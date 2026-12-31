#include "lib/types/test_interface.h"
#include "insignia.h"
#include "host_def.h"
#include "ica.h"
#include "nt_sb.h"

static IU8 status(void)
{
    IU8 value = 0xff;
    FMStatusRead(&value);
    return value;
}

int main(void)
{
    /* Independent transition table for no flag, timer 1, timer 2, both.
     * Both reset low-bit states (06 and 00) and every index/data are tested. */
    static const IU8 flags[4] = {0x00, 0xc0, 0xa0, 0xe0};
    lib_u32 cleared, before, index, data;
    softpc_device_sb_state saved;
    ResetMidiParser();
    SWPIC_init_funcptrs();
    ica0_init();
    ResetDSP();
    for (cleared = 0; cleared != 2; ++cleared) {
        for (before = 0; before != 4; ++before) {
            for (index = 0; index != 256; ++index) {
                for (data = 0; data != 256; ++data) {
                    IU8 expected = (IU8)(flags[before] | (cleared ? 0 : 6));
                    ResetFM();
                    FMRegisterSelect(4);
                    FMDataWrite((IU8)(before | (cleared ? 0x80 : 0)));
                    lib_test_assert(status() == expected);
                    FMRegisterSelect((IU8)index);
                    lib_test_assert(status() == expected);
                    FMDataWrite((IU8)data);
                    if (index == 4) {
                        if (data >= 128) expected = 0;
                        expected = (IU8)(expected | flags[data % 4]);
                    }
                    lib_test_assert(status() == expected);
                    lib_test_assert(status() == expected); /* Reads do not clear. */
                    /* Only register 4 changes the archived FM state across data bytes. */
                    if (index != 4 && data != 0) continue;
                    lib_test_assert(softpc_device_snapshot_capture_sb(&saved));
                    lib_test_assert(saved.fm.selected == index && saved.fm.status == expected);
                    ResetFM();
                    lib_test_assert(softpc_device_snapshot_restore_sb(&saved));
                    lib_test_assert(status() == expected);
                    /* The restored index, not only status, controls the next write. */
                    FMDataWrite(0x80);
                    lib_test_assert(status() == (index == 4 ? 0 : expected));
                }
            }
        }
    }
    FMRegisterSelect(4);
    FMDataWrite(3);
    ResetFM();
    lib_test_assert(status() == 6);
    FMDataWrite(3); /* Reset also clears the selected register. */
    lib_test_assert(status() == 6);
    return 0;
}
