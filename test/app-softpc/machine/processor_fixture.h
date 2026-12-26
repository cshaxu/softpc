#ifndef APP_SOFTPC_MACHINE_TEST_PROCESSOR_FIXTURE_H
#define APP_SOFTPC_MACHINE_TEST_PROCESSOR_FIXTURE_H

#include "../fixture_execution_interface.h"
#include "../fixture_cleanup_interface.h"
#include "../fixture_floppy_interface.h"

static app_softpc_machine *app_softpc_machine_test_create_processor(const char *path, lib_u32 memory_bytes)
{
    app_softpc_machine_options options = { .floppy_path = path, .memory_bytes = memory_bytes };
    app_softpc_machine *machine = NULL;
    app_softpc_test_write_idle_sector(path);
    assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
    return machine;
}

static void app_softpc_machine_test_destroy_processor(app_softpc_machine *machine, const char *path)
{
    assert(app_softpc_machine_destroy(machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_test_remove_image(path));
}

static inline int app_softpc_machine_test_run_processor_probe(const char *path, lib_u32 memory_bytes,
    int (*verify)(app_softpc_machine *))
{
    app_softpc_machine *machine = app_softpc_machine_test_create_processor(path, memory_bytes);
    int result = verify(machine);
    app_softpc_machine_test_destroy_processor(machine, path);
    return result;
}

#endif
