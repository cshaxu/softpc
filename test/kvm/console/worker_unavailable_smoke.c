#include "lib/types/test_interface.h"
#include "kvm/console/console.h"

static lib_status unavailable(lib_base_sync_task_entry entry, void *context, lib_base_sync_task **out)
{
    (void)entry; (void)context; (void)out;
    return LIB_STATUS_UNSUPPORTED;
}
#define lib_base_sync_task_create unavailable
#include "kvm/console/worker.c"

static lib_bool input(void *context, const kvm_types_input_event *event)
{ (void)context; (void)event; lib_test_assert(0); return LIB_FALSE; }
static void failure(void *context, lib_u64 source, lib_status status)
{ (void)context; (void)source; (void)status; lib_test_assert(0); }

static void reject(const kvm_console_options *options,
    const kvm_base_component_delivery *delivery)
{
    kvm_console *console = (void *)&console;
    lib_test_assert(kvm_console_create(options, delivery, &console) == LIB_STATUS_INVALID_ARGUMENT);
    lib_test_assert(console == LIB_NULL);
}

int main(void)
{
    kvm_console_options options = {0};
    kvm_base_component_delivery callbacks = { .input_sink = input, .failure_sink = failure };
    reject(LIB_NULL, &callbacks);
    reject(&options, LIB_NULL);
    reject(&options, &(kvm_base_component_delivery){ .failure_sink = failure });
    reject(&options, &(kvm_base_component_delivery){ .input_sink = input });
    for (lib_u32 i = 0u; i < 2u; ++i) {
        kvm_console *console = (void *)&console;
        lib_test_assert(kvm_console_create(&options, &callbacks, &console) == LIB_STATUS_UNSUPPORTED);
        lib_test_assert(console == LIB_NULL);
        lib_test_assert(kvm_console_destroy(console) == LIB_STATUS_OK);
    }
    return 0;
}
