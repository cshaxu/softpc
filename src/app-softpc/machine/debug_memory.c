#include "machine.h"
#include "x86-debug/product/protocol_interface.h"
#include "compat/platform_interface.h"

lib_status app_softpc_machine_debug_memory(void *context, lib_u32 address,
    lib_u8 *data, lib_u8 bytes, lib_bool write)
{
    unsigned long physical[X86_DEBUG_BYTES];
    (void)context;
    if (bytes == 0u || bytes > X86_DEBUG_BYTES ||
        address > LIB_UINT32_MAX - (bytes - 1u))
        return LIB_STATUS_INVALID_ARGUMENT;
    return app_softpc_compat_platform_debug_memory(address, data, bytes, write, physical) ?
        LIB_STATUS_OK : LIB_STATUS_INVALID_ARGUMENT;
}
