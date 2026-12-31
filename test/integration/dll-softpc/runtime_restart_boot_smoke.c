#include "lib/types/atomic_interface.h"
#include "lib/types/memory_interface.h"
#include "machine_fixture.h"
#include "process_interface.h"

#include <stdio.h>

typedef struct integration_dll_softpc_test_runtime_frame_probe {
    lib_atomic_u32 last_sequence;
    lib_atomic_u32 last_generation;
} integration_dll_softpc_test_runtime_frame_probe;

#define INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "runtime restart boot check failed: %s at line %d\n", \
            #condition, __LINE__); \
        goto cleanup; \
    } \
} while (0)

/* These regions belong to the fixed image, not Windows in general. Include
   the active Program Manager title AND its initialized Main group's title. */
typedef struct integration_dll_softpc_test_runtime_caption {
    lib_u32 x, y, width, height, hash;
} integration_dll_softpc_test_runtime_caption;
static const integration_dll_softpc_test_runtime_caption integration_dll_softpc_test_program_manager = {252u, 56u, 116u, 52u, 0xdc71b0dfu};
static const integration_dll_softpc_test_runtime_caption integration_dll_softpc_test_run_dialog = {280u, 108u, 32u, 10u, 0xfd3f1585u};

static int integration_dll_softpc_test_frame_has_caption(const kvm_types_window_frame *frame, const integration_dll_softpc_test_runtime_caption *caption)
{
    const kvm_types_window_graphics_frame *image = frame->graphics;
    lib_u32 hash = 2166136261u;
    if (!image || image->width != 640u || image->height != 480u ||
        caption->x > image->width || caption->width > image->width - caption->x ||
        caption->y > image->height || caption->height > image->height - caption->y) return 0;
    for (lib_u32 y = caption->y; y < caption->y + caption->height; ++y)
        for (lib_u32 x = caption->x; x < caption->x + caption->width; ++x)
            hash = (hash ^ image->pixels[(lib_size)y * image->stride + x]) * 16777619u;
    return hash == caption->hash;
}

/* Poll metadata first. The copy still checks the generation and owns the final sequence. */
static int integration_dll_softpc_test_copy_new_frame(integration_dll_softpc_test_machine_fixture *fixture, kvm_types_window_frame_storage *frame)
{
    lib_u32 generation = emulator_machine_run_generation(fixture->machine);
    lib_u32 sequence;
    lib_bool graphics;
    return kvm_base_publisher_read_presentation(&fixture->publisher, generation, &sequence, &graphics) &&
        sequence != frame->frame.sequence &&
        kvm_base_publisher_copy_published_frame(&fixture->publisher, generation, frame);
}

static int integration_dll_softpc_test_wait_for_caption(integration_dll_softpc_test_machine_fixture *fixture, const integration_dll_softpc_test_runtime_caption *caption)
{
    kvm_types_window_frame_storage frame = {0};
    lib_u64 deadline = dll_softpc_test_clock_milliseconds() + 15000u;
    int matched = 0;
    do {
        if (emulator_machine_state_get(fixture->machine) != EMULATOR_MACHINE_RUNNING) break;
        if (integration_dll_softpc_test_copy_new_frame(fixture, &frame) && integration_dll_softpc_test_frame_has_caption(&frame.frame, caption)) {
            matched = 1;
            break;
        }
        dll_softpc_test_sleep_milliseconds(10u);
    } while (dll_softpc_test_clock_milliseconds() < deadline);
    if (!matched) fprintf(stderr, "caption not ready: %u,%u %ux%u hash=%08x\n",
        caption->x, caption->y, caption->width, caption->height, caption->hash);
    kvm_base_window_frame_release(&frame);
    return matched;
}

static void integration_dll_softpc_test_receive_frame(void *opaque, lib_u32 sequence, lib_bool graphics,
    lib_u32 run_generation)
{
    integration_dll_softpc_test_runtime_frame_probe *probe = (integration_dll_softpc_test_runtime_frame_probe *)opaque;
    (void)graphics;
    if (probe == NULL) return;
    lib_atomic_u32_store_explicit(&probe->last_sequence, sequence, LIB_MEMORY_ORDER_SEQ_CST);
    lib_atomic_u32_store_explicit(&probe->last_generation, run_generation, LIB_MEMORY_ORDER_SEQ_CST);
}

static int integration_dll_softpc_test_wait_for_frame_of_run(const integration_dll_softpc_test_runtime_frame_probe *probe,
    lib_u32 run_generation, lib_u32 after_sequence)
{
    lib_u64 deadline = dll_softpc_test_clock_milliseconds() + 10000u;
    do {
        lib_u32 sequence = lib_atomic_u32_load_explicit(&probe->last_sequence, LIB_MEMORY_ORDER_SEQ_CST);
        lib_u32 generation = lib_atomic_u32_load_explicit(&probe->last_generation, LIB_MEMORY_ORDER_SEQ_CST);
        if (generation == run_generation && sequence > after_sequence)
            return 1;
        dll_softpc_test_sleep_milliseconds(10u);
    } while (dll_softpc_test_clock_milliseconds() < deadline);
    return 0;
}

/* This test consumes the copied runtime snapshot, never the original video
 * surface.  A real command prompt is the owner-observed post-BIOS fact for
 * this installed image; CS merely leaving F000 is not an adequate proxy. */
static int integration_dll_softpc_test_frame_has_dos_prompt(const kvm_types_window_frame *frame)
{
    lib_u32 row;

    if (frame == NULL || frame->text == LIB_NULL || frame->graphics != LIB_NULL)
        return 0;
    for (row = 0u; row < frame->text->text_rows; ++row) {
        const kvm_types_text_cell *line = &frame->text->cells[(lib_size)row * frame->text->stride];
        lib_u32 column;

        for (column = 0u; column + 3u < frame->text->text_columns; ++column) {
            if (((lib_u8)kvm_base_text_symbol(line[column]) == 'C' || (lib_u8)kvm_base_text_symbol(line[column]) == 'c') &&
                (lib_u8)kvm_base_text_symbol(line[column + 1u]) == ':' && (lib_u8)kvm_base_text_symbol(line[column + 2u]) == '\\' &&
                (lib_u8)kvm_base_text_symbol(line[column + 3u]) == '>')
                return 1;
        }
    }
    return 0;
}

static void integration_dll_softpc_test_report_last_frame(integration_dll_softpc_test_machine_fixture *fixture)
{
    static kvm_types_window_frame_storage frame;
    lib_u32 row;

    if (!integration_dll_softpc_test_copy_current_frame(fixture, &frame)) return;
    if (frame.frame.graphics != LIB_NULL) {
        const kvm_types_window_graphics_frame *image = frame.frame.graphics;
        fprintf(stderr, "last frame: graphics=%ux%u sequence=%lu\n",
            image->width, image->height, (unsigned long)frame.frame.sequence);
        FILE *file = fopen("restart-failure.ppm", "wb");
        if (file != NULL) {
            fprintf(file, "P6\n%u %u\n255\n", image->width, image->height);
            for (lib_u32 y = 0; y < image->height; ++y)
                for (lib_u32 x = 0; x < image->width; ++x) {
                    lib_u32 pixel = image->pixels[(lib_size)y * image->stride + x];
                    const unsigned char rgb[] = {
                        (unsigned char)(pixel >> 16), (unsigned char)(pixel >> 8),
                        (unsigned char)pixel };
                    (void)fwrite(rgb, 1, sizeof(rgb), file);
                }
            (void)fclose(file);
        }
        return;
    }
    const kvm_types_text_frame *text = frame.frame.text;
    fprintf(stderr, "last frame: text=%ux%u sequence=%lu\n",
        text->text_columns, text->text_rows, (unsigned long)frame.frame.sequence);
    for (row = 0u; row < text->text_rows; ++row) {
        for (lib_u32 column = 0u; column < text->text_columns; ++column) {
            lib_u8 c = (lib_u8)kvm_base_text_symbol(text->cells[(lib_size)row * text->stride + column]);
            fputc(c >= 0x20u && c < 0x7fu ? c : ' ', stderr);
        }
        fputc('\n', stderr);
    }
}

static int integration_dll_softpc_test_wait_for_dos_prompt(integration_dll_softpc_test_machine_fixture *fixture, lib_u32 timeout_ms)
{
    static kvm_types_window_frame_storage frame;
    lib_u64 deadline = dll_softpc_test_clock_milliseconds() + timeout_ms;

    do {
        if (integration_dll_softpc_test_copy_new_frame(fixture, &frame) && integration_dll_softpc_test_frame_has_dos_prompt(&frame.frame))
            return 1;
        dll_softpc_test_sleep_milliseconds(10u);
    } while (dll_softpc_test_clock_milliseconds() < deadline);
    return 0;
}

static int integration_dll_softpc_test_run_reaches_post_bios(integration_dll_softpc_test_machine_fixture *fixture,
    integration_dll_softpc_test_runtime_frame_probe *probe, lib_u32 run_generation,
    lib_u32 prior_sequence)
{
    emulator_machine *runtime = fixture->machine;
    if (!integration_dll_softpc_test_wait_state(runtime, EMULATOR_MACHINE_RUNNING, 10000u, 10u)) goto failed;
    /* This is deliberately stronger than an executor/IP check: a new cold
     * run must commit a copied frame tagged with its own run generation.
     * Otherwise the product layer could retain the previous run's surface
     * and make a live VM look stalled after `pause -> stop -> start`. */
    if (!integration_dll_softpc_test_wait_for_frame_of_run(probe, run_generation, prior_sequence)) goto failed;
    /* No test-side wake-up: every boot must reach its normal DOS command
     * prompt under the ordinary executor clock within the product's ten
     * second expectation. */
    return integration_dll_softpc_test_wait_for_dos_prompt(fixture, 10000u);

failed:
    fprintf(stderr, "runtime restart boot check failed: run=%lu state=%d\n",
        (unsigned long)run_generation, (int)emulator_machine_state_get(runtime));
    integration_dll_softpc_test_report_last_frame(fixture);
    return 0;
}

static int integration_dll_softpc_test_send_key(emulator_machine *runtime, lib_u32 key, lib_u32 scan, int down)
{
    kvm_types_input_event event = { 0 };
    event.type = KVM_TYPES_EVENT_KEY;
    event.data.key.key = key;
    event.data.key.scan_code = scan;
    event.data.key.pressed = down != 0;
    lib_status status = emulator_machine_enqueue_input(runtime, &event);
    if (status != LIB_STATUS_OK)
        fprintf(stderr, "input scan=%02x down=%d status=%d\n", scan, down, status);
    return status == LIB_STATUS_OK;
}

static int integration_dll_softpc_test_tap_key(emulator_machine *runtime, lib_u32 key, lib_u32 scan, unsigned delay_ms)
{
    if (!integration_dll_softpc_test_send_key(runtime, key, scan, 1) || !integration_dll_softpc_test_send_key(runtime, key, scan, 0))
        return 0;
    dll_softpc_test_sleep_milliseconds(delay_ms);
    return 1;
}

/* The installed PIF starts on row 13. CLS moves its prompt to row 1.
   A mode change alone can precede both the prompt and the DOS palette. */
typedef struct integration_dll_softpc_test_echo {
    const char *text;
    lib_u32 width, hash;
} integration_dll_softpc_test_echo;

static int integration_dll_softpc_test_pif_ready(const kvm_types_window_frame *frame, int graphics, lib_u32 row,
    const integration_dll_softpc_test_echo *echo)
{
    if (graphics) {
        static const integration_dll_softpc_test_runtime_caption title = {252u, 4u, 116u, 16u, 0x40af62c5u};
        const integration_dll_softpc_test_runtime_caption prompt = {7u, 24u + row * 12u, 88u, 10u, 0xddf72305u};
        if (!integration_dll_softpc_test_frame_has_caption(frame, &title) ||
            !integration_dll_softpc_test_frame_has_caption(frame, &prompt)) return 0;
        if (!echo) return 1;
        const integration_dll_softpc_test_runtime_caption cells = {95u, prompt.y, 8u * echo->width, 10u, echo->hash};
        return integration_dll_softpc_test_frame_has_caption(frame, &cells);
    }

    static const char prompt[] = "C:\\WINDOWS>";
    if (!frame->text || frame->graphics) return 0;
    const kvm_types_text_frame *text = frame->text;
    if (row >= text->text_rows || text->text_columns < sizeof(prompt) - 1u + (echo ? echo->width : 0u) ||
        text->text_palette[7] != 0xa8a8a8u || text->text_palette[15] != 0xfcfcfcu) return 0;
    const kvm_types_text_cell *line = text->cells + (lib_size)row * text->stride;
    for (lib_u32 x = 0; x < sizeof(prompt) - 1u; ++x)
        if ((lib_u8)kvm_base_text_symbol(line[x]) != (lib_u32)prompt[x]) return 0;
    if (echo)
        for (lib_u32 x = 0; x < echo->width; ++x)
            if ((lib_u8)kvm_base_text_symbol(line[sizeof(prompt) - 1u + x]) != (lib_u32)echo->text[x]) return 0;
    return 1;
}

static int integration_dll_softpc_test_wait_for_mode(integration_dll_softpc_test_machine_fixture *fixture, kvm_types_window_frame_storage *frame,
    int graphics, lib_u32 prompt_row, int wait_for_blink, const integration_dll_softpc_test_echo *echo)
{
    int cursor_seen = 0;
    lib_u32 after = frame->frame.sequence;
    lib_u64 deadline = dll_softpc_test_clock_milliseconds() + 10000u;
    do {
        if (emulator_machine_state_get(fixture->machine) != EMULATOR_MACHINE_RUNNING) break;
        if (integration_dll_softpc_test_copy_new_frame(fixture, frame) && frame->frame.sequence > after) {
            after = frame->frame.sequence;
            int ready = prompt_row ? integration_dll_softpc_test_pif_ready(&frame->frame, graphics, prompt_row, echo) : frame->frame.graphics != NULL;
            if (!ready) cursor_seen = 0;
            else if (!wait_for_blink) return 1;
            else {
                /* The installed DOS window blinks its underline below the first input cell. */
                const kvm_types_window_graphics_frame *image = frame->frame.graphics;
                int visible = image->pixels[(34u + 12u * prompt_row) * image->stride + 96u] != 0u;
                if (cursor_seen && !visible) return 1;
                cursor_seen = visible;
            }
        }
        dll_softpc_test_sleep_milliseconds(10u);
    } while (dll_softpc_test_clock_milliseconds() < deadline);
    fprintf(stderr, "waiting for graphics=%d row=%u after=%u latest=%u state=%d\n",
        graphics, prompt_row, after, frame->frame.sequence, emulator_machine_state_get(fixture->machine));
    if (!graphics && frame->frame.text != LIB_NULL)
        fprintf(stderr, "fullscreen palette: gray=%06x white=%06x\n",
            frame->frame.text->text_palette[7],
            frame->frame.text->text_palette[15]);
    return 0;
}

/* Only word interiors may run faster. Keep the handoff delay after the final key. */
static int integration_dll_softpc_test_type_text(emulator_machine *runtime, const char *text, unsigned interval_ms)
{
    static const lib_u32 scans[] = {
        0x1e, 0x30, 0x2e, 0x20, 0x12, 0x21, 0x22, 0x23, 0x17,
        0x24, 0x25, 0x26, 0x32, 0x31, 0x18, 0x19, 0x10, 0x13,
        0x1f, 0x14, 0x16, 0x2f, 0x11, 0x2d, 0x15, 0x2c
    };
    for (; *text; ++text) {
        lib_u32 key = (lib_u32)*text;
        if (*text != '.' && (*text < 'A' || *text > 'Z')) return 0;
        lib_u32 scan = *text == '.' ? 0x34u : scans[*text - 'A'];
        if (!integration_dll_softpc_test_tap_key(runtime, key, scan, text[1] ? interval_ms : 50u)) return 0;
    }
    return 1;
}

static int integration_dll_softpc_test_enter_windows(integration_dll_softpc_test_machine_fixture *fixture)
{
    emulator_machine *runtime = fixture->machine;
    return integration_dll_softpc_test_type_text(runtime, "WIN", 10u) &&
        integration_dll_softpc_test_tap_key(runtime, LIB_KEY_ENTER, 0x1c, 50u) &&
        integration_dll_softpc_test_wait_for_caption(fixture, &integration_dll_softpc_test_program_manager);
}

static int integration_dll_softpc_test_alt_key(integration_dll_softpc_test_machine_fixture *fixture,
    kvm_types_window_frame_storage *frame, lib_u32 key, lib_u32 scan, int graphics, lib_u32 row)
{
    emulator_machine *runtime = fixture->machine;
    if (!integration_dll_softpc_test_send_key(runtime, LIB_KEY_ALT, 0x38, 1)) return 0;
    int ok = integration_dll_softpc_test_tap_key(runtime, key, scan, 50u);
    /* Keep Alt across the PIF handoff, including the target window's cursor cycle. */
    if (ok && row) ok = integration_dll_softpc_test_wait_for_mode(fixture, frame, graphics, row, graphics, NULL);
    return integration_dll_softpc_test_send_key(runtime, LIB_KEY_ALT, 0x38, 0) && ok;
}

static int integration_dll_softpc_test_prompt_roundtrip(integration_dll_softpc_test_machine_fixture *fixture, int windowed)
{
    emulator_machine *runtime = fixture->machine;
    kvm_types_window_frame_storage *frame = lib_allocate_zero(1u, sizeof(*frame));
    int succeeded = 0;
    unsigned stage = 0u;
    const char *operation = "launch";
    if (frame == NULL) return 0;
    /* Program Manager File/Run, through the ordinary machine input queue. */
    if (!integration_dll_softpc_test_alt_key(fixture, frame, 'F', 0x21, 0, 0) || !integration_dll_softpc_test_tap_key(runtime, 'R', 0x13, 50u)) goto done;
    if (!integration_dll_softpc_test_wait_for_caption(fixture, &integration_dll_softpc_test_run_dialog)) goto done;
    if (!integration_dll_softpc_test_copy_current_frame(fixture, frame) ||
        !integration_dll_softpc_test_type_text(runtime, windowed ? "DOSPMPTW.PIF" : "DOSPRMPT.PIF", 10u) ||
        !integration_dll_softpc_test_tap_key(runtime, LIB_KEY_ENTER, 0x1c, 50u)) goto done;
    stage = 1u;
    operation = "initial prompt";
    if (!integration_dll_softpc_test_wait_for_mode(fixture, frame, windowed, 13u, 0, NULL)) goto done;
    /* Each PIF leaves its initial mode and returns after CLS changed the row. */
    for (unsigned i = 0; i < 2u; ++i) {
        stage = 2u + i;
        int graphics = i ? windowed : !windowed;
        lib_u32 row = i ? 1u : 13u;
        operation = "Alt+Enter handoff";
        if (!integration_dll_softpc_test_alt_key(fixture, frame, LIB_KEY_ENTER, 0x1c, graphics, row)) goto done;

        /* Require the command and its result on distinct frames. A prompt
           prefix alone survives dropped input and an unexecuted CLS. */
        static const integration_dll_softpc_test_echo first = {"c", 1u, 0xa6394005u};
        static const integration_dll_softpc_test_echo cls = {"cls", 3u, 0xca3d6105u};
        static const integration_dll_softpc_test_echo cleared = {"   ", 3u, 0x8261a685u};
        operation = "CLS echo";
        if (!integration_dll_softpc_test_type_text(runtime, "C", 50u)) goto done;
        if (!i && graphics && !integration_dll_softpc_test_wait_for_mode(fixture, frame, graphics, row, 0, &first)) goto done;
        if (!integration_dll_softpc_test_type_text(runtime, "LS", 50u) ||
            !integration_dll_softpc_test_wait_for_mode(fixture, frame, graphics, row, 0, &cls)) goto done;
        operation = "CLS completion";
        if (!integration_dll_softpc_test_tap_key(runtime, LIB_KEY_ENTER, 0x1c, 50u) ||
            !integration_dll_softpc_test_wait_for_mode(fixture, frame, graphics, 1u, 0, &cleared)) goto done;
    }
    static const integration_dll_softpc_test_echo exit_echo = {"exit", 4u, 0x33688645u};
    operation = "EXIT echo";
    if (!integration_dll_softpc_test_type_text(runtime, "EXIT", 10u) ||
        !integration_dll_softpc_test_wait_for_mode(fixture, frame, windowed, 1u, 0, &exit_echo) ||
        !integration_dll_softpc_test_tap_key(runtime, LIB_KEY_ENTER, 0x1c, 50u)) goto done;
    stage = 4u;
    operation = "desktop";
    if (!integration_dll_softpc_test_wait_for_mode(fixture, frame, 1, 0u, 0, NULL)) goto done;
    if (!integration_dll_softpc_test_wait_for_caption(fixture, &integration_dll_softpc_test_program_manager)) goto done;
    succeeded = 1;
done:
    if (!succeeded) {
        fprintf(stderr, "prompt roundtrip windowed=%d stage=%u operation=%s\n", windowed, stage, operation);
        integration_dll_softpc_test_report_last_frame(fixture);
    }
    kvm_base_window_frame_release(frame); lib_release(frame);
    return succeeded;
}

int main(void)
{
    dll_softpc_machine_options options = { 0 };
    dll_softpc_machine *machine = NULL;
    integration_dll_softpc_test_machine_fixture fixture = { 0 };
    emulator_machine *runtime;
    lib_u32 generation;
    lib_u32 sequence;
    int result = 1;
    integration_dll_softpc_test_runtime_frame_probe frame_probe = { 0 };

    {
        /* Keep the old row-80 address in bounds as a false-positive control. */
        kvm_types_text_cell cells[96] = {0};
        kvm_types_text_frame text = {.text_columns = 4u, .text_rows = 2u,
            .stride = 6u, .capacity = 96u, .cells = cells};
        kvm_types_window_frame frame = {.text = &text};
        for (unsigned i = 0; i < 4u; ++i) cells[6u + i] = kvm_base_text_glyph("C:\\>"[i], 0);
        INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(integration_dll_softpc_test_frame_has_dos_prompt(&frame));
        INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(!integration_dll_softpc_test_frame_has_caption(&frame, &integration_dll_softpc_test_program_manager));
        for (unsigned i = 0; i < 4u; ++i) {
            cells[6u + i] = kvm_base_text_glyph(0u, 0);
            cells[80u + i] = kvm_base_text_glyph("C:\\>"[i], 0);
        }
        INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(!integration_dll_softpc_test_frame_has_dos_prompt(&frame));
    }
    options.hard_disk_path = SOFTPC_TEST_RESTART_BOOT_IMAGE;
    options.memory_bytes = 16u * 1024u * 1024u;
    options.floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    options.hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(dll_softpc_machine_create(&options, &machine) == DLL_SOFTPC_MACHINE_OK);
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(integration_dll_softpc_test_machine_fixture_create(machine, &fixture));
    runtime = fixture.machine;
    emulator_machine_set_frame_sink(runtime, integration_dll_softpc_test_receive_frame, &frame_probe);

    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(emulator_machine_start(runtime));
    generation = emulator_machine_run_generation(runtime);
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(generation != 0u);
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(integration_dll_softpc_test_run_reaches_post_bios(&fixture, &frame_probe,
        generation, 0u));
    {
        lib_u64 before, after;
        /* A copied prompt alone cannot prove idle: a busy CCPU can draw it.
           Allow the original heuristic to settle, then bound CPU time, not
           host speed. 25 percent leaves generous CI margin above idle. */
        dll_softpc_test_sleep_milliseconds(1000u);
        INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(integration_dll_softpc_test_process_cpu_100ns(&before));
        dll_softpc_test_sleep_milliseconds(2000u);
        INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(integration_dll_softpc_test_process_cpu_100ns(&after));
        fprintf(stderr, "DOS idle CPU: %.2f ms over 2000 ms\n",
            (double)(after - before) / 10000.0);
        INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(after - before < 5000000u);
        INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(emulator_machine_state_get(runtime) == EMULATOR_MACHINE_RUNNING);
    }
    sequence = lib_atomic_u32_load_explicit(&frame_probe.last_sequence, LIB_MEMORY_ORDER_SEQ_CST);

    /* Restart from paused DOS here and from running Windows below. */
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(emulator_machine_pause(runtime));
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(integration_dll_softpc_test_wait_state(runtime, EMULATOR_MACHINE_PAUSED, 10000u, 10u));
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(emulator_machine_stop(runtime));
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(integration_dll_softpc_test_wait_state(runtime, EMULATOR_MACHINE_STOPPED, 10000u, 10u));
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(emulator_machine_start(runtime));
    generation = emulator_machine_run_generation(runtime);
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(generation != 0u);
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(integration_dll_softpc_test_run_reaches_post_bios(&fixture, &frame_probe,
        generation, sequence));
    sequence = lib_atomic_u32_load_explicit(&frame_probe.last_sequence, LIB_MEMORY_ORDER_SEQ_CST);

    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(integration_dll_softpc_test_enter_windows(&fixture));
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(integration_dll_softpc_test_prompt_roundtrip(&fixture, 0));
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(integration_dll_softpc_test_prompt_roundtrip(&fixture, 1));
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(emulator_machine_stop(runtime));
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(integration_dll_softpc_test_wait_state(runtime, EMULATOR_MACHINE_STOPPED, 10000u, 10u));
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(emulator_machine_start(runtime));
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(integration_dll_softpc_test_run_reaches_post_bios(&fixture, &frame_probe,
        emulator_machine_run_generation(runtime), sequence));
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(emulator_machine_stop(runtime));
    INTEGRATION_DLL_SOFTPC_TEST_REQUIRE(integration_dll_softpc_test_wait_state(runtime, EMULATOR_MACHINE_STOPPED, 10000u, 10u));
    result = 0;
cleanup:
    integration_dll_softpc_test_machine_fixture_destroy(&fixture);
    dll_softpc_machine_destroy(machine);
    return result;
}
