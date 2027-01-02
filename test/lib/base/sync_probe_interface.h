#ifndef LIB_BASE_TEST_SYNC_PROBE_H
#define LIB_BASE_TEST_SYNC_PROBE_H

#include "lib/base/sync_interface.h"
#include "lib/types/test_interface.h"

/* Each driver controls only its own translation unit. Successful operations
 * use real events, locks and tasks. No synthetic handles cross the API. */
static struct {
    lib_u32 mutex_ordinal, fail_mutex_at;
    lib_status mutex_failure, event_failure, start_failure;
    lib_u32 creates, destroys, signals, reaps;
    void (*before_lock)(void);
    void (*before_wait)(void);
    lib_bool (*fail_wait)(void);
    lib_bool fail_cancel, fail_join, fail_close;
    lib_bool waited, observe_signals;
} lib_base_test_sync;

static inline lib_status lib_base_test_mutex_create(lib_base_sync_mutex **out_mutex)
{
    if (++lib_base_test_sync.mutex_ordinal != lib_base_test_sync.fail_mutex_at)
        return lib_base_sync_mutex_create(out_mutex);
    *out_mutex = LIB_NULL;
    return lib_base_test_sync.mutex_failure;
}

static inline void lib_base_test_lock(lib_base_sync_mutex *mutex)
{
    if (lib_base_test_sync.before_lock) lib_base_test_sync.before_lock();
    lib_base_sync_mutex_lock(mutex);
}

static inline lib_status lib_base_test_event_create(lib_base_sync_event_mode mode, lib_base_sync_event **out_event)
{
    ++lib_base_test_sync.creates;
    if (!lib_base_test_sync.event_failure) return lib_base_sync_event_create(mode, out_event);
    *out_event = LIB_NULL;
    return lib_base_test_sync.event_failure;
}

static inline void lib_base_test_event_destroy(lib_base_sync_event *event)
{
    if (event) ++lib_base_test_sync.destroys;
    lib_base_sync_event_destroy(event);
}

static inline lib_status lib_base_test_event_signal(lib_base_sync_event *event)
{
    if (lib_base_test_sync.observe_signals) ++lib_base_test_sync.signals;
    return lib_base_sync_event_signal(event);
}

static inline lib_status lib_base_test_task_start(lib_base_sync_task_entry entry,
    void *context, lib_base_sync_task **out_task)
{
    if (!lib_base_test_sync.start_failure) return lib_base_sync_task_create(entry, context, out_task);
    *out_task = LIB_NULL;
    return lib_base_test_sync.start_failure;
}

static inline lib_base_sync_wait_result lib_base_test_wait(lib_base_sync_event *const *events,
    lib_u32 count, const lib_base_sync_task *task, lib_u32 timeout, lib_u32 *out_index)
{
    if (lib_base_test_sync.before_wait) lib_base_test_sync.before_wait();
    lib_base_sync_wait_result result = lib_base_sync_wait_any(events, count, task, timeout, out_index);
    return lib_base_test_sync.fail_wait && lib_base_test_sync.fail_wait() ? LIB_BASE_SYNC_WAIT_FAULT : result;
}

static inline lib_status lib_base_test_cancel(lib_base_sync_task *task)
{
    return lib_base_test_sync.fail_cancel ? LIB_STATUS_IO_ERROR : lib_base_sync_task_request_cancel(task);
}

static inline lib_status lib_base_test_reap(lib_base_sync_task *task, lib_bool wait)
{
    lib_base_test_sync.waited = wait;
    ++lib_base_test_sync.reaps;
    if (lib_base_test_sync.fail_join) return LIB_STATUS_INTERNAL_ERROR;
    lib_status status = lib_base_sync_task_reap(task, wait);
    return lib_base_test_sync.fail_close && status == LIB_STATUS_OK ? LIB_STATUS_IO_ERROR : status;
}

#define lib_base_sync_event_create lib_base_test_event_create
#define lib_base_sync_event_destroy lib_base_test_event_destroy
#define lib_base_sync_event_signal lib_base_test_event_signal
#define lib_base_sync_mutex_create lib_base_test_mutex_create
#define lib_base_sync_mutex_lock lib_base_test_lock
#define lib_base_sync_task_create lib_base_test_task_start
#define lib_base_sync_task_reap lib_base_test_reap
#define lib_base_sync_task_request_cancel lib_base_test_cancel
#define lib_base_sync_wait_any lib_base_test_wait

#endif
