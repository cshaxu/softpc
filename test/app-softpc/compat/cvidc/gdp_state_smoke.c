#include "lib/types/types_interface.h"
#include "mirror_types.h"
#include "evid_c.h"
#include "compat/cvidc/gdp_rule_access.h"
#include <assert.h>

IHP Gdp;

int main(void)
{
    const lib_u32 masks[][2] = {
        { 0, 0 }, { 0xffffffffu, 0 }, { 0, 0xffffffffu },
        { 0x12345678u, 0x87654321u }
    };
    Gdp = softpc_gdp_create();
    assert(Gdp != NULL);
    IU8 *first = softpc_gdp_slot(Gdp, 0, sizeof(*first));
    assert(first != NULL && *first == 0);
    *first = 0xa5;
    /* Reverse-order sparse and unaligned keys must not alias or move storage. */
    for (unsigned offset = 4095; offset != 0; --offset) {
        IU8 *field = softpc_gdp_slot(Gdp, offset, sizeof(*field));
        assert(field != NULL && *field == 0);
        *field = (IU8)offset;
    }
    for (unsigned offset = 1; offset < 4096; ++offset)
        assert(*(IU8 *)softpc_gdp_slot(Gdp, offset, sizeof(IU8)) == (IU8)offset);
    assert(softpc_gdp_slot(Gdp, 0, sizeof(*first)) == first && *first == 0xa5);
    assert(softpc_gdp_slot(Gdp, 0, sizeof(IU32)) == NULL && *first == 0xa5);
    assert(softpc_gdp_slot(Gdp, 4096, sizeof(IU8)) == NULL);
    assert(softpc_gdp_slot(Gdp, ~0u, sizeof(IU8)) == NULL);
    assert(softpc_gdp_slot(Gdp, 1, 0) == NULL);
    softpc_gdp_destroy_global();
    Gdp = softpc_gdp_create();
    assert(Gdp != NULL);
    struct VGAGLOBALSETTINGS *vga = softpc_gdp_slot(Gdp, 1280, sizeof(*vga));
    assert(vga != NULL);
    lib_u32 i;
    for (i = 0; i < sizeof(masks) / sizeof(masks[0]); ++i) {
        vga->colour_comp = masks[i][0];
        vga->dont_care = masks[i][1];
        /* Historical subfield offsets address the low-order native value. */
        assert(softpc_gdp_rule_slot(Gdp, 1378, sizeof(IU16)) ==
            softpc_gdp_rule_slot(Gdp, 1376, sizeof(IU32)));
        assert(*(IU8 *)softpc_gdp_rule_slot(Gdp, 1379, sizeof(IU8)) ==
            (IU8)masks[i][0]);
        assert(softpc_gdp_rule_slot(Gdp, 1382, sizeof(IU16)) ==
            softpc_gdp_rule_slot(Gdp, 1380, sizeof(IU32)));
        assert(*(IU8 *)softpc_gdp_rule_slot(Gdp, 1383, sizeof(IU8)) ==
            (IU8)masks[i][1]);
    }
    for (i = 0; i < 8; ++i) {
        vga->rotate = i;
        assert(*(IU8 *)softpc_gdp_rule_slot(Gdp, 1407, sizeof(IU8)) == i);
    }
    softpc_gdp_destroy_global();
    assert(Gdp == NULL);
    return 0;
}

