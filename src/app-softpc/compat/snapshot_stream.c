#include "lib/types/scalar_interface.h"
#include "snapshot_stream.h"

lib_status app_softpc_compat_snapshot_stream_write_bytes(app_softpc_compat_snapshot_bytes_write write,
    void *context, const lib_u8 *bytes, lib_size byte_count)
{
    return write == NULL || (byte_count != 0u && bytes == NULL) ?
        LIB_STATUS_INVALID_ARGUMENT : write(context, bytes, byte_count);
}

lib_status app_softpc_compat_snapshot_stream_read_bytes(app_softpc_compat_snapshot_bytes_read read,
    void *context, lib_u8 *bytes, lib_size byte_count)
{
    return read == NULL || (byte_count != 0u && bytes == NULL) ?
        LIB_STATUS_INVALID_ARGUMENT : read(context, bytes, byte_count);
}

lib_status app_softpc_compat_snapshot_stream_write_u16(app_softpc_compat_snapshot_bytes_write write,
    void *context, lib_u16 value)
{
    return app_softpc_compat_snapshot_stream_write_bytes(write, context,
        (const lib_u8 *)&value, sizeof(value));
}

lib_status app_softpc_compat_snapshot_stream_write_u32(app_softpc_compat_snapshot_bytes_write write,
    void *context, lib_u32 value)
{
    return app_softpc_compat_snapshot_stream_write_bytes(write, context,
        (const lib_u8 *)&value, sizeof(value));
}

lib_status app_softpc_compat_snapshot_stream_write_u64(app_softpc_compat_snapshot_bytes_write write,
    void *context, lib_u64 value)
{
    return app_softpc_compat_snapshot_stream_write_bytes(write, context,
        (const lib_u8 *)&value, sizeof(value));
}

lib_status app_softpc_compat_snapshot_stream_read_u16(app_softpc_compat_snapshot_bytes_read read,
    void *context, lib_u16 *out_value)
{
    return app_softpc_compat_snapshot_stream_read_bytes(read, context,
        (lib_u8 *)out_value, sizeof(*out_value));
}

lib_status app_softpc_compat_snapshot_stream_read_u32(app_softpc_compat_snapshot_bytes_read read,
    void *context, lib_u32 *out_value)
{
    return app_softpc_compat_snapshot_stream_read_bytes(read, context,
        (lib_u8 *)out_value, sizeof(*out_value));
}

lib_status app_softpc_compat_snapshot_stream_read_u64(app_softpc_compat_snapshot_bytes_read read,
    void *context, lib_u64 *out_value)
{
    return app_softpc_compat_snapshot_stream_read_bytes(read, context,
        (lib_u8 *)out_value, sizeof(*out_value));
}
