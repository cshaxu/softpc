#include "lib/types/atomic_interface.h"
#include "lib/types/memory_interface.h"
#include "machine_fixture.h"
#include "../../app-softpc/fixture_cleanup_interface.h"
#include "../../app-softpc/fixture_floppy_interface.h"

#include <assert.h>
#include <stdio.h>

typedef struct integration_app_softpc_test_runtime_completion_probe {
    lib_atomic_u32 state_facts;
    lib_atomic_u32 frame_facts;
} integration_app_softpc_test_runtime_completion_probe;

static void integration_app_softpc_test_runtime_state_probe_receive(void *opaque, emulator_machine_state state,
    lib_u32 run_generation)
{
    integration_app_softpc_test_runtime_completion_probe *probe = (integration_app_softpc_test_runtime_completion_probe *)opaque;
    (void)state;
    (void)run_generation;
    (void)lib_atomic_u32_fetch_add_explicit(&probe->state_facts, 1u, LIB_MEMORY_ORDER_SEQ_CST);
}

static void integration_app_softpc_test_runtime_frame_probe_receive(void *opaque, lib_u32 sequence,
    lib_bool graphics, lib_u32 run_generation)
{
    integration_app_softpc_test_runtime_completion_probe *probe = (integration_app_softpc_test_runtime_completion_probe *)opaque;
    (void)sequence;
    (void)graphics;
    (void)run_generation;
    (void)lib_atomic_u32_fetch_add_explicit(&probe->frame_facts, 1u, LIB_MEMORY_ORDER_SEQ_CST);
}

int main(void)
{
    const char *path = "softpc-runtime-smoke.img";
    app_softpc_machine_options options = { path, NULL };
    app_softpc_machine *machine = NULL;
    integration_app_softpc_test_machine_fixture fixture = { 0 };
    emulator_machine *runtime;
    kvm_types_window_frame_storage *frame;
    lib_u32 first_run;
    integration_app_softpc_test_runtime_completion_probe completion_probe = { 0 };

    options.floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    options.hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    app_softpc_test_write_idle_sector(path);
    assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
    assert(integration_app_softpc_test_machine_fixture_create(machine, &fixture));
    runtime = fixture.machine;
    emulator_machine_set_state_sink(runtime, integration_app_softpc_test_runtime_state_probe_receive,
        &completion_probe);
    emulator_machine_set_frame_sink(runtime, integration_app_softpc_test_runtime_frame_probe_receive,
        &completion_probe);
    assert(emulator_machine_start(runtime));
    first_run = emulator_machine_run_generation(runtime);
    assert(first_run != 0u);
    frame = (kvm_types_window_frame_storage *)lib_allocate_zero(1u, sizeof(*frame));
    assert(frame != NULL);
    {
        lib_u64 deadline = app_softpc_test_clock_milliseconds() + 5000u;
        int cursor_seen = 0;
        do {
            /* BIOS may still be publishing frames while the cursor initializes. */
            if (kvm_base_publisher_copy_published_frame(&fixture.publisher, first_run, frame) &&
                frame->frame.graphics == LIB_NULL && frame->data.text->cursor_column >= 0 &&
                frame->data.text->cursor_column < 80u &&
                frame->data.text->cursor_row >= 0 &&
                frame->data.text->cursor_row < 50u &&
                frame->data.text->cursor_mode == KVM_TYPES_CURSOR_HOST && frame->data.text->cursor_phase != 0u) {
                cursor_seen = 1;
                break;
            }
            app_softpc_test_sleep_milliseconds(10u);
        } while (app_softpc_test_clock_milliseconds() < deadline);
        /* Original video's calculated cursor shape must reach the copied
           frame.  Both outer frontends consume this value without reading a
           controller register or a guest-memory pointer. */
        assert(cursor_seen);
        assert(frame->data.text->font_height > 0u && frame->data.text->font_height <= 16u);
        kvm_types_text_cursor_span spans[2];
        lib_u32 font_height;
        assert(kvm_base_text_cursor_shape(frame->data.text, &font_height, spans) != 0u);
    }
    assert(frame->frame.sequence != 0u);
    {
        lib_u32 stable_sequence, observed;
        lib_bool graphics;
        lib_u64 deadline = app_softpc_test_clock_milliseconds() + 5000u;
        lib_bool settled = LIB_FALSE;
        lib_u32 stable_state_facts, stable_frame_facts;
        /* A valid original cursor is available before BIOS finishes painting.
           Observe quiescence before asserting that the idle guest stays idle. */
        do {
            assert(kvm_base_publisher_read_presentation(&fixture.publisher, first_run, &stable_sequence, &graphics));
            assert(!graphics);
            app_softpc_test_sleep_milliseconds(150u);
            if (kvm_base_publisher_copy_published_frame(&fixture.publisher, first_run, frame) &&
                frame->frame.sequence == stable_sequence &&
                kvm_base_publisher_read_presentation(&fixture.publisher, first_run, &observed, &graphics) &&
                !graphics && observed == stable_sequence) {
                settled = LIB_TRUE;
                break;
            }
        } while (app_softpc_test_clock_milliseconds() < deadline);
        assert(settled);
        stable_frame_facts = lib_atomic_u32_load_explicit(&completion_probe.frame_facts, LIB_MEMORY_ORDER_SEQ_CST);
        /* An unchanged text screen is not an executor heartbeat.  Repeated
           publication would flood the app control FIFO and starve Console
           raw input behind redundant frame completions. */
        app_softpc_test_sleep_milliseconds(150u);
        assert(kvm_base_publisher_copy_published_frame(&fixture.publisher, first_run, frame));
        assert(frame->frame.sequence == stable_sequence);
        assert(stable_frame_facts > 0);
        assert(lib_atomic_u32_load_explicit(&completion_probe.frame_facts, LIB_MEMORY_ORDER_SEQ_CST) ==
            stable_frame_facts);
        /* Executor paint callbacks are frame facts only. They must not create
           additional lifecycle completions while the machine stays running. */
        stable_state_facts = lib_atomic_u32_load_explicit(&completion_probe.state_facts, LIB_MEMORY_ORDER_SEQ_CST);
        app_softpc_test_sleep_milliseconds(150u);
        assert(lib_atomic_u32_load_explicit(&completion_probe.state_facts, LIB_MEMORY_ORDER_SEQ_CST) ==
            stable_state_facts);
    }
    /* Runtime owns copied frame production only.  Component existence and
       Console/Window selection belong to Emulator Session/UI,
       not a shared KVM target router. */
    /* Lifecycle policy is interpreted by the injected product control;
       this runtime unit directly proves the executor request/completion ABI. */
    assert(emulator_machine_pause(runtime));
    assert(integration_app_softpc_test_wait_state(runtime, EMULATOR_MACHINE_PAUSED, 5000u, 10u));
    assert(emulator_machine_set_removable_media(runtime, NULL, LIB_STORAGE_MEDIUM_OVERLAY));
    assert(emulator_machine_resume(runtime));
    assert(integration_app_softpc_test_wait_state(runtime, EMULATOR_MACHINE_RUNNING, 5000u, 10u));
    assert(emulator_machine_stop(runtime));
    assert(integration_app_softpc_test_wait_state(runtime, EMULATOR_MACHINE_STOPPED, 5000u, 10u));
    /* The preceding media test ejected the only boot device. Restore this
       fixture's program before testing a new cold run, not an empty BIOS boot. */
    assert(emulator_machine_set_removable_media(runtime, path, LIB_STORAGE_MEDIUM_OVERLAY));
    /* A monitor `start` after `stop` is a new cold run, not merely an
       accepted request.  Waiting for RUNNING catches a restart that reaches
       BIOS setup but never re-enters the executor. */
    assert(emulator_machine_start(runtime));
    assert(emulator_machine_run_generation(runtime) != first_run);
    assert(integration_app_softpc_test_wait_state(runtime, EMULATOR_MACHINE_RUNNING, 5000u, 10u));
    /* Reset is now one runtime command.  It hides its stop/start sequence
       and returns only once the new run has reached its public paused state. */
    assert(emulator_machine_reset(runtime));
    assert(integration_app_softpc_test_wait_state(runtime, EMULATOR_MACHINE_PAUSED, 5000u, 10u));
    assert(emulator_machine_resume(runtime));
    assert(integration_app_softpc_test_wait_state(runtime, EMULATOR_MACHINE_RUNNING, 5000u, 10u));
    assert(emulator_machine_stop(runtime));
    assert(integration_app_softpc_test_wait_state(runtime, EMULATOR_MACHINE_STOPPED, 5000u, 10u));
    assert(emulator_machine_set_removable_media(runtime, NULL, LIB_STORAGE_MEDIUM_OVERLAY));
    kvm_base_window_frame_release(frame); lib_release(frame);
    integration_app_softpc_test_machine_fixture_destroy(&fixture);
    assert(app_softpc_machine_destroy(machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_test_remove_image(path));
    return 0;
}
