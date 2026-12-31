#ifndef DLL_SOFTPC_COMPAT_SURFACE_INTERFACE_H
#define DLL_SOFTPC_COMPAT_SURFACE_INTERFACE_H

#include "lib/types/scalar_interface.h"

#define DLL_SOFTPC_COMPAT_DIB_COLOURS 256u

typedef struct {
    const lib_u8 *bits;
    lib_u32 width, height, stride;
    lib_u32 palette[DLL_SOFTPC_COMPAT_DIB_COLOURS];
} dll_softpc_compat_indexed_surface;

/* Executor only. A null pixel pointer means no completed frame. Borrow the
 * indexed pixels only until the next update. Invalid headers retain damage. */
lib_status dll_softpc_compat_take_graphics(dll_softpc_compat_indexed_surface *surface);
/* Copy the first count colours (up to 256), or black before DIB binding. */
void dll_softpc_compat_copy_palette(lib_u32 *out_palette, lib_size count);

void dll_softpc_compat_standalone_text_release(void);
int dll_softpc_compat_standalone_text_take_dirty(void);
int dll_softpc_compat_standalone_text_surface(const void **cells_out,
    unsigned long *columns_out, unsigned long *rows_out,
    unsigned long *stride_out, unsigned long *cell_bytes_out);

#endif
