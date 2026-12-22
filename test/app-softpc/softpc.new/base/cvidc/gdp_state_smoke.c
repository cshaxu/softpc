#include "lib/types/memory_interface.h"
#include "mirror_types_interface.h"
#include "evid_c.h"
#include "gdpvar.h"
#include <assert.h>

_Static_assert(sizeof(IUH) == 4 && sizeof(IHPE) == sizeof(IUH), "XP rule word");
_Static_assert(lib_offsetof(struct VGAGLOBALSETTINGS, mark_byte) == 76, "marker vector");
_Static_assert(lib_offsetof(struct VGAGLOBALSETTINGS, colour_comp) == 96, "compare");
_Static_assert(lib_offsetof(struct VGAGLOBALSETTINGS, dont_care) == 100, "mask");
_Static_assert(lib_offsetof(struct VGAGLOBALSETTINGS, rotate) == 124, "rotation");

int main(void)
{
    IHP Gdp = lib_allocate_zero(1, 4096);
    IU8 *bytes = Gdp;

    assert(Gdp != NULL);
    assert((IU8 *)&GLOBAL_SubrRingPtr == bytes + 8);
    assert((IU8 *)&GLOBAL_SubrRingLowIncl == bytes + 12);
    assert((IU8 *)&GLOBAL_SubrRingHighIncl == bytes + 16);
    GLOBAL_VGAGlobals.colour_comp = 0x12345678u;
    GLOBAL_VGAGlobals.dont_care = 0x87654321u;
    GLOBAL_VGAGlobals.rotate = 7;
    assert(bytes[1376] == 0x78 && bytes[1377] == 0x56);
    assert(bytes[1380] == 0x21 && bytes[1381] == 0x43);
    assert(bytes[1404] == 7);
    lib_release(Gdp);
    return 0;
}
