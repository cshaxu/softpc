#include "machine/machine.h"
#include "../fixture_cleanup_interface.h"
#include "../fixture_floppy_interface.h"

#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <wchar.h>

#include "insignia.h"
#include "host_def.h"
#include "ios.h"
#include "host_lpt.h"
#include "compat/devices/snapshot_interface.h"

static void check_parallel_snapshot_rejection(void)
{
    softpc_device_parallel_host_state state = { 0 };

    state.port[0].bytes_in_buffer = 1;
    assert(!softpc_device_snapshot_restore_parallel_host(&state));
    state.port[0].bytes_in_buffer = 0;
    state.port[0].active = 1;
    assert(!softpc_device_snapshot_restore_parallel_host(&state));
    state.port[0].flush_threshold = 1020;
    assert(softpc_device_snapshot_restore_parallel_host(&state));
    host_lpt_close_all();
}

int main(void)
{
    const char *path = "softpc-printer-smoke.img";
    const char *output_path = "softpc-printer-\xe6\xb5\x8b-\xf0\x9f\x8e\xb5.bin";
    const wchar_t *native_path = L"softpc-printer-\u6d4b-\U0001f3b5.bin";
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    half_word status = 0u;

    check_parallel_snapshot_rejection();
    softpc_test_write_floppy(path, (unsigned char[512]){0});
    assert(_wremove(native_path) == 0 || errno == ENOENT);
    options.printer_output_path = output_path;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    assert(_wfopen(native_path, L"rb") == NULL);
    {
        FILE *file = _wfopen(native_path, L"wb");
        assert(file != NULL && fputc('P', file) == 'P');
        assert(fclose(file) == 0);
    }
    outb(LPT1_PORT_START, 0x41u);
    outb(LPT1_PORT_START + 2u, 0x0du);
    inb(LPT1_PORT_START + 1u, &status);
    /* Original controller clears NOTBUSY while a strobed byte awaits ACK. */
    assert((status & 0x80u) == 0u);
    inb(LPT1_PORT_START + 1u, &status);
    assert((status & 0x80u) != 0u);
    softpc_device_parallel_host_state saved;
    assert(softpc_device_snapshot_capture_parallel_host(&saved));
    host_lpt_close_all();
    saved.port[0].bytes_in_buffer = 1;
    saved.port[0].buffer[0] = 'B';
    assert(softpc_device_snapshot_restore_parallel_host(&saved));
    assert(host_print_doc(0));
    {
        FILE *file = _wfopen(native_path, L"rb");
        assert(file != NULL);
        assert(fgetc(file) == 'P');
        assert(fgetc(file) == 0x41);
        assert(fgetc(file) == 'B');
        assert(fgetc(file) == EOF);
        assert(fclose(file) == 0);
    }
    softpc_machine_destroy(machine);
    assert(_wremove(native_path) == 0);
    assert(softpc_test_remove_image(path));
    return 0;
}
