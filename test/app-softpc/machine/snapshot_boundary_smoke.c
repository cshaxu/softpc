#include <assert.h>
#include "machine/snapshot.h"
#include "../compat/platform_probe_interface.h"

int main(void)
{
    app_softpc_machine_snapshot snapshot = {0};
    app_softpc_compat_test_snapshot_time(0, 1000, 0, 0);
    app_softpc_compat_test_snapshot_timer(1);
    unsigned stops = app_softpc_compat_test_snapshot_stops(), starts = app_softpc_compat_test_snapshot_starts();
    assert(app_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_OK);
    assert(app_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_INVALID_STATE);
    app_softpc_compat_test_snapshot_time(999, 1000, 0, 0);
    assert(!app_softpc_machine_snapshot_checkpoint(&snapshot, 2u));
    assert(app_softpc_compat_test_snapshot_stops() == stops && snapshot.phase == APP_SOFTPC_MACHINE_SNAPSHOT_WAITING);
    assert(app_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    assert(snapshot.phase == APP_SOFTPC_MACHINE_SNAPSHOT_READY && snapshot.status == LIB_STATUS_OK);
    assert(app_softpc_compat_test_snapshot_stops() == stops + 1u);
    app_softpc_compat_test_snapshot_time(10000, 1000, 0, 0);
    assert(!app_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    app_softpc_machine_snapshot_finish(&snapshot);
    assert(snapshot.phase == APP_SOFTPC_MACHINE_SNAPSHOT_IDLE && app_softpc_compat_test_snapshot_starts() == starts);
    app_softpc_compat_test_snapshot_timer(1);
    unsigned depth, fault;
    for (depth = 1u; depth <= 2u; ++depth) {
        app_softpc_compat_test_snapshot_time(0, 1000, 0, 0);
        assert(app_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_OK);
        app_softpc_compat_test_snapshot_time(1000, 1000, 0, 0);
        assert(app_softpc_machine_snapshot_checkpoint(&snapshot, depth));
        assert(snapshot.status == LIB_STATUS_LIMIT_EXCEEDED && snapshot.phase == APP_SOFTPC_MACHINE_SNAPSHOT_FAILED);
        assert(!app_softpc_machine_snapshot_checkpoint(&snapshot, depth));
        app_softpc_machine_snapshot_finish(&snapshot);
    }
    app_softpc_compat_test_snapshot_time(0, 1000, 1, 0);
    assert(app_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_IO_ERROR);
    assert(snapshot.phase == APP_SOFTPC_MACHINE_SNAPSHOT_IDLE);
    for (fault = 0; fault < 3u; ++fault) {
        app_softpc_compat_test_snapshot_time(0, 1000, 0, 0);
        assert(app_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_OK);
        app_softpc_compat_test_snapshot_time(1, fault == 1 ? 1001 : 1000, fault == 0, fault == 2);
        assert(app_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
        assert(snapshot.phase == APP_SOFTPC_MACHINE_SNAPSHOT_FAILED && snapshot.status == LIB_STATUS_IO_ERROR);
        app_softpc_machine_snapshot_finish(&snapshot);
        assert(snapshot.phase == APP_SOFTPC_MACHINE_SNAPSHOT_IDLE && snapshot.status == LIB_STATUS_OK);
    }
    assert(app_softpc_compat_test_snapshot_stops() == stops + 1u);
    app_softpc_compat_test_snapshot_time(2, 1000, 0, 0);
    assert(app_softpc_machine_snapshot_begin(&snapshot) == LIB_STATUS_OK);
    assert(app_softpc_machine_snapshot_checkpoint(&snapshot, 1u));
    assert(snapshot.phase == APP_SOFTPC_MACHINE_SNAPSHOT_READY && snapshot.status == LIB_STATUS_OK);
    app_softpc_machine_snapshot_finish(&snapshot);
    assert(app_softpc_compat_test_snapshot_stops() == stops + 2u && app_softpc_compat_test_snapshot_starts() == starts + 1u);
    app_softpc_compat_test_snapshot_timer(0);
    return 0;
}
