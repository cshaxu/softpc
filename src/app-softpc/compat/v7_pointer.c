#include "lib/types/memory_interface.h"
#include "mirror_types_interface.h"
#include "host_def.h"

#include "gmi.h"
#include "gfx_upd.h"
#include "gvi.h"
#include "egaports.h"
#include "egamode.h"
#include "egagraph.h"
#include "egavideo.h"
#include "dib_surface_interface.h"

/* V7's original controller owns the hardware-pointer registers.  Its pattern
   storage is 32 rows of four screen-mask plane bytes, followed by 32 rows of
   four XOR-mask plane bytes.  The controller supplies the pattern's physical
   address and current coordinates here; the standalone host merely composites
   that already-selected hardware pointer into the DIB which the original
   nt_ega/nt_vga painters own. */
#define APP_SOFTPC_COMPAT_V7_POINTER_WIDTH 32u
#define APP_SOFTPC_COMPAT_V7_POINTER_HEIGHT 32u
#define APP_SOFTPC_COMPAT_V7_POINTER_MASK_BYTES_PER_ROW 4u
#define APP_SOFTPC_COMPAT_V7_POINTER_MASK_SIZE \
    (APP_SOFTPC_COMPAT_V7_POINTER_HEIGHT * APP_SOFTPC_COMPAT_V7_POINTER_MASK_BYTES_PER_ROW)

static struct {
    unsigned char background[APP_SOFTPC_COMPAT_V7_POINTER_HEIGHT][APP_SOFTPC_COMPAT_V7_POINTER_WIDTH];
    SMALL_RECT rect;
    unsigned long generation;
    int visible;
} app_softpc_compat_pointer;

static void app_softpc_compat_v7_pointer_clear(x, y)
word x;
word y;
{
    const void *surface;
    const void *info;
    unsigned long width;
    unsigned long height;
    unsigned char *pixels;
    unsigned long stride;
    long row;

    UNUSED(x);
    UNUSED(y);
    if (!app_softpc_compat_pointer.visible) return;
    app_softpc_compat_pointer.visible = 0;
    /* Every rebind advances the generation, including same-size changes. */
    if (app_softpc_compat_pointer.generation != app_softpc_compat_standalone_dib_generation()) return;
    app_softpc_compat_standalone_dib_surface(&surface, &info, &width, &height);
    pixels = (unsigned char *)surface;
    stride = (width + 3u) & ~3u;
    for (row = app_softpc_compat_pointer.rect.Top; row <= app_softpc_compat_pointer.rect.Bottom; ++row)
        lib_memory_copy(pixels + row * stride + app_softpc_compat_pointer.rect.Left,
            app_softpc_compat_pointer.background[row - app_softpc_compat_pointer.rect.Top],
            app_softpc_compat_pointer.rect.Right - app_softpc_compat_pointer.rect.Left + 1);
    (void)app_softpc_compat_standalone_dib_damage(&app_softpc_compat_pointer.rect, FALSE);
}

static void app_softpc_compat_v7_pointer_paint(pattern, x, y)
sys_addr pattern;
word x;
word y;
{
    const void *surface;
    const void *info;
    unsigned long width;
    unsigned long height;
    unsigned char *pixels;
    const unsigned char *cursor;
    unsigned long stride;
    long row;
    long left = (long)x;
    long top = (long)y;
    SMALL_RECT *rect = &app_softpc_compat_pointer.rect;

    /* A V7 pattern occupies 256 physical bytes.  EGA_planes contains all
       four interleaved VGA planes, so this check also covers the one-MiB
       compatibility allocation retained by the original V7 controller. */
    if (!app_softpc_compat_standalone_dib_body_ready() ||
        EGA_planes == NULL || pattern > (4u * EGA_PLANE_SIZE) -
        (2u * APP_SOFTPC_COMPAT_V7_POINTER_MASK_SIZE) ||
        !app_softpc_compat_standalone_dib_surface(&surface, &info, &width, &height))
        return;

    app_softpc_compat_v7_pointer_clear(0, 0);
    /* Clip once. Pattern coordinates remain relative to the original
       pointer, while saved pixels are relative to the visible rectangle. */
    if (left >= (long)width || top >= (long)height) return;
    rect->Left = (SHORT)left;
    rect->Top = (SHORT)top;
    rect->Right = (SHORT)(min((long)width, left + (long)APP_SOFTPC_COMPAT_V7_POINTER_WIDTH) - 1);
    rect->Bottom = (SHORT)(min((long)height, top + (long)APP_SOFTPC_COMPAT_V7_POINTER_HEIGHT) - 1);
    app_softpc_compat_pointer.generation = app_softpc_compat_standalone_dib_generation();
    pixels = (unsigned char *)surface;
    cursor = EGA_planes + pattern;
    stride = (width + 3u) & ~3u;
    for (row = rect->Top; row <= rect->Bottom; ++row) {
        const unsigned char *mask = cursor + (row - top) * APP_SOFTPC_COMPAT_V7_POINTER_MASK_BYTES_PER_ROW;
        unsigned char *pixel = pixels + row * stride + rect->Left;
        long col;
        lib_memory_copy(app_softpc_compat_pointer.background[row - rect->Top], pixel,
            rect->Right - rect->Left + 1);
        for (col = rect->Left; col <= rect->Right; ++col, ++pixel) {
            unsigned bit = (unsigned)(col - left);
            unsigned index = bit >> 3;
            unsigned select = 0x80u >> (bit & 7u);
            if (!(mask[index] & select)) *pixel = 0;
            if (mask[APP_SOFTPC_COMPAT_V7_POINTER_MASK_SIZE + index] & select) *pixel ^= 0xffu;
        }
    }
    app_softpc_compat_pointer.visible = 1;
    (void)app_softpc_compat_standalone_dib_damage(rect, FALSE);
}

void (*paint_v7ptr)() = app_softpc_compat_v7_pointer_paint;
void (*clear_v7ptr)() = app_softpc_compat_v7_pointer_clear;
