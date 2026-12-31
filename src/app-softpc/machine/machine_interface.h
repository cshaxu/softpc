#ifndef APP_SOFTPC_MACHINE_INTERFACE_H
#define APP_SOFTPC_MACHINE_INTERFACE_H

#include "vm_interface.h"

#define APP_SOFTPC_MACHINE_MINIMUM_RAM_BYTES (1024ul * 1024ul)

typedef struct app_softpc_machine app_softpc_machine;
struct app_softpc_machine_snapshot_image;

typedef void (*app_softpc_machine_executor_callback)(void *context);

typedef enum app_softpc_machine_result {
    APP_SOFTPC_MACHINE_OK,
    APP_SOFTPC_MACHINE_INVALID_ARGUMENT,
    APP_SOFTPC_MACHINE_IO_ERROR
} app_softpc_machine_result;

app_softpc_machine_result app_softpc_machine_create(const app_softpc_machine_options *options,
    app_softpc_machine **machine_out);
app_softpc_machine_result app_softpc_machine_reset(app_softpc_machine *machine);
lib_u32 app_softpc_machine_memory_bytes(const app_softpc_machine *machine);
/* Run continuously until the existing lifecycle requests an outer exit. */
app_softpc_machine_result app_softpc_machine_run(app_softpc_machine *machine);
app_softpc_machine_result app_softpc_machine_read_physical(const app_softpc_machine *machine,
    lib_u32 address, void *buffer, lib_u32 bytes);
/* Copy through the original physical bus mapping, including A20 and video.
 * ROM writes are accepted but ignored by SAS; out-of-range requests fail.
 * This is a serialized machine operation, not a live host RAM alias. */
app_softpc_machine_result app_softpc_machine_write_physical(app_softpc_machine *machine,
    lib_u32 address, const void *buffer, lib_u32 bytes);
/* Wake an executor that is halted in guest idle without manufacturing a
 * timer/device tick. This is safe to call from a frontend input thread. */
void app_softpc_machine_request_wake(app_softpc_machine *machine);
/* Request an orderly return from the outer original CCPU invocation.  The
 * request is observed only at the original timer rendezvous, never by an
 * asynchronous host thread or a nested host_simulate frame. */
void app_softpc_machine_request_stop(app_softpc_machine *machine);
/* Called by the original CCPU host-timer event on the executor thread.  The
 * callback must copy/consume host records only; it must not retain machine
 * surfaces or invoke nested execution. */
void app_softpc_machine_set_executor_callback(app_softpc_machine *machine,
    app_softpc_machine_executor_callback callback, void *context);
/* Replace drive A's removable medium through the original GFI/FDC host-media
 * boundary. Passing NULL ejects it. Callers must stop or pause execution
 * before changing media. */
app_softpc_machine_result app_softpc_machine_set_floppy(app_softpc_machine *machine,
    const char *path, lib_storage_medium_mode mode);
/* Failure retains the machine and resources still owned by its host output. */
app_softpc_machine_result app_softpc_machine_destroy(app_softpc_machine *machine);

#endif
