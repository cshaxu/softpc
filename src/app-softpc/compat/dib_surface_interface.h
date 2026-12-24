#ifndef SOFTPC_STANDALONE_DIB_H
#define SOFTPC_STANDALONE_DIB_H
#include <windows.h>

/* The original nt_ega.c/nt_vga.c render into this small Console-DIB
 * contract. Standalone owns the surface and receives only dirty rectangles. */
typedef struct _CONSOLE_GRAPHICS_BUFFER_INFO {
    DWORD dwBitMapInfoLength;
    PBITMAPINFO lpBitMapInfo;
    DWORD dwUsage;
    HANDLE hMutex;
    void *lpBitMap;
} CONSOLE_GRAPHICS_BUFFER_INFO, *PCONSOLE_GRAPHICS_BUFFER_INFO;

int softpc_standalone_dib_init(void);
/* Original text painter's destination, sized before its existing copies. */
int softpc_standalone_text_prepare(unsigned long columns, unsigned long rows);
void softpc_standalone_text_release(void);
/* Surface queries require all output addresses. They report whether the
 * painter has installed backing storage. */
int softpc_standalone_dib_surface(const void **bits_out, const void **info_out,
    unsigned long *width_out, unsigned long *height_out);
/* Bind the DIB allocated by original nt_graph::CreateSpcDIB to standalone
 * pixel storage.  The original header remains the painter contract; a
 * separate 8-bit indexed header is published to the frontend. Indexed writers
 * share its pixels; packed mono writers use conversion storage. */
int softpc_standalone_dib_bind(PBITMAPINFO painter_info);
/* Every host display update uses this one transaction boundary. A bind or
 * damage update remains private until the matching outer end. */
void softpc_standalone_dib_begin_update(void);
void softpc_standalone_dib_end_update(void);
void softpc_standalone_dib_begin_host_update(void);
void softpc_standalone_dib_end_host_update(void);
BOOL softpc_standalone_dib_damage(const SMALL_RECT *rect, BOOL body);
unsigned long softpc_standalone_dib_generation(void);
/* Pointer composition may follow body painting inside the outer update. */
int softpc_standalone_dib_body_ready(void);
int softpc_standalone_text_surface(const void **cells_out,
    unsigned long *columns_out, unsigned long *rows_out,
    unsigned long *stride_out, unsigned long *cell_bytes_out);
/* Executor-owned readiness; original host update completion is the authority. */
void softpc_standalone_text_damage(void);
int softpc_standalone_text_take_dirty(void);
/* Console validates the logical range and selects character or attribute. */
int softpc_standalone_text_surface_fill(unsigned long column, unsigned long row,
    unsigned long columns, unsigned long count, unsigned long byte_offset,
    unsigned char value);
void softpc_standalone_dib_set_palette_entries(const PALETTEENTRY *entries,
    int count);
int softpc_standalone_dib_take_dirty(long *left, long *top, long *right,
    long *bottom);
void softpc_standalone_dib_invalidate_all(void);

#define InvalidateConsoleDIBits(handle, rect) \
    ((void)(handle), softpc_standalone_dib_damage((rect), TRUE))

#endif
