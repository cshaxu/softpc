#ifndef DLL_SOFTPC_MACHINE_INTERFACE_H
#define DLL_SOFTPC_MACHINE_INTERFACE_H

#include "vm_interface.h"

#define DLL_SOFTPC_MACHINE_MINIMUM_RAM_BYTES (1024ul * 1024ul)

typedef struct dll_softpc_machine dll_softpc_machine;
struct dll_softpc_machine_snapshot_image;

typedef void (*dll_softpc_machine_executor_callback)(void *context);

typedef enum dll_softpc_machine_result {
    DLL_SOFTPC_MACHINE_OK,
    DLL_SOFTPC_MACHINE_INVALID_ARGUMENT,
    DLL_SOFTPC_MACHINE_IO_ERROR
} dll_softpc_machine_result;

dll_softpc_machine_result dll_softpc_machine_create(const dll_softpc_machine_options *options,
    dll_softpc_machine **machine_out);
dll_softpc_machine_result dll_softpc_machine_reset(dll_softpc_machine *machine);
lib_u32 dll_softpc_machine_memory_bytes(const dll_softpc_machine *machine);
/* Run continuously until the existing lifecycle requests an outer exit. */
dll_softpc_machine_result dll_softpc_machine_run(dll_softpc_machine *machine);
dll_softpc_machine_result dll_softpc_machine_read_physical(const dll_softpc_machine *machine,
    lib_u32 address, void *buffer, lib_u32 bytes);
/* Copy through the original physical bus mapping, including A20 and video.
 * ROM writes are accepted but ignored by SAS; out-of-range requests fail.
 * This is a serialized machine operation, not a live host RAM alias. */
dll_softpc_machine_result dll_softpc_machine_write_physical(dll_softpc_machine *machine,
    lib_u32 address, const void *buffer, lib_u32 bytes);
/* Wake an executor that is halted in guest idle without manufacturing a
 * timer/device tick. This is safe to call from a frontend input thread. */
void dll_softpc_machine_request_wake(dll_softpc_machine *machine);
/* Request an orderly return from the outer original CCPU invocation.  The
 * request is observed only at the original timer rendezvous, never by an
 * asynchronous host thread or a nested host_simulate frame. */
void dll_softpc_machine_request_stop(dll_softpc_machine *machine);
/* Called by the original CCPU host-timer event on the executor thread.  The
 * callback must copy/consume host records only; it must not retain machine
 * surfaces or invoke nested execution. */
void dll_softpc_machine_set_executor_callback(dll_softpc_machine *machine,
    dll_softpc_machine_executor_callback callback, void *context);
/* Replace drive A's removable medium through the original GFI/FDC host-media
 * boundary. Passing NULL ejects it. Callers must stop or pause execution
 * before changing media. */
dll_softpc_machine_result dll_softpc_machine_set_floppy(dll_softpc_machine *machine,
    const char *path, lib_storage_medium_mode mode);
/* Failure retains the machine and resources still owned by its host output. */
dll_softpc_machine_result dll_softpc_machine_destroy(dll_softpc_machine *machine);

#endif
