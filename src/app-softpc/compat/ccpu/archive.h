#ifndef SOFTPC_CCPU_ARCHIVE_H
#define SOFTPC_CCPU_ARCHIVE_H

#include "../snapshot_stream.h"
#include "snapshot.h"

typedef struct softpc_device_archive softpc_device_archive;

/* Callers supply a non-null archive, initially zeroed. Only capture or
 * complete image decoding sets valid, with all three buffers installed.
 * Backing pointers never cross the snapshot or machine boundary. */
typedef struct softpc_ccpu_archive {
    softpc_ccpu_register_state registers;
    softpc_ccpu_execution_state execution;
    softpc_ccpu_tlb_state tlb;
    softpc_ccpu_fpu_state fpu;
    softpc_ccpu_sas_state sas;
    lib_u8 *memory;
    lib_u8 *page_types;
    lib_u8 *tlb_page_index;
    softpc_device_archive *devices;
    int valid;
} softpc_ccpu_archive;

void softpc_ccpu_archive_dispose(softpc_ccpu_archive *archive);
int softpc_ccpu_archive_capture(softpc_ccpu_archive *archive);
int softpc_ccpu_archive_restore(const softpc_ccpu_archive *archive);
lib_status softpc_ccpu_archive_write_core(const softpc_ccpu_archive *archive,
    softpc_snapshot_bytes_write write, void *context);
lib_status softpc_ccpu_archive_read_core(softpc_ccpu_archive *archive,
    lib_u32 expected_memory_bytes, softpc_snapshot_bytes_read read,
    void *context);

#endif
