#ifndef APP_SOFTPC_COMPAT_DEVICES_QUICK_SNAPSHOT_H
#define APP_SOFTPC_COMPAT_DEVICES_QUICK_SNAPSHOT_H

typedef struct app_softpc_compat_devices_q_event_snapshot_entry {
    unsigned long time_from_last;
    unsigned long original_time;
    q_ev_handle handle;
    long param;
    unsigned long callback_id;
    unsigned long hash_next_index;
} Q_EVENT_SNAPSHOT_ENTRY;

typedef struct app_softpc_compat_devices_q_event_snapshot_state {
    q_ev_handle next_quick_handle;
    q_ev_handle next_tick_handle;
    unsigned long quick_delay_us;
    IU32 calibration_usec;
    IU32 calibration_real, calibration_ideal;
    unsigned long tick_count;
    unsigned long quick_entries;
    unsigned long tick_entries;
    unsigned long quick_hash_head[16];
    unsigned long tick_hash_head[16];
} Q_EVENT_SNAPSHOT_STATE;

typedef int (*Q_SNAPSHOT_ENCODE_CALLBACK) IPT2(Q_CALLBACK_FN, callback,
    unsigned long *, callback_id);
typedef Q_CALLBACK_FN (*Q_SNAPSHOT_DECODE_CALLBACK) IPT1(unsigned long,
    callback_id);

/* Restart host sampling after execution resumes; retain the active ratio. */
extern void quick_tick_rebaseline IPT0();

extern void q_event_snapshot_measure IPT1(Q_EVENT_SNAPSHOT_STATE *, state);
extern void q_event_snapshot_capture IPT4(Q_EVENT_SNAPSHOT_STATE *, state,
    Q_EVENT_SNAPSHOT_ENTRY *, quick_entries,
    Q_EVENT_SNAPSHOT_ENTRY *, tick_entries,
    Q_SNAPSHOT_ENCODE_CALLBACK, encode);
extern int q_event_snapshot_restore IPT6(const Q_EVENT_SNAPSHOT_STATE *, state,
    const Q_EVENT_SNAPSHOT_ENTRY *, quick_entries, unsigned long, quick_capacity,
    const Q_EVENT_SNAPSHOT_ENTRY *, tick_entries, unsigned long, tick_capacity,
    Q_SNAPSHOT_DECODE_CALLBACK, decode);

#endif
