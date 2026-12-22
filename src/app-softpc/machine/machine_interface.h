#ifndef SOFTPC_MACHINE_INTERFACE_H
#define SOFTPC_MACHINE_INTERFACE_H

#include "lib/types/scalar_interface.h"

#include "lib/storage/medium_interface.h"

#define SOFTPC_MINIMUM_RAM_BYTES (1024ul * 1024ul)

typedef struct softpc_machine softpc_machine;
struct softpc_snapshot_image;

typedef void (*softpc_machine_executor_callback)(void *context);

typedef enum softpc_machine_result {
    SOFTPC_MACHINE_OK,
    SOFTPC_MACHINE_INVALID_ARGUMENT,
    SOFTPC_MACHINE_IO_ERROR,
    SOFTPC_MACHINE_BACKEND_UNAVAILABLE
} softpc_machine_result;

typedef struct softpc_machine_options {
    const char *floppy_path;
    const char *hard_disk_path;
    lib_u32 memory_bytes;
    lib_storage_medium_mode floppy_mode;
    lib_storage_medium_mode hard_disk_mode;
    /* Optional standalone host endpoints for the original COM1/LPT1 host
       contracts. NULL retains their bounded virtual sinks. */
    const char *serial_output_path;
    const char *printer_output_path;
    lib_u8 sb_resources;
} softpc_machine_options;

softpc_machine_result softpc_machine_create(const softpc_machine_options *options,
    softpc_machine **machine_out);
softpc_machine_result softpc_machine_reset(softpc_machine *machine);
lib_u32 softpc_machine_memory_bytes(const softpc_machine *machine);
/* Run continuously until the existing lifecycle requests an outer exit. */
softpc_machine_result softpc_machine_run(softpc_machine *machine);
softpc_machine_result softpc_machine_read_physical(const softpc_machine *machine,
    lib_u32 address, void *buffer, lib_u32 bytes);
/* Copy through the original physical bus mapping, including A20 and video.
 * ROM writes are accepted but ignored by SAS; out-of-range requests fail.
 * This is a serialized machine operation, not a live host RAM alias. */
softpc_machine_result softpc_machine_write_physical(softpc_machine *machine,
    lib_u32 address, const void *buffer, lib_u32 bytes);
/* Wake an executor that is halted in guest idle without manufacturing a
 * timer/device tick. This is safe to call from a frontend input thread. */
void softpc_machine_request_wake(softpc_machine *machine);
/* Request an orderly return from the outer original CCPU invocation.  The
 * request is observed only at the original timer rendezvous, never by an
 * asynchronous host thread or a nested host_simulate frame. */
void softpc_machine_request_stop(softpc_machine *machine);
/* Called by the original CCPU host-timer event on the executor thread.  The
 * callback must copy/consume host records only; it must not retain machine
 * surfaces or invoke nested execution. */
void softpc_machine_set_executor_callback(softpc_machine *machine,
    softpc_machine_executor_callback callback, void *context);
/* Replace drive A's removable medium through the original GFI/FDC host-media
 * boundary. Passing NULL ejects it. Callers must stop or pause execution
 * before changing media. */
softpc_machine_result softpc_machine_set_floppy(softpc_machine *machine,
    const char *path, lib_storage_medium_mode mode);
/* Failure retains the machine and resources still owned by its host output. */
softpc_machine_result softpc_machine_destroy(softpc_machine *machine);

#endif
