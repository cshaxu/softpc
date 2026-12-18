#ifndef SOFTPC_PROCESSOR_FIXTURE_H
#define SOFTPC_PROCESSOR_FIXTURE_H

#include "../fixture_execution_interface.h"
#include "../fixture_cleanup_interface.h"
#include "../fixture_floppy_interface.h"

static int run_processor_probe(const char *path, lib_u32 memory_bytes,
    int (*verify)(softpc_machine *))
{
    softpc_machine_options options = { .floppy_path = path, .memory_bytes = memory_bytes };
    softpc_machine *machine = NULL;
    softpc_test_write_idle_sector(path);
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    int result = verify(machine);
    assert(softpc_machine_destroy(machine) == SOFTPC_MACHINE_OK);
    assert(softpc_test_remove_image(path));
    return result;
}

#endif
