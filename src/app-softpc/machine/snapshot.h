#ifndef APP_SOFTPC_MACHINE_SNAPSHOT_H
#define APP_SOFTPC_MACHINE_SNAPSHOT_H

#include "snapshot_interface.h"

/* Executor-owned operation state, not a second machine lifecycle. */
typedef enum app_softpc_machine_snapshot_phase {
    APP_SOFTPC_MACHINE_SNAPSHOT_IDLE,
    APP_SOFTPC_MACHINE_SNAPSHOT_WAITING,
    APP_SOFTPC_MACHINE_SNAPSHOT_READY,
    APP_SOFTPC_MACHINE_SNAPSHOT_FAILED
} app_softpc_machine_snapshot_phase;

typedef struct app_softpc_machine_snapshot {
    app_softpc_machine_snapshot_phase phase;
    lib_status status;
    lib_u64 started, frequency;
} app_softpc_machine_snapshot;

lib_status app_softpc_machine_snapshot_begin(app_softpc_machine_snapshot *snapshot);
/* True exactly once on reaching READY/FAILED. Never unwinds the CPU. */
lib_bool app_softpc_machine_snapshot_checkpoint(app_softpc_machine_snapshot *snapshot,
    unsigned long depth);
/* Finish capture bookkeeping; the runtime resume path restarts the clock. */
void app_softpc_machine_snapshot_finish(app_softpc_machine_snapshot *snapshot);
lib_status app_softpc_machine_snapshot_image_capture(app_softpc_machine_snapshot_image *image,
    const softpc_ccpu_entry *entry);
/* Apply CPU and devices after machine reset installed the image media. */
lib_status app_softpc_machine_snapshot_image_restore(app_softpc_machine_snapshot_image *image);
/* VM-private canonical image container. It composes the independently owned
   core and device streams; paths/files remain outside this boundary. */
lib_status app_softpc_machine_snapshot_image_write(const app_softpc_machine_snapshot_image *image,
    app_softpc_compat_snapshot_bytes_write write, void *context);

#endif
