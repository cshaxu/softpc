#include "../../../fixture_execution.h"
#include "compat/ccpu/abi.h"
#include "insignia.h"
#include "host_def.h"
#include "sas.h"
#undef const
#include "../../../fixture_cleanup.h"
#include <stdio.h>

extern IU8 *c_GetPhyAdd(IU32 address);

/* Execute both widths through the original decoder and real #GP delivery.
 * The successful path and exception handler meet at one debug breakpoint. */
static lib_i32 span_case(softpc_machine *machine, lib_u32 which)
{
    lib_bool wide = (which & 1u) != 0;
    lib_bool restore = (which & 2u) != 0;
    lib_bool short_span = (which & 4u) != 0;
    lib_u32 span = wide ? 108u : 94u;
    lib_u32 limit = 0x1000u + span - 1u - short_span;
    lib_u8 program[16] = {0xdb, 0xe3}; /* FNINIT */
    lib_u8 before[128] = {0};
    lib_u32 length = 2u;
    lib_bool ok;

    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    sas_disable_20_bit_wrapping();
    /* Ring-zero 16-bit code and stack; only DS has the tested exact limit. */
    sas_storedw(0x10008, 0x0000ffff);
    sas_storedw(0x1000c, 0x00009a00);
    sas_storedw(0x10010, 0x0000ffff);
    sas_storedw(0x10014, 0x00009200);
    c_setGDT_BASE_LIMIT(0x10000, 0x17);
    sas_storedw(0x12000 + 13 * 8, 0x00087100);
    sas_storedw(0x12004 + 13 * 8, 0x00008e00); /* 32-bit #GP gate */
    c_setIDT_BASE_LIMIT(0x12000, 13 * 8 + 7);
    c_setCR0((c_getCR0() | 1u) & ~0xcu); /* PE, clear EM/TS */
    c_setCPL(0); c_setEFLAGS(2);
    assert(c_setCS(8) == 0 && c_setSS(0x10) == 0 && c_setDS(0x10) == 0);
    c_setDS_BASE_LIMIT_AR(0, limit, 0x93);
    c_setESP(0x9000); c_setEIP(0x7000);

    if (wide) program[length++] = 0x66;
    program[length++] = 0xdd;
    program[length++] = restore ? 0x26 : 0x36; /* FRSTOR/FNSAVE [1000h] */
    program[length++] = 0x00; program[length++] = 0x10;
    program[length++] = 0xe9;
    program[length] = (lib_u8)(0x100u - length - 2u);
    program[length + 1u] = 0;
    length += 2u;
    lib_memory_copy(c_GetPhyAdd(0x7000), program, length);
    sas_store(0x7100, 0xeb); sas_store(0x7101, 0xfe);
    lib_memory_set(before + span, 0xa5, sizeof(before) - span);
    if (restore) {
        before[0] = 0x7f; before[1] = 3; /* masked x87 exceptions */
        before[wide ? 8 : 4] = 0xff;
        before[wide ? 9 : 5] = 0xff; /* empty register stack */
    }
    lib_memory_copy(c_GetPhyAdd(0x1000), before, sizeof(before));
    assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR,
        0x7100) == SOFTPC_MACHINE_OK);
    ok = c_getESP() == (short_span ? 0x8ff0u : 0x9000u);
    if (short_span) {
        ok = ok && sas_dw_at(0x8ff0) == 0 && sas_dw_at(0x8ff4) == 0x7002;
    }
    if (short_span || restore) {
        ok = ok && lib_memory_compare(c_GetPhyAdd(0x1000), before, sizeof(before)) == 0;
    } else {
        ok = ok && sas_w_at(0x1000) == 0x037f;
        ok = ok && lib_memory_compare(c_GetPhyAdd(0x1000 + span), before + span,
            sizeof(before) - span) == 0;
    }
    printf("x87 %u-bit %s %s: %s\n", wide ? 32u : 16u,
        restore ? "restore" : "save", short_span ? "one-byte-short" : "exact",
        ok ? "PASS" : "FAIL");
    return !ok;
}

int main(void)
{
    softpc_machine_options options = { "x87-span.img", NULL };
    softpc_machine *machine = NULL;
    lib_u8 boot[512] = {0xeb, 0xfe};
    lib_i32 failures = 0;
    FILE *file = fopen(options.floppy_path, "wb");
    assert(file);
    boot[510] = 0x55; boot[511] = 0xaa;
    assert(fwrite(boot, 1, sizeof(boot), file) == sizeof(boot));
    assert(fclose(file) == 0);
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    for (lib_u32 which = 0; which < 8; ++which) failures += span_case(machine, which);
    assert(softpc_machine_destroy(machine) == SOFTPC_MACHINE_OK);
    assert(softpc_test_remove_image(options.floppy_path));
    return failures != 0;
}
