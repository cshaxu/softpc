macro(ibmpc_product_test_fixtures)
    lib_test_fixture(../emulator/machine/input_probe_interface.h emulator/machine "(floppy|hotkey|debug_result)_smoke[.]c$")
endmacro()
