#include <windows.h>
#include "platform_probe_interface.h"
#include "lib/types/atomic_interface.h"
#include "lib/base/sync_interface.h"
#include "lib/base/clock_interface.h"
#include <assert.h>
#include <stdio.h>
#include <time.h>

static int controlled_clock, fail_counter;
static lib_u64 clock_microseconds;
static unsigned heartbeat_calls;
static lib_status read_counter(lib_u64 *counter, lib_u64 *frequency)
{
    if (fail_counter) return LIB_STATUS_IO_ERROR;
    if (!controlled_clock) return lib_base_clock_monotonic_counter(counter, frequency);
    *counter = clock_microseconds;
    *frequency = 1000000u;
    return LIB_STATUS_OK;
}
static void counted_time_strobe(void);

static int fail_event, fail_timer, fail_wait, fake_timer, fail_delete;
static int signal_on_wait;
static unsigned wait_calls, timer_calls;
static unsigned delete_calls;
static time_t supplied_time;
static time_t read_time(time_t *output)
{
    if (!supplied_time) return time(output);
    if (output) *output = supplied_time;
    return supplied_time;
}
static int fail_sound_init, fail_sound_term;
static unsigned sound_init_calls, sound_term_calls;
extern unsigned int SbInitialize(void);
extern int SbTerminate(void);
static unsigned int initialize_sound(void)
{
    ++sound_init_calls;
    return fail_sound_init ? 0 : SbInitialize();
}
static int terminate_sound(void)
{
    ++sound_term_calls;
    return fail_sound_term ? 0 : SbTerminate();
}
static WAITORTIMERCALLBACK saved_tick;
static int check_sound_order;
static void set_sound_running(int running);
static HANDLE WINAPI create_event(LPSECURITY_ATTRIBUTES a, BOOL manual,
    BOOL signaled, LPCSTR name)
{ return fail_event ? NULL : CreateEventA(a, manual, signaled, name); }
static BOOL WINAPI create_timer(PHANDLE timer, HANDLE queue,
    WAITORTIMERCALLBACK callback, PVOID context, DWORD due, DWORD period, ULONG flags)
{
    ++timer_calls;
    if (fake_timer && !fail_timer) {
        assert(due == 1u && period == 50u);
        saved_tick = callback;
        *timer = (HANDLE)(ULONG_PTR)1u;
        return TRUE;
    }
    return fail_timer ? FALSE :
        CreateTimerQueueTimer(timer, queue, callback, context, due, period, flags);
}
static DWORD scheduled_ms;
static BOOL WINAPI change_timer(HANDLE queue, HANDLE timer, DWORD due, DWORD period)
{
    if (!fake_timer) return ChangeTimerQueueTimer(queue, timer, due, period);
    assert(timer == (HANDLE)(ULONG_PTR)1u && period == 50u);
    scheduled_ms = due;
    return TRUE;
}
static BOOL WINAPI delete_timer(HANDLE queue, HANDLE timer, HANDLE completion)
{
    ++delete_calls;
    assert(completion == INVALID_HANDLE_VALUE); /* Return is a join barrier. */
    if (fail_delete) return FALSE;
    if (fake_timer) {
        assert(timer == (HANDLE)(ULONG_PTR)1u);
        saved_tick(NULL, FALSE); /* Last in-flight tick completes before join. */
        saved_tick = NULL;
        return TRUE;
    }
    return DeleteTimerQueueTimer(queue, timer, completion);
}
static DWORD WINAPI wait_event(HANDLE event, DWORD timeout)
{
    ++wait_calls;
    assert(timeout == INFINITE);
    if (signal_on_wait) {
        signal_on_wait = 0;
        lib_base_sync_sleep_milliseconds(20u); /* Deliberate test-only idle duration. */
        assert(SetEvent(event)); /* Signal after the idle pending check. */
    }
    if (fail_wait) {
        assert(wait_calls == 1u); /* Never retry an immediately failed HLT. */
        return WAIT_FAILED;
    }
    return WaitForSingleObject(event, timeout);
}
static unsigned baselines, calibrations;
extern void quick_tick_rebaseline(void);
extern void quick_tick_recalibrate(void);
static void counted_rebaseline(void) { ++baselines; quick_tick_rebaseline(); }
static void counted_calibration(void) { ++calibrations; quick_tick_recalibrate(); }
#define quick_tick_rebaseline counted_rebaseline
#define quick_tick_recalibrate counted_calibration
#define lib_base_clock_monotonic_counter read_counter
#define time_strobe counted_time_strobe
#define CreateEventA create_event
#define CreateTimerQueueTimer create_timer
#define ChangeTimerQueueTimer change_timer
#define DeleteTimerQueueTimer delete_timer
#define WaitForSingleObject wait_event
#define SbInitialize initialize_sound
#define SbTerminate terminate_sound
#define SbSetRunning set_sound_running
#define time read_time
#include "compat/platform.c"
#undef quick_tick_rebaseline
#undef quick_tick_recalibrate
#undef lib_base_clock_monotonic_counter
#undef time_strobe
#undef SbSetRunning
#undef time
#undef SbTerminate
#undef SbInitialize
#undef WaitForSingleObject
#undef CreateTimerQueueTimer
#undef ChangeTimerQueueTimer
#undef DeleteTimerQueueTimer
#undef CreateEventA

extern void time_strobe(void);
static void counted_time_strobe(void)
{
    ++heartbeat_calls;
    time_strobe();
}

extern void SbSetRunning(int running);
static unsigned sound_starts, sound_stops;
static void set_sound_running(int running)
{
    if (running) ++sound_starts;
    else ++sound_stops;
    if (check_sound_order) {
        /* A slow suspend/restore must not produce ticks during either call. */
        assert(softpc_clock_timer == NULL && saved_tick == NULL);
        assert(softpc_clock_pending == 1);
    }
    SbSetRunning(running);
}

static void fail_clock_in_executor(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    UNUSED(context); UNUSED(entry);
    assert(depth == 1u);
    fail_delete = 1;
    softpc_platform_set_runtime_heartbeat(0);
    assert(0); /* Failure must unwind before the runtime can park. */
}

static void verify_runtime_clock(platform_action reject_run, void *context)
{
    assert(softpc_platform_set_clock_running(0));
    fake_timer = 1;
    assert(softpc_platform_set_clock_running(1));
    lib_atomic_i32_store_explicit(&softpc_clock_pending, 1, LIB_MEMORY_ORDER_RELEASE);
    check_sound_order = 1;
    softpc_platform_set_runtime_heartbeat(0);
    assert(softpc_platform_executor_ready()); /* Stopped intentionally. */
    softpc_platform_request_executor_wake();
    assert(softpc_executor_wake_pending == 1);
    softpc_platform_set_runtime_heartbeat(1);
    check_sound_order = 0;
    assert(saved_tick != NULL && softpc_clock_pending == 1);
    fail_delete = 1;
    softpc_platform_set_runtime_heartbeat(0);
    assert(!softpc_platform_executor_ready());
    reject_run(context);
    assert(saved_tick != NULL); /* Failed join retains the live producer. */
    fail_delete = 0;
    host_timer_shutdown();
    softpc_ccpu_lifecycle_clear_exit();
    host_timer_init();
    softpc_platform_set_runtime_heartbeat(0);
    fail_timer = 1;
    softpc_platform_set_runtime_heartbeat(1);
    assert(!softpc_platform_executor_ready());
    reject_run(context);
    assert(saved_tick == NULL);
    fail_timer = 0;
    host_timer_shutdown();
    softpc_ccpu_lifecycle_clear_exit();
    fake_timer = 0;
    lib_atomic_i32_store_explicit(&softpc_clock_pending, 0, LIB_MEMORY_ORDER_RELEASE);
    lib_atomic_i32_store_explicit(&softpc_executor_wake_pending, 0, LIB_MEMORY_ORDER_RELEASE);
    host_timer_init();
    assert(softpc_platform_executor_ready());
    softpc_ccpu_lifecycle_observe(fail_clock_in_executor, NULL);
    reject_run(context);
    softpc_ccpu_lifecycle_observe(NULL, NULL);
    fail_delete = 0;
    host_timer_shutdown();
    softpc_ccpu_lifecycle_clear_exit();
    host_timer_init();
}

extern void reset(void);
static void reboot_failure(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    UNUSED(context); UNUSED(entry);
    assert(depth == 1u);
    NIDDB_System_Reboot();
    assert(softpc_ccpu_lifecycle_exit_requested());
}

static unsigned dispatch_calls;
static int stop_on_dispatch;
static void observe_dispatch(void *context)
{
    UNUSED(context);
    ++dispatch_calls;
    assert(softpc_clock_pending == 1);
    assert(softpc_executor_wake_pending == (dispatch_calls == 1 ? 1 : 0));
    if (stop_on_dispatch) softpc_ccpu_lifecycle_request_exit();
}

static void verify_pending_dispatch(platform_action run, void *context)
{
    assert(softpc_platform_set_clock_running(0));
    controlled_clock = 1;
    clock_microseconds = 5000000000ULL;
    softpc_platform_reset_boot_clock();
    fake_timer = 1;
    assert(softpc_platform_set_clock_running(1));
    softpc_platform_set_executor_callback(observe_dispatch, NULL);
    lib_atomic_i32_store_explicit(&softpc_clock_pending, 1, LIB_MEMORY_ORDER_RELEASE);
    softpc_platform_request_executor_wake();
    dispatch_calls = 0;
    clock_microseconds += HOST_IDEAL_ALARM;
    softpc_platform_dispatch_pending_events();
    assert(dispatch_calls == 2 && softpc_clock_pending == 1);
    softpc_platform_set_executor_callback(NULL, NULL);
    softpc_platform_dispatch_pending_events();
    assert(!softpc_platform_has_pending_executor_event());
    softpc_platform_dispatch_pending_events(); /* Empty is a no-op. */

    /* Real CCPU entry: exiting from the clock callback must leave wake pending. */
    softpc_platform_set_executor_callback(observe_dispatch, NULL);
    lib_atomic_i32_store_explicit(&softpc_clock_pending, 1, LIB_MEMORY_ORDER_RELEASE);
    softpc_platform_request_executor_wake();
    dispatch_calls = 0;
    stop_on_dispatch = 1;
    clock_microseconds += HOST_IDEAL_ALARM;
    run(context);
    assert(dispatch_calls == 1 && softpc_executor_wake_pending == 1);
    stop_on_dispatch = 0;
    softpc_platform_set_executor_callback(NULL, NULL);
    softpc_ccpu_lifecycle_clear_exit();
    softpc_platform_dispatch_pending_events();
    assert(!softpc_platform_has_pending_executor_event());
    assert(softpc_platform_set_clock_running(0));
    fake_timer = 0;
    controlled_clock = 0;
    softpc_platform_reset_boot_clock();
    lib_atomic_i32_store_explicit(&softpc_clock_pending, 0, LIB_MEMORY_ORDER_RELEASE);
    assert(softpc_platform_set_clock_running(1));
}

static void verify_elapsed_heartbeats(platform_action reject_run, void *context)
{
    unsigned index, before;
    assert(softpc_platform_set_clock_running(0));
    controlled_clock = 1;
    clock_microseconds = 5000000000ULL;
    softpc_platform_reset_boot_clock();
    fake_timer = 1;
    assert(softpc_platform_set_clock_running(1));
    before = heartbeat_calls;
    baselines = calibrations = 0;

    outb(0x43, 0x34);
    outb(0x40, 0);
    outb(0x40, 0x40);
    softpc_platform_dispatch_pending_events();
    assert(scheduled_ms == 14 && heartbeat_calls == before);
    /* A hundred scheduling notifications cannot manufacture a PIT interval. */
    clock_microseconds += 50000u;
    for (index = 0; index < 100; ++index) saved_tick(NULL, FALSE);
    softpc_platform_dispatch_pending_events();
    assert(heartbeat_calls == before && !softpc_clock_pending);
    clock_microseconds += 4925u;
    saved_tick(NULL, FALSE);
    softpc_platform_dispatch_pending_events();
    assert(heartbeat_calls == before + 1 && softpc_clock_pending);
    softpc_platform_dispatch_pending_events();
    assert(heartbeat_calls == before + 1 && !softpc_clock_pending);

    assert(!baselines && calibrations == 1);
    /* Delayed delivery is drained one heartbeat per CPU boundary. */
    clock_microseconds += 3u * HOST_IDEAL_ALARM;
    saved_tick(NULL, FALSE);
    for (index = 2; index <= 4; ++index) {
        softpc_platform_dispatch_pending_events();
        assert(heartbeat_calls == before + index && softpc_clock_pending);
        assert(baselines + calibrations == index);
        assert(calibrations == (index < 4 ? 1u : 2u));
    }
    softpc_platform_dispatch_pending_events();
    assert(!softpc_clock_pending);

    clock_microseconds += 17u;
    /* Preserve the fractional interval, excluding a pause longer than an
       x86 microsecond timestamp wrap. */
    assert(softpc_platform_set_clock_running(0));
    assert(softpc_clock_paused_elapsed == 17u);
    clock_microseconds += 9000000000ULL;
    assert(softpc_platform_set_clock_running(1));
    softpc_platform_dispatch_pending_events();
    assert(heartbeat_calls == before + 4);
    clock_microseconds += HOST_IDEAL_ALARM - 17u;
    saved_tick(NULL, FALSE);
    softpc_platform_dispatch_pending_events();
    assert(heartbeat_calls == before + 5);

    /* The production restore path discards bootstrap timing after joining. */
    clock_microseconds += 10000u;
    assert(softpc_platform_set_clock_running(0));
    softpc_platform_reset_boot_clock();
    assert(softpc_platform_set_clock_running(1));
    clock_microseconds += HOST_IDEAL_ALARM - 1u;
    saved_tick(NULL, FALSE);
    softpc_platform_dispatch_pending_events();
    assert(heartbeat_calls == before + 5);
    ++clock_microseconds;
    saved_tick(NULL, FALSE);
    softpc_platform_dispatch_pending_events();
    assert(heartbeat_calls == before + 6);

    fail_counter = 1;
    saved_tick(NULL, FALSE);
    softpc_platform_dispatch_pending_events();
    assert(heartbeat_calls == before + 6);
    assert(!softpc_platform_executor_ready());
    reject_run(context);
    fail_counter = 0;
    host_timer_shutdown();
    softpc_ccpu_lifecycle_clear_exit();
    fake_timer = controlled_clock = 0;
    softpc_platform_reset_boot_clock();
    host_timer_init();
}

static void assert_sound_ports(void)
{
    half_word value;
    outb(0x226u, 1u);
    outb(0x226u, 0u);
    inb(0x22au, &value);
    assert(value == 0xaau);
    outb(0x22cu, 0xe1u);
    inb(0x22au, &value);
    assert(value == 2u);
    inb(0x22au, &value);
    assert(value == 1u);
}

static lib_atomic_i32 pending_producer_done;
static DWORD WINAPI produce_pending_ticks(void *context)
{
    unsigned index;
    UNUSED(context);
    for (index = 0; index < 100000u; ++index)
        softpc_clock_tick(NULL, FALSE);
    lib_atomic_i32_store_explicit(&pending_producer_done, 1,
        LIB_MEMORY_ORDER_RELEASE);
    return 0;
}

static void verify_concurrent_pending(void)
{
    unsigned consumed = 0;
    HANDLE producer;
    /* Give the real producer its event lifetime, without guest callbacks. */
    assert(softpc_executor_event == NULL);
    softpc_executor_event = CreateEventA(NULL, FALSE, FALSE, NULL);
    assert(softpc_executor_event != NULL);
    producer = CreateThread(NULL, 0, produce_pending_ticks, NULL, 0, NULL);
    assert(producer != NULL);
    while (!lib_atomic_i32_load_explicit(&pending_producer_done,
               LIB_MEMORY_ORDER_ACQUIRE) ||
           softpc_platform_has_pending_executor_event())
        if (lib_atomic_i32_exchange_explicit(&softpc_clock_pending, 0, LIB_MEMORY_ORDER_ACQ_REL))
            ++consumed;
    assert(WaitForSingleObject(producer, 10000u) == WAIT_OBJECT_0);
    assert(CloseHandle(producer));
    assert(consumed > 0u && consumed <= 100000u);
    assert(!softpc_platform_has_pending_executor_event());
    softpc_platform_request_executor_wake();
    softpc_platform_request_executor_wake(); /* Both notification sources coalesce. */
    assert(softpc_platform_has_pending_executor_event());
    assert(lib_atomic_i32_exchange_explicit(&softpc_executor_wake_pending, 0, LIB_MEMORY_ORDER_ACQ_REL));
    assert(!lib_atomic_i32_exchange_explicit(&softpc_executor_wake_pending, 0, LIB_MEMORY_ORDER_ACQ_REL));
    softpc_platform_request_executor_wake(); /* A subsequent wake survives. */
    assert(lib_atomic_i32_exchange_explicit(&softpc_executor_wake_pending, 0, LIB_MEMORY_ORDER_ACQ_REL));
    assert(!softpc_platform_has_pending_executor_event());
    assert(CloseHandle(softpc_executor_event));
    softpc_executor_event = NULL;
}

static void verify_clock_freeze(void)
{
    /* Capture freezes the timer and sound. Do not clear accepted ticks or the
       wake endpoint. Fake native callbacks make the join ordering deterministic. */
    assert(softpc_platform_set_clock_running(0));
    {
        HANDLE event = softpc_executor_event;
        unsigned deletes = delete_calls;
        unsigned starts = sound_starts, stops = sound_stops;
        lib_atomic_i32_store_explicit(&softpc_clock_pending, 1, LIB_MEMORY_ORDER_RELEASE);
        assert(softpc_platform_set_clock_running(0));
        assert(delete_calls == deletes && sound_stops == stops + 1);
        fake_timer = 1;
        assert(softpc_platform_set_clock_running(1));
        assert(softpc_platform_set_clock_running(1));
        assert(sound_starts == starts + 1);
        saved_tick(NULL, FALSE);
        fail_delete = 1;
        assert(!softpc_platform_set_clock_running(0));
        assert(sound_stops == stops + 1);
        assert(softpc_clock_timer != NULL && saved_tick != NULL);
        assert(softpc_clock_pending == 1);
        fail_delete = 0;
        assert(softpc_platform_set_clock_running(0));
        assert(saved_tick == NULL && softpc_clock_timer == NULL);
        assert(softpc_executor_event == event && softpc_clock_pending == 1);
        fail_timer = 1;
        assert(!softpc_platform_set_clock_running(1));
        assert(sound_starts == starts + 2 && sound_stops == stops + 3);
        assert(softpc_executor_event == event && softpc_clock_pending == 1);
        fail_timer = 0;
        assert(softpc_platform_set_clock_running(1));
        assert(softpc_clock_pending == 1); /* No catch-up ticks on resume. */
        assert(softpc_platform_set_clock_running(0));
        fake_timer = 0;
        lib_atomic_i32_store_explicit(&softpc_clock_pending, 0, LIB_MEMORY_ORDER_RELEASE);
        assert(softpc_platform_set_clock_running(1));
    }
}

static void verify_executor_idle(void)
{
    /* Idle shares HLT's event/failure owner, but must not park over queued
       input/clock records. */
    softpc_platform_request_executor_wake();
    host_release_timeslice();
    assert(wait_calls == 1u);
    softpc_platform_dispatch_pending_events();
    assert(softpc_executor_wake_pending == 0);
    lib_atomic_i32_store_explicit(&softpc_clock_pending, 1, LIB_MEMORY_ORDER_RELEASE);
    host_release_timeslice();
    assert(wait_calls == 1u);
    softpc_platform_dispatch_pending_events();
    assert(softpc_clock_pending == 0);
    assert(SetEvent(softpc_executor_event));
    host_release_timeslice();
    assert(wait_calls == 2u && softpc_platform_executor_ready());
    softpc_platform_set_runtime_heartbeat(1);
    signal_on_wait = 1;
    host_release_timeslice();
    assert(wait_calls == 3u && signal_on_wait == 0);
    softpc_platform_set_runtime_heartbeat(0);
}

static int fail_gdp, fail_dib;
extern IHP Gdp;
extern PBYTE textBuffer;
extern unsigned char *host_sas_term(void);
extern IHP __real_setup_global_data_ptr(void);
extern int __real_softpc_standalone_dib_init(void);

IHP __wrap_setup_global_data_ptr(void)
{
    return fail_gdp ? NULL : __real_setup_global_data_ptr();
}

int __wrap_softpc_standalone_dib_init(void)
{
    if (!fail_dib) return __real_softpc_standalone_dib_init();
    assert(softpc_standalone_text_prepare(80u, 25u));
    return 0;
}

void probe_reset_failures(platform_action reject_reset, void *context)
{
    fail_gdp = 1;
    reject_reset(context);
    assert(!Gdp && !host_sas_term());
    fail_gdp = 0;
    fail_dib = 1;
    reject_reset(context);
    assert(!Gdp && !host_sas_term() && !textBuffer);
    fail_dib = 0;
    fail_event = 1;
    reject_reset(context);
    assert(softpc_executor_event == NULL && timer_calls == 0u);
    fail_event = 0; fail_timer = 1;
    reject_reset(context);
    assert(softpc_executor_event != NULL && softpc_clock_timer == NULL);
    host_timer_shutdown(); /* Partial initialization is disposable. */
    assert(softpc_executor_event == NULL);

    fail_timer = 0;
}

void probe_clocks(platform_action run, platform_action reject_run, void *context)
{
    unsigned restart;
    assert(softpc_platform_executor_ready());
    assert_sound_ports();
    for (restart = 0; restart < 2u; ++restart) {
        unsigned inits = sound_init_calls, terms = sound_term_calls;
        soft_reset = 1;
        reset(); /* Original BIOS guest-restart route, not Machine cold reset. */
        assert(sound_term_calls == terms + 1u);
        assert(sound_init_calls == inits + 1u);
        assert(softpc_platform_executor_ready());
        assert_sound_ports();
    }
    assert(SetEvent(softpc_executor_event));
    softpc_platform_wait_for_executor_event();
    assert(wait_calls == 1u && softpc_platform_executor_ready());
    verify_executor_idle();
    verify_clock_freeze();
    verify_runtime_clock(reject_run, context);
    verify_pending_dispatch(run, context);
    verify_elapsed_heartbeats(reject_run, context);
}

void probe_sound_start(platform_action reject_reset, void *context)
{
    /* Callback failures are terminal for this host binding, and must not be
       erased by timer teardown or the following initialization callback. */
    fail_sound_init = 1;
    {
        unsigned calls = sound_init_calls;
        reject_reset(context);
        assert(sound_init_calls == calls + 1u);
        assert(!softpc_platform_executor_ready());
        /* Outside a CPU frame, readiness is the observable failure contract. */
    }
    fail_sound_init = 0;
}

void probe_sound_stop(platform_action reject_run, void *context)
{
    unsigned calls = sound_init_calls;
    unsigned terms = sound_term_calls;
    fail_sound_term = 1;
    softpc_ccpu_lifecycle_observe(reboot_failure, NULL);
    reject_run(context);
    softpc_ccpu_lifecycle_observe(NULL, NULL);
    assert(sound_term_calls == terms + 1u);
    assert(!softpc_ccpu_lifecycle_exit_requested());
    host_timer_shutdown();
    host_reset();
    assert(sound_init_calls == calls); /* No restart after failed teardown. */
    assert(!softpc_platform_executor_ready());
    fail_sound_term = 0;
}

void probe_host(void)
{
    time_t written = 0;
    /* No native mutex is owned by the single-executor renderer. */
    GrabMutex(NULL);
    RelMutex(NULL);
    verify_concurrent_pending();
    supplied_time = sizeof(time_t) > 4 ? (time_t)4294967297LL : (time_t)1234567890;
    assert(host_time(&written) == supplied_time && written == supplied_time);
    assert(host_time(NULL) == supplied_time);
    supplied_time = (time_t)-1;
    assert(host_time(&written) == supplied_time && written == supplied_time);
    supplied_time = 0;
}

void probe_halt(platform_action reject_run, void *context)
{
    assert(c_setCS(0u) == 0);
    c_setEIP(0x500u);
    fail_wait = 1; wait_calls = 0u;
    reject_run(context);
    assert(wait_calls == 1u && !softpc_platform_executor_ready());
    reject_run(context);
    assert(wait_calls == 1u); /* Reject execution before entering the CPU again. */
}

void probe_shutdown(void)
{
    assert(softpc_executor_event == NULL && softpc_clock_timer == NULL);
    assert(!softpc_executor_wait_failed);
    fail_wait = 0;
}
