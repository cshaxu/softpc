#ifndef SOFTPC_SNAPSHOT_H
#define SOFTPC_SNAPSHOT_H

#include "snapshot_interface.h"

/* Executor-owned operation state, not a second machine lifecycle. */
typedef enum softpc_snapshot_phase {
    SOFTPC_SNAPSHOT_IDLE,
    SOFTPC_SNAPSHOT_WAITING,
    SOFTPC_SNAPSHOT_READY,
    SOFTPC_SNAPSHOT_FAILED
} softpc_snapshot_phase;

typedef struct softpc_snapshot {
    softpc_snapshot_phase phase;
    lib_status status;
    lib_u64 started, frequency;
} softpc_snapshot;

lib_status softpc_snapshot_begin(softpc_snapshot *snapshot);
/* True exactly once on reaching READY/FAILED. Never unwinds the CPU. */
lib_bool softpc_snapshot_checkpoint(softpc_snapshot *snapshot,
    unsigned long depth);
/* Finish capture bookkeeping; the runtime resume path restarts the clock. */
lib_status softpc_snapshot_finish(softpc_snapshot *snapshot);
lib_status softpc_snapshot_image_capture(softpc_snapshot_image *image,
    const softpc_ccpu_entry *entry);
/* Apply CPU and devices after machine reset installed the image media. */
lib_status softpc_snapshot_image_restore(softpc_snapshot_image *image);
/* VM-private canonical image container. It composes the independently owned
   core and device streams; paths/files remain outside this boundary. */
lib_status softpc_snapshot_image_write(const softpc_snapshot_image *image,
    softpc_snapshot_bytes_write write, void *context);

#endif
