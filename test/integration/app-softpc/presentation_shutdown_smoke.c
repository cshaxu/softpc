#include "kvm/base/publisher_interface.h"
#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "emulator/session/presentation_interface.h"
#include "x86-ibmpc/product/entry_interface.h"
#include "product/config_interface.h"
#include "product/composed_machine_interface.h"

#include <assert.h>
#include "../../app-softpc/fixture_floppy_interface.h"

struct emulator_presentation {
    emulator_presentation_event_sink sink;
    void *context;
    kvm_publisher *publisher;
};

static emulator_presentation surface;
static enum { NORMAL_EXIT, CONSOLE_ERROR, DELIVERY_ERROR, DESTROY_ERROR } scenario;
static lib_u32 requests;
static lib_u32 destroyed;
static lib_u32 reported;
static lib_u32 generations;
static lib_u32 states;

lib_status emulator_presentation_create(const emulator_presentation_options *options,
    emulator_presentation_event_sink sink, void *context, emulator_presentation **out_ui)
{
    assert(options->publisher && sink && context);
    surface = (emulator_presentation){ sink, context, options->publisher };
    *out_ui = &surface;
    return LIB_STATUS_OK;
}

lib_status emulator_presentation_destroy(emulator_presentation *ui)
{
    assert(ui == &surface && requests == 1u);
    ++destroyed;
    return scenario == DESTROY_ERROR ? LIB_STATUS_IO_ERROR : LIB_STATUS_OK;
}

lib_status emulator_presentation_request_monitor_line(emulator_presentation *ui)
{
    emulator_presentation_event event = {0};

    assert(ui == &surface && ++requests == 1u);
    if (scenario == NORMAL_EXIT || scenario == DESTROY_ERROR) {
        event.kind = EMULATOR_PRESENTATION_EVENT_MONITOR_LINE;
        lib_memory_copy(event.value.line.text, "exit", 5u);
        event.value.line.length = 4u;
    } else if (scenario == CONSOLE_ERROR) {
        event.kind = EMULATOR_PRESENTATION_EVENT_CONSOLE_FAILED;
    } else {
        event.kind = EMULATOR_PRESENTATION_EVENT_KVM_DELIVERY_FAILED;
        event.value.delivery_failure.source_identity = 1u;
        event.value.delivery_failure.status = LIB_STATUS_IO_ERROR;
    }
    assert(surface.sink(surface.context, &event));
    return LIB_STATUS_OK;
}

lib_status emulator_presentation_write_monitor(emulator_presentation *ui, const char *text)
{
    assert(ui == &surface);
    if (lib_text_find_substring(text, "input failed") ||
        lib_text_find_substring(text, "delivery failed")) ++reported;
    return LIB_STATUS_OK;
}

kvm_session *emulator_presentation_kvm(const emulator_presentation *ui)
{ return (kvm_session *)ui; }

const kvm_session_selection *kvm_session_get_selection(const kvm_session *ui)
{
    static kvm_session_selection selection;
    (void)ui;
    return &selection;
}

lib_status kvm_session_handle_hotkey(kvm_session *ui,
    const kvm_input_event *event, lib_bool *handled)
{
    (void)ui;
    (void)event;
    *handled = LIB_FALSE;
    return LIB_STATUS_OK;
}

void emulator_presentation_set_run_generation(emulator_presentation *ui, lib_u32 generation)
{
    assert(ui == &surface);
    (void)generation;
    ++generations;
}

lib_status emulator_presentation_apply_action(emulator_presentation *ui, emulator_presentation_action action,
    emulator_session_machine_state state)
{
    assert(ui == &surface);
    (void)action;
    (void)state;
    return LIB_STATUS_OK;
}

lib_status emulator_presentation_set_state(emulator_presentation *ui, emulator_session_machine_state state)
{
    assert(ui == &surface);
    (void)state;
    ++states;
    return LIB_STATUS_OK;
}


lib_status emulator_presentation_produce_console_status(void *context, kvm_text_frame *frame)
{ (void)context; (void)frame; assert(0); return LIB_STATUS_IO_ERROR; }

lib_bool emulator_presentation_observe(emulator_presentation *ui, lib_u32 run_generation,
    lib_u32 *out_sequence, lib_bool *out_graphics)
{
    return kvm_publisher_read_presentation(ui->publisher, run_generation,
        out_sequence, out_graphics);
}

lib_status emulator_presentation_publish_frame(emulator_presentation *ui, lib_bool graphics, lib_u32 sequence,
    lib_bool window, lib_bool console, lib_bool status)
{
    (void)ui; (void)graphics; (void)sequence;
    (void)window; (void)console; (void)status;
    assert(0);
    return LIB_STATUS_IO_ERROR;
}

lib_bool kvm_session_take_viewport(kvm_session *ui, lib_u64 source_identity,
    kvm_window_viewport *viewport)
{
    (void)ui; (void)source_identity; (void)viewport;
    assert(0);
    return LIB_FALSE;
}


lib_status emulator_presentation_cancel_monitor_line(emulator_presentation *ui, lib_bool *completed)
{ (void)ui; (void)completed; assert(0); return LIB_STATUS_IO_ERROR; }

int main(void)
{
    const char *path = "presentation-shutdown.img";
    app_startup_config config = {0};
    x86_ibmpc_product_definition definition = {0};

    softpc_test_blank_image(path, 512L);
    lib_text_copy(config.floppy_path, path);
    config.floppy_mode = LIB_STORAGE_MEDIUM_READONLY;
    config.hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    assert(app_startup_compose_ui(&config, &definition.ui) == LIB_STATUS_OK);
    definition.name = "presentation-shutdown";
    definition.banner = definition.name;
    definition.build_timestamp = "fixture";
    for (scenario = NORMAL_EXIT; scenario <= DESTROY_ERROR; ++scenario) {
        requests = destroyed = reported = generations = states = 0u;
        assert(softpc_product_compose_machine(&config, &definition.machine) ==
            LIB_STATUS_OK);
        assert(definition.machine.map_state);
        static const emulator_session_machine_state expected[] = {
            [EMULATOR_MACHINE_STOPPED] = EMULATOR_SESSION_MACHINE_STOPPED,
            [EMULATOR_MACHINE_STARTING] = EMULATOR_SESSION_MACHINE_INIT,
            [EMULATOR_MACHINE_RUNNING] = EMULATOR_SESSION_MACHINE_RUNNING,
            [EMULATOR_MACHINE_PAUSED] = EMULATOR_SESSION_MACHINE_PAUSED,
            [EMULATOR_MACHINE_ERROR] = EMULATOR_SESSION_MACHINE_ERROR,
            [EMULATOR_MACHINE_RESET_COMPLETED] = EMULATOR_SESSION_MACHINE_RESET_COMPLETED
        };
        for (unsigned i = 0; i < sizeof(expected) / sizeof(expected[0]); ++i)
            assert(definition.machine.map_state(definition.machine.state_context,
                (emulator_machine_state)i) == expected[i]);
        assert(x86_ibmpc_product_run(&definition) == (scenario == NORMAL_EXIT ? 0 : 1));
        assert(destroyed == 1u && generations != 0u && states != 0u &&
            reported == (scenario == CONSOLE_ERROR || scenario == DELIVERY_ERROR));
    }
    assert(remove(path) == 0);
    return 0;
}
