#include <windows.h>
#include "../platform_probe_interface.h"
#include "lib/types/atomic_interface.h"
#include "lib/base/sync_interface.h"
#include "lib/base/clock_interface.h"
#include <assert.h>
#include <stdio.h>
#include <time.h>

static int dll_softpc_compat_win32_test_controlled_clock, dll_softpc_compat_win32_test_fail_counter;
static lib_u64 dll_softpc_compat_win32_test_clock_microseconds;
static unsigned dll_softpc_compat_win32_test_heartbeat_calls;
static lib_status dll_softpc_compat_win32_test_read_counter(lib_u64 *counter, lib_u64 *frequency)
{
    if (dll_softpc_compat_win32_test_fail_counter) return LIB_STATUS_IO_ERROR;
    if (!dll_softpc_compat_win32_test_controlled_clock) return lib_base_clock_monotonic_counter(counter, frequency);
    *counter = dll_softpc_compat_win32_test_clock_microseconds;
    *frequency = 1000000u;
    return LIB_STATUS_OK;
}
static void dll_softpc_compat_win32_test_counted_time_strobe(void);

static int dll_softpc_compat_win32_test_fail_event, dll_softpc_compat_win32_test_fail_timer, dll_softpc_compat_win32_test_fail_wait, dll_softpc_compat_win32_test_fake_timer, dll_softpc_compat_win32_test_fail_delete;
static int dll_softpc_compat_win32_test_signal_on_wait;
static unsigned dll_softpc_compat_win32_test_wait_calls, dll_softpc_compat_win32_test_timer_calls;
static unsigned dll_softpc_compat_win32_test_delete_calls;
static time_t dll_softpc_compat_win32_test_supplied_time;
static time_t dll_softpc_compat_win32_test_read_time(time_t *output)
{
    if (!dll_softpc_compat_win32_test_supplied_time) return time(output);
    if (output) *output = dll_softpc_compat_win32_test_supplied_time;
    return dll_softpc_compat_win32_test_supplied_time;
}
static int dll_softpc_compat_win32_test_fail_sound_init, dll_softpc_compat_win32_test_fail_sound_term;
static unsigned dll_softpc_compat_win32_test_sound_init_calls, dll_softpc_compat_win32_test_sound_term_calls;
extern unsigned int SbInitialize(void);
extern int SbTerminate(void);
static unsigned int dll_softpc_compat_win32_test_initialize_sound(void)
{
    ++dll_softpc_compat_win32_test_sound_init_calls;
    return dll_softpc_compat_win32_test_fail_sound_init ? 0 : SbInitialize();
}
static int dll_softpc_compat_win32_test_terminate_sound(void)
{
    ++dll_softpc_compat_win32_test_sound_term_calls;
    return dll_softpc_compat_win32_test_fail_sound_term ? 0 : SbTerminate();
}
static WAITORTIMERCALLBACK dll_softpc_compat_win32_test_saved_tick;
static int dll_softpc_compat_win32_test_check_sound_order;
static void dll_softpc_compat_win32_test_set_sound_running(int running);
static HANDLE WINAPI dll_softpc_compat_win32_test_create_event(LPSECURITY_ATTRIBUTES a, BOOL manual,
    BOOL signaled, LPCSTR name)
{ return dll_softpc_compat_win32_test_fail_event ? NULL : CreateEventA(a, manual, signaled, name); }
static BOOL WINAPI dll_softpc_compat_win32_test_create_timer(PHANDLE timer, HANDLE queue,
    WAITORTIMERCALLBACK callback, PVOID context, DWORD due, DWORD period, ULONG flags)
{
    ++dll_softpc_compat_win32_test_timer_calls;
    if (dll_softpc_compat_win32_test_fake_timer && !dll_softpc_compat_win32_test_fail_timer) {
        assert(due == 1u && period == 50u);
        dll_softpc_compat_win32_test_saved_tick = callback;
        *timer = (HANDLE)(ULONG_PTR)1u;
        return TRUE;
    }
    return dll_softpc_compat_win32_test_fail_timer ? FALSE :
        CreateTimerQueueTimer(timer, queue, callback, context, due, period, flags);
}
static DWORD dll_softpc_compat_win32_test_scheduled_ms;
static BOOL WINAPI dll_softpc_compat_win32_test_change_timer(HANDLE queue, HANDLE timer, DWORD due, DWORD period)
{
    if (!dll_softpc_compat_win32_test_fake_timer) return ChangeTimerQueueTimer(queue, timer, due, period);
    assert(timer == (HANDLE)(ULONG_PTR)1u && period == 50u);
    dll_softpc_compat_win32_test_scheduled_ms = due;
    return TRUE;
}
static BOOL WINAPI dll_softpc_compat_win32_test_delete_timer(HANDLE queue, HANDLE timer, HANDLE completion)
{
    ++dll_softpc_compat_win32_test_delete_calls;
    assert(completion == INVALID_HANDLE_VALUE); /* Return is a join barrier. */
    if (dll_softpc_compat_win32_test_fail_delete) return FALSE;
    if (dll_softpc_compat_win32_test_fake_timer) {
        assert(timer == (HANDLE)(ULONG_PTR)1u);
        dll_softpc_compat_win32_test_saved_tick(NULL, FALSE); /* Last in-flight tick completes before join. */
        dll_softpc_compat_win32_test_saved_tick = NULL;
        return TRUE;
    }
    return DeleteTimerQueueTimer(queue, timer, completion);
}
static DWORD WINAPI dll_softpc_compat_win32_test_wait_event(HANDLE event, DWORD timeout)
{
    ++dll_softpc_compat_win32_test_wait_calls;
    assert(timeout == INFINITE);
    if (dll_softpc_compat_win32_test_signal_on_wait) {
        dll_softpc_compat_win32_test_signal_on_wait = 0;
        lib_base_sync_sleep_milliseconds(20u); /* Deliberate test-only idle duration. */
        assert(SetEvent(event)); /* Signal after the idle pending check. */
    }
    if (dll_softpc_compat_win32_test_fail_wait) {
        assert(dll_softpc_compat_win32_test_wait_calls == 1u); /* Never retry an immediately failed HLT. */
        return WAIT_FAILED;
    }
    return WaitForSingleObject(event, timeout);
}
static unsigned dll_softpc_compat_win32_test_baselines, dll_softpc_compat_win32_test_calibrations;
extern void quick_tick_rebaseline(void);
extern void quick_tick_recalibrate(void);
static void dll_softpc_compat_win32_test_counted_rebaseline(void) { ++dll_softpc_compat_win32_test_baselines; quick_tick_rebaseline(); }
static void dll_softpc_compat_win32_test_counted_calibration(void) { ++dll_softpc_compat_win32_test_calibrations; quick_tick_recalibrate(); }
#define quick_tick_rebaseline dll_softpc_compat_win32_test_counted_rebaseline
#define quick_tick_recalibrate dll_softpc_compat_win32_test_counted_calibration
#define lib_base_clock_monotonic_counter dll_softpc_compat_win32_test_read_counter
#define time_strobe dll_softpc_compat_win32_test_counted_time_strobe
#define CreateEventA dll_softpc_compat_win32_test_create_event
#define CreateTimerQueueTimer dll_softpc_compat_win32_test_create_timer
#define ChangeTimerQueueTimer dll_softpc_compat_win32_test_change_timer
#define DeleteTimerQueueTimer dll_softpc_compat_win32_test_delete_timer
#define WaitForSingleObject dll_softpc_compat_win32_test_wait_event
#define SbInitialize dll_softpc_compat_win32_test_initialize_sound
#define SbTerminate dll_softpc_compat_win32_test_terminate_sound
#define SbSetRunning dll_softpc_compat_win32_test_set_sound_running
#define time dll_softpc_compat_win32_test_read_time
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
static void dll_softpc_compat_win32_test_counted_time_strobe(void)
{
    ++dll_softpc_compat_win32_test_heartbeat_calls;
    time_strobe();
}

extern void SbSetRunning(int running);
static unsigned dll_softpc_compat_win32_test_sound_starts, dll_softpc_compat_win32_test_sound_stops;
static void dll_softpc_compat_win32_test_set_sound_running(int running)
{
    if (running) ++dll_softpc_compat_win32_test_sound_starts;
    else ++dll_softpc_compat_win32_test_sound_stops;
    if (dll_softpc_compat_win32_test_check_sound_order) {
        /* A slow suspend/restore must not produce ticks during either call. */
        assert(dll_softpc_compat_clock_timer == NULL && dll_softpc_compat_win32_test_saved_tick == NULL);
        assert(dll_softpc_compat_clock_pending == 1);
    }
    SbSetRunning(running);
}

static void dll_softpc_compat_win32_test_fail_clock_in_executor(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    UNUSED(context); UNUSED(entry);
    assert(depth == 1u);
    dll_softpc_compat_win32_test_fail_delete = 1;
    dll_softpc_compat_platform_set_runtime_heartbeat(0);
    assert(0); /* Failure must unwind before the runtime can park. */
}

static void dll_softpc_compat_win32_test_verify_runtime_clock(dll_softpc_compat_test_platform_action reject_run, void *context)
{
    assert(dll_softpc_compat_platform_set_clock_running(0));
    dll_softpc_compat_win32_test_fake_timer = 1;
    assert(dll_softpc_compat_platform_set_clock_running(1));
    lib_atomic_i32_store_explicit(&dll_softpc_compat_clock_pending, 1, LIB_MEMORY_ORDER_RELEASE);
    dll_softpc_compat_win32_test_check_sound_order = 1;
    dll_softpc_compat_platform_set_runtime_heartbeat(0);
    assert(dll_softpc_compat_platform_executor_ready()); /* Stopped intentionally. */
    dll_softpc_compat_platform_request_executor_wake();
    assert(dll_softpc_compat_executor_wake_pending == 1);
    dll_softpc_compat_platform_set_runtime_heartbeat(1);
    dll_softpc_compat_win32_test_check_sound_order = 0;
    assert(dll_softpc_compat_win32_test_saved_tick != NULL && dll_softpc_compat_clock_pending == 1);
    dll_softpc_compat_win32_test_fail_delete = 1;
    dll_softpc_compat_platform_set_runtime_heartbeat(0);
    assert(!dll_softpc_compat_platform_executor_ready());
    reject_run(context);
    assert(dll_softpc_compat_win32_test_saved_tick != NULL); /* Failed join retains the live producer. */
    dll_softpc_compat_win32_test_fail_delete = 0;
    host_timer_shutdown();
    dll_softpc_compat_ccpu_lifecycle_clear_exit();
    host_timer_init();
    dll_softpc_compat_platform_set_runtime_heartbeat(0);
    dll_softpc_compat_win32_test_fail_timer = 1;
    dll_softpc_compat_platform_set_runtime_heartbeat(1);
    assert(!dll_softpc_compat_platform_executor_ready());
    reject_run(context);
    assert(dll_softpc_compat_win32_test_saved_tick == NULL);
    dll_softpc_compat_win32_test_fail_timer = 0;
    host_timer_shutdown();
    dll_softpc_compat_ccpu_lifecycle_clear_exit();
    dll_softpc_compat_win32_test_fake_timer = 0;
    lib_atomic_i32_store_explicit(&dll_softpc_compat_clock_pending, 0, LIB_MEMORY_ORDER_RELEASE);
    lib_atomic_i32_store_explicit(&dll_softpc_compat_executor_wake_pending, 0, LIB_MEMORY_ORDER_RELEASE);
    host_timer_init();
    assert(dll_softpc_compat_platform_executor_ready());
    dll_softpc_compat_ccpu_lifecycle_observe(dll_softpc_compat_win32_test_fail_clock_in_executor, NULL);
    reject_run(context);
    dll_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    dll_softpc_compat_win32_test_fail_delete = 0;
    host_timer_shutdown();
    dll_softpc_compat_ccpu_lifecycle_clear_exit();
    host_timer_init();
}

extern void reset(void);
static void dll_softpc_compat_win32_test_reboot_failure(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    UNUSED(context); UNUSED(entry);
    assert(depth == 1u);
    NIDDB_System_Reboot();
    assert(softpc_ccpu_lifecycle_exit_requested());
}

static unsigned dll_softpc_compat_win32_test_dispatch_calls;
static int dll_softpc_compat_win32_test_stop_on_dispatch;
static void dll_softpc_compat_win32_test_observe_dispatch(void *context)
{
    UNUSED(context);
    ++dll_softpc_compat_win32_test_dispatch_calls;
    assert(dll_softpc_compat_clock_pending == 1);
    assert(dll_softpc_compat_executor_wake_pending == (dll_softpc_compat_win32_test_dispatch_calls == 1 ? 1 : 0));
    if (dll_softpc_compat_win32_test_stop_on_dispatch) dll_softpc_compat_ccpu_lifecycle_request_exit();
}

static void dll_softpc_compat_win32_test_verify_pending_dispatch(dll_softpc_compat_test_platform_action run, void *context)
{
    assert(dll_softpc_compat_platform_set_clock_running(0));
    dll_softpc_compat_win32_test_controlled_clock = 1;
    dll_softpc_compat_win32_test_clock_microseconds = 5000000000ULL;
    dll_softpc_compat_platform_reset_boot_clock();
    dll_softpc_compat_win32_test_fake_timer = 1;
    assert(dll_softpc_compat_platform_set_clock_running(1));
    dll_softpc_compat_platform_set_executor_callback(dll_softpc_compat_win32_test_observe_dispatch, NULL);
    lib_atomic_i32_store_explicit(&dll_softpc_compat_clock_pending, 1, LIB_MEMORY_ORDER_RELEASE);
    dll_softpc_compat_platform_request_executor_wake();
    dll_softpc_compat_win32_test_dispatch_calls = 0;
    dll_softpc_compat_win32_test_clock_microseconds += HOST_IDEAL_ALARM;
    softpc_platform_dispatch_pending_events();
    assert(dll_softpc_compat_win32_test_dispatch_calls == 2 && dll_softpc_compat_clock_pending == 1);
    dll_softpc_compat_platform_set_executor_callback(NULL, NULL);
    softpc_platform_dispatch_pending_events();
    assert(!softpc_platform_has_pending_executor_event());
    softpc_platform_dispatch_pending_events(); /* Empty is a no-op. */

    /* Real CCPU entry: exiting from the clock callback must leave wake pending. */
    dll_softpc_compat_platform_set_executor_callback(dll_softpc_compat_win32_test_observe_dispatch, NULL);
    lib_atomic_i32_store_explicit(&dll_softpc_compat_clock_pending, 1, LIB_MEMORY_ORDER_RELEASE);
    dll_softpc_compat_platform_request_executor_wake();
    dll_softpc_compat_win32_test_dispatch_calls = 0;
    dll_softpc_compat_win32_test_stop_on_dispatch = 1;
    dll_softpc_compat_win32_test_clock_microseconds += HOST_IDEAL_ALARM;
    run(context);
    assert(dll_softpc_compat_win32_test_dispatch_calls == 1 && dll_softpc_compat_executor_wake_pending == 1);
    dll_softpc_compat_win32_test_stop_on_dispatch = 0;
    dll_softpc_compat_platform_set_executor_callback(NULL, NULL);
    dll_softpc_compat_ccpu_lifecycle_clear_exit();
    softpc_platform_dispatch_pending_events();
    assert(!softpc_platform_has_pending_executor_event());
    assert(dll_softpc_compat_platform_set_clock_running(0));
    dll_softpc_compat_win32_test_fake_timer = 0;
    dll_softpc_compat_win32_test_controlled_clock = 0;
    dll_softpc_compat_platform_reset_boot_clock();
    lib_atomic_i32_store_explicit(&dll_softpc_compat_clock_pending, 0, LIB_MEMORY_ORDER_RELEASE);
    assert(dll_softpc_compat_platform_set_clock_running(1));
}

static void dll_softpc_compat_win32_test_verify_elapsed_heartbeats(dll_softpc_compat_test_platform_action reject_run, void *context)
{
    unsigned index, before;
    assert(dll_softpc_compat_platform_set_clock_running(0));
    dll_softpc_compat_win32_test_controlled_clock = 1;
    dll_softpc_compat_win32_test_clock_microseconds = 5000000000ULL;
    dll_softpc_compat_platform_reset_boot_clock();
    dll_softpc_compat_win32_test_fake_timer = 1;
    assert(dll_softpc_compat_platform_set_clock_running(1));
    before = dll_softpc_compat_win32_test_heartbeat_calls;
    dll_softpc_compat_win32_test_baselines = dll_softpc_compat_win32_test_calibrations = 0;

    outb(0x43, 0x34);
    outb(0x40, 0);
    outb(0x40, 0x40);
    softpc_platform_dispatch_pending_events();
    assert(dll_softpc_compat_win32_test_scheduled_ms == 14 && dll_softpc_compat_win32_test_heartbeat_calls == before);
    /* A hundred scheduling notifications cannot manufacture a PIT interval. */
    dll_softpc_compat_win32_test_clock_microseconds += 50000u;
    for (index = 0; index < 100; ++index) dll_softpc_compat_win32_test_saved_tick(NULL, FALSE);
    softpc_platform_dispatch_pending_events();
    assert(dll_softpc_compat_win32_test_heartbeat_calls == before && !dll_softpc_compat_clock_pending);
    dll_softpc_compat_win32_test_clock_microseconds += 4925u;
    dll_softpc_compat_win32_test_saved_tick(NULL, FALSE);
    softpc_platform_dispatch_pending_events();
    assert(dll_softpc_compat_win32_test_heartbeat_calls == before + 1 && dll_softpc_compat_clock_pending);
    softpc_platform_dispatch_pending_events();
    assert(dll_softpc_compat_win32_test_heartbeat_calls == before + 1 && !dll_softpc_compat_clock_pending);

    assert(!dll_softpc_compat_win32_test_baselines && dll_softpc_compat_win32_test_calibrations == 1);
    /* Delayed delivery is drained one heartbeat per CPU boundary. */
    dll_softpc_compat_win32_test_clock_microseconds += 3u * HOST_IDEAL_ALARM;
    dll_softpc_compat_win32_test_saved_tick(NULL, FALSE);
    for (index = 2; index <= 4; ++index) {
        softpc_platform_dispatch_pending_events();
        assert(dll_softpc_compat_win32_test_heartbeat_calls == before + index && dll_softpc_compat_clock_pending);
        assert(dll_softpc_compat_win32_test_baselines + dll_softpc_compat_win32_test_calibrations == index);
        assert(dll_softpc_compat_win32_test_calibrations == (index < 4 ? 1u : 2u));
    }
    softpc_platform_dispatch_pending_events();
    assert(!dll_softpc_compat_clock_pending);

    dll_softpc_compat_win32_test_clock_microseconds += 17u;
    /* Preserve the fractional interval, excluding a pause longer than an
       x86 microsecond timestamp wrap. */
    assert(dll_softpc_compat_platform_set_clock_running(0));
    assert(dll_softpc_compat_clock_paused_elapsed == 17u);
    dll_softpc_compat_win32_test_clock_microseconds += 9000000000ULL;
    assert(dll_softpc_compat_platform_set_clock_running(1));
    softpc_platform_dispatch_pending_events();
    assert(dll_softpc_compat_win32_test_heartbeat_calls == before + 4);
    dll_softpc_compat_win32_test_clock_microseconds += HOST_IDEAL_ALARM - 17u;
    dll_softpc_compat_win32_test_saved_tick(NULL, FALSE);
    softpc_platform_dispatch_pending_events();
    assert(dll_softpc_compat_win32_test_heartbeat_calls == before + 5);

    /* The production restore path discards bootstrap timing after joining. */
    dll_softpc_compat_win32_test_clock_microseconds += 10000u;
    assert(dll_softpc_compat_platform_set_clock_running(0));
    dll_softpc_compat_platform_reset_boot_clock();
    assert(dll_softpc_compat_platform_set_clock_running(1));
    dll_softpc_compat_win32_test_clock_microseconds += HOST_IDEAL_ALARM - 1u;
    dll_softpc_compat_win32_test_saved_tick(NULL, FALSE);
    softpc_platform_dispatch_pending_events();
    assert(dll_softpc_compat_win32_test_heartbeat_calls == before + 5);
    ++dll_softpc_compat_win32_test_clock_microseconds;
    dll_softpc_compat_win32_test_saved_tick(NULL, FALSE);
    softpc_platform_dispatch_pending_events();
    assert(dll_softpc_compat_win32_test_heartbeat_calls == before + 6);

    dll_softpc_compat_win32_test_fail_counter = 1;
    dll_softpc_compat_win32_test_saved_tick(NULL, FALSE);
    softpc_platform_dispatch_pending_events();
    assert(dll_softpc_compat_win32_test_heartbeat_calls == before + 6);
    assert(!dll_softpc_compat_platform_executor_ready());
    reject_run(context);
    dll_softpc_compat_win32_test_fail_counter = 0;
    host_timer_shutdown();
    dll_softpc_compat_ccpu_lifecycle_clear_exit();
    dll_softpc_compat_win32_test_fake_timer = dll_softpc_compat_win32_test_controlled_clock = 0;
    dll_softpc_compat_platform_reset_boot_clock();
    host_timer_init();
}

static void dll_softpc_compat_win32_test_assert_sound_ports(void)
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

static lib_atomic_i32 dll_softpc_compat_win32_test_pending_producer_done;
static DWORD WINAPI dll_softpc_compat_win32_test_produce_pending_ticks(void *context)
{
    unsigned index;
    UNUSED(context);
    for (index = 0; index < 100000u; ++index)
        dll_softpc_compat_clock_tick(NULL, FALSE);
    lib_atomic_i32_store_explicit(&dll_softpc_compat_win32_test_pending_producer_done, 1,
        LIB_MEMORY_ORDER_RELEASE);
    return 0;
}

static void dll_softpc_compat_win32_test_verify_concurrent_pending(void)
{
    unsigned consumed = 0;
    HANDLE producer;
    /* Give the real producer its event lifetime, without guest callbacks. */
    assert(dll_softpc_compat_executor_event == NULL);
    dll_softpc_compat_executor_event = CreateEventA(NULL, FALSE, FALSE, NULL);
    assert(dll_softpc_compat_executor_event != NULL);
    producer = CreateThread(NULL, 0, dll_softpc_compat_win32_test_produce_pending_ticks, NULL, 0, NULL);
    assert(producer != NULL);
    while (!lib_atomic_i32_load_explicit(&dll_softpc_compat_win32_test_pending_producer_done,
               LIB_MEMORY_ORDER_ACQUIRE) ||
           softpc_platform_has_pending_executor_event())
        if (lib_atomic_i32_exchange_explicit(&dll_softpc_compat_clock_pending, 0, LIB_MEMORY_ORDER_ACQ_REL))
            ++consumed;
    assert(WaitForSingleObject(producer, 10000u) == WAIT_OBJECT_0);
    assert(CloseHandle(producer));
    assert(consumed > 0u && consumed <= 100000u);
    assert(!softpc_platform_has_pending_executor_event());
    dll_softpc_compat_platform_request_executor_wake();
    dll_softpc_compat_platform_request_executor_wake(); /* Both notification sources coalesce. */
    assert(softpc_platform_has_pending_executor_event());
    assert(lib_atomic_i32_exchange_explicit(&dll_softpc_compat_executor_wake_pending, 0, LIB_MEMORY_ORDER_ACQ_REL));
    assert(!lib_atomic_i32_exchange_explicit(&dll_softpc_compat_executor_wake_pending, 0, LIB_MEMORY_ORDER_ACQ_REL));
    dll_softpc_compat_platform_request_executor_wake(); /* A subsequent wake survives. */
    assert(lib_atomic_i32_exchange_explicit(&dll_softpc_compat_executor_wake_pending, 0, LIB_MEMORY_ORDER_ACQ_REL));
    assert(!softpc_platform_has_pending_executor_event());
    assert(CloseHandle(dll_softpc_compat_executor_event));
    dll_softpc_compat_executor_event = NULL;
}

static void dll_softpc_compat_win32_test_verify_clock_freeze(void)
{
    /* Capture freezes the timer and sound. Do not clear accepted ticks or the
       wake endpoint. Fake native callbacks make the join ordering deterministic. */
    assert(dll_softpc_compat_platform_set_clock_running(0));
    {
        HANDLE event = dll_softpc_compat_executor_event;
        unsigned deletes = dll_softpc_compat_win32_test_delete_calls;
        unsigned starts = dll_softpc_compat_win32_test_sound_starts, stops = dll_softpc_compat_win32_test_sound_stops;
        lib_atomic_i32_store_explicit(&dll_softpc_compat_clock_pending, 1, LIB_MEMORY_ORDER_RELEASE);
        assert(dll_softpc_compat_platform_set_clock_running(0));
        assert(dll_softpc_compat_win32_test_delete_calls == deletes && dll_softpc_compat_win32_test_sound_stops == stops + 1);
        dll_softpc_compat_win32_test_fake_timer = 1;
        assert(dll_softpc_compat_platform_set_clock_running(1));
        assert(dll_softpc_compat_platform_set_clock_running(1));
        assert(dll_softpc_compat_win32_test_sound_starts == starts + 1);
        dll_softpc_compat_win32_test_saved_tick(NULL, FALSE);
        dll_softpc_compat_win32_test_fail_delete = 1;
        assert(!dll_softpc_compat_platform_set_clock_running(0));
        assert(dll_softpc_compat_win32_test_sound_stops == stops + 1);
        assert(dll_softpc_compat_clock_timer != NULL && dll_softpc_compat_win32_test_saved_tick != NULL);
        assert(dll_softpc_compat_clock_pending == 1);
        dll_softpc_compat_win32_test_fail_delete = 0;
        assert(dll_softpc_compat_platform_set_clock_running(0));
        assert(dll_softpc_compat_win32_test_saved_tick == NULL && dll_softpc_compat_clock_timer == NULL);
        assert(dll_softpc_compat_executor_event == event && dll_softpc_compat_clock_pending == 1);
        dll_softpc_compat_win32_test_fail_timer = 1;
        assert(!dll_softpc_compat_platform_set_clock_running(1));
        assert(dll_softpc_compat_win32_test_sound_starts == starts + 2 && dll_softpc_compat_win32_test_sound_stops == stops + 3);
        assert(dll_softpc_compat_executor_event == event && dll_softpc_compat_clock_pending == 1);
        dll_softpc_compat_win32_test_fail_timer = 0;
        assert(dll_softpc_compat_platform_set_clock_running(1));
        assert(dll_softpc_compat_clock_pending == 1); /* No catch-up ticks on resume. */
        assert(dll_softpc_compat_platform_set_clock_running(0));
        dll_softpc_compat_win32_test_fake_timer = 0;
        lib_atomic_i32_store_explicit(&dll_softpc_compat_clock_pending, 0, LIB_MEMORY_ORDER_RELEASE);
        assert(dll_softpc_compat_platform_set_clock_running(1));
    }
}

static void dll_softpc_compat_win32_test_verify_executor_idle(void)
{
    /* Idle shares HLT's event/failure owner, but must not park over queued
       input/clock records. */
    dll_softpc_compat_platform_request_executor_wake();
    host_release_timeslice();
    assert(dll_softpc_compat_win32_test_wait_calls == 1u);
    softpc_platform_dispatch_pending_events();
    assert(dll_softpc_compat_executor_wake_pending == 0);
    lib_atomic_i32_store_explicit(&dll_softpc_compat_clock_pending, 1, LIB_MEMORY_ORDER_RELEASE);
    host_release_timeslice();
    assert(dll_softpc_compat_win32_test_wait_calls == 1u);
    softpc_platform_dispatch_pending_events();
    assert(dll_softpc_compat_clock_pending == 0);
    assert(SetEvent(dll_softpc_compat_executor_event));
    host_release_timeslice();
    assert(dll_softpc_compat_win32_test_wait_calls == 2u && dll_softpc_compat_platform_executor_ready());
    dll_softpc_compat_platform_set_runtime_heartbeat(1);
    dll_softpc_compat_win32_test_signal_on_wait = 1;
    host_release_timeslice();
    assert(dll_softpc_compat_win32_test_wait_calls == 3u && dll_softpc_compat_win32_test_signal_on_wait == 0);
    dll_softpc_compat_platform_set_runtime_heartbeat(0);
}

static int dll_softpc_compat_win32_test_fail_gdp, dll_softpc_compat_win32_test_fail_dib;
extern IHP Gdp;
extern PBYTE textBuffer;
extern unsigned char *host_sas_term(void);
extern IHP __real_setup_global_data_ptr(void);
extern int __real_dll_softpc_compat_standalone_dib_init(void);

IHP __wrap_setup_global_data_ptr(void)
{
    return dll_softpc_compat_win32_test_fail_gdp ? NULL : __real_setup_global_data_ptr();
}

int __wrap_dll_softpc_compat_standalone_dib_init(void)
{
    if (!dll_softpc_compat_win32_test_fail_dib) return __real_dll_softpc_compat_standalone_dib_init();
    assert(softpc_standalone_text_prepare(80u, 25u));
    return 0;
}

void dll_softpc_compat_test_probe_reset_failures(dll_softpc_compat_test_platform_action reject_reset, void *context)
{
    dll_softpc_compat_win32_test_fail_gdp = 1;
    reject_reset(context);
    assert(!Gdp && !host_sas_term());
    dll_softpc_compat_win32_test_fail_gdp = 0;
    dll_softpc_compat_win32_test_fail_dib = 1;
    reject_reset(context);
    assert(!Gdp && !host_sas_term() && !textBuffer);
    dll_softpc_compat_win32_test_fail_dib = 0;
    dll_softpc_compat_win32_test_fail_event = 1;
    reject_reset(context);
    assert(dll_softpc_compat_executor_event == NULL && dll_softpc_compat_win32_test_timer_calls == 0u);
    dll_softpc_compat_win32_test_fail_event = 0; dll_softpc_compat_win32_test_fail_timer = 1;
    reject_reset(context);
    assert(dll_softpc_compat_executor_event != NULL && dll_softpc_compat_clock_timer == NULL);
    host_timer_shutdown(); /* Partial initialization is disposable. */
    assert(dll_softpc_compat_executor_event == NULL);

    dll_softpc_compat_win32_test_fail_timer = 0;
}

void dll_softpc_compat_test_probe_clocks(dll_softpc_compat_test_platform_action run, dll_softpc_compat_test_platform_action reject_run, void *context)
{
    unsigned restart;
    assert(dll_softpc_compat_platform_executor_ready());
    dll_softpc_compat_win32_test_assert_sound_ports();
    for (restart = 0; restart < 2u; ++restart) {
        unsigned inits = dll_softpc_compat_win32_test_sound_init_calls, terms = dll_softpc_compat_win32_test_sound_term_calls;
        soft_reset = 1;
        reset(); /* Original BIOS guest-restart route, not Machine cold reset. */
        assert(dll_softpc_compat_win32_test_sound_term_calls == terms + 1u);
        assert(dll_softpc_compat_win32_test_sound_init_calls == inits + 1u);
        assert(dll_softpc_compat_platform_executor_ready());
        dll_softpc_compat_win32_test_assert_sound_ports();
    }
    assert(SetEvent(dll_softpc_compat_executor_event));
    softpc_platform_wait_for_executor_event();
    assert(dll_softpc_compat_win32_test_wait_calls == 1u && dll_softpc_compat_platform_executor_ready());
    dll_softpc_compat_win32_test_verify_executor_idle();
    dll_softpc_compat_win32_test_verify_clock_freeze();
    dll_softpc_compat_win32_test_verify_runtime_clock(reject_run, context);
    dll_softpc_compat_win32_test_verify_pending_dispatch(run, context);
    dll_softpc_compat_win32_test_verify_elapsed_heartbeats(reject_run, context);
}

void dll_softpc_compat_test_probe_sound_start(dll_softpc_compat_test_platform_action reject_reset, void *context)
{
    /* Callback failures are terminal for this host binding, and must not be
       erased by timer teardown or the following initialization callback. */
    dll_softpc_compat_win32_test_fail_sound_init = 1;
    {
        unsigned calls = dll_softpc_compat_win32_test_sound_init_calls;
        reject_reset(context);
        assert(dll_softpc_compat_win32_test_sound_init_calls == calls + 1u);
        assert(!dll_softpc_compat_platform_executor_ready());
        /* Outside a CPU frame, readiness is the observable failure contract. */
    }
    dll_softpc_compat_win32_test_fail_sound_init = 0;
}

void dll_softpc_compat_test_probe_sound_stop(dll_softpc_compat_test_platform_action reject_run, void *context)
{
    unsigned calls = dll_softpc_compat_win32_test_sound_init_calls;
    unsigned terms = dll_softpc_compat_win32_test_sound_term_calls;
    dll_softpc_compat_win32_test_fail_sound_term = 1;
    dll_softpc_compat_ccpu_lifecycle_observe(dll_softpc_compat_win32_test_reboot_failure, NULL);
    reject_run(context);
    dll_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    assert(dll_softpc_compat_win32_test_sound_term_calls == terms + 1u);
    assert(!softpc_ccpu_lifecycle_exit_requested());
    host_timer_shutdown();
    host_reset();
    assert(dll_softpc_compat_win32_test_sound_init_calls == calls); /* No restart after failed teardown. */
    assert(!dll_softpc_compat_platform_executor_ready());
    dll_softpc_compat_win32_test_fail_sound_term = 0;
}

void dll_softpc_compat_test_probe_host(void)
{
    time_t written = 0;
    /* No native mutex is owned by the single-executor renderer. */
    GrabMutex(NULL);
    RelMutex(NULL);
    dll_softpc_compat_win32_test_verify_concurrent_pending();
    dll_softpc_compat_win32_test_supplied_time = sizeof(time_t) > 4 ? (time_t)4294967297LL : (time_t)1234567890;
    assert(host_time(&written) == dll_softpc_compat_win32_test_supplied_time && written == dll_softpc_compat_win32_test_supplied_time);
    assert(host_time(NULL) == dll_softpc_compat_win32_test_supplied_time);
    dll_softpc_compat_win32_test_supplied_time = (time_t)-1;
    assert(host_time(&written) == dll_softpc_compat_win32_test_supplied_time && written == dll_softpc_compat_win32_test_supplied_time);
    dll_softpc_compat_win32_test_supplied_time = 0;
}

void dll_softpc_compat_test_probe_halt(dll_softpc_compat_test_platform_action reject_run, void *context)
{
    assert(c_setCS(0u) == 0);
    c_setEIP(0x500u);
    dll_softpc_compat_win32_test_fail_wait = 1; dll_softpc_compat_win32_test_wait_calls = 0u;
    reject_run(context);
    assert(dll_softpc_compat_win32_test_wait_calls == 1u && !dll_softpc_compat_platform_executor_ready());
    reject_run(context);
    assert(dll_softpc_compat_win32_test_wait_calls == 1u); /* Reject execution before entering the CPU again. */
}

void dll_softpc_compat_test_probe_shutdown(void)
{
    assert(dll_softpc_compat_executor_event == NULL && dll_softpc_compat_clock_timer == NULL);
    assert(!dll_softpc_compat_executor_wait_failed);
    dll_softpc_compat_win32_test_fail_wait = 0;
}
