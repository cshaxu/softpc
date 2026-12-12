#include "../fixture_time.h"
#include "lib/types/types_interface.h"
#include "machine/machine.h"
#include "compat/ccpu/lifecycle.h"
#include "compat/ccpu/abi.h"
#include "../fixture_cleanup.h"

#include <assert.h>
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>

static volatile LONG softpc_lifecycle_result;
static HANDLE entered;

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

static void check_observer_isolation(void)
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

static void observe_entry(void *context, unsigned long depth, const softpc_ccpu_entry *entry)
{
    (void)context; (void)entry;
    assert(depth == 1u && ccpu386SimulateDepth() == 1);
    assert(SetEvent(entered));
}

static DWORD WINAPI softpc_lifecycle_run(void *opaque)
{
    softpc_machine *machine = (softpc_machine *)opaque;
    assert(ccpu386SimulateDepth() == 0);
    softpc_machine_executor_thread_enter(machine);
    softpc_ccpu_lifecycle_observe(observe_entry, NULL);
    softpc_machine_result result = softpc_machine_run(machine);
    assert(ccpu386SimulateDepth() == 0);
    softpc_ccpu_lifecycle_observe(NULL, NULL);
    softpc_machine_set_heartbeat(machine, 0);
    softpc_machine_executor_thread_leave(machine);
    InterlockedExchange(&softpc_lifecycle_result, (LONG)result);
    return 0u;
}

int main(void)
{
    const char *path = "softpc-lifecycle-smoke.img";
    unsigned char sector[512] = { 0 };
    FILE *file;
    HANDLE worker;
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;

    check_observer_isolation();

    /* This probe covers executor exit, not direct-media persistence. Keep its
       fixture host-owned so its deletion has no CRT handle-timing dependency. */
    options.floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    options.hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY;

    /* jmp $: execution must leave only through the outer lifecycle request. */
    sector[0] = 0xebu;
    sector[1] = 0xfeu;
    sector[510] = 0x55u;
    sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);

    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    InterlockedExchange(&softpc_lifecycle_result, SOFTPC_MACHINE_IO_ERROR);
    softpc_machine_set_heartbeat(machine, 1);
    entered = CreateEvent(NULL, TRUE, FALSE, NULL);
    assert(entered != NULL);
    worker = CreateThread(NULL, 0u, softpc_lifecycle_run, machine, 0u, NULL);
    assert(worker != NULL);
    assert(WaitForSingleObject(entered, 5000u) == WAIT_OBJECT_0);
    softpc_machine_request_stop(machine);
    assert(WaitForSingleObject(worker, 5000u) == WAIT_OBJECT_0);
    assert(InterlockedCompareExchange(&softpc_lifecycle_result, 0, 0) ==
        SOFTPC_MACHINE_OK);
    CloseHandle(worker);
    CloseHandle(entered);
    softpc_machine_destroy(machine);
    assert(softpc_test_remove_image(path));
    return 0;
}
#else
int main(void)
{
    return 0;
}
#endif
