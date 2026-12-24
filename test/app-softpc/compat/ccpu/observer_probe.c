#include "observer_probe_interface.h"
#include "compat/ccpu/lifecycle_interface.h"

#include <assert.h>
#include <windows.h>

typedef struct app_softpc_compat_ccpu_test_observer_probe {
    HANDLE ready;
    HANDLE proceed;
    unsigned int calls;
} app_softpc_compat_ccpu_test_observer_probe;

static void app_softpc_compat_ccpu_test_observe_isolated(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    unsigned int *calls = (unsigned int *)context;
    assert(depth == 0u && entry->halted == 0 && entry->trap == 0ul);
    ++*calls;
}

static DWORD WINAPI app_softpc_compat_ccpu_test_isolated_observer(void *context)
{
    app_softpc_compat_ccpu_test_observer_probe *probe = (app_softpc_compat_ccpu_test_observer_probe *)context;
    app_softpc_compat_ccpu_lifecycle_observe(app_softpc_compat_ccpu_test_observe_isolated, &probe->calls);
    assert(SetEvent(probe->ready));
    assert(WaitForSingleObject(probe->proceed, 5000u) == WAIT_OBJECT_0);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    app_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    return 0u;
}

void app_softpc_compat_ccpu_test_probe_observer_isolation(void)
{
    app_softpc_compat_ccpu_test_observer_probe probe = { 0 };
    unsigned int first = 0, replacement = 0;
    HANDLE worker;
    probe.ready = CreateEvent(NULL, TRUE, FALSE, NULL);
    probe.proceed = CreateEvent(NULL, TRUE, FALSE, NULL);
    assert(probe.ready != NULL && probe.proceed != NULL);
    worker = CreateThread(NULL, 0u, app_softpc_compat_ccpu_test_isolated_observer, &probe, 0u, NULL);
    assert(worker != NULL);
    assert(WaitForSingleObject(probe.ready, 5000u) == WAIT_OBJECT_0);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    app_softpc_compat_ccpu_lifecycle_observe(app_softpc_compat_ccpu_test_observe_isolated, &first);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    app_softpc_compat_ccpu_lifecycle_observe(app_softpc_compat_ccpu_test_observe_isolated, &replacement);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    app_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    app_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    assert(first == 1u && replacement == 1u && probe.calls == 0u);
    assert(SetEvent(probe.proceed));
    assert(WaitForSingleObject(worker, 5000u) == WAIT_OBJECT_0);
    assert(probe.calls == 1u);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    CloseHandle(worker);
    CloseHandle(probe.proceed);
    CloseHandle(probe.ready);
}
