#include <assert.h>

#define lib_base_clock_monotonic_counter dll_softpc_machine_test_snapshot_test_counter
#define dll_softpc_compat_platform_set_clock_running dll_softpc_machine_test_snapshot_test_timer
#include "machine/snapshot.c"

static lib_u64 dll_softpc_machine_test_now, dll_softpc_machine_test_frequency = 1000u;
static lib_status dll_softpc_machine_test_clock_status;
static int dll_softpc_machine_test_timer_ok = 1, dll_softpc_machine_test_stops, dll_softpc_machine_test_starts;

lib_status dll_softpc_machine_test_snapshot_test_counter(lib_u64 *units, lib_u64 *units_per_second)
{
    *units = dll_softpc_machine_test_now;
    *units_per_second = dll_softpc_machine_test_frequency;
    return dll_softpc_machine_test_clock_status;
}

int dll_softpc_machine_test_snapshot_test_timer(int running)
{
    if (running) ++dll_softpc_machine_test_starts; else ++dll_softpc_machine_test_stops;
    return dll_softpc_machine_test_timer_ok;
}

int main(void)
{
    dll_softpc_machine_snapshot snapshot = {0};
    assert(dll_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_OK);
    assert(dll_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_INVALID_STATE);
    dll_softpc_machine_test_now = 999u;
    assert(!dll_softpc_machine_snapshot_checkpoint(&snapshot, 2u));
    assert(dll_softpc_machine_test_stops == 0 && snapshot.phase == DLL_SOFTPC_MACHINE_SNAPSHOT_WAITING);
    assert(dll_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    assert(snapshot.phase == DLL_SOFTPC_MACHINE_SNAPSHOT_READY && snapshot.status == LIB_STATUS_OK);
    assert(dll_softpc_machine_test_stops == 1);
    dll_softpc_machine_test_now = 10000u; /* Capture I/O time is not the boundary-seeking deadline. */
    assert(!dll_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    dll_softpc_machine_test_timer_ok = 0;
    /* Finishing never attempts a restart, even when the native start would fail. */
    dll_softpc_machine_snapshot_finish(&snapshot);
    assert(snapshot.phase == DLL_SOFTPC_MACHINE_SNAPSHOT_IDLE && dll_softpc_machine_test_starts == 0);
    dll_softpc_machine_test_timer_ok = 1;

    assert(dll_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_OK);
    dll_softpc_machine_test_now += 1000u; /* At the deadline even an outer entry is too late. */
    assert(dll_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    assert(snapshot.status == LIB_STATUS_LIMIT_EXCEEDED && dll_softpc_machine_test_stops == 1);
    assert(snapshot.phase == DLL_SOFTPC_MACHINE_SNAPSHOT_FAILED);
    assert(!dll_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    dll_softpc_machine_snapshot_finish(&snapshot);
    assert(dll_softpc_machine_test_starts == 0);

    assert(dll_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_OK);
    dll_softpc_machine_test_now += 1000u;
    assert(dll_softpc_machine_snapshot_checkpoint(&snapshot, 2u));
    assert(snapshot.status == LIB_STATUS_LIMIT_EXCEEDED && dll_softpc_machine_test_stops == 1);
    dll_softpc_machine_snapshot_finish(&snapshot);

    dll_softpc_machine_test_clock_status = LIB_STATUS_IO_ERROR;
    assert(dll_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_IO_ERROR);
    assert(snapshot.phase == DLL_SOFTPC_MACHINE_SNAPSHOT_IDLE);
    dll_softpc_machine_test_clock_status = LIB_STATUS_OK;
    assert(dll_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_OK);
    dll_softpc_machine_test_clock_status = LIB_STATUS_IO_ERROR;
    assert(dll_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    assert(snapshot.phase == DLL_SOFTPC_MACHINE_SNAPSHOT_FAILED && dll_softpc_machine_test_stops == 1);
    dll_softpc_machine_snapshot_finish(&snapshot);
    dll_softpc_machine_test_clock_status = LIB_STATUS_OK;
    assert(dll_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_OK);
    ++dll_softpc_machine_test_frequency;
    assert(dll_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    assert(snapshot.status == LIB_STATUS_IO_ERROR);
    dll_softpc_machine_snapshot_finish(&snapshot);

    assert(dll_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_OK);
    dll_softpc_machine_test_timer_ok = 0;
    assert(dll_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    assert(snapshot.phase == DLL_SOFTPC_MACHINE_SNAPSHOT_FAILED && snapshot.status == LIB_STATUS_IO_ERROR);
    assert(dll_softpc_machine_test_stops == 2);
    dll_softpc_machine_snapshot_finish(&snapshot);
    assert(snapshot.phase == DLL_SOFTPC_MACHINE_SNAPSHOT_IDLE && snapshot.status == LIB_STATUS_OK && dll_softpc_machine_test_starts == 0);

    dll_softpc_machine_test_timer_ok = 1;
    assert(dll_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_OK);
    assert(dll_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    assert(snapshot.phase == DLL_SOFTPC_MACHINE_SNAPSHOT_READY && snapshot.status == LIB_STATUS_OK);
    dll_softpc_machine_snapshot_finish(&snapshot);
    assert(snapshot.phase == DLL_SOFTPC_MACHINE_SNAPSHOT_IDLE && dll_softpc_machine_test_stops == 3 && dll_softpc_machine_test_starts == 0);
    return 0;
}
