#include "audio.h"
#include "lib/types/types_interface.h"
#include "lib/types/atomic.h"
#include "mirror_types.h"
#include "host_def.h"
#include "platform.h"
#include "quick_ev.h"
#include "devices/quick_snapshot.h"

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
#include "dib_surface.h"
#include "nt_graph.h"
#include "lifecycle.h"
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

static IBOOL softpc_sound_reset_failed;
static IBOOL softpc_clock_failed;

#ifdef _WIN32
/* The native timer only wakes the executor. Actual elapsed time determines
   the original HOST_IDEAL_ALARM heartbeats; host_timer_event() stays
   on the machine/executor thread where the original device state lives. */
static HANDLE softpc_clock_timer;
static HANDLE softpc_executor_event;
static int softpc_executor_wait_failed;
static lib_atomic_i32 softpc_clock_pending;
static lib_u64 softpc_clock_sample;
static lib_u64 softpc_clock_paused_elapsed;
static lib_u64 softpc_clock_ticks(void);
static lib_atomic_i32 softpc_executor_wake_pending;
static void (*softpc_executor_callback)(void *);
static void *softpc_executor_callback_context;

static VOID CALLBACK softpc_clock_tick(PVOID context, BOOLEAN fired)
{
    UNUSED(context);
    UNUSED(fired);
    /* The host timer is not allowed to mutate CCPU state.  The generated
       executor consumes this mailbox at an instruction boundary and then
       performs the original timer event on its owning thread. */
    lib_atomic_i32_store_explicit(&softpc_clock_pending, 1,
        LIB_MEMORY_ORDER_RELEASE);
    SetEvent(softpc_executor_event);
}
#endif

/* Timer and control threads never mutate CPU/device state.  They only cause
 * the generated executor to leave its original quick loop, after which the
 * normal CCPU instruction boundary consumes the pending mailbox record. */
IBOOL softpc_platform_has_pending_executor_event(void)
{
#ifdef _WIN32
    return lib_atomic_i32_load_explicit(&softpc_clock_pending,
               LIB_MEMORY_ORDER_ACQUIRE) > 0 ||
           lib_atomic_i32_load_explicit(&softpc_executor_wake_pending,
               LIB_MEMORY_ORDER_ACQUIRE) > 0;
#else
    return FALSE;
#endif
}

/* A frontend may request that an HLT loop return to its owning executor so
 * queued keyboard/mouse input can be applied.  This is deliberately separate
 * from the 20Hz device clock: waking must not advance the PIT, video, or
 * controller state. */
void softpc_platform_request_executor_wake(void)
{
#ifdef _WIN32
    lib_atomic_i32_store_explicit(&softpc_executor_wake_pending, 1,
        LIB_MEMORY_ORDER_RELEASE);
    if (softpc_executor_event != NULL)
        SetEvent(softpc_executor_event);
#endif
}

/* Used by CCPU HLT and original keyboard idle after pending sources have
 * been checked. The auto-reset event avoids a polling spin: either the
 * original host timer or frontend input wakes this executor immediately. */
void softpc_platform_wait_for_executor_event(void)
{
#ifdef _WIN32
    if (softpc_executor_event == NULL ||
        WaitForSingleObject(softpc_executor_event, INFINITE) != WAIT_OBJECT_0)
    {
        softpc_executor_wait_failed = 1;
        softpc_ccpu_lifecycle_return_outer();
    }
#endif
}

int softpc_platform_executor_ready(void)
{
#ifdef _WIN32
    return softpc_executor_event != NULL && !softpc_clock_failed &&
        !softpc_executor_wait_failed && !softpc_sound_reset_failed &&
        SbGetStatus() == LIB_STATUS_OK;
#else
    return 0;
#endif
}

void softpc_platform_set_boot_clock(int active)
{
#ifdef _WIN32
    /* Timer availability is owned by original timer.c.  Reset may call this
       legacy lifecycle hook, but it must not manufacture guest heartbeats. */
    if (!active) {
        softpc_clock_sample = softpc_clock_ticks();
        softpc_clock_paused_elapsed = 0;
        lib_atomic_i32_store_explicit(&softpc_clock_pending, 0,
            LIB_MEMORY_ORDER_RELEASE);
    }
#else
    UNUSED(active);
#endif
}

void softpc_platform_set_runtime_heartbeat(int enabled)
{
    /* Join before suspending output. Retain elapsed time and control wakes. */
    if (!enabled && !softpc_platform_set_clock_running(0))
        goto clock_failed;
    SbSetRunning(enabled != 0);
    /* Preserve the original keyboard idle policy at executor entry. */
    IDLE_ctl(enabled);
    if (enabled) IDLE_init();
#ifdef _WIN32
    /* Initial entry precedes host_timer_init. Later resumes restart the
       producer only after output restoration has finished. */
    if (enabled && softpc_executor_event != NULL &&
        SbGetStatus() == LIB_STATUS_OK &&
        !softpc_platform_set_clock_running(1))
        goto clock_failed;
#endif
    return;
clock_failed:
    softpc_clock_failed = TRUE;
    softpc_ccpu_lifecycle_request_exit();
    if (softpc_ccpu_lifecycle_exit_requested())
        softpc_ccpu_lifecycle_return_outer();
}

void softpc_platform_set_executor_callback(void (*callback)(void *),
                                           void *context)
{
    softpc_executor_callback_context = context;
    softpc_executor_callback = callback;
}

CHAR *SPC_Product_Name = "SoftPC";

void host_memset(address, value, size) char *address;
char value;
unsigned int size;
{
    if (address != NULL)
        lib_memory_set(address, (unsigned char)value, size);
}

void memfill(unsigned char data, unsigned char *first, unsigned char *last)
{
    if (first != NULL && last >= first)
        lib_memory_set(first, data,
               (lib_size)(last - first) + 1u);
}

void fwd_word_fill(unsigned short data, unsigned char *destination, int count)
{
    int index;
    for (index = 0; destination != NULL && index < count; ++index)
    {
        destination[index * 2] = (unsigned char)data;
        destination[index * 2 + 1] = (unsigned char)(data >> 8u);
    }
}

void memset4(unsigned int data, unsigned int *destination, unsigned int count)
{
    unsigned int index;
    for (index = 0u; destination != NULL && index < count; ++index)
        destination[index] = data;
}

#define SOFTPC_CONFIG_GFX_ADAPTER 54u
#define SOFTPC_VGA_ADAPTER 5u


/* Original idetect.c owns the idle decision. Keep pending work on its normal
   CCPU dispatch path; a signal between this check and wait remains latched in
   the auto-reset event. Timer/input/control producers all signal this event. */
void host_release_timeslice(void)
{
#ifdef _WIN32
    if (!softpc_platform_has_pending_executor_event()) {
        softpc_platform_wait_for_executor_event();
    }
#endif
}

/* The original CMOS controller expects the product configuration service.
 * A standalone fixed machine exposes no mutable product configuration: its
 * concrete media and memory are already supplied by softpc_machine_options. */
static CHAR softpc_empty_config_value[] = "";
#define SOFTPC_CONFIG_HARD_DISK1_NAME 25u
#define SOFTPC_CONFIG_HARD_DISK2_NAME 26u
#define SOFTPC_CONFIG_FLOPPY_A_DEVICE 51u
#define SOFTPC_CONFIG_WIN_SIZE 55u

/* The original CMOS controller owns its register values.  This host port
   reports only which concrete fixed-media backends have been attached. */
half_word softpc_host_cmos_fixed_disk_type(void)
{
    half_word disk = 0u;
    if (softpc_hdd_media_config_path(0u) != NULL &&
        softpc_hdd_media_config_path(0u)[0] != '\0')
        disk = 0x30u;
    if (softpc_hdd_media_config_path(1u) != NULL &&
        softpc_hdd_media_config_path(1u)[0] != '\0')
        disk |= 0x04u;
    return disk;
}
void *config_inquire(host_id, values)
UTINY host_id;
void *values;
{
    UNUSED(values);
    if (host_id == SOFTPC_CONFIG_GFX_ADAPTER)
        return (void *)(ULONG_PTR)SOFTPC_VGA_ADAPTER;
    /* nt_graph obtains this historical scalar through config_inquire(),
       encoded as a pointer.  The original NT host uses scale 2 by default. */
    if (host_id == SOFTPC_CONFIG_WIN_SIZE)
        return (void *)(ULONG_PTR)2u;
    if (host_id == SOFTPC_CONFIG_HARD_DISK1_NAME)
        return (void *)(softpc_hdd_media_config_path(0u) != NULL ? softpc_hdd_media_config_path(0u) : softpc_empty_config_value);
    if (host_id == SOFTPC_CONFIG_HARD_DISK2_NAME)
        return (void *)(softpc_hdd_media_config_path(1u) != NULL ? softpc_hdd_media_config_path(1u) : softpc_empty_config_value);
    if (host_id == SOFTPC_CONFIG_FLOPPY_A_DEVICE)
        return softpc_platform_floppy_config_value();
    /* config_inquire historically transports both string paths and scalar
       settings through void *.  Never use the empty-string address as a
       scalar false value: original code casts these settings to integers.
       The fixed standalone machine exposes no LIM, product security, NPX
       switch, printer/serial flush or other product configuration. */
    switch (host_id)
    {
    case C_EXTENDED_MEM_SIZE:
    case C_LIM_SIZE:
    case C_MEM_LIMIT:
    case C_SECURE:
    case C_SECURE_MASK:
    case C_SWITCHNPX:
    case C_SOUND:
        return (void *)0;
    }
    return softpc_empty_config_value;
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
#ifdef _WIN32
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
    resource = FindResourceA(NULL, MAKEINTRESOURCEA(identifier), RT_RCDATA);
    if (resource == NULL || (bytes = SizeofResource(NULL, resource)) == 0u)
        return 0L;
    loaded = LoadResource(NULL, resource);
    if (loaded == NULL)
        return 0L;
    if (bytes > (DWORD)maximum)
        bytes = (DWORD)maximum;
    lib_memory_copy((void *)destination, LockResource(loaded), (lib_size)bytes);
    return (long)bytes;
#else
    UNUSED(name);
    UNUSED(destination);
    UNUSED(maximum);
    return 0L;
#endif
}

void config_get(host_id, values)
    UTINY host_id;
void **values;
{
    UNUSED(host_id);
    if (values != NULL)
        *values = NULL;
}

SHORT config_put(host_id, error_data)
UTINY host_id;
void *error_data;
{
    UNUSED(host_id);
    UNUSED(error_data);
    return 0;
}

SHORT host_runtime_inquire(what)
UTINY what;
{
    if (what == C_SOUND_ON)
        return TRUE;
    return 0;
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

void config_activate(host_id, req_state)
    UTINY host_id;
BOOL req_state;
{
    UNUSED(host_id);
    UNUSED(req_state);
}

BOOL config_get_active(host_id)
UTINY host_id;
{
    if (host_id < SOFTPC_CONFIG_HARD_DISK1_NAME ||
        host_id > SOFTPC_CONFIG_HARD_DISK2_NAME)
        return FALSE;
    return softpc_hdd_media_config_path(host_id -
                                         SOFTPC_CONFIG_HARD_DISK1_NAME) != NULL;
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

int softpc_platform_set_clock_running(int running)
{
#ifdef _WIN32
    if (!running) {
        if (softpc_clock_timer == NULL) return 1;
        if (!DeleteTimerQueueTimer(NULL, softpc_clock_timer,
                INVALID_HANDLE_VALUE)) return 0;
        softpc_clock_timer = NULL;
        softpc_clock_paused_elapsed = softpc_clock_ticks() - softpc_clock_sample;
        return 1;
    }
    if (softpc_executor_event == NULL) return 0;
    if (softpc_clock_timer != NULL) return 1;
    quick_tick_rebaseline();
    softpc_clock_sample = softpc_clock_ticks() - softpc_clock_paused_elapsed;
    if (!CreateTimerQueueTimer(&softpc_clock_timer, NULL,
            softpc_clock_tick, NULL, 50u, 50u, WT_EXECUTEDEFAULT)) {
        softpc_clock_timer = NULL;
        return 0;
    }
    return 1;
#else
    UNUSED(running);
    return 0;
#endif
}

void host_timer_init(void)
{
#ifdef _WIN32
    softpc_clock_sample = softpc_clock_ticks();
    softpc_clock_paused_elapsed = 0;
    if (softpc_executor_event == NULL)
        softpc_executor_event = CreateEventA(NULL, FALSE, FALSE, NULL);
    if (!softpc_platform_set_clock_running(1))
        softpc_clock_failed = TRUE;
#endif
}

quick_event_delays host_delays = {0, 0, 0, 0, 0, 0, 25000};
void host_set_hw_int(void)
{
    c_cpu_interrupt(CPU_HW_INT, 0);
}

void host_clear_hw_int(void)
{
    c_cpu_clearHwInt();
}

/* CPU_40's original keyboard controller sets the CCPU reset bit and then
 * calls this historical host notification. CCPU's original NT endpoint is
 * empty; the sole executor is already executing the 8042 command, so no
 * second scheduler or CPU-state owner is needed here. */
void host_cpu_interrupt(void)
{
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
    /* quick_ev.c calibrates the original CCPU time-to-jump conversion from
       this host heartbeat.  It is machine timing support, not a frontend
       cadence or an invented guest tick. */
    quick_tick_recalibrate();
    host_com_heart_beat();
    host_lpt_heart_beat();
    time_strobe();
    PlayContinuousTone();
    softpc_platform_executor_event();
}

void softpc_platform_dispatch_pending_events(void)
{
#ifdef _WIN32
    if (lib_atomic_i32_exchange_explicit(&softpc_clock_pending, 0,
            LIB_MEMORY_ORDER_ACQ_REL)) {
        lib_u64 now = softpc_clock_ticks();
        if (!softpc_clock_failed && now - softpc_clock_sample >= HOST_IDEAL_ALARM) {
            softpc_clock_sample += HOST_IDEAL_ALARM;
            /* Leave elapsed backlog for the next instruction boundary. */
            lib_atomic_i32_store_explicit(&softpc_clock_pending, 1,
                LIB_MEMORY_ORDER_RELEASE);
            host_timer_event();
        }
    }
    if (lib_atomic_i32_exchange_explicit(&softpc_executor_wake_pending, 0,
            LIB_MEMORY_ORDER_ACQ_REL))
        softpc_platform_executor_event();
#endif
}

void softpc_platform_executor_event(void)
{
    if (softpc_executor_callback != NULL)
        (*softpc_executor_callback)(softpc_executor_callback_context);
    if (!softpc_ccpu_lifecycle_exit_requested() &&
        SbService() != LIB_STATUS_OK)
        softpc_ccpu_lifecycle_request_exit();
    /* The original keyboard polling service may have entered nested
       host_simulate frames.  A standalone stop returns to the outer executor
       frame; it does not alter normal device/BOP unwinds. */
    if (softpc_ccpu_lifecycle_exit_requested())
        softpc_ccpu_lifecycle_return_outer();
}

void host_note_queue_added(IU32 value)
{
    UNUSED(value);
}

/* nt_timer.c used the NT performance counter for CCPU's quick-event
 * recalibration.  Do the same at the standalone host boundary: clock() is
 * process CPU time, so it stops advancing while the window/event loop waits
 * and makes a real machine's elapsed-time accounting depend on host load. */
static lib_u64 softpc_clock_ticks(void)
{
    lib_u64 frequency;
    lib_u64 counter;
    ULONGLONG seconds;
    ULONGLONG remainder;
    ULONGLONG microseconds;

    if (base_clock_monotonic_counter(&counter, &frequency) != LIB_STATUS_OK) {
        softpc_clock_failed = TRUE;
        softpc_ccpu_lifecycle_request_exit();
        return 0;
    }
    seconds = (ULONGLONG)counter / (ULONGLONG)frequency;
    remainder = (ULONGLONG)counter % (ULONGLONG)frequency;
    microseconds = seconds * 1000000ULL +
                   (remainder * 1000000ULL) / (ULONGLONG)frequency;
    return microseconds;
}

void host_q_write_timestamp(QTIMESTAMP_PTR stamp)
{
    IUH now = (IUH)softpc_clock_ticks();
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

extern IU32 c_cpu_q_calib_read(void);

IUH host_get_q_calib_val(void)
{
    return c_cpu_q_calib_read();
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
        softpc_sound_reset_failed = TRUE;
        softpc_ccpu_lifecycle_request_exit();
    }
}
void host_timer_shutdown(void)
{
#ifdef _WIN32
    if (softpc_clock_timer != NULL)
    {
        (void)DeleteTimerQueueTimer(NULL, softpc_clock_timer,
                                    INVALID_HANDLE_VALUE);
        softpc_clock_timer = NULL;
    }
    if (softpc_executor_event != NULL)
        CloseHandle(softpc_executor_event);
    softpc_executor_event = NULL;
    softpc_executor_wait_failed = 0;
    softpc_clock_failed = FALSE;
#endif
}
void host_reset(void)
{
    softpc_platform_audio_reset();
    /* Both cold and guest resets reach here after rebuilding the I/O table. */
    if (!softpc_sound_reset_failed && !SbInitialize()) {
        softpc_sound_reset_failed = TRUE;
        softpc_ccpu_lifecycle_request_exit();
    }
}
/* The detached executor has no product logger.  Keep its optional diagnostic
 * stream valid so CCPU fault reports remain usable during standalone testing. */
FILE *trace_file = NULL;

static SHORT softpc_error_ignore()
{
    return 0;
}

static ERRORFUNCS softpc_error_functions = {
    softpc_error_ignore,
    softpc_error_ignore,
    softpc_error_ignore};
/* Original error.h only declares this table for BUILDING_CPU_TOOL. */
extern ERRORFUNCS *working_error_funcs;
extern VIDEOFUNCS nt_video_funcs;

/* `reset.c` remains the original owner of its GWI table storage.  Bind the
   standalone endpoints once before the original firmware reset runs. */
void softpc_platform_bind_reset_host_functions(void)
{
    extern KEYBDFUNCS softpc_keyboard_host_functions;

    softpc_sound_reset_failed = FALSE;
    nt_video_funcs.start_update = softpc_standalone_dib_begin_host_update;
    nt_video_funcs.end_update = softpc_standalone_dib_end_host_update;
    working_video_funcs = &nt_video_funcs;
    working_keybd_funcs = &softpc_keyboard_host_functions;
    working_error_funcs = &softpc_error_functions;
}

void LIM_b_write(sys_addr intel_addr)
{
    UNUSED(intel_addr);
}

void LIM_w_write(sys_addr intel_addr)
{
    UNUSED(intel_addr);
}

#undef host_simulate
/* CPU_40's original host contract dispatches through this slot.  The
 * standalone machine has one executor, so bind it directly at load time. */
void (*host_simulate_func)() = c_cpu_simulate;
void host_simulate(void)
{
    c_cpu_simulate();
}
