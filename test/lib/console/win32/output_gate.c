#include "../output_gate_interface.h"

static void (*enter_gate)(lib_base_sync_mutex *);
#define lib_base_sync_mutex_lock enter_gate
#include "lib/console/win32/output.c"
#include "lib/console/win32/console.c"
#undef lib_base_sync_mutex_lock

lib_console_backend *test_output_gate(lib_base_sync_mutex *gate, void (*enter)(lib_base_sync_mutex *))
{
    static lib_console_backend backend;
    backend.output_lock = gate;
    enter_gate = enter;
    return &backend;
}
