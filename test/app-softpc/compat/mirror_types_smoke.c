#include "lib/types/scalar_interface.h"
#include "mirror_types_interface.h"
#include "platform_interface.h"
#include "devices/snapshot_interface.h"

#ifdef const
#error "Mirror types must not leak the legacy const macro"
#endif

_Static_assert(_Generic(&app_softpc_compat_platform_floppy_attach,
    int (*)(const char *, lib_storage_medium_mode): 1, default: 0),
    "Floppy path must remain const-qualified");
_Static_assert(_Generic(&app_softpc_compat_devices_device_snapshot_restore_floppy_host,
    int (*)(const app_softpc_compat_devices_device_floppy_host_state *): 1, default: 0),
    "Snapshot input must remain const-qualified");

int main(void) { return 0; }
