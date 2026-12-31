#include "lib/types/memory_interface.h"
#include <windows.h>
#include <stdio.h>

#include "mirror_types_interface.h"
#include "host_def.h"
#include "gmi.h"
#include "gvi.h"
#include "gfx_upd.h"
#include "egacpu.h"
#include "dib_surface_interface.h"
#include "surface_interface.h"
#include "nt_graph.h"

#define DLL_SOFTPC_COMPAT_DIB_MAX_WIDTH 1280u
#define DLL_SOFTPC_COMPAT_DIB_MAX_HEIGHT 768u
#define DLL_SOFTPC_COMPAT_TEXT_CELL_BYTES 4u

/* One process-lifetime surface. Only the monochrome painter needs a
 * staging buffer. The indexed painter shares its destination with V7. */
typedef struct {
    SMALL_RECT rect;
    int flags;
} dll_softpc_compat_dib_damage;

enum { DLL_SOFTPC_COMPAT_DIB_DIRTY = 1, DLL_SOFTPC_COMPAT_DIB_BODY_REFRESH = 2, DLL_SOFTPC_COMPAT_DIB_BODY_DIRTY = 4 };

static struct {
    unsigned char bits[DLL_SOFTPC_COMPAT_DIB_MAX_WIDTH * DLL_SOFTPC_COMPAT_DIB_MAX_HEIGHT];
    unsigned char mono[DLL_SOFTPC_COMPAT_DIB_MAX_WIDTH / 8u * DLL_SOFTPC_COMPAT_DIB_MAX_HEIGHT];
    BITMAPINFO *info;
    unsigned long width, height, painter_stride, painter_bits_per_pixel;
    unsigned long generation, palette_updates;
    int ready;
    int trace;
    dll_softpc_compat_dib_damage pending, published;
} dll_softpc_compat_dib;

static int dll_softpc_compat_text_dirty = 1;
static unsigned long dll_softpc_compat_update_depth;

static void dll_softpc_compat_standalone_dib_set_default_geometry(void)
{
    dll_softpc_compat_dib.info->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    dll_softpc_compat_dib.info->bmiHeader.biWidth = DLL_SOFTPC_COMPAT_DIB_MAX_WIDTH;
    dll_softpc_compat_dib.info->bmiHeader.biHeight = -(LONG)DLL_SOFTPC_COMPAT_DIB_MAX_HEIGHT;
    dll_softpc_compat_dib.info->bmiHeader.biPlanes = 1;
    dll_softpc_compat_dib.info->bmiHeader.biBitCount = 8;
    dll_softpc_compat_dib.info->bmiHeader.biCompression = BI_RGB;
    dll_softpc_compat_dib.info->bmiHeader.biClrUsed = DLL_SOFTPC_COMPAT_DIB_COLOURS;
    dll_softpc_compat_dib.width = DLL_SOFTPC_COMPAT_DIB_MAX_WIDTH;
    dll_softpc_compat_dib.height = DLL_SOFTPC_COMPAT_DIB_MAX_HEIGHT;
    dll_softpc_compat_dib.painter_stride = DLL_SOFTPC_COMPAT_DIB_MAX_WIDTH;
    dll_softpc_compat_dib.painter_bits_per_pixel = 8u;
}

static void dll_softpc_compat_standalone_dib_record_palette(void)
{
    ++dll_softpc_compat_dib.palette_updates;
    if (getenv("SOFTPC_PALETTE_TRACE") != NULL) {
        const RGBQUAD *palette = dll_softpc_compat_dib.info->bmiColors;
        fprintf(stderr, "softpc palette[%lu] 1=%02x%02x%02x 4=%02x%02x%02x\n",
            dll_softpc_compat_dib.palette_updates - 1u,
            (unsigned int)palette[1].rgbRed,
            (unsigned int)palette[1].rgbGreen,
            (unsigned int)palette[1].rgbBlue,
            (unsigned int)palette[4].rgbRed,
            (unsigned int)palette[4].rgbGreen,
            (unsigned int)palette[4].rgbBlue);
        fflush(stderr);
    }
}

static SMALL_RECT dll_softpc_compat_full_surface(void)
{
    return (SMALL_RECT){0, 0, (SHORT)(dll_softpc_compat_dib.width - 1u), (SHORT)(dll_softpc_compat_dib.height - 1u)};
}

static void dll_softpc_compat_merge_damage(dll_softpc_compat_dib_damage *target, const SMALL_RECT *rect)
{
    if (!target->flags) {
        target->rect = *rect;
        target->flags = DLL_SOFTPC_COMPAT_DIB_DIRTY;
        return;
    }
    if (rect->Left < target->rect.Left) target->rect.Left = rect->Left;
    if (rect->Top < target->rect.Top) target->rect.Top = rect->Top;
    if (rect->Right > target->rect.Right) target->rect.Right = rect->Right;
    if (rect->Bottom > target->rect.Bottom) target->rect.Bottom = rect->Bottom;
}

static void dll_softpc_compat_standalone_dib_copy_pending(void)
{
    long left;
    long top;
    long right;
    long bottom;
    unsigned long output_stride;
    long row;

    /* Indexed painters and the V7 pointer already share the output surface.
       Copying a second background over it would erase the composed pointer. */
    if (dll_softpc_compat_dib.painter_bits_per_pixel == 8u ||
        !(dll_softpc_compat_dib.pending.flags & DLL_SOFTPC_COMPAT_DIB_BODY_DIRTY)) return;
    left = dll_softpc_compat_dib.pending.rect.Left;
    top = dll_softpc_compat_dib.pending.rect.Top;
    right = dll_softpc_compat_dib.pending.rect.Right;
    bottom = dll_softpc_compat_dib.pending.rect.Bottom;
    if (left < 0) left = 0;
    if (top < 0) top = 0;
    if (right >= (long)dll_softpc_compat_dib.width) right = (long)dll_softpc_compat_dib.width - 1;
    if (bottom >= (long)dll_softpc_compat_dib.height) bottom = (long)dll_softpc_compat_dib.height - 1;
    output_stride = (dll_softpc_compat_dib.width + 3u) & ~3u;
    for (row = top; row <= bottom; ++row) {
        unsigned long column;
        const unsigned char *source = dll_softpc_compat_dib.mono +
            (lib_size)row * dll_softpc_compat_dib.painter_stride;
        unsigned char *destination = dll_softpc_compat_dib.bits +
            (lib_size)row * output_stride;
        for (column = (unsigned long)left; column <= (unsigned long)right;
            ++column) {
            destination[column] = (source[column >> 3u] &
                (unsigned char)(0x80u >> (column & 7u))) != 0u ? 1u : 0u;
        }
    }
}

/* In the original Win32 host, SetPaletteEntries followed by
   SetConsolePalette repaints an indexed console DIB even when its pixel
   bytes have not changed.  The standalone frontend instead publishes a
   self-contained RGB DIB snapshot, so a palette-only update must explicitly
   make that snapshot observable. */
void dll_softpc_compat_standalone_dib_invalidate_all(void)
{
    if (dll_softpc_compat_dib.info == NULL) return;
    SMALL_RECT rect = dll_softpc_compat_full_surface();
    (void)dll_softpc_compat_standalone_dib_damage(&rect, FALSE);
}

/* nt_cga.c owns the original text update algorithm.  Its Windows console
   sharing buffer becomes standalone-owned storage; the frontend consumes it
   through the DIB/text presenter instead of a console server. */
PBYTE textBuffer;
static unsigned long dll_softpc_compat_text_columns, dll_softpc_compat_text_rows;

void dll_softpc_compat_standalone_text_release(void)
{
    lib_release(textBuffer);
    textBuffer = NULL;
    dll_softpc_compat_text_columns = dll_softpc_compat_text_rows = 0u;
}

int softpc_standalone_text_prepare(unsigned long columns, unsigned long rows)
{
    if (columns == 0u || rows == 0u ||
        (lib_size)columns > LIB_SIZE_MAX / rows / DLL_SOFTPC_COMPAT_TEXT_CELL_BYTES) return 0;
    if (textBuffer && columns == dll_softpc_compat_text_columns && rows == dll_softpc_compat_text_rows) return 1;
    dll_softpc_compat_standalone_text_release();
    dll_softpc_compat_text_columns = columns; dll_softpc_compat_text_rows = rows;
    textBuffer = lib_allocate_zero((lib_size)columns * rows, DLL_SOFTPC_COMPAT_TEXT_CELL_BYTES);
    return textBuffer != NULL;
}

int dll_softpc_compat_standalone_dib_init(void)
{
    if (textBuffer == NULL && !softpc_standalone_text_prepare(80u, 25u)) return 0;
    if (dll_softpc_compat_dib.info != NULL) return 1;
    dll_softpc_compat_dib.info = lib_allocate_zero(1u, sizeof(BITMAPINFOHEADER) +
        DLL_SOFTPC_COMPAT_DIB_COLOURS * sizeof(RGBQUAD));
    if (dll_softpc_compat_dib.info == NULL) return 0;
    /* Trace selection follows this process-lifetime surface. */
    dll_softpc_compat_dib.trace = getenv("SOFTPC_DIB_TRACE") != NULL;
    dll_softpc_compat_standalone_dib_set_default_geometry();
    /* The frontend owns dib.info for its whole lifetime.  Do not
       publish it through the historical console buffer: nt_graph owns and
       frees that slot whenever it rebuilds an indexed painter DIB. */
    sc.ScreenBufHandle = NULL;
    sc.ConsoleBufInfo.lpBitMap = NULL;
    sc.ConsoleBufInfo.lpBitMapInfo = NULL;
    sc.ConsoleBufInfo.dwBitMapInfoLength = 0;
    sc.ConsoleBufInfo.dwUsage = 0;
    sc.ConsoleBufInfo.hMutex = NULL;
    sc.PC_W_Width = DLL_SOFTPC_COMPAT_DIB_MAX_WIDTH;
    sc.PC_W_Height = DLL_SOFTPC_COMPAT_DIB_MAX_HEIGHT;
    DIBData = (char *)dll_softpc_compat_dib.bits;
    MonoDIB = dll_softpc_compat_dib.info;
    CGADIB = dll_softpc_compat_dib.info;
    EGADIB = dll_softpc_compat_dib.info;
    VGADIB = dll_softpc_compat_dib.info;
    return 1;
}

int dll_softpc_compat_standalone_dib_bind(PBITMAPINFO painter_info)
{
    int width;
    int height;
    int bits_per_pixel;

    if (painter_info == NULL || !dll_softpc_compat_standalone_dib_init()) return 0;
    width = (int)painter_info->bmiHeader.biWidth;
    height = (int)painter_info->bmiHeader.biHeight;
    if (height < -(int)DLL_SOFTPC_COMPAT_DIB_MAX_HEIGHT) return 0;
    if (height < 0) height = -height;
    bits_per_pixel = (int)painter_info->bmiHeader.biBitCount;
    if (width <= 0 || height <= 0 || width > (int)DLL_SOFTPC_COMPAT_DIB_MAX_WIDTH ||
        height > (int)DLL_SOFTPC_COMPAT_DIB_MAX_HEIGHT || (bits_per_pixel != 1 &&
        bits_per_pixel != 8)) return 0;

    dll_softpc_compat_dib.info->bmiHeader.biWidth = width;
    dll_softpc_compat_dib.info->bmiHeader.biHeight = -height;
    dll_softpc_compat_dib.info->bmiHeader.biBitCount = 8;
    dll_softpc_compat_dib.info->bmiHeader.biSizeImage =
        (DWORD)(((unsigned long)width + 3u) & ~3u) * (DWORD)height;
    dll_softpc_compat_dib.width = (unsigned long)width;
    dll_softpc_compat_dib.height = (unsigned long)height;
    dll_softpc_compat_dib.painter_bits_per_pixel = (unsigned long)bits_per_pixel;
    dll_softpc_compat_dib.painter_stride = (((unsigned long)width *
        dll_softpc_compat_dib.painter_bits_per_pixel + 31u) & ~31u) / 8u;
    lib_memory_set(dll_softpc_compat_dib.bits, 0, (lib_size)dll_softpc_compat_dib.info->bmiHeader.biSizeImage);
    if (bits_per_pixel == 1) lib_memory_set(dll_softpc_compat_dib.mono, 0,
        (lib_size)dll_softpc_compat_dib.painter_stride * (lib_size)height);

    sc.ConsoleBufInfo.lpBitMap = bits_per_pixel == 8 ? dll_softpc_compat_dib.bits :
        dll_softpc_compat_dib.mono;
    sc.ConsoleBufInfo.lpBitMapInfo = painter_info;
    sc.ConsoleBufInfo.dwUsage = DIB_PAL_COLORS;
    /* nt_ega.c/nt_vga.c retain the original console-buffer guard before
       writing a dirty rectangle.  In the detached host the DIB allocation is
       the buffer; preserve a non-NULL identity for that guard instead of
       accidentally making every original paint request a no-op. */
    sc.ScreenBufHandle = (HANDLE)sc.ConsoleBufInfo.lpBitMap;
    sc.ActiveOutputBufferHandle = sc.ScreenBufHandle;
    DIBData = (char *)sc.ConsoleBufInfo.lpBitMap;
    sc.BitmapLastLine = DIBData +
        ((lib_size)height - 1u) * dll_softpc_compat_dib.painter_stride;
    MonoDIB = painter_info;
    CGADIB = painter_info;
    EGADIB = painter_info;
    VGADIB = painter_info;
    /* Binding only replaces the staging destination. It cannot publish a
       frame; the enclosing display-update transaction does that at its end. */
    dll_softpc_compat_dib.published.flags = 0;
    dll_softpc_compat_dib.pending.flags = 0;
    dll_softpc_compat_dib.ready = 0;
    ++dll_softpc_compat_dib.generation;
    /* A replacement has no preserved pixels. Reuse the original full-refresh
       request, whose dirty total forces all selected graphics update loops
       to reconstruct their whole screen, including split/wrapped surfaces. */
    host_mark_screen_refresh();
    if (dll_softpc_compat_dib.trace) {
        fprintf(stderr, "softpc dib bind %dx%dx%d\n", width, height,
            bits_per_pixel);
        fflush(stderr);
    }
    return 1;
}

void dll_softpc_compat_standalone_dib_begin_update(void)
{
    ++dll_softpc_compat_update_depth;
}

extern void draw_v7ptr(void);
static void dll_softpc_compat_standalone_dib_finish_update(int host);

extern void nt_start_update(void);

void dll_softpc_compat_standalone_dib_begin_host_update(void)
{
    dll_softpc_compat_standalone_dib_begin_update();
    if (dll_softpc_compat_update_depth == 1u) (*clear_v7ptr)(0, 0);
    nt_start_update();
}

void dll_softpc_compat_standalone_dib_end_host_update(void)
{
    dll_softpc_compat_standalone_dib_finish_update(1);
}

unsigned long dll_softpc_compat_standalone_dib_generation(void)
{
    return dll_softpc_compat_dib.generation;
}

int dll_softpc_compat_standalone_dib_body_ready(void)
{
    return dll_softpc_compat_dib.ready ||
        (dll_softpc_compat_dib.pending.flags & DLL_SOFTPC_COMPAT_DIB_BODY_REFRESH) != 0;
}

void dll_softpc_compat_standalone_dib_end_update(void)
{
    dll_softpc_compat_standalone_dib_finish_update(0);
}

static void dll_softpc_compat_standalone_dib_finish_update(int host)
{
    if (dll_softpc_compat_update_depth == 0u) return;
    /* Keep the transaction open while V7 reports its own damage. */
    if (dll_softpc_compat_update_depth == 1u) {
        if (host && dll_softpc_compat_dib.painter_bits_per_pixel == 1u) (*clear_v7ptr)(0, 0);
        dll_softpc_compat_standalone_dib_copy_pending();
        if (host) draw_v7ptr();
    }
    if (--dll_softpc_compat_update_depth != 0u) return;
    if (sc.ModeType != GRAPHICS) dll_softpc_compat_text_dirty = 1;
    if (!dll_softpc_compat_dib.pending.flags) return;
    /* A new binding needs a full body before pointer or palette changes
       can publish it. Keep previous unconsumed damage across updates. */
    if (dll_softpc_compat_dib.ready) dll_softpc_compat_merge_damage(&dll_softpc_compat_dib.published, &dll_softpc_compat_dib.pending.rect);
    else if (dll_softpc_compat_dib.pending.flags & DLL_SOFTPC_COMPAT_DIB_BODY_REFRESH) {
        dll_softpc_compat_dib.ready = 1;
        dll_softpc_compat_dib.published = (dll_softpc_compat_dib_damage){dll_softpc_compat_full_surface(), DLL_SOFTPC_COMPAT_DIB_DIRTY};
    }
    dll_softpc_compat_dib.pending.flags = 0;
}

BOOL dll_softpc_compat_standalone_dib_damage(const SMALL_RECT *rect, BOOL body)
{
    if (dll_softpc_compat_dib.info == NULL || rect == NULL ||
        rect->Right < rect->Left || rect->Bottom < rect->Top ||
        rect->Right < 0 || rect->Bottom < 0 ||
        rect->Left >= (long)dll_softpc_compat_dib.width ||
        rect->Top >= (long)dll_softpc_compat_dib.height) return FALSE;
    dll_softpc_compat_standalone_dib_begin_update();
    dll_softpc_compat_merge_damage(&dll_softpc_compat_dib.pending, rect);
    /* screen_refresh_required's 1000000 sentinel selects a whole-screen
       repaint; a successful incremental body patch is not that proof. */
    if (body) {
        dll_softpc_compat_dib.pending.flags |= DLL_SOFTPC_COMPAT_DIB_BODY_DIRTY;
        if (!dll_softpc_compat_dib.ready && dll_softpc_compat_dib.generation != 0u &&
            getVideodirty_total() >= 1000000L)
            dll_softpc_compat_dib.pending.flags |= DLL_SOFTPC_COMPAT_DIB_BODY_REFRESH;
    }
    if (dll_softpc_compat_dib.trace) {
        fprintf(stderr, "softpc dib dirty %d,%d-%d,%d\n", (int)rect->Left,
            (int)rect->Top, (int)rect->Right, (int)rect->Bottom);
        fflush(stderr);
    }
    dll_softpc_compat_standalone_dib_end_update();
    return TRUE;
}

int dll_softpc_compat_standalone_dib_surface(const void **bits_out, const void **info_out,
    unsigned long *width_out, unsigned long *height_out)
{
    if (dll_softpc_compat_dib.info == NULL) return 0;
    *bits_out = dll_softpc_compat_dib.bits;
    *info_out = dll_softpc_compat_dib.info;
    *width_out = dll_softpc_compat_dib.width;
    *height_out = dll_softpc_compat_dib.height;
    return 1;
}

void dll_softpc_compat_copy_palette(lib_u32 *out_palette, lib_size count)
{
    const BITMAPINFO *dib = dll_softpc_compat_dib.info;
    lib_size i;
    if (dib == NULL) {
        lib_memory_set(out_palette, 0, count * sizeof(*out_palette));
        return;
    }
    for (i = 0; i < count; ++i) {
        const RGBQUAD *colour = &dib->bmiColors[i];
        out_palette[i] = ((lib_u32)colour->rgbRed << 16u) |
            ((lib_u32)colour->rgbGreen << 8u) | colour->rgbBlue;
    }
}

lib_status dll_softpc_compat_take_graphics(dll_softpc_compat_indexed_surface *surface)
{
    const BITMAPINFO *dib = dll_softpc_compat_dib.info;
    long left, top, right, bottom;

    surface->bits = NULL;
    if (dib == NULL) return LIB_STATUS_OK;
    if (dib->bmiHeader.biSize != sizeof(BITMAPINFOHEADER) ||
        dib->bmiHeader.biWidth != (LONG)dll_softpc_compat_dib.width ||
        dib->bmiHeader.biHeight != -(LONG)dll_softpc_compat_dib.height ||
        dib->bmiHeader.biPlanes != 1u)
        return LIB_STATUS_INVALID_ARGUMENT;
    if (dib->bmiHeader.biBitCount != 8u || dib->bmiHeader.biCompression != BI_RGB ||
        dib->bmiHeader.biClrUsed != DLL_SOFTPC_COMPAT_DIB_COLOURS)
        return LIB_STATUS_UNSUPPORTED;
    if (!softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom))
        return LIB_STATUS_OK;
    surface->bits = dll_softpc_compat_dib.bits;
    surface->width = dll_softpc_compat_dib.width;
    surface->height = dll_softpc_compat_dib.height;
    surface->stride = (surface->width + 3u) & ~3u;
    dll_softpc_compat_copy_palette(surface->palette, DLL_SOFTPC_COMPAT_DIB_COLOURS);
    return LIB_STATUS_OK;
}

int dll_softpc_compat_standalone_text_surface(const void **cells_out,
    unsigned long *columns_out, unsigned long *rows_out,
    unsigned long *stride_out, unsigned long *cell_bytes_out)
{
    if (textBuffer == NULL) return 0;
    *cells_out = textBuffer;
    *columns_out = dll_softpc_compat_text_columns;
    *rows_out = dll_softpc_compat_text_rows;
    *stride_out = dll_softpc_compat_text_columns;
    *cell_bytes_out = DLL_SOFTPC_COMPAT_TEXT_CELL_BYTES;
    return 1;
}

void dll_softpc_compat_standalone_text_damage(void)
{
    dll_softpc_compat_text_dirty = 1;
}

int dll_softpc_compat_standalone_text_take_dirty(void)
{
    if (dll_softpc_compat_update_depth != 0u || !dll_softpc_compat_text_dirty) return 0;
    dll_softpc_compat_text_dirty = 0;
    return 1;
}

int dll_softpc_compat_standalone_text_surface_fill(unsigned long column, unsigned long row,
    unsigned long columns, unsigned long count, unsigned long byte_offset,
    unsigned char value)
{
    if (textBuffer == NULL) return 0;
    /* Console and painter extents can differ during a mode change. Advance
       by logical rows, writing only their intersection with the painter. */
    while (count && row < dll_softpc_compat_text_rows) {
        unsigned long span = min(count, columns - column);
        unsigned long end = min(column + span, dll_softpc_compat_text_columns);
        if (column < end) {
            unsigned long cell = row * dll_softpc_compat_text_columns + column;
            for (; column < end; ++column, ++cell)
                textBuffer[cell * DLL_SOFTPC_COMPAT_TEXT_CELL_BYTES + byte_offset] = value;
            dll_softpc_compat_text_dirty = 1;
        }
        count -= span;
        column = 0;
        ++row;
    }
    return 1;
}

void dll_softpc_compat_standalone_dib_set_palette_entries(const PALETTEENTRY *entries,
    int count)
{
    int index;
    if (dll_softpc_compat_dib.info == NULL || entries == NULL || count <= 0) return;
    dll_softpc_compat_text_dirty = 1;
    if (count > (int)DLL_SOFTPC_COMPAT_DIB_COLOURS) count = (int)DLL_SOFTPC_COMPAT_DIB_COLOURS;
    for (index = 0; index < count; ++index) {
        dll_softpc_compat_dib.info->bmiColors[index].rgbRed = entries[index].peRed;
        dll_softpc_compat_dib.info->bmiColors[index].rgbGreen = entries[index].peGreen;
        dll_softpc_compat_dib.info->bmiColors[index].rgbBlue = entries[index].peBlue;
        dll_softpc_compat_dib.info->bmiColors[index].rgbReserved = 0;
    }
    dll_softpc_compat_standalone_dib_record_palette();
    dll_softpc_compat_standalone_dib_invalidate_all();
}

int softpc_standalone_dib_take_dirty(long *left, long *top, long *right,
    long *bottom)
{
    if (!dll_softpc_compat_dib.published.flags) return 0;
    *left = dll_softpc_compat_dib.published.rect.Left;
    *top = dll_softpc_compat_dib.published.rect.Top;
    *right = dll_softpc_compat_dib.published.rect.Right;
    *bottom = dll_softpc_compat_dib.published.rect.Bottom;
    dll_softpc_compat_dib.published.flags = 0;
    return 1;
}
