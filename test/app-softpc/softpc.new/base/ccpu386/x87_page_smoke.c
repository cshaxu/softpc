#include "../../../fixture_execution_interface.h"
#include "compat/ccpu/abi_interface.h"
#include "insignia.h"
#include "host_def.h"
#include "sas.h"
#undef const
#include "../../../fixture_cleanup_interface.h"
#include "../../../fixture_floppy_interface.h"
#include <stdio.h>

extern IU8 *c_GetPhyAdd(IU32 address);

/* Six widths, reads/writes, and seven mapping controls. Real guest #PF delivery
 * and a same-page reference check both permissions and noncontiguous data. */
static lib_i32 page_case(softpc_machine *machine, lib_u32 group, lib_bool read,
    lib_u32 mode, lib_u8 reference[108])
{
    static const struct {
        lib_u32 span;
        lib_bool wide;
        lib_u8 opcode, load, store, capture;
    } formats[] = {
        {  8, 0, 0xdd, 0x05, 0x15, 0xdd}, /* double */
        { 10, 0, 0xdb, 0x2d, 0x3d, 0xdd}, /* extended */
        { 14, 0, 0xd9, 0x25, 0x35, 0xd9}, /* environment */
        { 28, 1, 0xd9, 0x25, 0x35, 0xd9},
        { 94, 0, 0xdd, 0x25, 0x35, 0xdd}, /* state */
        {108, 1, 0xdd, 0x25, 0x35, 0xdd}
    };
    static const struct {
        lib_u32 offset, first_pte, second_pte;
        lib_u32 read_error, write_error;
        lib_bool first_page_fault;
    } mappings[] = {
        {0x800, 0x200007, 0x203007, 0, 0, 0},
        {0xffc, 0x200007, 0x203007, 0, 0, 0},
        {0xffc, 0x200007, 0,        4, 6, 0},
        {0xffc, 0x200007, 0x203005, 0, 7, 0},
        {0xffc, 0x200007, 0x203003, 5, 7, 0},
        {0xffc, 0x200003, 0x203007, 5, 7, 1},
        {0xfff, 0x200007, 0x203007, 0, 0, 0}
    };
    lib_u32 span = formats[group].span, offset = mappings[mode].offset;
    lib_u32 address = 0x400000u + offset;
    lib_bool wide = formats[group].wide;
    lib_u32 error = read ? mappings[mode].read_error : mappings[mode].write_error;
    lib_u8 input[108] = {0}, output[108] = {0}, guard[108];
    lib_u8 program[32] = {0xdb, 0xe3, 0xd9, 0xe8}; /* FNINIT; FLD1 */
    lib_u32 length = 4, first_count = mode ? 0x1000u - offset : span;
    lib_bool ok;
    lib_u8 *first, *second, *wrong;

    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    sas_disable_20_bit_wrapping();
    first = c_GetPhyAdd(0x200000); second = c_GetPhyAdd(0x203000);
    wrong = c_GetPhyAdd(0x201000);
    lib_memory_set(guard, 0xa5, sizeof(guard));
    lib_memory_copy(wrong, guard, sizeof(guard));
    if (!read) lib_memory_set(input, 0x5a, sizeof(input));
    else if (group == 0) { input[6] = 0xf0; input[7] = 0x3f; } /* double 1 */
    else if (group == 1) { input[7] = 0x80; input[8] = 0xff; input[9] = 0x3f; }
    else {
        input[0] = 0x7f; input[1] = 2;
        lib_memory_set(input + (wide ? 8 : 4), 0xff, 2);
    }
    lib_memory_copy(first + offset, input, first_count);
    lib_memory_copy(second, input + first_count, span - first_count);
    lib_memory_set(c_GetPhyAdd(0x1800), 0, 108);

    /* Identity-map code, descriptors and stack; map the operand's second
     * linear page to a nonadjacent physical page, leaving a poison guard. */
    lib_memory_set(c_GetPhyAdd(0x300000), 0, 0x3000);
    sas_storedw(0x300000, 0x301007);
    sas_storedw(0x300004, 0x302007);
    for (lib_u32 i = 0; i < 1024; ++i) sas_storedw(0x301000 + i * 4, i * 4096 + 7);
    sas_storedw(0x302000, mappings[mode].first_pte);
    sas_storedw(0x302004, mappings[mode].second_pte);
    sas_storedw(0x10018, 0x0000ffff); sas_storedw(0x1001c, 0x0000fa00);
    sas_storedw(0x10020, 0x0000ffff); sas_storedw(0x10024, 0x00cff200);
    c_setGDT_BASE_LIMIT(0x10000, 0x27);
    /* #PF stays at CPL3 so this test needs no independent TSS machinery. */
    sas_storedw(0x12000 + 14 * 8, 0x001b7100);
    sas_storedw(0x12004 + 14 * 8, 0x00008e00);
    c_setIDT_BASE_LIMIT(0x12000, 14 * 8 + 7);
    if (wide) program[length++] = 0x66;
    program[length++] = 0x67;
    program[length++] = formats[group].opcode;
    program[length++] = read ? formats[group].load : formats[group].store;
    lib_memory_copy(program + length, &address, 4); length += 4;
    if (read) {
        if (wide) program[length++] = 0x66;
        program[length++] = formats[group].capture;
        program[length++] = group < 2 ? 0x1e : 0x36;
        program[length++] = 0; program[length++] = 0x18;
    }
    program[length++] = 0xe9;
    program[length] = (lib_u8)(0x100u - length - 2u); program[length + 1] = 0; length += 2;
    lib_memory_copy(c_GetPhyAdd(0x7000), program, length);
    sas_store(0x7100, 0xeb); sas_store(0x7101, 0xfe);
    c_setCR3(0x300000); c_setCR0((c_getCR0() | 0x80000001ul) & ~0xcu);
    c_setCPL(0); c_setEFLAGS(2); c_setCPL(3);
    assert(c_setCS(0x1b) == 0 && c_setSS(0x23) == 0 && c_setDS(0x23) == 0);
    c_setESP(0x9000); c_setEIP(0x7000);
    assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR,
        0x7100) == SOFTPC_MACHINE_OK);
    ok = c_getESP() == (error ? 0x8ff0u : 0x9000u);
    if (error) {
        ok = ok && sas_dw_at(0x8ff0) == error && sas_dw_at(0x8ff4) == 0x7004;
        ok = ok && c_getCR2() == (mappings[mode].first_page_fault ? address : address + span - 1);
    }
    ok = ok && lib_memory_compare(wrong, guard, sizeof(guard)) == 0;
    if (error || read) {
        ok = ok && lib_memory_compare(first + offset, input, first_count) == 0;
        ok = ok && lib_memory_compare(second, input + first_count, span - first_count) == 0;
    }
    if (!error) {
        lib_bool numeric_read = read && group < 2;
        lib_u32 count = numeric_read ? 8u : span;
        if (read) lib_memory_copy(output, c_GetPhyAdd(0x1800), count);
        else {
            lib_memory_copy(output, first + offset, first_count);
            lib_memory_copy(output + first_count, second, span - first_count);
        }
        if (mode == 0) lib_memory_copy(reference, output, count);
        else ok = ok && lib_memory_compare(output, reference, count) == 0;
        if (numeric_read) ok = ok && output[6] == 0xf0 && output[7] == 0x3f;
    }
    printf("x87 span=%u %s mapping=%u: %s\n", span, read ? "read" : "write", mode, ok ? "PASS" : "FAIL");
    return !ok;
}

int main(void)
{
    softpc_machine_options options = { "x87-page.img", NULL };
    softpc_machine *machine = NULL;
    lib_i32 failures = 0;
    softpc_test_write_idle_sector(options.floppy_path);
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    for (lib_u32 group = 0; group < 6; ++group)
    for (lib_u32 read = 0; read < 2; ++read) {
        lib_u8 reference[108] = {0};
        for (lib_u32 mode = 0; mode < 7; ++mode)
            failures += page_case(machine, group, (lib_bool)read, mode, reference);
    }
    assert(softpc_machine_destroy(machine) == SOFTPC_MACHINE_OK);
    assert(softpc_test_remove_image(options.floppy_path));
    return failures != 0;
}
