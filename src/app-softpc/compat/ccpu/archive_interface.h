#ifndef APP_SOFTPC_COMPAT_CCPU_ARCHIVE_H
#define APP_SOFTPC_COMPAT_CCPU_ARCHIVE_H

#include "../snapshot_stream.h"
#include "snapshot_interface.h"

/* Zero-initialize before use. memory owns the complete SAS payload.
 * page_types and tlb_page_index are views into that allocation. */
typedef struct app_softpc_compat_ccpu_archive {
    app_softpc_compat_ccpu_register_state registers;
    app_softpc_compat_ccpu_execution_state execution;
    softpc_ccpu_tlb_state tlb;
    app_softpc_compat_ccpu_fpu_state fpu;
    app_softpc_compat_ccpu_sas_state sas;
    lib_u8 *memory;
    lib_u8 *page_types;
    lib_u8 *tlb_page_index;
} app_softpc_compat_ccpu_archive;

void app_softpc_compat_ccpu_archive_dispose(app_softpc_compat_ccpu_archive *archive);
int app_softpc_compat_ccpu_archive_capture(app_softpc_compat_ccpu_archive *archive);
int app_softpc_compat_ccpu_archive_restore(const app_softpc_compat_ccpu_archive *archive);
lib_status app_softpc_compat_ccpu_archive_write_core(const app_softpc_compat_ccpu_archive *archive,
    app_softpc_compat_snapshot_bytes_write write, void *context);
lib_status app_softpc_compat_ccpu_archive_read_core(app_softpc_compat_ccpu_archive *archive,
    lib_u32 expected_memory_bytes, app_softpc_compat_snapshot_bytes_read read,
    void *context);

#endif
