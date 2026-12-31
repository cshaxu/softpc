#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
/*
 * Standalone carrier for the original nt_com.c host contract.
 *
 * The original UART, IRQ and pacing state remain in base/comms/com.c.  This
 * file keeps the host-side port state that nt_com.c maintained, but replaces
 * its NT serial driver, OVERLAPPED requests and receive thread with a
 * bounded non-blocking virtual endpoint.  The fixed machine intentionally
 * has no implicit host serial device: receive queues start empty and output
 * goes to a virtual sink.
 */
#include "mirror_types_interface.h"
#include "host_def.h"
#include "platform_interface.h"

#include "xt.h"
#include "host_com.h"
#include "compat/devices/snapshot_interface.h"

#include "lib/storage/file_interface.h"

#define APP_SOFTPC_COMPAT_COM_OUTPUT_PATH_MAX 1024

static app_softpc_compat_devices_device_serial_host_state app_softpc_compat_serial;
static struct {
    lib_storage_file_writer *output;
    char path[APP_SOFTPC_COMPAT_COM_OUTPUT_PATH_MAX];
    unsigned consumed;
} app_softpc_compat_endpoints[APP_SOFTPC_COMPAT_DEVICES_DEVICE_SERIAL_PORT_COUNT];

int app_softpc_compat_devices_device_snapshot_capture_serial_host(
    app_softpc_compat_devices_device_serial_host_state *state)
{
    int adapter;
    for (adapter = 0; adapter < APP_SOFTPC_COMPAT_DEVICES_DEVICE_SERIAL_PORT_COUNT; ++adapter) {
        app_softpc_compat_devices_device_serial_host_port_state *port = &state->port[adapter];
        *port = app_softpc_compat_serial.port[adapter];
        /* Receive data is installed in order on restore and only consumed. */
        lib_memory_move(port->rx, port->rx + app_softpc_compat_endpoints[adapter].consumed, port->rx_count);
        lib_memory_set(port->rx + port->rx_count, 0, sizeof(port->rx) - port->rx_count);
    }
    return TRUE;
}

int app_softpc_compat_devices_device_snapshot_restore_serial_host(
    const app_softpc_compat_devices_device_serial_host_state *state)
{
    int adapter;
    for (adapter = 0; adapter < APP_SOFTPC_COMPAT_DEVICES_DEVICE_SERIAL_PORT_COUNT; ++adapter)
        if (state->port[adapter].rx_count > APP_SOFTPC_COMPAT_DEVICES_DEVICE_SERIAL_RX_COUNT) return FALSE;
    app_softpc_compat_serial = *state;
    for (adapter = 0; adapter < APP_SOFTPC_COMPAT_DEVICES_DEVICE_SERIAL_PORT_COUNT; ++adapter)
        app_softpc_compat_endpoints[adapter].consumed = 0;
    return TRUE;
}

static app_softpc_compat_devices_device_serial_host_port_state *app_softpc_compat_host_com_port(int adapter)
{
    if ((unsigned)adapter >= APP_SOFTPC_COMPAT_DEVICES_DEVICE_SERIAL_PORT_COUNT) return NULL;
    return &app_softpc_compat_serial.port[adapter];
}

int app_softpc_compat_host_com_set_output_path(int adapter, const char *path)
{
    app_softpc_compat_devices_device_serial_host_port_state *port = app_softpc_compat_host_com_port(adapter);
    lib_size length;
    if (port == 0) return FALSE;
    if (path == NULL) path = "";
    length = lib_text_length(path);
    if (length >= sizeof(app_softpc_compat_endpoints[adapter].path)) return FALSE;
    lib_memory_copy(app_softpc_compat_endpoints[adapter].path, path, length + 1u);
    return TRUE;
}

void host_com_init(adapter)
int adapter;
{
    app_softpc_compat_devices_device_serial_host_port_state *port = app_softpc_compat_host_com_port(adapter);
    if (port != 0) {
        port->opened = FALSE;
        app_softpc_compat_endpoints[adapter].consumed = 0;
        port->rx_count = 0;
        port->tx_count = 0;
    }
}

int host_com_open(adapter)
int adapter;
{
    app_softpc_compat_devices_device_serial_host_port_state *port = app_softpc_compat_host_com_port(adapter);
    if (port == 0) return FALSE;
    if (app_softpc_compat_endpoints[adapter].path[0] != '\0' && app_softpc_compat_endpoints[adapter].output == 0) {
        if (lib_storage_file_writer_open(app_softpc_compat_endpoints[adapter].path,
                LIB_STORAGE_FILE_WRITER_APPEND, &app_softpc_compat_endpoints[adapter].output) != LIB_STATUS_OK)
            return FALSE;
    }
    port->opened = TRUE;
    return TRUE;
}

void host_com_reset(adapter)
int adapter;
{
    app_softpc_compat_devices_device_serial_host_port_state *port = app_softpc_compat_host_com_port(adapter);
    if (port == 0) return;
    app_softpc_compat_endpoints[adapter].consumed = 0;
    port->rx_count = 0;
    port->tx_count = 0;
    port->baud = HOST_COM_B9600;
    port->data_bits = 8;
    port->stop_bits = 1;
    port->parity = HOST_COM_PARITY_NONE;
    port->break_enabled = FALSE;
    port->dtr = TRUE;
    port->rts = TRUE;
    port->opened = TRUE;
    port->xon_enabled = FALSE;
    port->modem = HOST_COM_MODEM_CTS | HOST_COM_MODEM_DSR |
        HOST_COM_MODEM_RLSD;
}

void host_com_close(adapter)
int adapter;
{
    app_softpc_compat_devices_device_serial_host_port_state *port = app_softpc_compat_host_com_port(adapter);
    if (port == 0) return;
    port->opened = FALSE;
    (void)lib_storage_file_writer_close(&app_softpc_compat_endpoints[adapter].output);
    app_softpc_compat_endpoints[adapter].consumed = 0;
    port->rx_count = 0;
    port->tx_count = 0;
}

void host_com_close_all(void)
{
    int adapter;
    for (adapter = 0; adapter < APP_SOFTPC_COMPAT_DEVICES_DEVICE_SERIAL_PORT_COUNT; ++adapter)
        host_com_close(adapter);
}

/* The original NT adapter used the heartbeat to harvest asynchronous serial
 * driver I/O.  This standalone backend has no host serial handle or worker;
 * its RX/TX state is synchronous, but retains the original event port so the
 * machine heartbeat has the same controller-facing shape. */
void host_com_heart_beat(void)
{
}

void host_com_read(adapter, value, error_mask)
int adapter;
UTINY *value;
int *error_mask;
{
    app_softpc_compat_devices_device_serial_host_port_state *port = app_softpc_compat_host_com_port(adapter);
    if (port == NULL || port->rx_count == 0) {
        *value = 0;
        *error_mask = HOST_COM_NO_DATA;
        return;
    }
    *value = port->rx[app_softpc_compat_endpoints[adapter].consumed++];
    --port->rx_count;
    *error_mask = 0;
}

void host_com_write(adapter, value)
int adapter;
char value;
{
    app_softpc_compat_devices_device_serial_host_port_state *port;
    if (!host_com_open(adapter)) return;
    port = &app_softpc_compat_serial.port[adapter];
    if (app_softpc_compat_endpoints[adapter].output != 0) {
        if (lib_storage_file_writer_write(app_softpc_compat_endpoints[adapter].output, &value, 1u) != LIB_STATUS_OK ||
            lib_storage_file_writer_flush(app_softpc_compat_endpoints[adapter].output) != LIB_STATUS_OK) return;
    }
    /* nt_com.c's WriteFile exit is a successful virtual sink here.  Keep a
       bounded accounting value so FLUSH and close retain original meaning. */
    if (port->tx_count != APP_SOFTPC_COMPAT_DEVICES_DEVICE_SERIAL_RX_COUNT) ++port->tx_count;
}

void host_com_ioctl(adapter, request, argument)
int adapter;
int request;
lib_iptr argument;
{
    app_softpc_compat_devices_device_serial_host_port_state *port = app_softpc_compat_host_com_port(adapter);
    if (port == 0) return;
    switch (request) {
    case HOST_COM_SBRK: port->break_enabled = TRUE; break;
    case HOST_COM_CBRK: port->break_enabled = FALSE; break;
    case HOST_COM_SDTR: port->dtr = TRUE; break;
    case HOST_COM_CDTR: port->dtr = FALSE; break;
    case HOST_COM_SRTS: port->rts = TRUE; break;
    case HOST_COM_CRTS: port->rts = FALSE; break;
    case HOST_COM_BAUD: port->baud = (int)argument; break;
    case HOST_COM_DATABITS: port->data_bits = (int)argument; break;
    case HOST_COM_STOPBITS: port->stop_bits = (int)argument; break;
    case HOST_COM_PARITY: port->parity = (int)argument; break;
    case HOST_COM_FLUSH: port->tx_count = 0; break;
    case HOST_COM_INPUT_READY:
        if (argument != 0) *(int *)argument = port->rx_count != 0;
        break;
    case HOST_COM_MODEM:
        if (argument != 0) *(int *)argument = port->modem;
        break;
    }
}

void host_com_xon_change(host_id, apply)
IU8 host_id;
IBOOL apply;
{
    app_softpc_compat_devices_device_serial_host_port_state *port = app_softpc_compat_host_com_port((int)host_id);
    if (port != 0) port->xon_enabled = apply != 0;
}

void host_com_send_delay_done(adapter, delay)
long adapter;
int delay;
{
    UNUSED(adapter);
    UNUSED(delay);
}

void host_com_msr_callback(adapter, status)
int adapter;
half_word status;
{
    app_softpc_compat_devices_device_serial_host_port_state *port = app_softpc_compat_host_com_port(adapter);
    if (port != 0) port->last_msr = status;
}
