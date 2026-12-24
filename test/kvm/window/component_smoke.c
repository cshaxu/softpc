#include "lib/types/test_interface.h"
#include "kvm/window/window_interface.h"

static lib_bool input(void *context, const kvm_types_input_event *event)
{ (void)context; (void)event; lib_test_assert(0); return LIB_FALSE; }
static void failure(void *context, lib_u64 source, lib_status status)
{ (void)context; (void)source; (void)status; lib_test_assert(0); }

static void reject(const kvm_window_options *options,
    const kvm_base_component_delivery *delivery, const char *title)
{
    kvm_window *window = (void *)&window;
    lib_test_assert(kvm_window_create(options, delivery, title, LIB_FALSE, &window) == LIB_STATUS_INVALID_ARGUMENT);
    lib_test_assert(window == LIB_NULL);
}

int main(void)
{
    kvm_base_component_delivery callbacks = { .input_sink = input, .failure_sink = failure };
    kvm_window_options options = {0};
    reject(LIB_NULL, &callbacks, "fixture");
    reject(&options, LIB_NULL, "fixture");
    reject(&options, &(kvm_base_component_delivery){ .failure_sink = failure }, "fixture");
    reject(&options, &(kvm_base_component_delivery){ .input_sink = input }, "fixture");
    reject(&options, &callbacks, LIB_NULL);
    reject(&(kvm_window_options){ .content_policy = (kvm_types_window_content_policy)2 },
        &callbacks, "fixture");
    for (lib_u32 i = 0u; i < 2u; ++i) {
        kvm_window *window = (void *)&window;
        lib_test_assert(kvm_window_create(&options, &callbacks, "fixture", LIB_FALSE, &window) == LIB_STATUS_UNSUPPORTED);
        lib_test_assert(window == LIB_NULL);
        lib_test_assert(kvm_window_destroy(window) == LIB_STATUS_OK);
    }
    return 0;
}
