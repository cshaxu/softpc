#include "../../../fixture_execution.h"
#include "compat/ccpu/abi.h"
#include "insignia.h"
#include "host_def.h"
#include "sas.h"
#undef const
#include "../../../fixture_cleanup.h"
#include <stdio.h>

extern IU8 *c_GetPhyAdd(IU32 address);

static lib_i32 bit_case(softpc_machine *machine, lib_u32 operation,
    lib_bool operand32, lib_bool address32, lib_u32 sample, lib_bool initial)
{
    static const lib_u8 opcodes[] = {0xa3, 0xab, 0xb3, 0xbb}; /* BT/BTS/BTR/BTC */
    lib_u32 bits = operand32 ? 32u : 16u, width = bits / 8;
    const lib_i64 indices[] = {-1, -(lib_i64)bits, -(lib_i64)bits - 1, 0,
        bits - 1, bits, bits + 1, operand32 ? -2147483648ll : -32768,
        operand32 ? 2147483647ll : 32767};
    lib_i64 index = indices[sample];
    /* Independent floor-division model, not the decoder's shift expression. */
    lib_i64 element = index / bits;
    lib_i64 bit = index % bits;
    lib_u32 target, base, mask, value, source;
    lib_u8 expected[0x10000], program[16] = {0};
    const lib_u32 displacement_bytes = address32 ? 4u : 2u;
    lib_u32 length = 0;
    lib_bool ok;
    if (bit < 0) { --element; bit += bits; }
    target = sample == 5 ? 0 : (!address32 && sample == 0 ? 0x10000u - width : 0x2000u);
    base = (lib_u32)((lib_i64)target - element * width);
    if (!address32) base &= 0xffffu;
    mask = (lib_u32)1u << (lib_u32)bit;
    value = initial ? mask : 0;
    source = (lib_u32)index;
    if (!operand32) source = 0xa5a50000u | (source & 0xffffu);

    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    sas_disable_20_bit_wrapping();
    sas_storedw(0x10008, 0x0000ffff); sas_storedw(0x1000c, 0x00009a00);
    sas_storedw(0x10010, 0x0000ffff); sas_storedw(0x10014, 0x00009200);
    c_setGDT_BASE_LIMIT(0x10000, 0x17);
    sas_storedw(0x12000 + 13 * 8, 0x00087100);
    sas_storedw(0x12004 + 13 * 8, 0x00008e00);
    c_setIDT_BASE_LIMIT(0x12000, 13 * 8 + 7);
    c_setCR0(c_getCR0() | 1u); c_setCPL(0); c_setEFLAGS(2);
    assert(c_setCS(8) == 0 && c_setSS(0x10) == 0 && c_setDS(0x10) == 0);
    c_setDS_BASE_LIMIT_AR(0x20000, 0xffff, 0x93);
    c_setESP(0x9000); c_setEIP(0x7000); c_setECX(source);
    lib_memory_set(expected, 0xa5, sizeof(expected));
    lib_memory_copy(expected + target, &value, width);
    lib_memory_copy(c_GetPhyAdd(0x20000), expected, sizeof(expected));
    if (operand32) program[length++] = 0x66;
    if (address32) program[length++] = 0x67;
    program[length++] = 0x0f; program[length++] = opcodes[operation];
    program[length++] = address32 ? 0x0d : 0x0e; /* [disp], (E)CX */
    lib_memory_copy(program + length, &base, displacement_bytes);
    length += displacement_bytes;
    program[length++] = 0xe9;
    program[length] = (lib_u8)(0x100u - length - 2u); program[length + 1] = 0; length += 2;
    lib_memory_copy(c_GetPhyAdd(0x7000), program, length);
    sas_store(0x7100, 0xeb); sas_store(0x7101, 0xfe);
    assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR,
        0x7100) == SOFTPC_MACHINE_OK);
    const lib_u32 results[] = {value, value | mask, value & ~mask, value ^ mask};
    value = results[operation];
    lib_memory_copy(expected + target, &value, width);
    ok = c_getESP() == 0x9000 && (c_getEFLAGS() & 1u) == initial && c_getECX() == source;
    ok = ok && lib_memory_compare(c_GetPhyAdd(0x20000), expected, sizeof(expected)) == 0;
    if (!ok) printf("bit op=%u operand=%u address=%u sample=%u initial=%u: FAIL\n",
        operation, bits, address32 ? 32u : 16u, sample, initial);
    return !ok;
}

int main(void)
{
    softpc_machine_options options = { "bit-index.img", NULL };
    softpc_machine *machine = NULL;
    lib_u8 boot[512] = {0xeb, 0xfe};
    lib_i32 failures = 0;
    FILE *file = fopen(options.floppy_path, "wb");
    assert(file); boot[510] = 0x55; boot[511] = 0xaa;
    assert(fwrite(boot, 1, sizeof(boot), file) == sizeof(boot)); assert(fclose(file) == 0);
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    for (lib_u32 op = 0; op < 4; ++op)
    for (lib_u32 wide = 0; wide < 2; ++wide)
    for (lib_u32 address = 0; address < 2; ++address)
    for (lib_u32 sample = 0; sample < 9; ++sample)
    for (lib_u32 initial = 0; initial < 2; ++initial)
        failures += bit_case(machine, op, (lib_bool)wide, (lib_bool)address, sample, (lib_bool)initial);
    assert(softpc_machine_destroy(machine) == SOFTPC_MACHINE_OK);
    assert(softpc_test_remove_image(options.floppy_path));
    printf("bit-index cases=288 failures=%d\n", failures);
    return failures != 0;
}
