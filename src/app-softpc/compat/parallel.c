#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
/*
 * Standalone carrier for the original nt_lpt.c host state machine.
 *
 * The parallel controller remains base/comms/printer.c.  This file retains
 * the original host-side buffering, status and lifecycle rules while the
 * NT file/device-control calls are replaced by the standalone VM's fixed
 * virtual printer sink.  No product monitor, DOS-open state or system handle
 * leaks across this boundary.
 */
#include "mirror_types_interface.h"
#include "host_def.h"
#include "platform_interface.h"

#include "lib/storage/file_interface.h"

#include "xt.h"
#include "host_lpt.h"
#include "compat/devices/snapshot_interface.h"

#define APP_SOFTPC_COMPAT_HIGH_WATER 1020
#define APP_SOFTPC_COMPAT_LPT_OUTPUT_PATH_MAX 1024

/* The port owns its fixed buffer. Only the host sink is outside the
 * checkpoint. File output stays with the current host. */
static app_softpc_compat_devices_device_parallel_host_state app_softpc_compat_ports;
static struct {
    lib_storage_file_writer *output;
    char path[APP_SOFTPC_COMPAT_LPT_OUTPUT_PATH_MAX];
} app_softpc_compat_sinks[NUM_PARALLEL_PORTS];

int app_softpc_compat_devices_device_snapshot_capture_parallel_host(
    app_softpc_compat_devices_device_parallel_host_state *state)
{
    int adapter;
    for (adapter = 0; adapter < NUM_PARALLEL_PORTS; ++adapter) {
        app_softpc_compat_devices_device_parallel_host_port_state *port = &state->port[adapter];
        *port = app_softpc_compat_ports.port[adapter];
        lib_memory_set(port->buffer + port->bytes_in_buffer, 0,
            sizeof(port->buffer) - port->bytes_in_buffer);
    }
    return TRUE;
}

static int app_softpc_compat_open_sink(int adapter)
{
    return !app_softpc_compat_sinks[adapter].path[0] || app_softpc_compat_sinks[adapter].output ||
        lib_storage_file_writer_open(app_softpc_compat_sinks[adapter].path, LIB_STORAGE_FILE_WRITER_APPEND,
            &app_softpc_compat_sinks[adapter].output) == LIB_STATUS_OK;
}

int app_softpc_compat_devices_device_snapshot_restore_parallel_host(
    const app_softpc_compat_devices_device_parallel_host_state *state)
{
    int adapter;
    for (adapter = 0; adapter < NUM_PARALLEL_PORTS; ++adapter) {
        const app_softpc_compat_devices_device_parallel_host_port_state *port = &state->port[adapter];
        if ((unsigned)port->active > 1u || (unsigned)port->direct_access > 1u ||
            (unsigned)port->no_device_attached > 1u ||
            (unsigned)port->bytes_in_buffer > sizeof(port->buffer)) return FALSE;
        if (port->active) {
            if (port->flush_threshold <= 0 ||
                (unsigned)port->flush_threshold > sizeof(port->buffer)) return FALSE;
        } else if (port->bytes_in_buffer != 0) return FALSE;
    }
    for (adapter = 0; adapter < NUM_PARALLEL_PORTS; ++adapter)
        if (state->port[adapter].active && !app_softpc_compat_open_sink(adapter)) return FALSE;
    app_softpc_compat_ports = *state;
    return TRUE;
}

int app_softpc_compat_host_lpt_set_output_path(int adapter, const char *path)
{
    lib_size length;
    if ((unsigned)adapter >= NUM_PARALLEL_PORTS) return FALSE;
    if (path == NULL) path = "";
    length = lib_text_length(path);
    if (length >= sizeof(app_softpc_compat_sinks[adapter].path)) return FALSE;
    lib_memory_copy(app_softpc_compat_sinks[adapter].path, path, length + 1u);
    return TRUE;
}

/* The fixed standalone profile deliberately has no physical printer
 * selection.  This is the sole replacement for nt_lpt's CreateFile,
 * WriteFile and DeviceIoControl exits: output is accepted by a virtual
 * sink, while all original buffering/state transitions stay intact. */
static boolean app_softpc_compat_flush_buffer(int adapter)
{
    app_softpc_compat_devices_device_parallel_host_port_state *lpt = &app_softpc_compat_ports.port[adapter];
    lib_size written;
    lib_status status;

    if (!lpt->active) return FALSE;
    if (app_softpc_compat_sinks[adapter].output != 0 && lpt->bytes_in_buffer != 0) {
        status = lib_storage_file_writer_write_some(app_softpc_compat_sinks[adapter].output, lpt->buffer,
            (lib_size)lpt->bytes_in_buffer, &written);
        if (written != 0u && written < (lib_size)lpt->bytes_in_buffer) {
            lib_memory_move(lpt->buffer, lpt->buffer + written,
                (lib_size)lpt->bytes_in_buffer - written);
            lpt->bytes_in_buffer -= (int)written;
            return FALSE;
        }
        if (written != (lib_size)lpt->bytes_in_buffer) return FALSE;
        /* Storage accepted the whole buffer. A later flush failure has no
           replay-safe prefix, so do not send those bytes twice. */
        lpt->bytes_in_buffer = 0;
        return lib_storage_file_writer_flush(app_softpc_compat_sinks[adapter].output) == LIB_STATUS_OK &&
            status == LIB_STATUS_OK;
    }
    lpt->bytes_in_buffer = 0;
    return TRUE;
}

static SHORT app_softpc_compat_host_lpt_open(int adapter, boolean direct_access)
{
    app_softpc_compat_devices_device_parallel_host_port_state *lpt;
    if ((unsigned)adapter >= NUM_PARALLEL_PORTS) return FALSE;
    lpt = &app_softpc_compat_ports.port[adapter];
    if (direct_access && lpt->no_device_attached) goto busy;
    if (lpt->active) return TRUE;
    if (!app_softpc_compat_open_sink(adapter)) goto busy;
    lpt->bytes_in_buffer = 0;
    lpt->flush_threshold = APP_SOFTPC_COMPAT_HIGH_WATER;
    lpt->port_status = 0;
    lpt->inactive_counter = 0;
    lpt->inactive_trigger = 0;
    lpt->direct_access = direct_access;
    lpt->active = TRUE;
    return TRUE;
busy:
    lpt->port_status = HOST_LPT_BUSY;
    return FALSE;
}

void host_lpt_close(int adapter)
{
    app_softpc_compat_devices_device_parallel_host_port_state *lpt;
    if ((unsigned)adapter >= NUM_PARALLEL_PORTS) return;
    lpt = &app_softpc_compat_ports.port[adapter];
    if (!lpt->active) return;
    (void)app_softpc_compat_flush_buffer(adapter);
    (void)lib_storage_file_writer_close(&app_softpc_compat_sinks[adapter].output);
    lpt->bytes_in_buffer = 0;
    lpt->active = FALSE;
    lpt->direct_access = FALSE;
    lpt->port_status = 0;
}

void host_lpt_close_all(void)
{
    int adapter;
    for (adapter = 0; adapter < NUM_PARALLEL_PORTS; ++adapter)
        host_lpt_close(adapter);
}

unsigned long host_lpt_status(int adapter)
{
    if ((unsigned)adapter >= NUM_PARALLEL_PORTS) return HOST_LPT_BUSY;
    return app_softpc_compat_ports.port[adapter].port_status;
}

boolean host_set_lpt_direct_access(int adapter, boolean direct_access)
{
    host_lpt_close(adapter);
    return app_softpc_compat_host_lpt_open(adapter, direct_access);
}

UCHAR host_read_printer_status_port(int adapter)
{
    (void)host_set_lpt_direct_access(adapter, TRUE);
    return 0;
}

BOOL host_print_byte(adapter, value)
int adapter;
byte value;
{
    app_softpc_compat_devices_device_parallel_host_port_state *lpt;
    if (!app_softpc_compat_host_lpt_open(adapter, FALSE)) return FALSE;
    lpt = &app_softpc_compat_ports.port[adapter];
    /* A failed flush can leave an unconfirmed tail at the threshold. */
    if (lpt->bytes_in_buffer >= lpt->flush_threshold && !app_softpc_compat_flush_buffer(adapter))
        goto busy;
    lpt->buffer[lpt->bytes_in_buffer++] = value;
    if (lpt->bytes_in_buffer >= lpt->flush_threshold && !app_softpc_compat_flush_buffer(adapter))
        goto busy;
    lpt->inactive_counter = 0;
    lpt->port_status = 0;
    return TRUE;
busy:
    lpt->port_status = HOST_LPT_BUSY;
    return FALSE;
}

BOOL host_print_doc(int adapter)
{
    if (!app_softpc_compat_flush_buffer(adapter)) return FALSE;
    app_softpc_compat_ports.port[adapter].port_status = 0;
    return TRUE;
}

void host_reset_print(int adapter)
{
    host_lpt_close(adapter);
}

void host_print_auto_feed(adapter, value)
int adapter;
BOOL value;
{
    UNUSED(adapter);
    UNUSED(value);
}

void host_lpt_heart_beat(void)
{
    int adapter;
    for (adapter = 0; adapter < NUM_PARALLEL_PORTS; ++adapter) {
        app_softpc_compat_devices_device_parallel_host_port_state *lpt = &app_softpc_compat_ports.port[adapter];
        if (lpt->active && lpt->inactive_trigger != 0 &&
            ++lpt->inactive_counter == lpt->inactive_trigger)
            host_lpt_close(adapter);
    }
}

void host_lpt_dos_open(int adapter)
{
    UNUSED(adapter);
}

void host_lpt_dos_close(int adapter)
{
    host_lpt_close(adapter);
}

void host_lpt_flush_initialize(void)
{
}
