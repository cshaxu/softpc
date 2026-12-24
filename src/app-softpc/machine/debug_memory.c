#include "machine.h"
#include "x86-debug/product/protocol_interface.h"
#include "insignia.h"
#include "host_def.h"
#include "cpu4.h"
#include "sas.h"

/* Debugger access is external translation, not CPU instruction execution:
 * no #PF, no CR2 update and no page-table accessed/dirty mutation. Preflight
 * each span before any bus access.
 * Physical SAS access then preserves A20, ROM and C-VID behavior without
 * translating the address a second time through c_sas_loads/stores. */
extern IBOOL xtrn2phy(LIN_ADDR linear, IUM8 access, PHY_ADDR *physical);
lib_status app_softpc_machine_debug_memory(void *context, lib_u32 address,
    lib_u8 *data, lib_u8 bytes, lib_bool write)
{
    PHY_ADDR physical[X86_DEBUG_BYTES];
    IU32 index;
    SAS_MEM_TYPE type;
    (void)context;
    if (bytes == 0u || bytes > sizeof(physical) / sizeof(physical[0]) ||
        address > UINT32_MAX - (bytes - 1u))
        return LIB_STATUS_INVALID_ARGUMENT;
    for (index = 0; index < bytes; ++index) {
        physical[index] = address + index;
        if ((c_getCR0() & 0x80000000u) &&
            !xtrn2phy(address + index, write, &physical[index])) return LIB_STATUS_INVALID_ARGUMENT;
        if (c_sas_twenty_bit_wrapping_enabled()) physical[index] &= 0xfffffu;
        if (physical[index] >= c_sas_memory_size()) return LIB_STATUS_INVALID_ARGUMENT;
        type = c_sas_memory_type(physical[index]);
        if (type != SAS_RAM && type != SAS_VIDEO && !(type == SAS_ROM && !write))
            return LIB_STATUS_INVALID_ARGUMENT;
    }
    for (index = 0; index < bytes; ++index) {
        if (write) phy_w8(physical[index], data[index]);
        else data[index] = phy_r8(physical[index]);
    }
    return LIB_STATUS_OK;
}
