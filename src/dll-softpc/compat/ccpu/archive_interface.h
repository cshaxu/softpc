#ifndef DLL_SOFTPC_COMPAT_CCPU_ARCHIVE_H
#define DLL_SOFTPC_COMPAT_CCPU_ARCHIVE_H

#include "../snapshot_stream.h"
#include "snapshot_interface.h"

/* Zero-initialize before use. memory owns the complete SAS payload.
 * page_types and tlb_page_index are views into that allocation. */
typedef struct dll_softpc_compat_ccpu_archive {
    dll_softpc_compat_ccpu_register_state registers;
    dll_softpc_compat_ccpu_execution_state execution;
    softpc_ccpu_tlb_state tlb;
    dll_softpc_compat_ccpu_fpu_state fpu;
    dll_softpc_compat_ccpu_sas_state sas;
    lib_u8 *memory;
    lib_u8 *page_types;
    lib_u8 *tlb_page_index;
} dll_softpc_compat_ccpu_archive;

void dll_softpc_compat_ccpu_archive_dispose(dll_softpc_compat_ccpu_archive *archive);
int dll_softpc_compat_ccpu_archive_capture(dll_softpc_compat_ccpu_archive *archive);
int dll_softpc_compat_ccpu_archive_restore(const dll_softpc_compat_ccpu_archive *archive);
lib_status dll_softpc_compat_ccpu_archive_write_core(const dll_softpc_compat_ccpu_archive *archive,
    dll_softpc_compat_snapshot_bytes_write write, void *context);
lib_status dll_softpc_compat_ccpu_archive_read_core(dll_softpc_compat_ccpu_archive *archive,
    lib_u32 expected_memory_bytes, dll_softpc_compat_snapshot_bytes_read read,
    void *context);

#endif
