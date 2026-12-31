#ifndef DLL_SOFTPC_MACHINE_TEST_PROCESSOR_FIXTURE_H
#define DLL_SOFTPC_MACHINE_TEST_PROCESSOR_FIXTURE_H

#include "../fixture_execution_interface.h"
#include "../fixture_cleanup_interface.h"
#include "../fixture_floppy_interface.h"

static dll_softpc_machine *dll_softpc_machine_test_create_processor(const char *path, lib_u32 memory_bytes)
{
    dll_softpc_machine_options options = { .floppy_path = path, .memory_bytes = memory_bytes };
    dll_softpc_machine *machine = NULL;
    dll_softpc_test_write_idle_sector(path);
    assert(dll_softpc_machine_create(&options, &machine) == DLL_SOFTPC_MACHINE_OK);
    return machine;
}

static void dll_softpc_machine_test_destroy_processor(dll_softpc_machine *machine, const char *path)
{
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_test_remove_image(path));
}

static inline int dll_softpc_machine_test_run_processor_probe(const char *path, lib_u32 memory_bytes,
    int (*verify)(dll_softpc_machine *))
{
    dll_softpc_machine *machine = dll_softpc_machine_test_create_processor(path, memory_bytes);
    int result = verify(machine);
    dll_softpc_machine_test_destroy_processor(machine, path);
    return result;
}

#endif
