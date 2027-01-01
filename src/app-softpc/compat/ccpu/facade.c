#include "lifecycle_interface.h"
#include "mirror_types_interface.h"
#include "host_def.h"
#include "xt.h"

#include "../cvidc/evidgen.h"
#include "cpu4.h"
#include "c_main.h"
#include "c_bsic.h"

extern struct VideoVector C_Video;

/* The original CPU_40 product bootstrap installs the generated C-VID vector
 * before EGA/VGA port initialisation.  The detached one-machine host owns
 * that bootstrap explicitly. */
void app_softpc_compat_ccpu_install_video_vector(void)
{
    Video = C_Video;
}

/* ROM discovery invokes this real-mode address provider.  The stripped
 * CPU40 executor does not export the historical generic helper spelling. */
IU32 c_effective_addr IFN2(IU16, selector, IU32, offset)
{
    return ((IU32)selector << 4) + offset;
}

void read_descriptor IFN2(LIN_ADDR, address, DESCR *, entry)
{
    CPU_DESCR descriptor;

    read_descriptor_linear(address, &descriptor);
    entry->base = descriptor.base;
    entry->limit = descriptor.limit;
    entry->AR = descriptor.AR;
}
