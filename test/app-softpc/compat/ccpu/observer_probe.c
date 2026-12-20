#include "observer_probe_interface.h"
#include "compat/ccpu/lifecycle_interface.h"

#include <assert.h>
#include <windows.h>

typedef struct observer_probe {
    HANDLE ready;
    HANDLE proceed;
    unsigned int calls;
} observer_probe;

static void observe_isolated(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    unsigned int *calls = (unsigned int *)context;
    assert(depth == 0u && entry->halted == 0 && entry->trap == 0ul);
    ++*calls;
}

static DWORD WINAPI isolated_observer(void *context)
{
    observer_probe *probe = (observer_probe *)context;
    softpc_ccpu_lifecycle_observe(observe_isolated, &probe->calls);
    assert(SetEvent(probe->ready));
    assert(WaitForSingleObject(probe->proceed, 5000u) == WAIT_OBJECT_0);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    softpc_ccpu_lifecycle_observe(NULL, NULL);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    return 0u;
}

void probe_observer_isolation(void)
{
    observer_probe probe = { 0 };
    unsigned int first = 0, replacement = 0;
    HANDLE worker;
    probe.ready = CreateEvent(NULL, TRUE, FALSE, NULL);
    probe.proceed = CreateEvent(NULL, TRUE, FALSE, NULL);
    assert(probe.ready != NULL && probe.proceed != NULL);
    worker = CreateThread(NULL, 0u, isolated_observer, &probe, 0u, NULL);
    assert(worker != NULL);
    assert(WaitForSingleObject(probe.ready, 5000u) == WAIT_OBJECT_0);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    softpc_ccpu_lifecycle_observe(observe_isolated, &first);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    softpc_ccpu_lifecycle_observe(observe_isolated, &replacement);
    softpc_ccpu_lifecycle_checkpoint(0, 0);
    softpc_ccpu_lifecycle_observe(NULL, NULL);
    softpc_ccpu_lifecycle_observe(NULL, NULL);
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
