#include "snapshot.h"
#include "compat/platform_interface.h"
#include "lib/base/clock_interface.h"

lib_status app_softpc_machine_snapshot_begin(app_softpc_machine_snapshot *snapshot)
{
    lib_status status;
    lib_u64 now, frequency;
    if (snapshot->phase != APP_SOFTPC_MACHINE_SNAPSHOT_IDLE) return LIB_STATUS_INVALID_STATE;
    status = lib_base_clock_monotonic_counter(&now, &frequency);
    if (status != LIB_STATUS_OK) return status;
    snapshot->started = now;
    snapshot->frequency = frequency;
    snapshot->phase = APP_SOFTPC_MACHINE_SNAPSHOT_WAITING;
    return LIB_STATUS_OK;
}

lib_bool app_softpc_machine_snapshot_checkpoint(app_softpc_machine_snapshot *snapshot,
    unsigned long depth)
{
    lib_u64 now, frequency;
    if (snapshot->phase != APP_SOFTPC_MACHINE_SNAPSHOT_WAITING) return LIB_FALSE;
    snapshot->status = lib_base_clock_monotonic_counter(&now, &frequency);
    if (snapshot->status == LIB_STATUS_OK) {
        if (frequency != snapshot->frequency)
            snapshot->status = LIB_STATUS_IO_ERROR;
        else if (now - snapshot->started >= frequency)
            snapshot->status = LIB_STATUS_LIMIT_EXCEEDED;
        else if (depth != 1u)
            return LIB_FALSE;
        else if (!app_softpc_compat_platform_set_clock_running(0))
            snapshot->status = LIB_STATUS_IO_ERROR;
    }
    snapshot->phase = snapshot->status == LIB_STATUS_OK ?
        APP_SOFTPC_MACHINE_SNAPSHOT_READY : APP_SOFTPC_MACHINE_SNAPSHOT_FAILED;
    return LIB_TRUE;
}

void app_softpc_machine_snapshot_finish(app_softpc_machine_snapshot *snapshot)
{
    *snapshot = (app_softpc_machine_snapshot){0};
}
