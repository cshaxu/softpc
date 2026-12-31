#include <assert.h>
#include "insignia.h"
void host_note_queue_added(IU32 value);
#include "softpc.new/base/system/quick_ev.c"

/* Controlled host samples, with the original queue and calibrator unchanged. */
int soft_reset = 1;
static IU32 sample_time, sample_count, countdown, delayed_read;
IUH host_get_jump_restart(void) { return 1000; }
IUH host_get_q_calib_val(void)
{
    IU32 count = sample_count;
    sample_count = 0;
    return count;
}
void host_q_write_timestamp(QTIMESTAMP_PTR stamp)
{
    if (delayed_read && --delayed_read == 0) sample_time += 5000000;
    stamp->data[0] = sample_time;
    stamp->data[1] = 0;
}
IUH host_q_timestamp_diff(QTIMESTAMP_PTR begin, QTIMESTAMP_PTR end)
{
    return end->data[0] - begin->data[0];
}
void c_cpu_q_ev_set_count(IU32 count) { countdown = count; }
IU32 c_cpu_q_ev_get_count(void) { return countdown; }
void host_note_queue_added(IU32 value) { (void)value; }

static void sample(IU32 count, IU32 elapsed)
{
    sample_count += count;
    sample_time += elapsed;
    quick_tick_recalibrate();
}

static void verify_calibration(void)
{
    unsigned tick;
    IU32 count;
    init_q_ratio();
    for (tick = 0; tick != FIRSTFEW + 2; ++tick) sample(0, 50000);
    assert(calc_q_inst_for_time(1000) == 100);
    sample(500000, 50000);
    assert(calc_q_inst_for_time(1000) == 10000);
    assert(calc_q_inst_for_time(1) != 0);
    assert(calc_q_inst_for_time(UINT32_MAX) == UINT32_MAX);

    init_q_ratio();
    for (tick = 1; tick <= 230; ++tick) {
        sample(500000, tick == FIRSTFEW + IJCPERIOD ? 2050000 : 50000);
        if (tick >= FIRSTFEW) {
            count = calc_q_inst_for_time(1000);
            assert(count >= 9999 && count <= 10000);
        }
    }
    /* Establish an exact ratio for the independent pending-event check. */
    init_q_ratio();
    for (tick = 0; tick < FIRSTFEW; ++tick) sample(500000, 50000);
    countdown = calc_q_inst_for_time(1000);
    sample(1000000, 50000);
    assert(countdown >= 19998 && countdown <= 20000);
    assert(calc_q_time_for_inst(countdown) >= 999);
    count = countdown;
    /* Exclude both pre-resume work and the partial first tick. */
    sample_count = 7100000;
    sample_time += 2000000000u;
    quick_tick_rebaseline();
    assert(countdown == count);
    sample(4500000, 50000);
    for (tick = 1; tick < FIRSTFEW; ++tick) sample(1000000, 50000);
    assert(calc_q_inst_for_time(1000) == 20000);
    assert(calc_q_time_for_inst(1) == 1);
    assert(countdown == 20000);
    countdown = 0;
    init_q_ratio();
    for (tick = 0; tick < FIRSTFEW; ++tick) sample(500000, 50000);
    /* The 90 completed samples total 4.5 billion instructions. */
    for (tick = 0; tick < IJCPERIOD; ++tick) sample(50000000, 200000);
    assert(calc_q_inst_for_time(1) == 250);
    init_q_ratio();
    assert(calc_q_inst_for_time(1) == 1);
    assert(calc_q_time_for_inst(calc_q_inst_for_time(UINT32_MAX)) == UINT32_MAX / 10u * 10u);
}

static void callback(long value) { (void)value; }
static int encode(Q_CALLBACK_FN function, unsigned long *id)
{
    assert(function == callback);
    *id = 1;
    return TRUE;
}

static Q_CALLBACK_FN decode(unsigned long id)
{
    return id == 1 ? callback : NULL;
}

static void verify_period_boundary(void)
{
    unsigned tick, stall;
    IU32 reference = 0;
    for (stall = 0; stall <= 1; ++stall) {
        q_event_init();
        for (tick = 1; tick < FIRSTFEW + IJCPERIOD; ++tick)
            sample(500000, 50000);
        countdown = 9987;
        sample(1000, 100);
        assert(countdown == 9987);
        /* Pause after sampling the last interval of a full period. */
        countdown = 10000;
        delayed_read = stall ? 2 : 0;
        sample(499000, 49900);
        if (!stall) reference = countdown;
        assert(countdown == reference && countdown >= 9999 && countdown <= 10000);
    }
}

static void verify_queue_conversions(void)
{
    Q_EVENT_SNAPSHOT_STATE state;
    Q_EVENT_SNAPSHOT_ENTRY entry;
    unsigned tick;
    q_event_init();
    for (tick = 0; tick <= FIRSTFEW; ++tick) sample(500000, 50000);
    assert(add_q_event_t(callback, 7000, 1) != 0);
    assert(countdown == 70000);
    countdown -= 2600;
    q_event_snapshot_capture(&state, &entry, NULL, encode);
    assert(state.quick_delay_us == 6740);
    countdown = 9;
    q_event_snapshot_capture(&state, &entry, NULL, encode);
    assert(state.quick_delay_us == 1);
    sample(100, 50000);
    assert(countdown == 1);

    /* A long DSP block can fit at one host rate and exceed the
       instruction counter at the next sample. */
    q_event_init();
    for (tick = 0; tick < FIRSTFEW; ++tick) sample(50000000, 200000);
    assert(add_q_event_t(callback, 16000000, 1) != 0);
    assert(countdown == 4000000000u);
    sample(60000000, 200000);
    assert(countdown == UINT32_MAX);
    q_event_init();
}

static void verify_calibrated_archive(void)
{
    Q_EVENT_SNAPSHOT_STATE state;
    Q_EVENT_SNAPSHOT_ENTRY entries[1];
    unsigned tick;
    q_event_init();
    tic_event_init();
    for (tick = 0; tick < FIRSTFEW; ++tick) sample(500000, 50000);
    assert(add_q_event_t(callback, 1000, 7) != 0);
    assert(countdown == 10000);
    q_event_snapshot_capture(&state, entries, NULL, encode);
    assert(state.quick_delay_us == 1000 && state.quick_entries == 1);
    q_event_init();
    jumpRestart = (IU32)-1;
    assert(q_event_snapshot_restore(&state, entries, 1, NULL, 0, decode));
    assert(countdown == 10000 && calc_q_time_for_inst(countdown) == 1000);
    /* A second host speed must not change the saved event's time remainder. */
    for (tick = 0; tick < FIRSTFEW; ++tick) sample(1000000, 50000);
    assert(countdown == 20000 && calc_q_time_for_inst(countdown) == 1000);
    sample(250000, 50000);
    assert(countdown == 5000 && calc_q_time_for_inst(countdown) == 1000);
    q_event_snapshot_capture(&state, entries, NULL, encode);
    q_event_init();
    assert(q_event_snapshot_restore(&state, entries, 1, NULL, 0, decode));
    assert(countdown == 5000 && calc_q_time_for_inst(countdown) == 1000);
    /* Invalid calibration must not replace the live queue or countdown. */
    {
        IU32 *fields[] = { &state.calibration_usec,
            &state.calibration_real, &state.calibration_ideal };
        unsigned i;
        for (i = 0; i < sizeof(fields) / sizeof(fields[0]); ++i) {
            IU32 saved = *fields[i];
            *fields[i] = 0;
            assert(!q_event_snapshot_restore(&state, entries, 1, NULL, 0, decode));
            assert(countdown == 5000 && q_list_head->param == 7);
            *fields[i] = saved;
        }
    }
    /* An early snapshot retains the original uncalibrated semantics. */
    q_event_init();
    assert(add_q_event_t(callback, 1000, 7) != 0);
    q_event_snapshot_capture(&state, entries, NULL, encode);
    for (tick = 0; tick < FIRSTFEW; ++tick) sample(500000, 50000);
    assert(q_event_snapshot_restore(&state, entries, 1, NULL, 0, decode));
    assert(usecPerIJC == (IU32)-1 && firstfew == FIRSTFEW);
    assert(countdown == 100 && calc_q_time_for_inst(countdown) == 1000);
    q_event_init();
}

static void verify_wrapped_handles(void)
{
    Q_EVENT_SNAPSHOT_STATE state;
    Q_EVENT_SNAPSHOT_ENTRY quick[2], ticks[2];
    q_event_init();
    tic_event_init();
    assert(add_q_event_t(callback, 1200, 11) == 1);
    /* After wrap, handle lookup follows insertion order, not deadline order. */
    next_free_handle = 0xffff;
    assert(add_q_event_i(callback, 80, 12) == 1);
    assert(add_tic_event(callback, 5, 21) == 1);
    tic_next_free_handle = 0xffff;
    assert(add_tic_event(callback, 2, 22) == 1);
    q_event_snapshot_capture(&state, quick, ticks, encode);
    assert(q_event_snapshot_restore(&state, quick, 2, ticks, 2, decode));
    delete_q_event(1);
    delete_tic_event(1);
    assert(q_list_head == q_list_tail && q_list_head->param == 12);
    assert(tic_list_head == tic_list_tail && tic_list_head->param == 22);

    /* Dispatch removes the due object, even if an older handle matches. */
    assert(q_event_snapshot_restore(&state, quick, 2, ticks, 2, decode));
    countdown = 0;
    dispatch_q_event();
    dispatch_tic_event();
    dispatch_tic_event();
    assert(q_list_head == q_list_tail && q_list_head->param == 11);
    assert(tic_list_head == tic_list_tail && tic_list_head->param == 21);
    q_event_snapshot_capture(&state, quick, ticks, encode);
    assert(q_event_snapshot_restore(&state, quick, 2, ticks, 2, decode));
    delete_q_event(1);
    delete_tic_event(1);
    assert(!q_list_head && !tic_list_head);
    q_event_init();
    tic_event_init();
}

static void verify_cancellation(void)
{
    q_ev_handle first;
    unsigned tick;
    q_event_init();
    first = add_q_event_t(callback, 1000, 1);
    add_q_event_t(callback, 7000, 2);
    countdown -= 50;
    delete_q_event(first);
    assert(countdown == 650);

    q_event_init();
    for (tick = 0; tick < FIRSTFEW; ++tick) sample(500000, 50000);
    first = add_q_event_t(callback, 1000, 1);
    add_q_event_t(callback, 7000, 2);
    countdown -= 5000;
    delete_q_event(first);
    assert(countdown == 65000);

    /* One instruction exceeds the cancelled delay at a low CPU rate. */
    q_event_init();
    for (tick = 0; tick < FIRSTFEW; ++tick) sample(100, 50000);
    add_q_event_t(callback, 7000, 2);
    first = add_q_event_t(callback, 122, 1);
    delete_q_event(first);
    assert(countdown == 14);

    q_event_init();
    add_q_event_t(callback, 1000, 1);
    first = add_q_event_t(callback, 1001, 2);
    add_q_event_t(callback, 1002, 3);
    countdown = 0;
    dispatch_q_event();
    delete_q_event(first);
    assert(countdown == 1);
    q_event_init();
}

int main(void)
{
    t_q_event first = {0}, second = {0};
    t_q_event *table[HASH_SIZE] = {0};
    Q_EVENT_SNAPSHOT_ENTRY entries[2];
    unsigned long count, hash[HASH_SIZE];
    verify_calibration();
    verify_cancellation();
    verify_period_boundary();
    verify_queue_conversions();
    verify_calibrated_archive();
    verify_wrapped_handles();
    first.func = second.func = callback;
    first.handle = 1; second.handle = 17;
    first.next = first.next_free = &second;
    second.previous = &first;
    hash[0] = 1;
    table[1] = &first;
    snapshot_capture_list(&first, table, entries, &count, hash, encode);
    assert(count == 2 && hash[0] == 0 && hash[1] == 1 && entries[0].hash_next_index == 2);
    assert(entries[1].hash_next_index == 0);
    puts("SoftPC queue archive membership: OK");
    return 0;
}
