#include <windows.h>
#include "../platform_probe_interface.h"
#include "lib/types/atomic_interface.h"
#include "lib/base/sync_interface.h"
#include "lib/base/clock_interface.h"
#include <assert.h>
#include <stdio.h>
#include <time.h>

static int app_softpc_compat_win32_test_controlled_clock, app_softpc_compat_win32_test_fail_counter;
static lib_u64 app_softpc_compat_win32_test_clock_microseconds;
static unsigned app_softpc_compat_win32_test_heartbeat_calls;
static lib_u64 app_softpc_compat_win32_test_frequency = 1000000u;
extern __typeof__(&QueryPerformanceCounter) app_softpc_compat_win32_test_native_counter __asm__("___real__imp__QueryPerformanceCounter@4");
extern __typeof__(&QueryPerformanceFrequency) app_softpc_compat_win32_test_native_rate __asm__("___real__imp__QueryPerformanceFrequency@4");
static BOOL WINAPI app_softpc_compat_win32_test_counter(LARGE_INTEGER *value)
{
    if (!app_softpc_compat_win32_test_controlled_clock) return app_softpc_compat_win32_test_native_counter(value);
    value->QuadPart = app_softpc_compat_win32_test_clock_microseconds;
    return !app_softpc_compat_win32_test_fail_counter;
}

static BOOL WINAPI app_softpc_compat_win32_test_rate(LARGE_INTEGER *value)
{
    if (!app_softpc_compat_win32_test_controlled_clock) return app_softpc_compat_win32_test_native_rate(value);
    value->QuadPart = app_softpc_compat_win32_test_frequency;
    return TRUE;
}

/* Only these executables control the native imports used by the real Base clock. */
__typeof__(&QueryPerformanceCounter) app_softpc_compat_win32_test_counter_import __asm__("___wrap__imp__QueryPerformanceCounter@4") = app_softpc_compat_win32_test_counter;
__typeof__(&QueryPerformanceFrequency) app_softpc_compat_win32_test_rate_import __asm__("___wrap__imp__QueryPerformanceFrequency@4") = app_softpc_compat_win32_test_rate;
static void app_softpc_compat_win32_test_counted_time_strobe(void);

static int app_softpc_compat_win32_test_fail_event, app_softpc_compat_win32_test_fail_timer, app_softpc_compat_win32_test_fail_wait, app_softpc_compat_win32_test_fake_timer, app_softpc_compat_win32_test_fail_delete;
static int app_softpc_compat_win32_test_signal_on_wait;
static unsigned app_softpc_compat_win32_test_wait_calls, app_softpc_compat_win32_test_timer_calls;
static unsigned app_softpc_compat_win32_test_delete_calls;
static time_t app_softpc_compat_win32_test_supplied_time;
static time_t app_softpc_compat_win32_test_read_time(time_t *output)
{
    if (!app_softpc_compat_win32_test_supplied_time) return time(output);
    if (output) *output = app_softpc_compat_win32_test_supplied_time;
    return app_softpc_compat_win32_test_supplied_time;
}
static int app_softpc_compat_win32_test_fail_sound_init, app_softpc_compat_win32_test_fail_sound_term;
static unsigned app_softpc_compat_win32_test_sound_init_calls, app_softpc_compat_win32_test_sound_term_calls;
extern unsigned int SbInitialize(void);
extern int SbTerminate(void);
static unsigned int app_softpc_compat_win32_test_initialize_sound(void)
{
    ++app_softpc_compat_win32_test_sound_init_calls;
    return app_softpc_compat_win32_test_fail_sound_init ? 0 : SbInitialize();
}
static int app_softpc_compat_win32_test_terminate_sound(void)
{
    ++app_softpc_compat_win32_test_sound_term_calls;
    return app_softpc_compat_win32_test_fail_sound_term ? 0 : SbTerminate();
}
static WAITORTIMERCALLBACK app_softpc_compat_win32_test_saved_tick;
static int app_softpc_compat_win32_test_check_sound_order;
static void app_softpc_compat_win32_test_set_sound_running(int running);
static HANDLE WINAPI app_softpc_compat_win32_test_create_event(LPSECURITY_ATTRIBUTES a, BOOL manual,
    BOOL signaled, LPCSTR name)
{ return app_softpc_compat_win32_test_fail_event ? NULL : CreateEventA(a, manual, signaled, name); }
static BOOL WINAPI app_softpc_compat_win32_test_create_timer(PHANDLE timer, HANDLE queue,
    WAITORTIMERCALLBACK callback, PVOID context, DWORD due, DWORD period, ULONG flags)
{
    ++app_softpc_compat_win32_test_timer_calls;
    if (app_softpc_compat_win32_test_fake_timer && !app_softpc_compat_win32_test_fail_timer) {
        assert(due == 1u && period == 50u);
        app_softpc_compat_win32_test_saved_tick = callback;
        *timer = (HANDLE)(ULONG_PTR)1u;
        return TRUE;
    }
    return app_softpc_compat_win32_test_fail_timer ? FALSE :
        CreateTimerQueueTimer(timer, queue, callback, context, due, period, flags);
}
static DWORD app_softpc_compat_win32_test_scheduled_ms;
static BOOL WINAPI app_softpc_compat_win32_test_change_timer(HANDLE queue, HANDLE timer, DWORD due, DWORD period)
{
    if (!app_softpc_compat_win32_test_fake_timer) return ChangeTimerQueueTimer(queue, timer, due, period);
    assert(timer == (HANDLE)(ULONG_PTR)1u && period == 50u);
    app_softpc_compat_win32_test_scheduled_ms = due;
    return TRUE;
}
static BOOL WINAPI app_softpc_compat_win32_test_delete_timer(HANDLE queue, HANDLE timer, HANDLE completion)
{
    ++app_softpc_compat_win32_test_delete_calls;
    assert(completion == INVALID_HANDLE_VALUE); /* Return is a join barrier. */
    if (app_softpc_compat_win32_test_fail_delete) return FALSE;
    if (app_softpc_compat_win32_test_fake_timer) {
        assert(timer == (HANDLE)(ULONG_PTR)1u);
        app_softpc_compat_win32_test_saved_tick(NULL, FALSE); /* Last in-flight tick completes before join. */
        app_softpc_compat_win32_test_saved_tick = NULL;
        return TRUE;
    }
    return DeleteTimerQueueTimer(queue, timer, completion);
}
static DWORD WINAPI app_softpc_compat_win32_test_wait_event(HANDLE event, DWORD timeout)
{
    ++app_softpc_compat_win32_test_wait_calls;
    assert(timeout == INFINITE);
    if (app_softpc_compat_win32_test_signal_on_wait) {
        app_softpc_compat_win32_test_signal_on_wait = 0;
        lib_base_sync_sleep_milliseconds(20u); /* Deliberate test-only idle duration. */
        assert(SetEvent(event)); /* Signal after the idle pending check. */
    }
    if (app_softpc_compat_win32_test_fail_wait) {
        assert(app_softpc_compat_win32_test_wait_calls == 1u); /* Never retry an immediately failed HLT. */
        return WAIT_FAILED;
    }
    return WaitForSingleObject(event, timeout);
}
static unsigned app_softpc_compat_win32_test_baselines, app_softpc_compat_win32_test_calibrations;
extern void quick_tick_rebaseline(void);
extern void quick_tick_recalibrate(void);
static void app_softpc_compat_win32_test_counted_rebaseline(void) { ++app_softpc_compat_win32_test_baselines; quick_tick_rebaseline(); }
static void app_softpc_compat_win32_test_counted_calibration(void) { ++app_softpc_compat_win32_test_calibrations; quick_tick_recalibrate(); }
#define quick_tick_rebaseline app_softpc_compat_win32_test_counted_rebaseline
#define quick_tick_recalibrate app_softpc_compat_win32_test_counted_calibration
#define time_strobe app_softpc_compat_win32_test_counted_time_strobe
#define CreateEventA app_softpc_compat_win32_test_create_event
#define CreateTimerQueueTimer app_softpc_compat_win32_test_create_timer
#define ChangeTimerQueueTimer app_softpc_compat_win32_test_change_timer
#define DeleteTimerQueueTimer app_softpc_compat_win32_test_delete_timer
#define WaitForSingleObject app_softpc_compat_win32_test_wait_event
#define SbInitialize app_softpc_compat_win32_test_initialize_sound
#define SbTerminate app_softpc_compat_win32_test_terminate_sound
#define SbSetRunning app_softpc_compat_win32_test_set_sound_running
#define time app_softpc_compat_win32_test_read_time
#include "compat/platform.c"
#undef quick_tick_rebaseline
#undef quick_tick_recalibrate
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
static void app_softpc_compat_win32_test_counted_time_strobe(void)
{
    ++app_softpc_compat_win32_test_heartbeat_calls;
    time_strobe();
}

extern void SbSetRunning(int running);
static unsigned app_softpc_compat_win32_test_sound_starts, app_softpc_compat_win32_test_sound_stops;
static void app_softpc_compat_win32_test_set_sound_running(int running)
{
    if (running) ++app_softpc_compat_win32_test_sound_starts;
    else ++app_softpc_compat_win32_test_sound_stops;
    if (app_softpc_compat_win32_test_check_sound_order) {
        /* A slow suspend/restore must not produce ticks during either call. */
        assert(app_softpc_compat_clock_timer == NULL && app_softpc_compat_win32_test_saved_tick == NULL);
        assert(app_softpc_compat_clock_pending == 1);
    }
    SbSetRunning(running);
}

void app_softpc_compat_test_snapshot_time(unsigned now, unsigned rate, int fail, int reject_stop)
{
    app_softpc_compat_win32_test_controlled_clock = 1;
    app_softpc_compat_win32_test_clock_microseconds = now;
    app_softpc_compat_win32_test_frequency = rate;
    app_softpc_compat_win32_test_fail_counter = fail;
    app_softpc_compat_win32_test_fail_delete = reject_stop;
}

unsigned app_softpc_compat_test_snapshot_stops(void) { return app_softpc_compat_win32_test_sound_stops; }
unsigned app_softpc_compat_test_snapshot_starts(void) { return app_softpc_compat_win32_test_timer_calls; }

void app_softpc_compat_test_snapshot_timer(int running)
{
    if (running) {
        app_softpc_compat_win32_test_fake_timer = 1;
        host_timer_init();
        assert(app_softpc_compat_clock_timer);
    } else host_timer_shutdown();
}
static void app_softpc_compat_win32_test_fail_clock_in_executor(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    UNUSED(context); UNUSED(entry);
    assert(depth == 1u);
    app_softpc_compat_win32_test_fail_delete = 1;
    app_softpc_compat_platform_set_runtime_heartbeat(0);
    assert(0); /* Failure must unwind before the runtime can park. */
}

static void app_softpc_compat_win32_test_verify_runtime_clock(app_softpc_compat_test_platform_action reject_run, void *context)
{
    assert(app_softpc_compat_platform_set_clock_running(0));
    app_softpc_compat_win32_test_fake_timer = 1;
    assert(app_softpc_compat_platform_set_clock_running(1));
    lib_atomic_i32_store_explicit(&app_softpc_compat_clock_pending, 1, LIB_MEMORY_ORDER_RELEASE);
    app_softpc_compat_win32_test_check_sound_order = 1;
    app_softpc_compat_platform_set_runtime_heartbeat(0);
    assert(app_softpc_compat_platform_executor_ready()); /* Stopped intentionally. */
    app_softpc_compat_platform_request_executor_wake();
    assert(app_softpc_compat_executor_wake_pending == 1);
    app_softpc_compat_platform_set_runtime_heartbeat(1);
    app_softpc_compat_win32_test_check_sound_order = 0;
    assert(app_softpc_compat_win32_test_saved_tick != NULL && app_softpc_compat_clock_pending == 1);
    app_softpc_compat_win32_test_fail_delete = 1;
    app_softpc_compat_platform_set_runtime_heartbeat(0);
    assert(!app_softpc_compat_platform_executor_ready());
    reject_run(context);
    assert(app_softpc_compat_win32_test_saved_tick != NULL); /* Failed join retains the live producer. */
    app_softpc_compat_win32_test_fail_delete = 0;
    host_timer_shutdown();
    app_softpc_compat_ccpu_lifecycle_clear_exit();
    host_timer_init();
    app_softpc_compat_platform_set_runtime_heartbeat(0);
    app_softpc_compat_win32_test_fail_timer = 1;
    app_softpc_compat_platform_set_runtime_heartbeat(1);
    assert(!app_softpc_compat_platform_executor_ready());
    reject_run(context);
    assert(app_softpc_compat_win32_test_saved_tick == NULL);
    app_softpc_compat_win32_test_fail_timer = 0;
    host_timer_shutdown();
    app_softpc_compat_ccpu_lifecycle_clear_exit();
    app_softpc_compat_win32_test_fake_timer = 0;
    lib_atomic_i32_store_explicit(&app_softpc_compat_clock_pending, 0, LIB_MEMORY_ORDER_RELEASE);
    lib_atomic_i32_store_explicit(&app_softpc_compat_executor_wake_pending, 0, LIB_MEMORY_ORDER_RELEASE);
    host_timer_init();
    assert(app_softpc_compat_platform_executor_ready());
    app_softpc_compat_ccpu_lifecycle_observe(app_softpc_compat_win32_test_fail_clock_in_executor, NULL);
    reject_run(context);
    app_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    app_softpc_compat_win32_test_fail_delete = 0;
    host_timer_shutdown();
    app_softpc_compat_ccpu_lifecycle_clear_exit();
    host_timer_init();
}

extern void reset(void);
static void app_softpc_compat_win32_test_reboot_failure(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    UNUSED(context); UNUSED(entry);
    assert(depth == 1u);
    NIDDB_System_Reboot();
    assert(softpc_ccpu_lifecycle_exit_requested());
}

static unsigned app_softpc_compat_win32_test_dispatch_calls;
static int app_softpc_compat_win32_test_stop_on_dispatch;
static void app_softpc_compat_win32_test_observe_dispatch(void *context)
{
    UNUSED(context);
    ++app_softpc_compat_win32_test_dispatch_calls;
    assert(app_softpc_compat_clock_pending == 1);
    assert(app_softpc_compat_executor_wake_pending == (app_softpc_compat_win32_test_dispatch_calls == 1 ? 1 : 0));
    if (app_softpc_compat_win32_test_stop_on_dispatch) app_softpc_compat_ccpu_lifecycle_request_exit();
}

static void app_softpc_compat_win32_test_verify_pending_dispatch(app_softpc_compat_test_platform_action run, void *context)
{
    assert(app_softpc_compat_platform_set_clock_running(0));
    app_softpc_compat_win32_test_controlled_clock = 1;
    app_softpc_compat_win32_test_clock_microseconds = 5000000000ULL;
    app_softpc_compat_platform_reset_boot_clock();
    app_softpc_compat_win32_test_fake_timer = 1;
    assert(app_softpc_compat_platform_set_clock_running(1));
    app_softpc_compat_platform_set_executor_callback(app_softpc_compat_win32_test_observe_dispatch, NULL);
    lib_atomic_i32_store_explicit(&app_softpc_compat_clock_pending, 1, LIB_MEMORY_ORDER_RELEASE);
    app_softpc_compat_platform_request_executor_wake();
    app_softpc_compat_win32_test_dispatch_calls = 0;
    app_softpc_compat_win32_test_clock_microseconds += HOST_IDEAL_ALARM;
    softpc_platform_dispatch_pending_events();
    assert(app_softpc_compat_win32_test_dispatch_calls == 2 && app_softpc_compat_clock_pending == 1);
    app_softpc_compat_platform_set_executor_callback(NULL, NULL);
    softpc_platform_dispatch_pending_events();
    assert(!softpc_platform_has_pending_executor_event());
    softpc_platform_dispatch_pending_events(); /* Empty is a no-op. */

    /* Real CCPU entry: exiting from the clock callback must leave wake pending. */
    app_softpc_compat_platform_set_executor_callback(app_softpc_compat_win32_test_observe_dispatch, NULL);
    lib_atomic_i32_store_explicit(&app_softpc_compat_clock_pending, 1, LIB_MEMORY_ORDER_RELEASE);
    app_softpc_compat_platform_request_executor_wake();
    app_softpc_compat_win32_test_dispatch_calls = 0;
    app_softpc_compat_win32_test_stop_on_dispatch = 1;
    app_softpc_compat_win32_test_clock_microseconds += HOST_IDEAL_ALARM;
    run(context);
    assert(app_softpc_compat_win32_test_dispatch_calls == 1 && app_softpc_compat_executor_wake_pending == 1);
    app_softpc_compat_win32_test_stop_on_dispatch = 0;
    app_softpc_compat_platform_set_executor_callback(NULL, NULL);
    app_softpc_compat_ccpu_lifecycle_clear_exit();
    softpc_platform_dispatch_pending_events();
    assert(!softpc_platform_has_pending_executor_event());
    assert(app_softpc_compat_platform_set_clock_running(0));
    app_softpc_compat_win32_test_fake_timer = 0;
    app_softpc_compat_win32_test_controlled_clock = 0;
    app_softpc_compat_platform_reset_boot_clock();
    lib_atomic_i32_store_explicit(&app_softpc_compat_clock_pending, 0, LIB_MEMORY_ORDER_RELEASE);
    assert(app_softpc_compat_platform_set_clock_running(1));
}

static void app_softpc_compat_win32_test_verify_elapsed_heartbeats(app_softpc_compat_test_platform_action reject_run, void *context)
{
    unsigned index, before;
    assert(app_softpc_compat_platform_set_clock_running(0));
    app_softpc_compat_win32_test_controlled_clock = 1;
    app_softpc_compat_win32_test_clock_microseconds = 5000000000ULL;
    app_softpc_compat_platform_reset_boot_clock();
    app_softpc_compat_win32_test_fake_timer = 1;
    assert(app_softpc_compat_platform_set_clock_running(1));
    before = app_softpc_compat_win32_test_heartbeat_calls;
    app_softpc_compat_win32_test_baselines = app_softpc_compat_win32_test_calibrations = 0;

    outb(0x43, 0x34);
    outb(0x40, 0);
    outb(0x40, 0x40);
    softpc_platform_dispatch_pending_events();
    assert(app_softpc_compat_win32_test_scheduled_ms == 14 && app_softpc_compat_win32_test_heartbeat_calls == before);
    /* A hundred scheduling notifications cannot manufacture a PIT interval. */
    app_softpc_compat_win32_test_clock_microseconds += 50000u;
    for (index = 0; index < 100; ++index) app_softpc_compat_win32_test_saved_tick(NULL, FALSE);
    softpc_platform_dispatch_pending_events();
    assert(app_softpc_compat_win32_test_heartbeat_calls == before && !app_softpc_compat_clock_pending);
    app_softpc_compat_win32_test_clock_microseconds += 4925u;
    app_softpc_compat_win32_test_saved_tick(NULL, FALSE);
    softpc_platform_dispatch_pending_events();
    assert(app_softpc_compat_win32_test_heartbeat_calls == before + 1 && app_softpc_compat_clock_pending);
    softpc_platform_dispatch_pending_events();
    assert(app_softpc_compat_win32_test_heartbeat_calls == before + 1 && !app_softpc_compat_clock_pending);

    assert(!app_softpc_compat_win32_test_baselines && app_softpc_compat_win32_test_calibrations == 1);
    /* Delayed delivery is drained one heartbeat per CPU boundary. */
    app_softpc_compat_win32_test_clock_microseconds += 3u * HOST_IDEAL_ALARM;
    app_softpc_compat_win32_test_saved_tick(NULL, FALSE);
    for (index = 2; index <= 4; ++index) {
        softpc_platform_dispatch_pending_events();
        assert(app_softpc_compat_win32_test_heartbeat_calls == before + index && app_softpc_compat_clock_pending);
        assert(app_softpc_compat_win32_test_baselines + app_softpc_compat_win32_test_calibrations == index);
        assert(app_softpc_compat_win32_test_calibrations == (index < 4 ? 1u : 2u));
    }
    softpc_platform_dispatch_pending_events();
    assert(!app_softpc_compat_clock_pending);

    app_softpc_compat_win32_test_clock_microseconds += 17u;
    /* Preserve the fractional interval, excluding a pause longer than an
       x86 microsecond timestamp wrap. */
    assert(app_softpc_compat_platform_set_clock_running(0));
    assert(app_softpc_compat_clock_paused_elapsed == 17u);
    app_softpc_compat_win32_test_clock_microseconds += 9000000000ULL;
    assert(app_softpc_compat_platform_set_clock_running(1));
    softpc_platform_dispatch_pending_events();
    assert(app_softpc_compat_win32_test_heartbeat_calls == before + 4);
    app_softpc_compat_win32_test_clock_microseconds += HOST_IDEAL_ALARM - 17u;
    app_softpc_compat_win32_test_saved_tick(NULL, FALSE);
    softpc_platform_dispatch_pending_events();
    assert(app_softpc_compat_win32_test_heartbeat_calls == before + 5);

    /* The production restore path discards bootstrap timing after joining. */
    app_softpc_compat_win32_test_clock_microseconds += 10000u;
    assert(app_softpc_compat_platform_set_clock_running(0));
    app_softpc_compat_platform_reset_boot_clock();
    assert(app_softpc_compat_platform_set_clock_running(1));
    app_softpc_compat_win32_test_clock_microseconds += HOST_IDEAL_ALARM - 1u;
    app_softpc_compat_win32_test_saved_tick(NULL, FALSE);
    softpc_platform_dispatch_pending_events();
    assert(app_softpc_compat_win32_test_heartbeat_calls == before + 5);
    ++app_softpc_compat_win32_test_clock_microseconds;
    app_softpc_compat_win32_test_saved_tick(NULL, FALSE);
    softpc_platform_dispatch_pending_events();
    assert(app_softpc_compat_win32_test_heartbeat_calls == before + 6);

    app_softpc_compat_win32_test_fail_counter = 1;
    app_softpc_compat_win32_test_saved_tick(NULL, FALSE);
    softpc_platform_dispatch_pending_events();
    assert(app_softpc_compat_win32_test_heartbeat_calls == before + 6);
    assert(!app_softpc_compat_platform_executor_ready());
    reject_run(context);
    app_softpc_compat_win32_test_fail_counter = 0;
    host_timer_shutdown();
    app_softpc_compat_ccpu_lifecycle_clear_exit();
    app_softpc_compat_win32_test_fake_timer = app_softpc_compat_win32_test_controlled_clock = 0;
    app_softpc_compat_platform_reset_boot_clock();
    host_timer_init();
}

static void app_softpc_compat_win32_test_assert_sound_ports(void)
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

static lib_atomic_i32 app_softpc_compat_win32_test_pending_producer_done;
static DWORD WINAPI app_softpc_compat_win32_test_produce_pending_ticks(void *context)
{
    unsigned index;
    UNUSED(context);
    for (index = 0; index < 100000u; ++index)
        app_softpc_compat_clock_tick(NULL, FALSE);
    lib_atomic_i32_store_explicit(&app_softpc_compat_win32_test_pending_producer_done, 1,
        LIB_MEMORY_ORDER_RELEASE);
    return 0;
}

static void app_softpc_compat_win32_test_verify_concurrent_pending(void)
{
    unsigned consumed = 0;
    HANDLE producer;
    /* Give the real producer its event lifetime, without guest callbacks. */
    assert(app_softpc_compat_executor_event == NULL);
    app_softpc_compat_executor_event = CreateEventA(NULL, FALSE, FALSE, NULL);
    assert(app_softpc_compat_executor_event != NULL);
    producer = CreateThread(NULL, 0, app_softpc_compat_win32_test_produce_pending_ticks, NULL, 0, NULL);
    assert(producer != NULL);
    while (!lib_atomic_i32_load_explicit(&app_softpc_compat_win32_test_pending_producer_done,
               LIB_MEMORY_ORDER_ACQUIRE) ||
           softpc_platform_has_pending_executor_event())
        if (lib_atomic_i32_exchange_explicit(&app_softpc_compat_clock_pending, 0, LIB_MEMORY_ORDER_ACQ_REL))
            ++consumed;
    assert(WaitForSingleObject(producer, 10000u) == WAIT_OBJECT_0);
    assert(CloseHandle(producer));
    assert(consumed > 0u && consumed <= 100000u);
    assert(!softpc_platform_has_pending_executor_event());
    app_softpc_compat_platform_request_executor_wake();
    app_softpc_compat_platform_request_executor_wake(); /* Both notification sources coalesce. */
    assert(softpc_platform_has_pending_executor_event());
    assert(lib_atomic_i32_exchange_explicit(&app_softpc_compat_executor_wake_pending, 0, LIB_MEMORY_ORDER_ACQ_REL));
    assert(!lib_atomic_i32_exchange_explicit(&app_softpc_compat_executor_wake_pending, 0, LIB_MEMORY_ORDER_ACQ_REL));
    app_softpc_compat_platform_request_executor_wake(); /* A subsequent wake survives. */
    assert(lib_atomic_i32_exchange_explicit(&app_softpc_compat_executor_wake_pending, 0, LIB_MEMORY_ORDER_ACQ_REL));
    assert(!softpc_platform_has_pending_executor_event());
    assert(CloseHandle(app_softpc_compat_executor_event));
    app_softpc_compat_executor_event = NULL;
}

static void app_softpc_compat_win32_test_verify_clock_freeze(void)
{
    /* Capture freezes the timer and sound. Do not clear accepted ticks or the
       wake endpoint. Fake native callbacks make the join ordering deterministic. */
    assert(app_softpc_compat_platform_set_clock_running(0));
    {
        HANDLE event = app_softpc_compat_executor_event;
        unsigned deletes = app_softpc_compat_win32_test_delete_calls;
        unsigned starts = app_softpc_compat_win32_test_sound_starts, stops = app_softpc_compat_win32_test_sound_stops;
        lib_atomic_i32_store_explicit(&app_softpc_compat_clock_pending, 1, LIB_MEMORY_ORDER_RELEASE);
        assert(app_softpc_compat_platform_set_clock_running(0));
        assert(app_softpc_compat_win32_test_delete_calls == deletes && app_softpc_compat_win32_test_sound_stops == stops + 1);
        app_softpc_compat_win32_test_fake_timer = 1;
        assert(app_softpc_compat_platform_set_clock_running(1));
        assert(app_softpc_compat_platform_set_clock_running(1));
        assert(app_softpc_compat_win32_test_sound_starts == starts + 1);
        app_softpc_compat_win32_test_saved_tick(NULL, FALSE);
        app_softpc_compat_win32_test_fail_delete = 1;
        assert(!app_softpc_compat_platform_set_clock_running(0));
        assert(app_softpc_compat_win32_test_sound_stops == stops + 1);
        assert(app_softpc_compat_clock_timer != NULL && app_softpc_compat_win32_test_saved_tick != NULL);
        assert(app_softpc_compat_clock_pending == 1);
        app_softpc_compat_win32_test_fail_delete = 0;
        assert(app_softpc_compat_platform_set_clock_running(0));
        assert(app_softpc_compat_win32_test_saved_tick == NULL && app_softpc_compat_clock_timer == NULL);
        assert(app_softpc_compat_executor_event == event && app_softpc_compat_clock_pending == 1);
        app_softpc_compat_win32_test_fail_timer = 1;
        assert(!app_softpc_compat_platform_set_clock_running(1));
        assert(app_softpc_compat_win32_test_sound_starts == starts + 2 && app_softpc_compat_win32_test_sound_stops == stops + 3);
        assert(app_softpc_compat_executor_event == event && app_softpc_compat_clock_pending == 1);
        app_softpc_compat_win32_test_fail_timer = 0;
        assert(app_softpc_compat_platform_set_clock_running(1));
        assert(app_softpc_compat_clock_pending == 1); /* No catch-up ticks on resume. */
        assert(app_softpc_compat_platform_set_clock_running(0));
        app_softpc_compat_win32_test_fake_timer = 0;
        lib_atomic_i32_store_explicit(&app_softpc_compat_clock_pending, 0, LIB_MEMORY_ORDER_RELEASE);
        assert(app_softpc_compat_platform_set_clock_running(1));
    }
}

static void app_softpc_compat_win32_test_verify_executor_idle(void)
{
    /* Idle shares HLT's event/failure owner, but must not park over queued
       input/clock records. */
    app_softpc_compat_platform_request_executor_wake();
    host_release_timeslice();
    assert(app_softpc_compat_win32_test_wait_calls == 1u);
    softpc_platform_dispatch_pending_events();
    assert(app_softpc_compat_executor_wake_pending == 0);
    lib_atomic_i32_store_explicit(&app_softpc_compat_clock_pending, 1, LIB_MEMORY_ORDER_RELEASE);
    host_release_timeslice();
    assert(app_softpc_compat_win32_test_wait_calls == 1u);
    softpc_platform_dispatch_pending_events();
    assert(app_softpc_compat_clock_pending == 0);
    assert(SetEvent(app_softpc_compat_executor_event));
    host_release_timeslice();
    assert(app_softpc_compat_win32_test_wait_calls == 2u && app_softpc_compat_platform_executor_ready());
    app_softpc_compat_platform_set_runtime_heartbeat(1);
    app_softpc_compat_win32_test_signal_on_wait = 1;
    host_release_timeslice();
    assert(app_softpc_compat_win32_test_wait_calls == 3u && app_softpc_compat_win32_test_signal_on_wait == 0);
    app_softpc_compat_platform_set_runtime_heartbeat(0);
}

static int app_softpc_compat_win32_test_fail_gdp, app_softpc_compat_win32_test_fail_dib;
extern IHP Gdp;
extern PBYTE textBuffer;
extern unsigned char *host_sas_term(void);
extern IHP __real_setup_global_data_ptr(void);
extern int __real_app_softpc_compat_standalone_dib_init(void);

IHP __wrap_setup_global_data_ptr(void)
{
    return app_softpc_compat_win32_test_fail_gdp ? NULL : __real_setup_global_data_ptr();
}

int __wrap_app_softpc_compat_standalone_dib_init(void)
{
    if (!app_softpc_compat_win32_test_fail_dib) return __real_app_softpc_compat_standalone_dib_init();
    assert(softpc_standalone_text_prepare(80u, 25u));
    return 0;
}

void app_softpc_compat_test_probe_reset_failures(app_softpc_compat_test_platform_action reject_reset, void *context)
{
    app_softpc_compat_win32_test_fail_gdp = 1;
    reject_reset(context);
    assert(!Gdp && !host_sas_term());
    app_softpc_compat_win32_test_fail_gdp = 0;
    app_softpc_compat_win32_test_fail_dib = 1;
    reject_reset(context);
    assert(!Gdp && !host_sas_term() && !textBuffer);
    app_softpc_compat_win32_test_fail_dib = 0;
    app_softpc_compat_win32_test_fail_event = 1;
    reject_reset(context);
    assert(app_softpc_compat_executor_event == NULL && app_softpc_compat_win32_test_timer_calls == 0u);
    app_softpc_compat_win32_test_fail_event = 0; app_softpc_compat_win32_test_fail_timer = 1;
    reject_reset(context);
    assert(app_softpc_compat_executor_event != NULL && app_softpc_compat_clock_timer == NULL);
    host_timer_shutdown(); /* Partial initialization is disposable. */
    assert(app_softpc_compat_executor_event == NULL);

    app_softpc_compat_win32_test_fail_timer = 0;
}

void app_softpc_compat_test_probe_clocks(app_softpc_compat_test_platform_action run, app_softpc_compat_test_platform_action reject_run, void *context)
{
    unsigned restart;
    assert(app_softpc_compat_platform_executor_ready());
    app_softpc_compat_win32_test_assert_sound_ports();
    for (restart = 0; restart < 2u; ++restart) {
        unsigned inits = app_softpc_compat_win32_test_sound_init_calls, terms = app_softpc_compat_win32_test_sound_term_calls;
        soft_reset = 1;
        reset(); /* Original BIOS guest-restart route, not Machine cold reset. */
        assert(app_softpc_compat_win32_test_sound_term_calls == terms + 1u);
        assert(app_softpc_compat_win32_test_sound_init_calls == inits + 1u);
        assert(app_softpc_compat_platform_executor_ready());
        app_softpc_compat_win32_test_assert_sound_ports();
    }
    assert(SetEvent(app_softpc_compat_executor_event));
    softpc_platform_wait_for_executor_event();
    assert(app_softpc_compat_win32_test_wait_calls == 1u && app_softpc_compat_platform_executor_ready());
    app_softpc_compat_win32_test_verify_executor_idle();
    app_softpc_compat_win32_test_verify_clock_freeze();
    app_softpc_compat_win32_test_verify_runtime_clock(reject_run, context);
    app_softpc_compat_win32_test_verify_pending_dispatch(run, context);
    app_softpc_compat_win32_test_verify_elapsed_heartbeats(reject_run, context);
}

void app_softpc_compat_test_probe_sound_start(app_softpc_compat_test_platform_action reject_reset, void *context)
{
    /* Callback failures are terminal for this host binding, and must not be
       erased by timer teardown or the following initialization callback. */
    app_softpc_compat_win32_test_fail_sound_init = 1;
    {
        unsigned calls = app_softpc_compat_win32_test_sound_init_calls;
        reject_reset(context);
        assert(app_softpc_compat_win32_test_sound_init_calls == calls + 1u);
        assert(!app_softpc_compat_platform_executor_ready());
        /* Outside a CPU frame, readiness is the observable failure contract. */
    }
    app_softpc_compat_win32_test_fail_sound_init = 0;
}

void app_softpc_compat_test_probe_sound_stop(app_softpc_compat_test_platform_action reject_run, void *context)
{
    unsigned calls = app_softpc_compat_win32_test_sound_init_calls;
    unsigned terms = app_softpc_compat_win32_test_sound_term_calls;
    app_softpc_compat_win32_test_fail_sound_term = 1;
    app_softpc_compat_ccpu_lifecycle_observe(app_softpc_compat_win32_test_reboot_failure, NULL);
    reject_run(context);
    app_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    assert(app_softpc_compat_win32_test_sound_term_calls == terms + 1u);
    assert(!softpc_ccpu_lifecycle_exit_requested());
    host_timer_shutdown();
    host_reset();
    assert(app_softpc_compat_win32_test_sound_init_calls == calls); /* No restart after failed teardown. */
    assert(!app_softpc_compat_platform_executor_ready());
    app_softpc_compat_win32_test_fail_sound_term = 0;
}

void app_softpc_compat_test_probe_host(void)
{
    time_t written = 0;
    /* No native mutex is owned by the single-executor renderer. */
    GrabMutex(NULL);
    RelMutex(NULL);
    app_softpc_compat_win32_test_verify_concurrent_pending();
    app_softpc_compat_win32_test_supplied_time = sizeof(time_t) > 4 ? (time_t)4294967297LL : (time_t)1234567890;
    assert(host_time(&written) == app_softpc_compat_win32_test_supplied_time && written == app_softpc_compat_win32_test_supplied_time);
    assert(host_time(NULL) == app_softpc_compat_win32_test_supplied_time);
    app_softpc_compat_win32_test_supplied_time = (time_t)-1;
    assert(host_time(&written) == app_softpc_compat_win32_test_supplied_time && written == app_softpc_compat_win32_test_supplied_time);
    app_softpc_compat_win32_test_supplied_time = 0;
}

void app_softpc_compat_test_probe_halt(app_softpc_compat_test_platform_action reject_run, void *context)
{
    assert(c_setCS(0u) == 0);
    c_setEIP(0x500u);
    app_softpc_compat_win32_test_fail_wait = 1; app_softpc_compat_win32_test_wait_calls = 0u;
    reject_run(context);
    assert(app_softpc_compat_win32_test_wait_calls == 1u && !app_softpc_compat_platform_executor_ready());
    reject_run(context);
    assert(app_softpc_compat_win32_test_wait_calls == 1u); /* Reject execution before entering the CPU again. */
}

void app_softpc_compat_test_probe_shutdown(void)
{
    assert(app_softpc_compat_executor_event == NULL && app_softpc_compat_clock_timer == NULL);
    assert(!app_softpc_compat_executor_wait_failed);
    app_softpc_compat_win32_test_fail_wait = 0;
}
