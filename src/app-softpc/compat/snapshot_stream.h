#ifndef SOFTPC_SNAPSHOT_STREAM_H
#define SOFTPC_SNAPSHOT_STREAM_H

#include "lib/types/scalar_interface.h"

/* The x86 product and the snapshot format both store fixed-width integers
 * in little-endian order. Transfer fields or arrays, never struct padding. */
#if __BYTE_ORDER__ != __ORDER_LITTLE_ENDIAN__
#error SoftPC snapshots require a little-endian host
#endif

typedef lib_status (*softpc_snapshot_bytes_write)(void *context,
    const lib_u8 *bytes, lib_size byte_count);
typedef lib_status (*softpc_snapshot_bytes_read)(void *context,
    lib_u8 *bytes, lib_size byte_count);

lib_status softpc_snapshot_stream_write_bytes(softpc_snapshot_bytes_write write,
    void *context, const lib_u8 *bytes, lib_size byte_count);
lib_status softpc_snapshot_stream_read_bytes(softpc_snapshot_bytes_read read,
    void *context, lib_u8 *bytes, lib_size byte_count);
lib_status softpc_snapshot_stream_write_u16(softpc_snapshot_bytes_write write,
    void *context, lib_u16 value);
lib_status softpc_snapshot_stream_write_u32(softpc_snapshot_bytes_write write,
    void *context, lib_u32 value);
lib_status softpc_snapshot_stream_write_u64(softpc_snapshot_bytes_write write,
    void *context, lib_u64 value);
lib_status softpc_snapshot_stream_read_u16(softpc_snapshot_bytes_read read,
    void *context, lib_u16 *out_value);
lib_status softpc_snapshot_stream_read_u32(softpc_snapshot_bytes_read read,
    void *context, lib_u32 *out_value);
lib_status softpc_snapshot_stream_read_u64(softpc_snapshot_bytes_read read,
    void *context, lib_u64 *out_value);
lib_status softpc_snapshot_stream_write_u32_array(
    softpc_snapshot_bytes_write write, void *context, const lib_u32 *values,
    lib_size count);
lib_status softpc_snapshot_stream_read_u32_array(
    softpc_snapshot_bytes_read read, void *context, lib_u32 *values,
    lib_size count);

#endif
