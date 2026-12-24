#include "processor_fixture.h"
#include "lib/types/memory_interface.h"
#include "compat/platform_interface.h"

#include <assert.h>
#include "insignia.h"
#include "host_def.h"
#include "quick_ev.h"
#include "compat/devices/quick_snapshot_interface.h"
#undef const

extern unsigned long c_cpu_q_ev_get_count(void);
extern void c_cpu_q_ev_set_count(unsigned long count);
extern void dispatch_tic_event(void);
extern IU32 calc_q_inst_for_time(IU32 time);
extern IU32 calc_q_time_for_inst(IU32 count);
extern IBOOL DisableQuickTickRecal;

static unsigned app_softpc_machine_test_event_count;
static long app_softpc_machine_test_event_order[8];

static void app_softpc_machine_test_record_event(long param)
{
    assert(app_softpc_machine_test_event_count < sizeof(app_softpc_machine_test_event_order) / sizeof(app_softpc_machine_test_event_order[0]));
    app_softpc_machine_test_event_order[app_softpc_machine_test_event_count++] = param;
}

static void app_softpc_machine_test_verify_event_queue(app_softpc_machine *machine)
{
    q_ev_handle quick_cancel, tick_cancel;
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_compat_platform_set_clock_running(0));
    /* Own these queues for the test; no device callbacks or wall-time sleeps. */
    q_event_init();
    tic_event_init();
    assert(!DisableQuickTickRecal);
    assert(calc_q_inst_for_time(100u) == 10u);
    assert(calc_q_time_for_inst(3u) == 30u);
    assert(add_q_event_i(app_softpc_machine_test_record_event, 100u, 11) == 1);
    assert(add_q_event_i(app_softpc_machine_test_record_event, 100u, 12) == 2);
    quick_cancel = add_q_event_i(app_softpc_machine_test_record_event, 200u, 13);
    assert(quick_cancel == 3 && c_cpu_q_ev_get_count() == 10u);
    /* The live counter may be below the head's original delay. Inserting
       another event must preserve this progress and the equal-deadline order. */
    c_cpu_q_ev_set_count(3u);
    assert(add_q_event_i(app_softpc_machine_test_record_event, 50u, 14) == 4);
    assert(c_cpu_q_ev_get_count() == 3u && app_softpc_machine_test_event_count == 0u);
    c_cpu_q_ev_set_count(0u);
    dispatch_q_event();
    assert(app_softpc_machine_test_event_count == 2u && app_softpc_machine_test_event_order[0] == 11 && app_softpc_machine_test_event_order[1] == 12);
    assert(c_cpu_q_ev_get_count() == 2u);
    delete_q_event(quick_cancel);
    c_cpu_q_ev_set_count(0u);
    dispatch_q_event();
    assert(app_softpc_machine_test_event_count == 3u && app_softpc_machine_test_event_order[2] == 14);
    dispatch_q_event();
    assert(app_softpc_machine_test_event_count == 3u);

    assert(add_tic_event(app_softpc_machine_test_record_event, 3u, 21) == 1);
    assert(add_tic_event(app_softpc_machine_test_record_event, 3u, 22) == 2);
    tick_cancel = add_tic_event(app_softpc_machine_test_record_event, 6u, 23);
    dispatch_tic_event();
    dispatch_tic_event();
    assert(app_softpc_machine_test_event_count == 3u);
    dispatch_tic_event();
    assert(app_softpc_machine_test_event_count == 5u && app_softpc_machine_test_event_order[3] == 21 && app_softpc_machine_test_event_order[4] == 22);
    delete_tic_event(tick_cancel);
    dispatch_tic_event();
    assert(app_softpc_machine_test_event_count == 5u);
    /* Replaying the add API during load would execute this immediately. */
    assert(add_q_event_i(app_softpc_machine_test_record_event, 0u, 31) == 0);
    assert(add_tic_event(app_softpc_machine_test_record_event, 0u, 32) == 0);
    assert(app_softpc_machine_test_event_count == 7u && app_softpc_machine_test_event_order[5] == 31 && app_softpc_machine_test_event_order[6] == 32);
    q_event_init();
    tic_event_init();
    assert(app_softpc_compat_platform_set_clock_running(1));
}

static int app_softpc_machine_test_snapshot_encode_event(Q_CALLBACK_FN callback,
    unsigned long *callback_id)
{
    if (callback != app_softpc_machine_test_record_event || callback_id == NULL) return 0;
    *callback_id = 1u;
    return 1;
}

static Q_CALLBACK_FN app_softpc_machine_test_snapshot_decode_event(unsigned long callback_id)
{
    return callback_id == 1u ? app_softpc_machine_test_record_event : NULL;
}

static void app_softpc_machine_test_verify_event_queue_archive(app_softpc_machine *machine)
{
    Q_EVENT_SNAPSHOT_STATE state;
    Q_EVENT_SNAPSHOT_ENTRY quick[4], tick[4];
    unsigned long saved_callback;

    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_compat_platform_set_clock_running(0));
    q_event_init();
    tic_event_init();
    app_softpc_machine_test_event_count = 0u;
    assert(add_q_event_i(app_softpc_machine_test_record_event, 100u, 41) == 1);
    assert(add_q_event_i(app_softpc_machine_test_record_event, 100u, 42) == 2);
    assert(add_tic_event(app_softpc_machine_test_record_event, 3u, 51) == 1);
    assert(add_tic_event(app_softpc_machine_test_record_event, 5u, 52) == 2);
    c_cpu_q_ev_set_count(4u);
    lib_memory_set(&state, 0xff, sizeof(state));
    q_event_snapshot_capture(&state, quick, tick,
        app_softpc_machine_test_snapshot_encode_event);
    assert(state.quick_entries == 2u && state.tick_entries == 2u);
    assert(state.quick_hash_head[0] == 0 && state.tick_hash_head[0] == 0);
    assert(state.quick_delay_us == 40u && state.tick_count == 3u);
    assert(app_softpc_machine_test_event_count == 0u);
    /* Rebuild must be all-or-nothing: a bad late tick callback must not
       discard the still-live quick queue while it validates the archive. */
    saved_callback = tick[1].callback_id;
    tick[1].callback_id = 99u;
    assert(!q_event_snapshot_restore(&state, quick, 4u, tick, 4u,
        app_softpc_machine_test_snapshot_decode_event));
    tick[1].callback_id = saved_callback;
    assert(app_softpc_machine_test_event_count == 0u && c_cpu_q_ev_get_count() == 4u);
    q_event_init();
    tic_event_init();
    assert(q_event_snapshot_restore(&state, quick, 4u, tick, 4u,
        app_softpc_machine_test_snapshot_decode_event));
    /* Restore links records only: it must never run an event callback. */
    assert(app_softpc_machine_test_event_count == 0u && c_cpu_q_ev_get_count() == 4u);
    c_cpu_q_ev_set_count(0u);
    dispatch_q_event();
    assert(app_softpc_machine_test_event_count == 2u && app_softpc_machine_test_event_order[0] == 41 && app_softpc_machine_test_event_order[1] == 42);
    dispatch_tic_event(); dispatch_tic_event(); dispatch_tic_event();
    assert(app_softpc_machine_test_event_count == 3u && app_softpc_machine_test_event_order[2] == 51);
    dispatch_tic_event();
    assert(app_softpc_machine_test_event_count == 3u);
    dispatch_tic_event();
    assert(app_softpc_machine_test_event_count == 4u && app_softpc_machine_test_event_order[3] == 52);
    q_event_init();
    tic_event_init();
    assert(app_softpc_compat_platform_set_clock_running(1));
}

static int app_softpc_machine_test_verify(app_softpc_machine *machine)
{
    app_softpc_machine_test_verify_event_queue(machine);
    app_softpc_machine_test_verify_event_queue_archive(machine);
    return 0;
}

int main(void)
{
    return app_softpc_machine_test_run_processor_probe("softpc-event-queue.img", 0, app_softpc_machine_test_verify);
}
