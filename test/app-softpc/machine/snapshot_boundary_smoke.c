#include <assert.h>

#define lib_base_clock_monotonic_counter app_softpc_machine_test_snapshot_test_counter
#define app_softpc_compat_platform_set_clock_running app_softpc_machine_test_snapshot_test_timer
#include "machine/snapshot.c"

static lib_u64 app_softpc_machine_test_now, app_softpc_machine_test_frequency = 1000u;
static lib_status app_softpc_machine_test_clock_status;
static int app_softpc_machine_test_timer_ok = 1, app_softpc_machine_test_stops, app_softpc_machine_test_starts;

lib_status app_softpc_machine_test_snapshot_test_counter(lib_u64 *units, lib_u64 *units_per_second)
{
    *units = app_softpc_machine_test_now;
    *units_per_second = app_softpc_machine_test_frequency;
    return app_softpc_machine_test_clock_status;
}

int app_softpc_machine_test_snapshot_test_timer(int running)
{
    if (running) ++app_softpc_machine_test_starts; else ++app_softpc_machine_test_stops;
    return app_softpc_machine_test_timer_ok;
}

int main(void)
{
    app_softpc_machine_snapshot snapshot = {0};
    assert(app_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_OK);
    assert(app_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_INVALID_STATE);
    app_softpc_machine_test_now = 999u;
    assert(!app_softpc_machine_snapshot_checkpoint(&snapshot, 2u));
    assert(app_softpc_machine_test_stops == 0 && snapshot.phase == APP_SOFTPC_MACHINE_SNAPSHOT_WAITING);
    assert(app_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    assert(snapshot.phase == APP_SOFTPC_MACHINE_SNAPSHOT_READY && snapshot.status == LIB_STATUS_OK);
    assert(app_softpc_machine_test_stops == 1);
    app_softpc_machine_test_now = 10000u; /* Capture I/O time is not the boundary-seeking deadline. */
    assert(!app_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    app_softpc_machine_test_timer_ok = 0;
    /* Finishing never attempts a restart, even when the native start would fail. */
    app_softpc_machine_snapshot_finish(&snapshot);
    assert(snapshot.phase == APP_SOFTPC_MACHINE_SNAPSHOT_IDLE && app_softpc_machine_test_starts == 0);
    app_softpc_machine_test_timer_ok = 1;

    assert(app_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_OK);
    app_softpc_machine_test_now += 1000u; /* At the deadline even an outer entry is too late. */
    assert(app_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    assert(snapshot.status == LIB_STATUS_LIMIT_EXCEEDED && app_softpc_machine_test_stops == 1);
    assert(snapshot.phase == APP_SOFTPC_MACHINE_SNAPSHOT_FAILED);
    assert(!app_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    app_softpc_machine_snapshot_finish(&snapshot);
    assert(app_softpc_machine_test_starts == 0);

    assert(app_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_OK);
    app_softpc_machine_test_now += 1000u;
    assert(app_softpc_machine_snapshot_checkpoint(&snapshot, 2u));
    assert(snapshot.status == LIB_STATUS_LIMIT_EXCEEDED && app_softpc_machine_test_stops == 1);
    app_softpc_machine_snapshot_finish(&snapshot);

    app_softpc_machine_test_clock_status = LIB_STATUS_IO_ERROR;
    assert(app_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_IO_ERROR);
    assert(snapshot.phase == APP_SOFTPC_MACHINE_SNAPSHOT_IDLE);
    app_softpc_machine_test_clock_status = LIB_STATUS_OK;
    assert(app_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_OK);
    app_softpc_machine_test_clock_status = LIB_STATUS_IO_ERROR;
    assert(app_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    assert(snapshot.phase == APP_SOFTPC_MACHINE_SNAPSHOT_FAILED && app_softpc_machine_test_stops == 1);
    app_softpc_machine_snapshot_finish(&snapshot);
    app_softpc_machine_test_clock_status = LIB_STATUS_OK;
    assert(app_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_OK);
    ++app_softpc_machine_test_frequency;
    assert(app_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    assert(snapshot.status == LIB_STATUS_IO_ERROR);
    app_softpc_machine_snapshot_finish(&snapshot);

    assert(app_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_OK);
    app_softpc_machine_test_timer_ok = 0;
    assert(app_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    assert(snapshot.phase == APP_SOFTPC_MACHINE_SNAPSHOT_FAILED && snapshot.status == LIB_STATUS_IO_ERROR);
    assert(app_softpc_machine_test_stops == 2);
    app_softpc_machine_snapshot_finish(&snapshot);
    assert(snapshot.phase == APP_SOFTPC_MACHINE_SNAPSHOT_IDLE && snapshot.status == LIB_STATUS_OK && app_softpc_machine_test_starts == 0);

    app_softpc_machine_test_timer_ok = 1;
    assert(app_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_OK);
    assert(app_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    assert(snapshot.phase == APP_SOFTPC_MACHINE_SNAPSHOT_READY && snapshot.status == LIB_STATUS_OK);
    app_softpc_machine_snapshot_finish(&snapshot);
    assert(snapshot.phase == APP_SOFTPC_MACHINE_SNAPSHOT_IDLE && app_softpc_machine_test_stops == 3 && app_softpc_machine_test_starts == 0);
    return 0;
}
