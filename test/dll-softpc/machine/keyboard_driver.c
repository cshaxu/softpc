#include "processor_fixture.h"
#include "machine/machine.h"
#include "../softpc.new/base/keymouse/keyboard_interface.h"

static int dll_softpc_machine_test_keyboard_after_post(dll_softpc_machine *machine)
{
    assert(dll_softpc_machine_reset(machine) == DLL_SOFTPC_MACHINE_OK);
    /* Configure translation, Num Lock and scan set 2 through the real POST. */
    assert(dll_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR,
        0x7c00u) == DLL_SOFTPC_MACHINE_OK);
    for (unsigned released = 0; released < 2; ++released) {
        lib_u8 scan = (lib_u8)(0x1eu | (released << 7));
        assert(dll_softpc_machine_key_scancode(machine, scan) == DLL_SOFTPC_MACHINE_OK);
        assert(softpc_test_keyboard_output() == scan);
    }
    assert(dll_softpc_machine_key_scancode(machine, 0x54u) == DLL_SOFTPC_MACHINE_IO_ERROR);
    assert(dll_softpc_machine_key_scancode(machine, 0xd4u) == DLL_SOFTPC_MACHINE_IO_ERROR);
    assert(softpc_test_keyboard_output() == -1);
    softpc_test_verify_keyboard();
    return 0;
}

int dll_softpc_machine_test_keyboard(void)
{
    return dll_softpc_machine_test_run_processor_probe("softpc-keyboard.img", 0,
        dll_softpc_machine_test_keyboard_after_post);
}
