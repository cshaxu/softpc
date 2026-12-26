#include "lib/types/memory_interface.h"
#include "mirror_types_interface.h"
#include "host_def.h"
#include "host_gen.h"
#include "platform_interface.h"

#include "cpu4.h"
#include "sas.h"
#include "c_tlb.h"

/* This is the sole host allocation backing the original SAS machine memory.
   All guest-visible physical reads and writes below remain routed through the
   recovered SAS/C-VID implementation rather than exposing this buffer. */
UTINY *host_sas_init(sys_addr size)
{
    return lib_allocate_zero((lib_size)size + NOWRAP_PROTECTION, 1u);
}

UTINY *host_sas_term(void)
{
    /* Let SAS release both the RAM and its size-dependent page-type map. */
    return Start_of_M_area;
}

static int app_softpc_compat_physical_range(IU32 address, IU32 length)
{
    return address <= Length_of_M_area && length <= Length_of_M_area - address;
}

int app_softpc_compat_platform_write_physical(IU32 address, const IU8 *bytes, IU32 length)
{
    if (!app_softpc_compat_physical_range(address, length)) return 0;
    /* A physical bus write must take the same original SAS route as reads.
       Direct host-RAM copying bypasses SAS_VIDEO, so it fails to update
       C-VID's EGA planes and its original dirty-marking algorithm. */
    c_sas_PWS(address, (IU8 *)bytes, length);
    return 1;
}

int app_softpc_compat_platform_read_physical(IU32 address, IU8 *bytes, IU32 length)
{
    if (!app_softpc_compat_physical_range(address, length)) return 0;
    /* A physical bus read must honour SAS_VIDEO and other original mapping
       types. Reading host_sas memory directly bypasses C-VID's EGA planes,
       making B8000h appear empty even after a guest has written text. */
    c_sas_PRS(address, bytes, length);
    return 1;
}

/* External translation avoids #PF, CR2 and page-table A/D changes.
 * Preflight the complete span before any physical SAS transfer. */
int app_softpc_compat_platform_debug_memory(LIN_ADDR address, IU8 *data,
    IU8 bytes, IU8 write, PHY_ADDR *physical)
{
    IU32 index;
    SAS_MEM_TYPE type;
    for (index = 0; index < bytes; ++index) {
        physical[index] = address + index;
        if ((c_getCR0() & 0x80000000u) &&
            !xtrn2phy(address + index, write, &physical[index])) return 0;
        if (c_sas_twenty_bit_wrapping_enabled()) physical[index] &= 0xfffffu;
        if (physical[index] >= c_sas_memory_size()) return 0;
        type = c_sas_memory_type(physical[index]);
        if (type != SAS_RAM && type != SAS_VIDEO && !(type == SAS_ROM && !write)) return 0;
    }
    for (index = 0; index < bytes; ++index) {
        if (write) phy_w8(physical[index], data[index]);
        else data[index] = phy_r8(physical[index]);
    }
    return 1;
}

void memfill(unsigned char data, unsigned char *first, unsigned char *last)
{
    if (first != NULL && last >= first)
        lib_memory_set(first, data,
               (lib_size)(last - first) + 1u);
}

void fwd_word_fill(unsigned short data, unsigned char *destination, int count)
{
    int index;
    for (index = 0; destination != NULL && index < count; ++index)
    {
        destination[index * 2] = (unsigned char)data;
        destination[index * 2 + 1] = (unsigned char)(data >> 8u);
    }
}

void memset4(unsigned int data, unsigned int *destination, unsigned int count)
{
    unsigned int index;
    for (index = 0u; destination != NULL && index < count; ++index)
        destination[index] = data;
}
