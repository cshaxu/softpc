#ifndef DLL_SOFTPC_COMPAT_STANDALONE_DIB_H
#define DLL_SOFTPC_COMPAT_STANDALONE_DIB_H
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

int dll_softpc_compat_standalone_dib_init(void);
/* Original text painter's destination, sized before its existing copies. */
int softpc_standalone_text_prepare(unsigned long columns, unsigned long rows);
/* Surface queries require all output addresses. They report whether the
 * painter has installed backing storage. */
int dll_softpc_compat_standalone_dib_surface(const void **bits_out, const void **info_out,
    unsigned long *width_out, unsigned long *height_out);
/* Bind the DIB allocated by original nt_graph::CreateSpcDIB to standalone
 * pixel storage.  The original header remains the painter contract; a
 * separate 8-bit indexed header is published to the frontend. Indexed writers
 * share its pixels; packed mono writers use conversion storage. */
int dll_softpc_compat_standalone_dib_bind(PBITMAPINFO painter_info);
/* Every host display update uses this one transaction boundary. A bind or
 * damage update remains private until the matching outer end. */
void dll_softpc_compat_standalone_dib_begin_update(void);
void dll_softpc_compat_standalone_dib_end_update(void);
void dll_softpc_compat_standalone_dib_begin_host_update(void);
void dll_softpc_compat_standalone_dib_end_host_update(void);
BOOL dll_softpc_compat_standalone_dib_damage(const SMALL_RECT *rect, BOOL body);
unsigned long dll_softpc_compat_standalone_dib_generation(void);
/* Pointer composition may follow body painting inside the outer update. */
int dll_softpc_compat_standalone_dib_body_ready(void);
/* Executor-owned readiness; original host update completion is the authority. */
void dll_softpc_compat_standalone_text_damage(void);
/* Console validates the logical range and selects character or attribute. */
int dll_softpc_compat_standalone_text_surface_fill(unsigned long column, unsigned long row,
    unsigned long columns, unsigned long count, unsigned long byte_offset,
    unsigned char value);
void dll_softpc_compat_standalone_dib_set_palette_entries(const PALETTEENTRY *entries,
    int count);
int softpc_standalone_dib_take_dirty(long *left, long *top, long *right,
    long *bottom);
void dll_softpc_compat_standalone_dib_invalidate_all(void);

#define InvalidateConsoleDIBits(handle, rect) \
    ((void)(handle), dll_softpc_compat_standalone_dib_damage((rect), TRUE))

#endif
