#ifndef DLL_SOFTPC_MACHINE_SNAPSHOT_H
#define DLL_SOFTPC_MACHINE_SNAPSHOT_H

#include "snapshot_interface.h"

/* Executor-owned operation state, not a second machine lifecycle. */
typedef enum dll_softpc_machine_snapshot_phase {
    DLL_SOFTPC_MACHINE_SNAPSHOT_IDLE,
    DLL_SOFTPC_MACHINE_SNAPSHOT_WAITING,
    DLL_SOFTPC_MACHINE_SNAPSHOT_READY,
    DLL_SOFTPC_MACHINE_SNAPSHOT_FAILED
} dll_softpc_machine_snapshot_phase;

typedef struct dll_softpc_machine_snapshot {
    dll_softpc_machine_snapshot_phase phase;
    lib_status status;
    lib_u64 started, frequency;
} dll_softpc_machine_snapshot;

lib_status dll_softpc_machine_snapshot_begin(dll_softpc_machine_snapshot *snapshot);
/* True exactly once on reaching READY/FAILED. Never unwinds the CPU. */
lib_bool dll_softpc_machine_snapshot_checkpoint(dll_softpc_machine_snapshot *snapshot,
    unsigned long depth);
/* Finish capture bookkeeping; the runtime resume path restarts the clock. */
void dll_softpc_machine_snapshot_finish(dll_softpc_machine_snapshot *snapshot);
lib_status dll_softpc_machine_snapshot_image_capture(dll_softpc_machine_snapshot_image *image,
    const softpc_ccpu_entry *entry);
/* Apply CPU and devices after machine reset installed the image media. */
lib_status dll_softpc_machine_snapshot_image_restore(dll_softpc_machine_snapshot_image *image);
/* VM-private canonical image container. It composes the independently owned
   core and device streams; paths/files remain outside this boundary. */
lib_status dll_softpc_machine_snapshot_image_write(const dll_softpc_machine_snapshot_image *image,
    dll_softpc_compat_snapshot_bytes_write write, void *context);

#endif
