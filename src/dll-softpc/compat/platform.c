#include "audio_interface.h"
#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "lib/types/atomic_interface.h"
#include "mirror_types_interface.h"
#include "host_def.h"
#include "platform_interface.h"
#include "quick_ev.h"
#include "devices/quick_snapshot_interface.h"

#include <stdio.h>
#include <time.h>

#include "cpu4.h"
#include "cpu_vid.h"
#include "xt.h"
#include "error.h"
#include "fdisk.h"
#include "gfi.h"
#include "config.h"
#include "ios.h"
#include "ica.h"
#include "timestmp.h"
#include "timeval.h"
#include "timer.h"
#include "idetect.h"
#include "keyboard.h"
#include "gmi.h"
#include "gfx_upd.h"
#include "egaports.h"
#include "egamode.h"
#include "gvi.h"
#include "egagraph.h"
#include "egavideo.h"
#include "video.h"
#include "host_com.h"
#include "virtual.h"
#include "dib_surface_interface.h"
#include "nt_graph.h"
#include "lifecycle_interface.h"
#include "hdd_media.h"
#include "nt_sb.h"
#include "sndblst.h"
#include "c_main.h"
#include "lib/base/clock_interface.h"
#include "lib/base/sync_interface.h"

/*
 * Minimal host ports for the detached CCPU.  These are deliberately machine
 * mechanics only: RAM allocation, a monotonic event clock, and interrupt
 * notification.  There is no product-session or service-dispatch layer here.
 */

static IBOOL dll_softpc_compat_sound_reset_failed;
static IBOOL dll_softpc_compat_clock_failed;

/* The native timer only wakes the executor. Actual elapsed time determines
   the original HOST_IDEAL_ALARM heartbeats; host_timer_event() stays
   on the machine/executor thread where the original device state lives. */
static HANDLE dll_softpc_compat_clock_timer;
static HANDLE dll_softpc_compat_executor_event;
static int dll_softpc_compat_executor_wait_failed;
static lib_atomic_i32 dll_softpc_compat_clock_pending;
static lib_u64 dll_softpc_compat_clock_sample;
static lib_u64 dll_softpc_compat_clock_paused_elapsed;
static lib_u64 dll_softpc_compat_clock_ticks(void);
static lib_atomic_i32 dll_softpc_compat_executor_wake_pending;
static void (*dll_softpc_compat_executor_callback)(void *);
static void *dll_softpc_compat_executor_callback_context;

static VOID CALLBACK dll_softpc_compat_clock_tick(PVOID context, BOOLEAN fired)
{
    UNUSED(context);
    UNUSED(fired);
    /* The host timer is not allowed to mutate CCPU state.  The generated
       executor consumes this mailbox at an instruction boundary and then
       performs the original timer event on its owning thread. */
    softpc_platform_request_clock();
    SetEvent(dll_softpc_compat_executor_event);
}

/* Timer and control threads never mutate CPU/device state.  They only cause
 * the generated executor to leave its original quick loop, after which the
 * normal CCPU instruction boundary consumes the pending mailbox record. */
IBOOL softpc_platform_has_pending_executor_event(void)
{
    return lib_atomic_i32_load_explicit(&dll_softpc_compat_clock_pending,
               LIB_MEMORY_ORDER_ACQUIRE) > 0 ||
           lib_atomic_i32_load_explicit(&dll_softpc_compat_executor_wake_pending,
               LIB_MEMORY_ORDER_ACQUIRE) > 0;
}

/* A frontend may request that an HLT loop return to its owning executor so
 * queued keyboard/mouse input can be applied.  This is deliberately separate
 * from the 20Hz device clock: waking must not advance the PIT, video, or
 * controller state. */
void dll_softpc_compat_platform_request_executor_wake(void)
{
    lib_atomic_i32_store_explicit(&dll_softpc_compat_executor_wake_pending, 1,
        LIB_MEMORY_ORDER_RELEASE);
    if (dll_softpc_compat_executor_event != NULL)
        SetEvent(dll_softpc_compat_executor_event);
}

/* Used by CCPU HLT and original keyboard idle after pending sources have
 * been checked. The auto-reset event avoids a polling spin: either the
 * original host timer or frontend input wakes this executor immediately. */
void softpc_platform_wait_for_executor_event(void)
{
    if (dll_softpc_compat_executor_event == NULL ||
        WaitForSingleObject(dll_softpc_compat_executor_event, INFINITE) != WAIT_OBJECT_0)
    {
        dll_softpc_compat_executor_wait_failed = 1;
        dll_softpc_compat_ccpu_lifecycle_return_outer();
    }
}

int dll_softpc_compat_platform_executor_ready(void)
{
    return dll_softpc_compat_executor_event != NULL && !dll_softpc_compat_clock_failed &&
        !dll_softpc_compat_executor_wait_failed && !dll_softpc_compat_sound_reset_failed &&
        SbGetStatus() == LIB_STATUS_OK;
}

void dll_softpc_compat_platform_reset_boot_clock(void)
{
    dll_softpc_compat_clock_sample = dll_softpc_compat_clock_ticks();
    dll_softpc_compat_clock_paused_elapsed = 0;
    lib_atomic_i32_store_explicit(&dll_softpc_compat_clock_pending, 0, LIB_MEMORY_ORDER_RELEASE);
}

void dll_softpc_compat_platform_set_runtime_heartbeat(int enabled)
{
    if (!enabled && !dll_softpc_compat_platform_set_clock_running(0))
        goto clock_failed;
    /* Preserve the original keyboard idle policy at executor entry. */
    IDLE_ctl(enabled);
    if (enabled) IDLE_init();
    /* Initial entry precedes host_timer_init. */
    if (enabled && dll_softpc_compat_executor_event != NULL &&
        SbGetStatus() == LIB_STATUS_OK &&
        !dll_softpc_compat_platform_set_clock_running(1))
        goto clock_failed;
    return;
clock_failed:
    if (SbGetStatus() == LIB_STATUS_OK) dll_softpc_compat_clock_failed = TRUE;
    dll_softpc_compat_ccpu_lifecycle_request_exit();
    if (softpc_ccpu_lifecycle_exit_requested())
        dll_softpc_compat_ccpu_lifecycle_return_outer();
}

void dll_softpc_compat_platform_set_executor_callback(void (*callback)(void *),
                                           void *context)
{
    dll_softpc_compat_executor_callback_context = context;
    dll_softpc_compat_executor_callback = callback;
}

CHAR *SPC_Product_Name = "SoftPC";

#define DLL_SOFTPC_COMPAT_CONFIG_GFX_ADAPTER 54u
#define DLL_SOFTPC_COMPAT_VGA_ADAPTER 5u


/* Original idetect.c owns the idle decision. Keep pending work on its normal
   CCPU dispatch path; a signal between this check and wait remains latched in
   the auto-reset event. Timer/input/control producers all signal this event. */
void host_release_timeslice(void)
{
    if (!softpc_platform_has_pending_executor_event()) {
        softpc_platform_wait_for_executor_event();
    }
}

/* The original CMOS controller expects the product configuration service.
 * A standalone fixed machine exposes no mutable product configuration: its
 * concrete media and memory are already supplied by softpc_machine_options. */
static CHAR dll_softpc_compat_empty_config_value[] = "";
#define DLL_SOFTPC_COMPAT_CONFIG_HARD_DISK1_NAME 25u
#define DLL_SOFTPC_COMPAT_CONFIG_HARD_DISK2_NAME 26u
#define DLL_SOFTPC_COMPAT_CONFIG_FLOPPY_A_DEVICE 51u
#define DLL_SOFTPC_COMPAT_CONFIG_WIN_SIZE 55u

/* The original CMOS controller owns its register values.  This host port
   reports only which concrete fixed-media backends have been attached. */
half_word softpc_host_cmos_fixed_disk_type(void)
{
    return (dll_softpc_compat_hdd_media_config_path(0u) ? 0x30u : 0u) |
        (dll_softpc_compat_hdd_media_config_path(1u) ? 0x04u : 0u);
}
void *config_inquire(host_id, values)
UTINY host_id;
void *values;
{
    UNUSED(values);
    switch (host_id) {
    case DLL_SOFTPC_COMPAT_CONFIG_GFX_ADAPTER:
        return (void *)(ULONG_PTR)DLL_SOFTPC_COMPAT_VGA_ADAPTER;
    case DLL_SOFTPC_COMPAT_CONFIG_WIN_SIZE:
        return (void *)(ULONG_PTR)2u;
    case DLL_SOFTPC_COMPAT_CONFIG_HARD_DISK1_NAME:
    case DLL_SOFTPC_COMPAT_CONFIG_HARD_DISK2_NAME: {
        const CHAR *path = dll_softpc_compat_hdd_media_config_path(host_id - DLL_SOFTPC_COMPAT_CONFIG_HARD_DISK1_NAME);
        return (void *)(path ? path : dll_softpc_compat_empty_config_value);
    }
    case DLL_SOFTPC_COMPAT_CONFIG_FLOPPY_A_DEVICE:
        return dll_softpc_compat_platform_floppy_config_value();
    /* config_inquire historically transports both string paths and scalar
       settings through void *.  Never use the empty-string address as a
       scalar false value: original code casts these settings to integers.
       The fixed standalone machine exposes no LIM, product security, NPX
       switch, printer/serial flush or other product configuration. */
    case C_EXTENDED_MEM_SIZE:
    case C_LIM_SIZE:
    case C_MEM_LIMIT:
    case C_SECURE:
    case C_SECURE_MASK:
    case C_SWITCHNPX:
    case C_SOUND:
        return (void *)0;
    }
    return dll_softpc_compat_empty_config_value;
}

/* Original ROM loading is a machine resource lookup.  The standalone VM
   embeds its fixed firmware as RCDATA, so launching it never depends on the
   process working directory or an adjacent ROM directory. */
long host_read_resource(resource_id, name, destination, maximum, binary)
int resource_id;
char *name;
host_addr destination;
int maximum;
int binary;
{
    UNUSED(resource_id);
    UNUSED(binary);
    extern IMAGE_DOS_HEADER __ImageBase;
    HMODULE module = (HMODULE)&__ImageBase;
    HRSRC resource;
    HGLOBAL loaded;
    DWORD bytes;
    int identifier;

    if (name == NULL || destination == 0 || maximum <= 0)
        return 0L;
    if (lib_text_compare(name, "bios1.rom") == 0)
        identifier = 101;
    else if (lib_text_compare(name, "bios4.rom") == 0)
        identifier = 102;
    else if (lib_text_compare(name, "v7vga.rom") == 0)
        identifier = 103;
    else
        return 0L;
    resource = FindResourceA(module, MAKEINTRESOURCEA(identifier), RT_RCDATA);
    if (resource == NULL || (bytes = SizeofResource(module, resource)) == 0u)
        return 0L;
    loaded = LoadResource(module, resource);
    if (loaded == NULL)
        return 0L;
    if (bytes > (DWORD)maximum)
        bytes = (DWORD)maximum;
    lib_memory_copy((void *)destination, LockResource(loaded), (lib_size)bytes);
    return (long)bytes;
}

void config_get(host_id, values)
    UTINY host_id;
void **values;
{
    UNUSED(host_id);
    if (values != NULL)
        *values = NULL;
}

SHORT config_put(host_id, dll_softpc_compat_error_data)
UTINY host_id;
void *dll_softpc_compat_error_data;
{
    UNUSED(host_id);
    UNUSED(dll_softpc_compat_error_data);
    return 0;
}

SHORT host_runtime_inquire(what)
UTINY what;
{
    return what == C_SOUND_ON;
}

/* GFI's old product configuration callbacks are retained as inert fixed-VM
   ports.  Actual image attachment installs the standalone GFI server directly
   and does not use a runtime configuration graph. */
void host_runtime_set(what, value)
    UTINY what;
SHORT value;
{
    UNUSED(what);
    UNUSED(value);
}

void config_activate(host_id, dll_softpc_compat_req_state)
    UTINY host_id;
BOOL dll_softpc_compat_req_state;
{
    UNUSED(host_id);
    UNUSED(dll_softpc_compat_req_state);
}

BOOL config_get_active(host_id)
UTINY host_id;
{
    return dll_softpc_compat_hdd_media_config_path(host_id - DLL_SOFTPC_COMPAT_CONFIG_HARD_DISK1_NAME) != NULL;
}

SHORT host_gfi_rdiskette_valid(host_id, values, error)
UTINY host_id;
ConfigValues *values;
CHAR *error;
{
    UNUSED(host_id);
    UNUSED(values);
    UNUSED(error);
    return C_CONFIG_OP_OK;
}

SHORT host_gfi_rdiskette_active(host_id, active, error)
UTINY host_id;
BOOL active;
CHAR *error;
{
    UNUSED(host_id);
    UNUSED(active);
    UNUSED(error);
    return C_CONFIG_OP_OK;
}

void host_gfi_rdiskette_change(host_id, apply)
    UTINY host_id;
BOOL apply;
{
    UNUSED(host_id);
    UNUSED(apply);
}

time_t host_time(time_t *location)
{
    return time(location);
}

struct host_tm *host_localtime(time_t *clock_value)
{
    static struct host_tm result;
    struct tm *native_time;
    if (clock_value == NULL)
        return NULL;
    native_time = localtime(clock_value);
    if (native_time == NULL)
        return NULL;
    result.tm_sec = native_time->tm_sec;
    result.tm_min = native_time->tm_min;
    result.tm_hour = native_time->tm_hour;
    result.tm_mday = native_time->tm_mday;
    result.tm_mon = native_time->tm_mon;
    result.tm_year = native_time->tm_year;
    result.tm_wday = native_time->tm_wday;
    result.tm_yday = native_time->tm_yday;
    result.tm_isdst = native_time->tm_isdst;
    return &result;
}

/* The original 8253 remains responsible for guest time.  These functions
   are only its standalone host ports: wall-clock sampling, executor
   scheduling, host-speed calibration, and optional speaker presentation. */
void host_gettimeofday(struct host_timeval *value, struct host_timezone *zone)
{
    FILETIME file_time;
    ULARGE_INTEGER ticks;
    const ULONGLONG unix_epoch_in_filetime = 116444736000000000ULL;
    ULONGLONG microseconds;

    if (value == NULL)
        return;
    GetSystemTimeAsFileTime(&file_time);
    ticks.LowPart = file_time.dwLowDateTime;
    ticks.HighPart = file_time.dwHighDateTime;
    microseconds = (ticks.QuadPart - unix_epoch_in_filetime) / 10ULL;
    value->tv_sec = (IS32)(microseconds / 1000000ULL);
    value->tv_usec = (IS32)(microseconds % 1000000ULL);
    if (zone != NULL)
    {
        zone->tz_minuteswest = 0;
        zone->tz_dsttime = 0;
    }
}

IU32 host_speed(IU32 nominal_instructions)
{
    return nominal_instructions == 0u ? 1u : nominal_instructions;
}

/* BIOS timer setup precedes sound device initialization. */
static int dll_softpc_compat_start_clock(void)
{
    if (dll_softpc_compat_executor_event == NULL) return 0;
    if (dll_softpc_compat_clock_timer != NULL) return 1;
    quick_tick_rebaseline();
    dll_softpc_compat_clock_sample = dll_softpc_compat_clock_ticks() - dll_softpc_compat_clock_paused_elapsed;
    if (!CreateTimerQueueTimer(&dll_softpc_compat_clock_timer, NULL,
            dll_softpc_compat_clock_tick, NULL, 1u, 50u, WT_EXECUTEDEFAULT)) {
        dll_softpc_compat_clock_timer = NULL;
        return 0;
    }
    return 1;
}

int dll_softpc_compat_platform_set_clock_running(int running)
{
    if (!running && dll_softpc_compat_clock_timer != NULL) {
        if (!DeleteTimerQueueTimer(NULL, dll_softpc_compat_clock_timer,
                INVALID_HANDLE_VALUE)) return 0;
        dll_softpc_compat_clock_timer = NULL;
        dll_softpc_compat_clock_paused_elapsed = dll_softpc_compat_clock_ticks() - dll_softpc_compat_clock_sample;
    }
    if (running && dll_softpc_compat_clock_timer != NULL) return 1;
    SbSetRunning(running != 0);
    if (SbGetStatus() != LIB_STATUS_OK) return 0;
    if (!running || dll_softpc_compat_start_clock()) return 1;
    SbSetRunning(FALSE);
    return 0;
}

void host_timer_init(void)
{
    dll_softpc_compat_clock_sample = dll_softpc_compat_clock_ticks();
    dll_softpc_compat_clock_paused_elapsed = 0;
    if (dll_softpc_compat_executor_event == NULL)
        dll_softpc_compat_executor_event = CreateEventA(NULL, FALSE, FALSE, NULL);
    if (!dll_softpc_compat_start_clock())
        dll_softpc_compat_clock_failed = TRUE;
}

quick_event_delays host_delays = {0, 0, 0, 0, 0, 0, 25000};
void host_set_hw_int(void)
{
    c_cpu_interrupt(CPU_HW_INT, 0);
}

void PurgeLostIretHookLine(line_num, depth)
    IU16 line_num;
IU32 depth;
{
    UNUSED(line_num);
    UNUSED(depth);
}

void host_timer_event(void)
{
    /* Preserve the machine-facing portion of the original nt_timer heartbeat.
       Product scheduling (WOW, DEM, console switching and NT worker threads)
       is deliberately absent; these calls advance only restored devices and
       the standalone DIB renderer. */
    host_graphics_tick();
    /* Catch-up advances devices, but the stalled interval cannot measure CPU speed. */
    if (softpc_platform_clock_remainder() >= HOST_IDEAL_ALARM)
        quick_tick_rebaseline();
    else
        quick_tick_recalibrate();
    host_com_heart_beat();
    host_lpt_heart_beat();
    time_strobe();
    PlayContinuousTone();
    dll_softpc_compat_platform_executor_event();
}

void softpc_platform_request_clock(void)
{
    lib_atomic_i32_store_explicit(&dll_softpc_compat_clock_pending, 1, LIB_MEMORY_ORDER_RELEASE);
}

lib_u64 softpc_platform_clock_remainder(void)
{
    return dll_softpc_compat_clock_timer ? dll_softpc_compat_clock_ticks() - dll_softpc_compat_clock_sample :
        dll_softpc_compat_clock_paused_elapsed;
}

static void dll_softpc_compat_dispatch_clock(void)
{
    if (!dll_softpc_compat_clock_timer) return;
    lib_u64 elapsed = softpc_platform_clock_remainder();
    if (dll_softpc_compat_clock_failed) return;
    if (elapsed >= HOST_IDEAL_ALARM) {
        dll_softpc_compat_clock_sample += HOST_IDEAL_ALARM;
        /* Leave elapsed backlog for the next instruction boundary. */
        softpc_platform_request_clock();
        host_timer_event();
    } else {
        unsigned long pit = softpc_pit_service();
        lib_u64 remaining = HOST_IDEAL_ALARM - elapsed;
        DWORD ms = (DWORD)(((pit < remaining ? pit : remaining) + 999) / 1000);
        if (!ChangeTimerQueueTimer(NULL, dll_softpc_compat_clock_timer, ms ? ms : 1, 50)) {
            dll_softpc_compat_clock_failed = TRUE;
            dll_softpc_compat_ccpu_lifecycle_request_exit();
        }
    }
}

void softpc_platform_dispatch_pending_events(void)
{
    if (!softpc_platform_has_pending_executor_event()) return;
    if (lib_atomic_i32_exchange_explicit(&dll_softpc_compat_clock_pending, 0,
            LIB_MEMORY_ORDER_ACQ_REL))
        dll_softpc_compat_dispatch_clock();
    if (lib_atomic_i32_exchange_explicit(&dll_softpc_compat_executor_wake_pending, 0,
            LIB_MEMORY_ORDER_ACQ_REL))
        dll_softpc_compat_platform_executor_event();
}

void dll_softpc_compat_platform_executor_event(void)
{
    if (dll_softpc_compat_executor_callback != NULL)
        (*dll_softpc_compat_executor_callback)(dll_softpc_compat_executor_callback_context);
    if (!softpc_ccpu_lifecycle_exit_requested() &&
        SbService() != LIB_STATUS_OK)
        dll_softpc_compat_ccpu_lifecycle_request_exit();
    /* The original keyboard polling service may have entered nested
       host_simulate frames.  A standalone stop returns to the outer executor
       frame; it does not alter normal device/BOP unwinds. */
    if (softpc_ccpu_lifecycle_exit_requested())
        dll_softpc_compat_ccpu_lifecycle_return_outer();
}

void host_note_queue_added(IU32 value)
{
    UNUSED(value);
}

/* nt_timer.c used the NT performance counter for CCPU's quick-event
 * recalibration.  Do the same at the standalone host boundary: clock() is
 * process CPU time, so it stops advancing while the window/event loop waits
 * and makes a real machine's elapsed-time accounting depend on host load. */
static lib_u64 dll_softpc_compat_clock_ticks(void)
{
    lib_u64 frequency;
    lib_u64 counter;
    if (lib_base_clock_monotonic_counter(&counter, &frequency) != LIB_STATUS_OK) {
        dll_softpc_compat_clock_failed = TRUE;
        dll_softpc_compat_ccpu_lifecycle_request_exit();
        return 0;
    }
    return (counter / frequency) * 1000000ULL +
        (counter % frequency) * 1000000ULL / frequency;
}

void host_q_write_timestamp(QTIMESTAMP_PTR stamp)
{
    IUH now = (IUH)dll_softpc_compat_clock_ticks();
    stamp->data[0] = now;
    stamp->data[1] = 0;
}

IUH host_q_timestamp_diff(QTIMESTAMP_PTR begin, QTIMESTAMP_PTR end)
{
    return end->data[0] - begin->data[0];
}

IUH host_get_jump_restart(void)
{
    return 1000;
}

extern int soft_reset;

/* Ctrl-Alt-Del reaches this original keyboard BIOS hook. The host side of
   the original contract asserts the processor reset line; the original CCPU
   then restarts at the ROM reset vector and its normal BIOS reset path owns
   every controller initialization. */
void reboot(void)
{
    soft_reset = 1;
    c_cpu_interrupt(CPU_HW_RESET, 0);
}

void (*BIOS[256])() = {0};

/* Original reset.c asks the host only for presentation metadata and lifecycle
 * notifications.  A standalone machine has no product shell to notify. */
CHAR *host_get_version(void) { return ""; }
CHAR *host_get_unpublished_version(void) { return ""; }
CHAR *host_get_years(void) { return ""; }
CHAR *host_get_copyright(void) { return ""; }
void NIDDB_System_Reboot(void)
{
    /* Original BIOS calls this before recreating quick-event queues. */
    if (!SbTerminate()) {
        dll_softpc_compat_sound_reset_failed = TRUE;
        dll_softpc_compat_ccpu_lifecycle_request_exit();
    }
}
void host_timer_shutdown(void)
{
    if (dll_softpc_compat_clock_timer != NULL)
    {
        (void)DeleteTimerQueueTimer(NULL, dll_softpc_compat_clock_timer,
                                    INVALID_HANDLE_VALUE);
        dll_softpc_compat_clock_timer = NULL;
    }
    if (dll_softpc_compat_executor_event != NULL)
        CloseHandle(dll_softpc_compat_executor_event);
    dll_softpc_compat_executor_event = NULL;
    dll_softpc_compat_executor_wait_failed = 0;
    dll_softpc_compat_clock_failed = FALSE;
}
void host_reset(void)
{
    dll_softpc_compat_platform_audio_reset();
    /* Both cold and guest resets reach here after rebuilding the I/O table. */
    if (!dll_softpc_compat_sound_reset_failed && !SbInitialize()) {
        dll_softpc_compat_sound_reset_failed = TRUE;
        dll_softpc_compat_ccpu_lifecycle_request_exit();
    }
}
/* The detached executor has no product logger.  Keep its optional diagnostic
 * stream valid so CCPU fault reports remain usable during standalone testing. */
FILE *trace_file = NULL;

static SHORT dll_softpc_compat_error_ignore()
{
    return 0;
}

static ERRORFUNCS dll_softpc_compat_error_functions = {
    dll_softpc_compat_error_ignore,
    dll_softpc_compat_error_ignore,
    dll_softpc_compat_error_ignore};
/* Original error.h only declares this table for BUILDING_CPU_TOOL. */
extern ERRORFUNCS *working_error_funcs;
extern VIDEOFUNCS nt_video_funcs;

/* `reset.c` remains the original owner of its GWI table storage.  Bind the
   standalone endpoints once before the original firmware reset runs. */
void dll_softpc_compat_platform_bind_reset_host_functions(void)
{
    extern KEYBDFUNCS dll_softpc_compat_keyboard_host_functions;

    dll_softpc_compat_sound_reset_failed = FALSE;
    nt_video_funcs.start_update = dll_softpc_compat_standalone_dib_begin_host_update;
    nt_video_funcs.end_update = dll_softpc_compat_standalone_dib_end_host_update;
    working_video_funcs = &nt_video_funcs;
    working_keybd_funcs = &dll_softpc_compat_keyboard_host_functions;
    working_error_funcs = &dll_softpc_compat_error_functions;
}

void LIM_b_write(sys_addr intel_addr)
{
    UNUSED(intel_addr);
}

void LIM_w_write(sys_addr intel_addr)
{
    UNUSED(intel_addr);
}

void host_simulate(void)
{
    c_cpu_simulate();
}
