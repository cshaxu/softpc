#ifndef APP_SOFTPC_COMPAT_PLATFORM_H
#define APP_SOFTPC_COMPAT_PLATFORM_H

#include "lib/types/scalar_interface.h"
#include "lib/storage/mode_interface.h"
#include "ccpu/host_callbacks_interface.h"
struct kvm_types_text_frame;

/* Host support used by the machine bootstrap and VM adapter. Implementations
 * include this contract too; it does not own CPU/device state. */
int app_softpc_compat_platform_write_physical(unsigned long address,
    const unsigned char *bytes, unsigned long length);
int app_softpc_compat_platform_read_physical(unsigned long address,
    unsigned char *bytes, unsigned long length);
/* Paused executor only. Supply one scratch address per byte of a checked,
 * non-wrapping linear span. A failed translation performs no transfer. */
int app_softpc_compat_platform_debug_memory(unsigned long address, lib_u8 *data,
    lib_u8 bytes, lib_bool write, unsigned long *physical);
void app_softpc_compat_device_bop_register_machine_services(void);
int app_softpc_compat_platform_keyboard_scancode(unsigned char scan_code);
lib_u8 app_softpc_compat_platform_keyboard_number(lib_u8 scan_code, lib_bool extended, lib_bool pause);
int app_softpc_compat_platform_keyboard_key(int key, int released);
void app_softpc_compat_platform_keyboard_discard_stale_output(void);
void app_softpc_compat_platform_request_executor_wake(void);
int app_softpc_compat_platform_executor_ready(void);
void app_softpc_compat_platform_presentation_request_refresh(void);
/* Executor only. The PIT consumes the running fraction of the heartbeat. */
lib_u64 softpc_platform_clock_remainder(void);
void softpc_platform_request_clock(void);
unsigned long softpc_pit_service(void);
void app_softpc_compat_platform_reset_boot_clock(void);
/* Executor-owned producer control. Stop joins callbacks without consuming
 * accepted ticks or closing the wake event. Runtime resume owns restart after
 * pause/save/load; no original device clock is advanced by this operation. */
int app_softpc_compat_platform_set_clock_running(int running);
void app_softpc_compat_platform_set_runtime_heartbeat(int enabled);
void app_softpc_compat_platform_set_executor_callback(void (*callback)(void *),
    void *context);
int app_softpc_compat_host_com_set_output_path(int adapter, const char *path);
int app_softpc_compat_host_lpt_set_output_path(int adapter, const char *path);
int app_softpc_compat_platform_hdd_attach(const char *hard_disk_path,
    lib_storage_medium_mode mode);
void app_softpc_compat_platform_hdd_detach(void);
int app_softpc_compat_platform_floppy_attach(const char *path, lib_storage_medium_mode mode);
void app_softpc_compat_platform_floppy_detach(void);
int app_softpc_compat_platform_video_buffers_init(void);
void app_softpc_compat_platform_bind_reset_host_functions(void);
void app_softpc_compat_platform_executor_event(void);
char *app_softpc_compat_platform_floppy_config_value(void);
int app_softpc_compat_platform_presentation_is_graphics(void);
int app_softpc_compat_platform_presentation_text_extent(unsigned long *, unsigned long *);
void app_softpc_compat_platform_presentation_text_style(struct kvm_types_text_frame *);
lib_u8 app_softpc_compat_platform_text_underline(lib_u8 attribute);
int app_softpc_compat_platform_presentation_fonts(lib_u8 *, lib_u8 *, lib_u32 *, lib_u32 *);

#endif
