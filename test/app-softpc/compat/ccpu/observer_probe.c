#include "observer_probe_interface.h"
#include "compat/ccpu/lifecycle_interface.h"

#include <assert.h>
#include "lib/base/sync_interface.h"

typedef struct app_softpc_compat_ccpu_test_observer_probe {
    lib_base_sync_event *ready;
    lib_base_sync_event *proceed;
    lib_base_sync_event *completed;
    unsigned int calls;
} app_softpc_compat_ccpu_test_observer_probe;

static void app_softpc_compat_ccpu_test_observe_isolated(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    unsigned int *calls = (unsigned int *)context;
    assert(depth == 0u && entry->halted == 0 && entry->trap == 0ul);
    ++*calls;
}

static void app_softpc_compat_ccpu_test_isolated_observer(void *context, const lib_base_sync_task *task)
{
    app_softpc_compat_ccpu_test_observer_probe *probe = (app_softpc_compat_ccpu_test_observer_probe *)context;
    (void)task;
    app_softpc_compat_ccpu_lifecycle_observe(app_softpc_compat_ccpu_test_observe_isolated, &probe->calls);
    assert(lib_base_sync_event_signal(probe->ready) == LIB_STATUS_OK);
    assert(lib_base_sync_event_wait(probe->proceed, 5000u) == LIB_BASE_SYNC_WAIT_SIGNALED);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    app_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    assert(lib_base_sync_event_signal(probe->completed) == LIB_STATUS_OK);
}

void app_softpc_compat_ccpu_test_probe_observer_isolation(void)
{
    app_softpc_compat_ccpu_test_observer_probe probe = { 0 };
    unsigned int first = 0, replacement = 0;
    lib_base_sync_task *worker;
    assert(lib_base_sync_event_create(LIB_BASE_SYNC_EVENT_MANUAL_RESET, &probe.ready) == LIB_STATUS_OK);
    assert(lib_base_sync_event_create(LIB_BASE_SYNC_EVENT_MANUAL_RESET, &probe.proceed) == LIB_STATUS_OK);
    assert(lib_base_sync_event_create(LIB_BASE_SYNC_EVENT_MANUAL_RESET, &probe.completed) == LIB_STATUS_OK);
    assert(lib_base_sync_task_create(app_softpc_compat_ccpu_test_isolated_observer, &probe, &worker) == LIB_STATUS_OK);
    assert(lib_base_sync_event_wait(probe.ready, 5000u) == LIB_BASE_SYNC_WAIT_SIGNALED);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    app_softpc_compat_ccpu_lifecycle_observe(app_softpc_compat_ccpu_test_observe_isolated, &first);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    app_softpc_compat_ccpu_lifecycle_observe(app_softpc_compat_ccpu_test_observe_isolated, &replacement);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    app_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    app_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    assert(first == 1u && replacement == 1u && probe.calls == 0u);
    assert(lib_base_sync_event_signal(probe.proceed) == LIB_STATUS_OK);
    assert(lib_base_sync_event_wait(probe.completed, 5000u) == LIB_BASE_SYNC_WAIT_SIGNALED);
    assert(probe.calls == 1u);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    assert(lib_base_sync_task_destroy(worker) == LIB_STATUS_OK);
    lib_base_sync_event_destroy(probe.completed);
    lib_base_sync_event_destroy(probe.proceed);
    lib_base_sync_event_destroy(probe.ready);
}
