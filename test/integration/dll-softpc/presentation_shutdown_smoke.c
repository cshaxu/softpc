#include "kvm/base/publisher_interface.h"
#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "emulator/session/presentation_interface.h"
#include "exe-nxvm/product_interface.h"

#include <assert.h>
#include "../../dll-softpc/fixture_floppy_interface.h"

struct emulator_session_presentation {
    emulator_session_presentation_event_sink sink;
    void *context;
    kvm_base_publisher *publisher;
};

static emulator_session_presentation integration_dll_softpc_test_surface;
static enum { INTEGRATION_DLL_SOFTPC_TEST_NORMAL_EXIT, INTEGRATION_DLL_SOFTPC_TEST_CONSOLE_ERROR, INTEGRATION_DLL_SOFTPC_TEST_DELIVERY_ERROR, INTEGRATION_DLL_SOFTPC_TEST_DESTROY_ERROR } integration_dll_softpc_test_scenario;
static lib_u32 integration_dll_softpc_test_requests;
static lib_u32 integration_dll_softpc_test_destroyed;
static lib_u32 integration_dll_softpc_test_reported;
static lib_u32 integration_dll_softpc_test_generations;
static lib_u32 integration_dll_softpc_test_states;

lib_status emulator_session_presentation_create(const emulator_session_presentation_options *options,
    emulator_session_presentation_event_sink sink, void *context, emulator_session_presentation **out_presentation)
{
    assert(options->publisher && sink && context);
    integration_dll_softpc_test_surface = (emulator_session_presentation){ sink, context, options->publisher };
    *out_presentation = &integration_dll_softpc_test_surface;
    return LIB_STATUS_OK;
}

lib_status emulator_session_presentation_destroy(emulator_session_presentation *ui)
{
    assert(ui == &integration_dll_softpc_test_surface && integration_dll_softpc_test_requests == 1u);
    ++integration_dll_softpc_test_destroyed;
    return integration_dll_softpc_test_scenario == INTEGRATION_DLL_SOFTPC_TEST_DESTROY_ERROR ? LIB_STATUS_IO_ERROR : LIB_STATUS_OK;
}

lib_status emulator_session_presentation_request_monitor_line(emulator_session_presentation *ui)
{
    emulator_session_presentation_event event = {0};

    assert(ui == &integration_dll_softpc_test_surface && ++integration_dll_softpc_test_requests == 1u);
    if (integration_dll_softpc_test_scenario == INTEGRATION_DLL_SOFTPC_TEST_NORMAL_EXIT || integration_dll_softpc_test_scenario == INTEGRATION_DLL_SOFTPC_TEST_DESTROY_ERROR) {
        event.kind = EMULATOR_SESSION_PRESENTATION_EVENT_MONITOR_LINE;
        lib_memory_copy(event.value.line.text, "exit", 5u);
        event.value.line.length = 4u;
    } else if (integration_dll_softpc_test_scenario == INTEGRATION_DLL_SOFTPC_TEST_CONSOLE_ERROR) {
        event.kind = EMULATOR_SESSION_PRESENTATION_EVENT_CONSOLE_FAILED;
    } else {
        event.kind = EMULATOR_SESSION_PRESENTATION_EVENT_KVM_DELIVERY_FAILED;
        event.value.delivery_failure.source_identity = 1u;
        event.value.delivery_failure.status = LIB_STATUS_IO_ERROR;
    }
    assert(integration_dll_softpc_test_surface.sink(integration_dll_softpc_test_surface.context, &event));
    return LIB_STATUS_OK;
}

lib_status emulator_session_presentation_write_monitor(emulator_session_presentation *ui, const char *text)
{
    assert(ui == &integration_dll_softpc_test_surface);
    if (lib_text_find_substring(text, "input failed") ||
        lib_text_find_substring(text, "delivery failed")) ++integration_dll_softpc_test_reported;
    return LIB_STATUS_OK;
}

kvm_session *emulator_session_presentation_kvm(const emulator_session_presentation *ui)
{ return (kvm_session *)ui; }

const kvm_types_session_selection *kvm_session_get_selection(const kvm_session *ui)
{
    static kvm_types_session_selection selection;
    (void)ui;
    return &selection;
}

lib_status kvm_session_handle_hotkey(kvm_session *ui,
    const kvm_types_input_event *event, lib_bool *out_handled)
{
    (void)ui;
    (void)event;
    *out_handled = LIB_FALSE;
    return LIB_STATUS_OK;
}

void emulator_session_presentation_set_run_generation(emulator_session_presentation *ui, lib_u32 generation)
{
    assert(ui == &integration_dll_softpc_test_surface);
    (void)generation;
    ++integration_dll_softpc_test_generations;
}

lib_status emulator_session_presentation_apply_action(emulator_session_presentation *ui, kvm_session_surface_action action,
    emulator_session_machine_state state)
{
    assert(ui == &integration_dll_softpc_test_surface);
    (void)action;
    (void)state;
    return LIB_STATUS_OK;
}

lib_status emulator_session_presentation_set_state(emulator_session_presentation *ui, emulator_session_machine_state state)
{
    assert(ui == &integration_dll_softpc_test_surface);
    (void)state;
    ++integration_dll_softpc_test_states;
    return LIB_STATUS_OK;
}


lib_status emulator_session_presentation_produce_console_status(void *context, kvm_types_text_frame *frame)
{ (void)context; (void)frame; assert(0); return LIB_STATUS_IO_ERROR; }

lib_bool emulator_session_presentation_observe(emulator_session_presentation *ui, lib_u32 run_generation,
    lib_u32 *out_sequence, lib_bool *out_graphics)
{
    return kvm_base_publisher_read_presentation(ui->publisher, run_generation,
        out_sequence, out_graphics);
}

lib_status emulator_session_presentation_publish_frame(emulator_session_presentation *ui, lib_bool graphics, lib_u32 sequence,
    lib_bool window, lib_bool console)
{
    (void)ui; (void)graphics; (void)sequence;
    (void)window; (void)console;
    assert(0);
    return LIB_STATUS_IO_ERROR;
}

lib_bool kvm_session_take_viewport(kvm_session *ui, lib_u64 source_identity,
    kvm_types_window_viewport *out_viewport)
{
    (void)ui; (void)source_identity; (void)out_viewport;
    assert(0);
    return LIB_FALSE;
}


lib_status emulator_session_presentation_cancel_monitor_line(emulator_session_presentation *ui, lib_bool *out_completed)
{ (void)ui; (void)out_completed; assert(0); return LIB_STATUS_IO_ERROR; }

int main(void)
{
    const char *path = "presentation-shutdown.img";
    const nxvm_backend_pair pairs[] = {
        {"softpc", "floppy_disk0", path}, {"softpc", "floppy_disk0_mode", "readonly"}
    };
    exe_nxvm_config config = {
        .request = {.argc = 1, .directory = "./", .pairs = pairs, .count = 2},
        .console_control = -1, .initial_full_screen = -1
    };

    dll_softpc_test_blank_image(path, 512L);
    for (integration_dll_softpc_test_scenario = INTEGRATION_DLL_SOFTPC_TEST_NORMAL_EXIT; integration_dll_softpc_test_scenario <= INTEGRATION_DLL_SOFTPC_TEST_DESTROY_ERROR; ++integration_dll_softpc_test_scenario) {
        integration_dll_softpc_test_requests = integration_dll_softpc_test_destroyed = integration_dll_softpc_test_reported = integration_dll_softpc_test_generations = integration_dll_softpc_test_states = 0u;
        assert(exe_nxvm_product_launch(nxvm_backend_query(), &config, "fixture") ==
            (integration_dll_softpc_test_scenario == INTEGRATION_DLL_SOFTPC_TEST_NORMAL_EXIT ? 0 : 1));
        assert(!config.request.product);
        assert(integration_dll_softpc_test_destroyed == 1u && integration_dll_softpc_test_generations != 0u && integration_dll_softpc_test_states != 0u &&
            integration_dll_softpc_test_reported == (integration_dll_softpc_test_scenario == INTEGRATION_DLL_SOFTPC_TEST_CONSOLE_ERROR || integration_dll_softpc_test_scenario == INTEGRATION_DLL_SOFTPC_TEST_DELIVERY_ERROR));
    }
    assert(remove(path) == 0);
    return 0;
}
