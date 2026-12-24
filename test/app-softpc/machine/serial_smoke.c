#include "lib/types/scalar_interface.h"
#include "machine/machine.h"
#include "../fixture_cleanup_interface.h"
#include "../fixture_floppy_interface.h"

#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <wchar.h>

#include "insignia.h"
#include "host_def.h"
#include "host_com.h"
#include "compat/devices/snapshot_interface.h"
#include "ios.h"

enum {
    APP_SOFTPC_MACHINE_TEST_RS232_TX_RX = 0,
    APP_SOFTPC_MACHINE_TEST_RS232_LSR = 5,
    APP_SOFTPC_MACHINE_TEST_RS232_MSR = 6
};

int main(void)
{
    const char *path = "softpc-serial-smoke.img";
    const char *output_path = "softpc-serial-\xe6\xb5\x8b-\xf0\x9f\x8e\xb5.bin";
    const wchar_t *native_path = L"softpc-serial-\u6d4b-\U0001f3b5.bin";
    app_softpc_machine_options options = { path, NULL };
    app_softpc_machine *machine = NULL;
    half_word status = 0u;
    UTINY received = 0xffu;
    int error_mask = 0;
    int input_ready = TRUE;
    int modem = 0;

    app_softpc_test_write_floppy(path, (unsigned char[512]){0});
    assert(_wremove(native_path) == 0 || errno == ENOENT);
    options.serial_output_path = output_path;
    assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    /* No endpoint is created before transmission. Seed an existing file to
       prove append without truncation through a non-code-page native name. */
    assert(_wfopen(native_path, L"rb") == NULL);
    {
        FILE *file = _wfopen(native_path, L"wb");
        assert(file != NULL && fputc('P', file) == 'P');
        assert(fclose(file) == 0);
    }

    /* The original UART remains the controller.  Exercise the recovered
       host edge independently: fixed-profile COM1 is connected, has no
       synthetic input and accepts/flushes output without an NT driver. */
    host_com_ioctl(0, HOST_COM_MODEM, (lib_iptr)&modem);
    assert((modem & (HOST_COM_MODEM_CTS | HOST_COM_MODEM_DSR |
        HOST_COM_MODEM_RLSD)) == (HOST_COM_MODEM_CTS | HOST_COM_MODEM_DSR |
        HOST_COM_MODEM_RLSD));
    host_com_ioctl(0, HOST_COM_INPUT_READY, (lib_iptr)&input_ready);
    assert(!input_ready);
    host_com_read(0, &received, &error_mask);
    assert(error_mask == HOST_COM_NO_DATA);
    host_com_write(0, 'S');
    app_softpc_compat_devices_device_serial_host_state saved;
    assert(app_softpc_compat_devices_device_snapshot_capture_serial_host(&saved));
    assert(app_softpc_compat_devices_device_snapshot_restore_serial_host(&saved));
    {
        FILE *file = _wfopen(native_path, L"rb");
        assert(file != NULL && fgetc(file) == 'P' && fgetc(file) == 'S');
        assert(fclose(file) == 0); /* Visible before device close. */
    }
    host_com_ioctl(0, HOST_COM_FLUSH, 0);

    inb(RS232_COM1_PORT_START + APP_SOFTPC_MACHINE_TEST_RS232_LSR, &status);
    assert((status & 0x60u) == 0x60u);
    inb(RS232_COM1_PORT_START + APP_SOFTPC_MACHINE_TEST_RS232_MSR, &status);
    assert((status & 0x10u) != 0u);
    outb(RS232_COM1_PORT_START + APP_SOFTPC_MACHINE_TEST_RS232_TX_RX, 0x41u);
    inb(RS232_COM1_PORT_START + APP_SOFTPC_MACHINE_TEST_RS232_LSR, &status);
    assert((status & 0x60u) == 0x60u);

    /* Reset must retain the configured host endpoint without retaining UART
       state or leaking an extra endpoint handle. */
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    host_com_write(0, 'R');

    app_softpc_machine_destroy(machine);
    {
        unsigned char output[4];
        FILE *file = _wfopen(native_path, L"rb");
        assert(file != NULL);
        assert(fread(output, 1u, sizeof(output), file) == sizeof(output));
        assert(output[0] == 'P');
        assert(output[1] == 'S');
        assert(output[2] == 'A');
        assert(output[3] == 'R');
        assert(fgetc(file) == EOF);
        assert(fclose(file) == 0);
    }
    assert(_wremove(native_path) == 0);
    assert(app_softpc_test_remove_image(path));
    return 0;
}
