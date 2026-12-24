#include "lib/types/memory_interface.h"
#include "machine_fixture.h"

#include <stdio.h>

#ifdef _WIN32
#include <windows.h>

typedef struct runtime_frame_probe {
    volatile LONG last_sequence;
    volatile LONG last_generation;
    volatile LONG frame_count;
} runtime_frame_probe;

#define REQUIRE(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "runtime restart boot check failed: %s at line %d\n", \
            #condition, __LINE__); \
        goto cleanup; \
    } \
} while (0)

/* These regions belong to the fixed image, not Windows in general. Include
   the active Program Manager title AND its initialized Main group's title. */
typedef struct runtime_caption {
    lib_u32 x, y, width, height, hash;
} runtime_caption;
static const runtime_caption program_manager = {252u, 56u, 116u, 52u, 0xdc71b0dfu};
static const runtime_caption run_dialog = {280u, 108u, 32u, 10u, 0xfd3f1585u};

static int frame_has_caption(const kvm_types_window_frame *frame, const runtime_caption *caption)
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

static int wait_for_caption(softpc_machine_fixture *fixture, const runtime_caption *caption)
{
    kvm_types_window_frame_storage frame = {0};
    lib_u64 deadline = softpc_test_clock_milliseconds() + 15000u;
    int matched = 0;
    do {
        if (emulator_machine_state_get(fixture->machine) != EMULATOR_MACHINE_RUNNING) break;
        if (softpc_test_copy_current_frame(fixture, &frame) && frame_has_caption(&frame.frame, caption)) {
            matched = 1;
            break;
        }
        softpc_test_sleep_milliseconds(10u);
    } while (softpc_test_clock_milliseconds() < deadline);
    if (!matched) fprintf(stderr, "caption not ready: %u,%u %ux%u hash=%08x\n",
        caption->x, caption->y, caption->width, caption->height, caption->hash);
    kvm_base_window_frame_release(&frame);
    return matched;
}

static ULONGLONG cpu_ticks(const FILETIME *kernel, const FILETIME *user)
{
    return (((ULONGLONG)kernel->dwHighDateTime << 32) | kernel->dwLowDateTime) +
        (((ULONGLONG)user->dwHighDateTime << 32) | user->dwLowDateTime);
}

static void receive_frame(void *opaque, lib_u32 sequence, lib_bool graphics,
    lib_u32 run_generation)
{
    runtime_frame_probe *probe = (runtime_frame_probe *)opaque;
    (void)graphics;
    if (probe == NULL) return;
    InterlockedExchange(&probe->last_sequence, (LONG)sequence);
    InterlockedExchange(&probe->last_generation, (LONG)run_generation);
    InterlockedIncrement(&probe->frame_count);
}

static int wait_for_frame_of_run(const runtime_frame_probe *probe,
    lib_u32 run_generation, lib_u32 after_sequence)
{
    lib_u64 deadline = softpc_test_clock_milliseconds() + 10000u;
    do {
        lib_u32 sequence = (lib_u32)InterlockedCompareExchange(
            (volatile LONG *)&probe->last_sequence, 0, 0);
        lib_u32 generation = (lib_u32)InterlockedCompareExchange(
            (volatile LONG *)&probe->last_generation, 0, 0);
        if (generation == run_generation && sequence > after_sequence)
            return 1;
        softpc_test_sleep_milliseconds(10u);
    } while (softpc_test_clock_milliseconds() < deadline);
    return 0;
}

/* This test consumes the copied runtime snapshot, never the original video
 * surface.  A real command prompt is the owner-observed post-BIOS fact for
 * this installed image; CS merely leaving F000 is not an adequate proxy. */
static int frame_has_dos_prompt(const kvm_types_window_frame *frame)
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

static void report_last_frame(softpc_machine_fixture *fixture)
{
    static kvm_types_window_frame_storage frame;
    lib_u32 row;

    if (!softpc_test_copy_current_frame(fixture, &frame)) return;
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

static int wait_for_dos_prompt(softpc_machine_fixture *fixture, DWORD timeout_ms)
{
    static kvm_types_window_frame_storage frame;
    lib_u64 deadline = softpc_test_clock_milliseconds() + timeout_ms;

    do {
        if (softpc_test_copy_current_frame(fixture, &frame) && frame_has_dos_prompt(&frame.frame))
            return 1;
        softpc_test_sleep_milliseconds(10u);
    } while (softpc_test_clock_milliseconds() < deadline);
    return 0;
}

static int run_reaches_post_bios(softpc_machine_fixture *fixture,
    runtime_frame_probe *probe, lib_u32 run_generation,
    lib_u32 prior_sequence)
{
    emulator_machine *runtime = fixture->machine;
    if (!softpc_test_wait_state(runtime, EMULATOR_MACHINE_RUNNING, 10000u, 10u)) goto failed;
    /* This is deliberately stronger than an executor/IP check: a new cold
     * run must commit a copied frame tagged with its own run generation.
     * Otherwise the product layer could retain the previous run's surface
     * and make a live VM look stalled after `pause -> stop -> start`. */
    if (!wait_for_frame_of_run(probe, run_generation, prior_sequence)) goto failed;
    /* No test-side wake-up: every boot must reach its normal DOS command
     * prompt under the ordinary executor clock within the product's ten
     * second expectation. */
    return wait_for_dos_prompt(fixture, 10000u);

failed:
    fprintf(stderr, "runtime restart boot check failed: run=%lu state=%d\n",
        (unsigned long)run_generation, (int)emulator_machine_state_get(runtime));
    report_last_frame(fixture);
    return 0;
}

static int send_key(emulator_machine *runtime, lib_u32 key, lib_u32 scan, int down)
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

static int tap_key(emulator_machine *runtime, lib_u32 key, lib_u32 scan)
{
    if (!send_key(runtime, key, scan, 1) || !send_key(runtime, key, scan, 0))
        return 0;
    softpc_test_sleep_milliseconds(50u);
    return 1;
}

/* The installed PIF starts on row 13. CLS moves its prompt to row 1.
   A mode change alone can precede both the prompt and the DOS palette. */
static int pif_ready(const kvm_types_window_frame *frame, int graphics, lib_u32 row)
{
    if (graphics) {
        static const runtime_caption title = {252u, 4u, 116u, 16u, 0x40af62c5u};
        const runtime_caption prompt = {7u, 24u + row * 12u, 88u, 10u, 0xddf72305u};
        return frame_has_caption(frame, &title) && frame_has_caption(frame, &prompt);
    }

    static const char prompt[] = "C:\\WINDOWS>";
    if (!frame->text || frame->graphics) return 0;
    const kvm_types_text_frame *text = frame->text;
    if (row >= text->text_rows || text->text_columns < sizeof(prompt) - 1u ||
        text->text_palette[7] != 0xa8a8a8u || text->text_palette[15] != 0xfcfcfcu) return 0;
    const kvm_types_text_cell *line = text->cells + (lib_size)row * text->stride;
    for (lib_u32 x = 0; x < sizeof(prompt) - 1u; ++x)
        if ((lib_u8)kvm_base_text_symbol(line[x]) != (lib_u32)prompt[x]) return 0;
    return 1;
}

static int wait_for_mode(softpc_machine_fixture *fixture, kvm_types_window_frame_storage *frame,
    int graphics, lib_u32 prompt_row)
{
    lib_u32 after = frame->frame.sequence;
    lib_u64 deadline = softpc_test_clock_milliseconds() + 10000u;
    do {
        if (emulator_machine_state_get(fixture->machine) != EMULATOR_MACHINE_RUNNING) break;
        if (softpc_test_copy_current_frame(fixture, frame) && frame->frame.sequence > after &&
            (prompt_row ? pif_ready(&frame->frame, graphics, prompt_row) : frame->frame.graphics != NULL))
            return 1;
        softpc_test_sleep_milliseconds(10u);
    } while (softpc_test_clock_milliseconds() < deadline);
    fprintf(stderr, "waiting for graphics=%d row=%u after=%u latest=%u state=%d\n",
        graphics, prompt_row, after, frame->frame.sequence, emulator_machine_state_get(fixture->machine));
    if (!graphics && frame->frame.text != LIB_NULL)
        fprintf(stderr, "fullscreen palette: gray=%06x white=%06x\n",
            frame->frame.text->text_palette[7],
            frame->frame.text->text_palette[15]);
    return 0;
}

static int type_command(emulator_machine *runtime, const char *text)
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
        if (!tap_key(runtime, key, scan)) return 0;
    }
    return tap_key(runtime, LIB_KEY_ENTER, 0x1c);
}

static int enter_windows(softpc_machine_fixture *fixture)
{
    emulator_machine *runtime = fixture->machine;
    const lib_u32 keys[] = { 'W', 'I', 'N', LIB_KEY_ENTER };
    const lib_u32 scans[] = { 0x11u, 0x17u, 0x31u, 0x1cu };
    for (unsigned i = 0; i < 4u; ++i) {
        if (!send_key(runtime, keys[i], scans[i], 1) ||
            !send_key(runtime, keys[i], scans[i], 0)) return 0;
    }
    return wait_for_caption(fixture, &program_manager);
}

static int alt_key(emulator_machine *runtime, lib_u32 key, lib_u32 scan)
{
    return send_key(runtime, LIB_KEY_ALT, 0x38, 1) &&
        tap_key(runtime, key, scan) && send_key(runtime, LIB_KEY_ALT, 0x38, 0);
}

static int prompt_roundtrip(softpc_machine_fixture *fixture, int windowed)
{
    emulator_machine *runtime = fixture->machine;
    kvm_types_window_frame_storage *frame = lib_allocate_zero(1u, sizeof(*frame));
    int succeeded = 0;
    unsigned stage = 0u;
    const char *operation = "launch";
    if (frame == NULL) return 0;
    /* Program Manager File/Run, through the ordinary machine input queue. */
    if (!alt_key(runtime, 'F', 0x21) || !tap_key(runtime, 'R', 0x13)) goto done;
    if (!wait_for_caption(fixture, &run_dialog)) goto done;
    if (!softpc_test_copy_current_frame(fixture, frame) ||
        !type_command(runtime, windowed ? "DOSPMPTW.PIF" : "DOSPRMPT.PIF")) goto done;
    stage = 1u;
    operation = "initial prompt";
    if (!wait_for_mode(fixture, frame, windowed, 13u)) goto done;
    for (unsigned i = 0; i < 6u; ++i) {
        stage = 2u + i;
        operation = "copy frame";
        if (!softpc_test_copy_current_frame(fixture, frame)) goto done;
        operation = "Alt+Enter";
        if (!alt_key(runtime, LIB_KEY_ENTER, 0x1c)) goto done;
        operation = "mode/prompt";
        if (!wait_for_mode(fixture, frame, windowed ^ ((i & 1u) == 0u), i ? 1u : 13u)) goto done;
        operation = "CLS";
        if (i == 0u && !windowed) {
            /* The initial text-to-window transition can still reorder the
               first two scans after the prompt appears. Wait for DOS echo. */
            static const runtime_caption echo_c = {95u, 180u, 8u, 10u, 0xa6394005u};
            if (!tap_key(runtime, 'C', 0x2e) || !wait_for_caption(fixture, &echo_c) ||
                !type_command(runtime, "LS")) goto done;
        } else if (!type_command(runtime, "CLS")) goto done;
    }
    operation = "exit";
    if (!softpc_test_copy_current_frame(fixture, frame) ||
        !type_command(runtime, "EXIT")) goto done;
    stage = 8u;
    operation = "desktop";
    if (!wait_for_mode(fixture, frame, 1, 0u)) goto done;
    if (!wait_for_caption(fixture, &program_manager)) goto done;
    succeeded = 1;
done:
    if (!succeeded) {
        fprintf(stderr, "prompt roundtrip windowed=%d stage=%u operation=%s\n", windowed, stage, operation);
        report_last_frame(fixture);
    }
    kvm_base_window_frame_release(frame); lib_release(frame);
    return succeeded;
}

int main(void)
{
    softpc_machine_options options = { 0 };
    softpc_machine *machine = NULL;
    softpc_machine_fixture fixture = { 0 };
    emulator_machine *runtime;
    lib_u32 generation;
    lib_u32 sequence;
    unsigned int cycle;
    int result = 1;
    runtime_frame_probe frame_probe = { 0 };

    {
        /* Keep the old row-80 address in bounds as a false-positive control. */
        kvm_types_text_cell cells[96] = {0};
        kvm_types_text_frame text = {.text_columns = 4u, .text_rows = 2u,
            .stride = 6u, .capacity = 96u, .cells = cells};
        kvm_types_window_frame frame = {.text = &text};
        for (unsigned i = 0; i < 4u; ++i) cells[6u + i] = kvm_base_text_glyph("C:\\>"[i], 0);
        REQUIRE(frame_has_dos_prompt(&frame));
        REQUIRE(!frame_has_caption(&frame, &program_manager));
        for (unsigned i = 0; i < 4u; ++i) {
            cells[6u + i] = kvm_base_text_glyph(0u, 0);
            cells[80u + i] = kvm_base_text_glyph("C:\\>"[i], 0);
        }
        REQUIRE(!frame_has_dos_prompt(&frame));
    }
    options.hard_disk_path = SOFTPC_TEST_RESTART_BOOT_IMAGE;
    options.memory_bytes = 16u * 1024u * 1024u;
    options.floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    options.hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    REQUIRE(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    REQUIRE(softpc_machine_fixture_create(machine, &fixture));
    runtime = fixture.machine;
    emulator_machine_set_frame_sink(runtime, receive_frame, &frame_probe);

    REQUIRE(emulator_machine_start(runtime));
    generation = emulator_machine_run_generation(runtime);
    REQUIRE(generation != 0u);
    REQUIRE(run_reaches_post_bios(&fixture, &frame_probe,
        generation, 0u));
    {
        FILETIME created, exited, kernel, user;
        ULONGLONG before;
        /* A copied prompt alone cannot prove idle: a busy CCPU can draw it.
           Allow the original heuristic to settle, then bound CPU time, not
           host speed. 25 percent leaves generous CI margin above idle. */
        softpc_test_sleep_milliseconds(1000u);
        REQUIRE(GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user));
        before = cpu_ticks(&kernel, &user);
        softpc_test_sleep_milliseconds(2000u);
        REQUIRE(GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user));
        fprintf(stderr, "DOS idle CPU: %.2f ms over 2000 ms\n",
            (double)(cpu_ticks(&kernel, &user) - before) / 10000.0);
        REQUIRE(cpu_ticks(&kernel, &user) - before < 5000000u);
        REQUIRE(emulator_machine_state_get(runtime) == EMULATOR_MACHINE_RUNNING);
    }
    sequence = (lib_u32)InterlockedCompareExchange(
        &frame_probe.last_sequence, 0, 0);

    /* Monitor `stop` normally arrives after pause has returned Current
       Console to the cooked monitor.  Repeat that exact public path: reset
       bugs often appear only after one or more prior controller lifetimes. */
    for (cycle = 0u; cycle < 3u; ++cycle) {
        REQUIRE(emulator_machine_pause(runtime));
        REQUIRE(softpc_test_wait_state(runtime, EMULATOR_MACHINE_PAUSED, 10000u, 10u));
        REQUIRE(emulator_machine_stop(runtime));
        REQUIRE(softpc_test_wait_state(runtime, EMULATOR_MACHINE_STOPPED, 10000u, 10u));
        REQUIRE(emulator_machine_start(runtime));
        generation = emulator_machine_run_generation(runtime);
        REQUIRE(generation != 0u);
        REQUIRE(run_reaches_post_bios(&fixture, &frame_probe,
            generation, sequence));
        sequence = (lib_u32)InterlockedCompareExchange(
            &frame_probe.last_sequence, 0, 0);
    }

    REQUIRE(enter_windows(&fixture));
    REQUIRE(prompt_roundtrip(&fixture, 0));
    REQUIRE(prompt_roundtrip(&fixture, 1));
    REQUIRE(emulator_machine_stop(runtime));
    REQUIRE(softpc_test_wait_state(runtime, EMULATOR_MACHINE_STOPPED, 10000u, 10u));
    REQUIRE(emulator_machine_start(runtime));
    REQUIRE(run_reaches_post_bios(&fixture, &frame_probe,
        emulator_machine_run_generation(runtime), sequence));
    REQUIRE(emulator_machine_stop(runtime));
    REQUIRE(softpc_test_wait_state(runtime, EMULATOR_MACHINE_STOPPED, 10000u, 10u));
    result = 0;
cleanup:
    softpc_machine_fixture_destroy(&fixture);
    softpc_machine_destroy(machine);
    return result;
}
#else
int main(void) { return 0; }
#endif
