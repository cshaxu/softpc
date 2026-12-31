#ifndef APP_SOFTPC_COMPAT_SURFACE_INTERFACE_H
#define APP_SOFTPC_COMPAT_SURFACE_INTERFACE_H

#include "lib/types/scalar_interface.h"

#define APP_SOFTPC_COMPAT_DIB_COLOURS 256u

typedef struct {
    const lib_u8 *bits;
    lib_u32 width, height, stride;
    lib_u32 palette[APP_SOFTPC_COMPAT_DIB_COLOURS];
} app_softpc_compat_indexed_surface;

/* Executor only. A null pixel pointer means no completed frame. Borrow the
 * indexed pixels only until the next update. Invalid headers retain damage. */
lib_status app_softpc_compat_take_graphics(app_softpc_compat_indexed_surface *surface);
/* Copy the first count colours (up to 256), or black before DIB binding. */
void app_softpc_compat_copy_palette(lib_u32 *out_palette, lib_size count);

void app_softpc_compat_standalone_text_release(void);
int app_softpc_compat_standalone_text_take_dirty(void);
int app_softpc_compat_standalone_text_surface(const void **cells_out,
    unsigned long *columns_out, unsigned long *rows_out,
    unsigned long *stride_out, unsigned long *cell_bytes_out);

#endif
