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
#include "nt_graph.h"

#define SOFTPC_DIB_MAX_WIDTH 1280u
#define SOFTPC_DIB_MAX_HEIGHT 768u
#define SOFTPC_DIB_COLOURS 256u
#define SOFTPC_TEXT_CELL_BYTES 4u

/* One process-lifetime surface. Only the monochrome painter needs a
 * staging buffer. The indexed painter shares its destination with V7. */
typedef struct {
    SMALL_RECT rect;
    int flags;
} dib_damage;

enum { DIB_DIRTY = 1, DIB_BODY_REFRESH = 2, DIB_BODY_DIRTY = 4 };

static struct {
    unsigned char bits[SOFTPC_DIB_MAX_WIDTH * SOFTPC_DIB_MAX_HEIGHT];
    unsigned char mono[SOFTPC_DIB_MAX_WIDTH / 8u * SOFTPC_DIB_MAX_HEIGHT];
    BITMAPINFO *info;
    unsigned long width, height, painter_stride, painter_bits_per_pixel;
    unsigned long generation, palette_updates;
    int ready;
    int trace;
    dib_damage pending, published;
} dib;

static int softpc_text_dirty = 1;
static unsigned long update_depth;

static void softpc_standalone_dib_set_default_geometry(void)
{
    dib.info->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    dib.info->bmiHeader.biWidth = SOFTPC_DIB_MAX_WIDTH;
    dib.info->bmiHeader.biHeight = -(LONG)SOFTPC_DIB_MAX_HEIGHT;
    dib.info->bmiHeader.biPlanes = 1;
    dib.info->bmiHeader.biBitCount = 8;
    dib.info->bmiHeader.biCompression = BI_RGB;
    dib.info->bmiHeader.biClrUsed = SOFTPC_DIB_COLOURS;
    dib.width = SOFTPC_DIB_MAX_WIDTH;
    dib.height = SOFTPC_DIB_MAX_HEIGHT;
    dib.painter_stride = SOFTPC_DIB_MAX_WIDTH;
    dib.painter_bits_per_pixel = 8u;
}

static void softpc_standalone_dib_record_palette(void)
{
    ++dib.palette_updates;
    if (getenv("SOFTPC_PALETTE_TRACE") != NULL) {
        const RGBQUAD *palette = dib.info->bmiColors;
        fprintf(stderr, "softpc palette[%lu] 1=%02x%02x%02x 4=%02x%02x%02x\n",
            dib.palette_updates - 1u,
            (unsigned int)palette[1].rgbRed,
            (unsigned int)palette[1].rgbGreen,
            (unsigned int)palette[1].rgbBlue,
            (unsigned int)palette[4].rgbRed,
            (unsigned int)palette[4].rgbGreen,
            (unsigned int)palette[4].rgbBlue);
        fflush(stderr);
    }
}

static SMALL_RECT full_surface(void)
{
    return (SMALL_RECT){0, 0, (SHORT)(dib.width - 1u), (SHORT)(dib.height - 1u)};
}

static void merge_damage(dib_damage *target, const SMALL_RECT *rect)
{
    if (!target->flags) {
        target->rect = *rect;
        target->flags = DIB_DIRTY;
        return;
    }
    if (rect->Left < target->rect.Left) target->rect.Left = rect->Left;
    if (rect->Top < target->rect.Top) target->rect.Top = rect->Top;
    if (rect->Right > target->rect.Right) target->rect.Right = rect->Right;
    if (rect->Bottom > target->rect.Bottom) target->rect.Bottom = rect->Bottom;
}

static void softpc_standalone_dib_copy_pending(void)
{
    long left;
    long top;
    long right;
    long bottom;
    unsigned long output_stride;
    long row;

    /* Indexed painters and the V7 pointer already share the output surface.
       Copying a second background over it would erase the composed pointer. */
    if (dib.painter_bits_per_pixel == 8u ||
        !(dib.pending.flags & DIB_BODY_DIRTY)) return;
    left = dib.pending.rect.Left;
    top = dib.pending.rect.Top;
    right = dib.pending.rect.Right;
    bottom = dib.pending.rect.Bottom;
    if (left < 0) left = 0;
    if (top < 0) top = 0;
    if (right >= (long)dib.width) right = (long)dib.width - 1;
    if (bottom >= (long)dib.height) bottom = (long)dib.height - 1;
    output_stride = (dib.width + 3u) & ~3u;
    for (row = top; row <= bottom; ++row) {
        unsigned long column;
        const unsigned char *source = dib.mono +
            (lib_size)row * dib.painter_stride;
        unsigned char *destination = dib.bits +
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
void softpc_standalone_dib_invalidate_all(void)
{
    if (dib.info == NULL) return;
    SMALL_RECT rect = full_surface();
    (void)softpc_standalone_dib_damage(&rect, FALSE);
}

/* nt_cga.c owns the original text update algorithm.  Its Windows console
   sharing buffer becomes standalone-owned storage; the frontend consumes it
   through the DIB/text presenter instead of a console server. */
PBYTE textBuffer;
static unsigned long softpc_text_columns, softpc_text_rows;

void softpc_standalone_text_release(void)
{
    lib_release(textBuffer);
    textBuffer = NULL;
    softpc_text_columns = softpc_text_rows = 0u;
}

int softpc_standalone_text_prepare(unsigned long columns, unsigned long rows)
{
    if (columns == 0u || rows == 0u ||
        (lib_size)columns > LIB_SIZE_MAX / rows / SOFTPC_TEXT_CELL_BYTES) return 0;
    if (textBuffer && columns == softpc_text_columns && rows == softpc_text_rows) return 1;
    softpc_standalone_text_release();
    softpc_text_columns = columns; softpc_text_rows = rows;
    textBuffer = lib_allocate_zero((lib_size)columns * rows, SOFTPC_TEXT_CELL_BYTES);
    return textBuffer != NULL;
}

int softpc_standalone_dib_init(void)
{
    if (textBuffer == NULL && !softpc_standalone_text_prepare(80u, 25u)) return 0;
    if (dib.info != NULL) return 1;
    dib.info = lib_allocate_zero(1u, sizeof(BITMAPINFOHEADER) +
        SOFTPC_DIB_COLOURS * sizeof(RGBQUAD));
    if (dib.info == NULL) return 0;
    /* Trace selection follows this process-lifetime surface. */
    dib.trace = getenv("SOFTPC_DIB_TRACE") != NULL;
    softpc_standalone_dib_set_default_geometry();
    /* The frontend owns dib.info for its whole lifetime.  Do not
       publish it through the historical console buffer: nt_graph owns and
       frees that slot whenever it rebuilds an indexed painter DIB. */
    sc.ScreenBufHandle = NULL;
    sc.ConsoleBufInfo.lpBitMap = NULL;
    sc.ConsoleBufInfo.lpBitMapInfo = NULL;
    sc.ConsoleBufInfo.dwBitMapInfoLength = 0;
    sc.ConsoleBufInfo.dwUsage = 0;
    sc.ConsoleBufInfo.hMutex = NULL;
    sc.PC_W_Width = SOFTPC_DIB_MAX_WIDTH;
    sc.PC_W_Height = SOFTPC_DIB_MAX_HEIGHT;
    DIBData = (char *)dib.bits;
    MonoDIB = dib.info;
    CGADIB = dib.info;
    EGADIB = dib.info;
    VGADIB = dib.info;
    return 1;
}

int softpc_standalone_dib_bind(PBITMAPINFO painter_info)
{
    int width;
    int height;
    int bits_per_pixel;

    if (painter_info == NULL || !softpc_standalone_dib_init()) return 0;
    width = (int)painter_info->bmiHeader.biWidth;
    height = (int)painter_info->bmiHeader.biHeight;
    if (height < -(int)SOFTPC_DIB_MAX_HEIGHT) return 0;
    if (height < 0) height = -height;
    bits_per_pixel = (int)painter_info->bmiHeader.biBitCount;
    if (width <= 0 || height <= 0 || width > (int)SOFTPC_DIB_MAX_WIDTH ||
        height > (int)SOFTPC_DIB_MAX_HEIGHT || (bits_per_pixel != 1 &&
        bits_per_pixel != 8)) return 0;

    dib.info->bmiHeader.biWidth = width;
    dib.info->bmiHeader.biHeight = -height;
    dib.info->bmiHeader.biBitCount = 8;
    dib.info->bmiHeader.biSizeImage =
        (DWORD)(((unsigned long)width + 3u) & ~3u) * (DWORD)height;
    dib.width = (unsigned long)width;
    dib.height = (unsigned long)height;
    dib.painter_bits_per_pixel = (unsigned long)bits_per_pixel;
    dib.painter_stride = (((unsigned long)width *
        dib.painter_bits_per_pixel + 31u) & ~31u) / 8u;
    lib_memory_set(dib.bits, 0, (lib_size)dib.info->bmiHeader.biSizeImage);
    if (bits_per_pixel == 1) lib_memory_set(dib.mono, 0,
        (lib_size)dib.painter_stride * (lib_size)height);

    sc.ConsoleBufInfo.lpBitMap = bits_per_pixel == 8 ? dib.bits :
        dib.mono;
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
        ((lib_size)height - 1u) * dib.painter_stride;
    MonoDIB = painter_info;
    CGADIB = painter_info;
    EGADIB = painter_info;
    VGADIB = painter_info;
    /* Binding only replaces the staging destination. It cannot publish a
       frame; the enclosing display-update transaction does that at its end. */
    dib.published.flags = 0;
    dib.pending.flags = 0;
    dib.ready = 0;
    ++dib.generation;
    /* A replacement has no preserved pixels. Reuse the original full-refresh
       request, whose dirty total forces all selected graphics update loops
       to reconstruct their whole screen, including split/wrapped surfaces. */
    host_mark_screen_refresh();
    if (dib.trace) {
        fprintf(stderr, "softpc dib bind %dx%dx%d\n", width, height,
            bits_per_pixel);
        fflush(stderr);
    }
    return 1;
}

void softpc_standalone_dib_begin_update(void)
{
    ++update_depth;
}

extern void draw_v7ptr(void);
static void softpc_standalone_dib_finish_update(int host);

extern void nt_start_update(void);

void softpc_standalone_dib_begin_host_update(void)
{
    softpc_standalone_dib_begin_update();
    if (update_depth == 1u) (*clear_v7ptr)(0, 0);
    nt_start_update();
}

void softpc_standalone_dib_end_host_update(void)
{
    softpc_standalone_dib_finish_update(1);
}

unsigned long softpc_standalone_dib_generation(void)
{
    return dib.generation;
}

int softpc_standalone_dib_body_ready(void)
{
    return dib.ready ||
        (dib.pending.flags & DIB_BODY_REFRESH) != 0;
}

void softpc_standalone_dib_end_update(void)
{
    softpc_standalone_dib_finish_update(0);
}

static void softpc_standalone_dib_finish_update(int host)
{
    if (update_depth == 0u) return;
    /* Keep the transaction open while V7 reports its own damage. */
    if (update_depth == 1u) {
        if (host && dib.painter_bits_per_pixel == 1u) (*clear_v7ptr)(0, 0);
        softpc_standalone_dib_copy_pending();
        if (host) draw_v7ptr();
    }
    if (--update_depth != 0u) return;
    if (sc.ModeType != GRAPHICS) softpc_text_dirty = 1;
    if (!dib.pending.flags) return;
    /* A new binding needs a full body before pointer or palette changes
       can publish it. Keep previous unconsumed damage across updates. */
    if (dib.ready) merge_damage(&dib.published, &dib.pending.rect);
    else if (dib.pending.flags & DIB_BODY_REFRESH) {
        dib.ready = 1;
        dib.published = (dib_damage){full_surface(), DIB_DIRTY};
    }
    dib.pending.flags = 0;
}

BOOL softpc_standalone_dib_damage(const SMALL_RECT *rect, BOOL body)
{
    if (dib.info == NULL || rect == NULL ||
        rect->Right < rect->Left || rect->Bottom < rect->Top ||
        rect->Right < 0 || rect->Bottom < 0 ||
        rect->Left >= (long)dib.width ||
        rect->Top >= (long)dib.height) return FALSE;
    softpc_standalone_dib_begin_update();
    merge_damage(&dib.pending, rect);
    /* screen_refresh_required's 1000000 sentinel selects a whole-screen
       repaint; a successful incremental body patch is not that proof. */
    if (body) {
        dib.pending.flags |= DIB_BODY_DIRTY;
        if (!dib.ready && dib.generation != 0u &&
            getVideodirty_total() >= 1000000L)
            dib.pending.flags |= DIB_BODY_REFRESH;
    }
    if (dib.trace) {
        fprintf(stderr, "softpc dib dirty %d,%d-%d,%d\n", (int)rect->Left,
            (int)rect->Top, (int)rect->Right, (int)rect->Bottom);
        fflush(stderr);
    }
    softpc_standalone_dib_end_update();
    return TRUE;
}

int softpc_standalone_dib_surface(const void **bits_out, const void **info_out,
    unsigned long *width_out, unsigned long *height_out)
{
    if (dib.info == NULL) return 0;
    *bits_out = dib.bits;
    *info_out = dib.info;
    *width_out = dib.width;
    *height_out = dib.height;
    return 1;
}

int softpc_standalone_text_surface(const void **cells_out,
    unsigned long *columns_out, unsigned long *rows_out,
    unsigned long *stride_out, unsigned long *cell_bytes_out)
{
    if (textBuffer == NULL) return 0;
    *cells_out = textBuffer;
    *columns_out = softpc_text_columns;
    *rows_out = softpc_text_rows;
    *stride_out = softpc_text_columns;
    *cell_bytes_out = SOFTPC_TEXT_CELL_BYTES;
    return 1;
}

void softpc_standalone_text_damage(void)
{
    softpc_text_dirty = 1;
}

int softpc_standalone_text_take_dirty(void)
{
    if (update_depth != 0u || !softpc_text_dirty) return 0;
    softpc_text_dirty = 0;
    return 1;
}

int softpc_standalone_text_surface_fill(unsigned long column, unsigned long row,
    unsigned long columns, unsigned long count, unsigned long byte_offset,
    unsigned char value)
{
    if (textBuffer == NULL) return 0;
    /* Console and painter extents can differ during a mode change. Advance
       by logical rows, writing only their intersection with the painter. */
    while (count && row < softpc_text_rows) {
        unsigned long span = min(count, columns - column);
        unsigned long end = min(column + span, softpc_text_columns);
        if (column < end) {
            unsigned long cell = row * softpc_text_columns + column;
            for (; column < end; ++column, ++cell)
                textBuffer[cell * SOFTPC_TEXT_CELL_BYTES + byte_offset] = value;
            softpc_text_dirty = 1;
        }
        count -= span;
        column = 0;
        ++row;
    }
    return 1;
}

void softpc_standalone_dib_set_palette_entries(const PALETTEENTRY *entries,
    int count)
{
    int index;
    if (dib.info == NULL || entries == NULL || count <= 0) return;
    softpc_text_dirty = 1;
    if (count > (int)SOFTPC_DIB_COLOURS) count = (int)SOFTPC_DIB_COLOURS;
    for (index = 0; index < count; ++index) {
        dib.info->bmiColors[index].rgbRed = entries[index].peRed;
        dib.info->bmiColors[index].rgbGreen = entries[index].peGreen;
        dib.info->bmiColors[index].rgbBlue = entries[index].peBlue;
        dib.info->bmiColors[index].rgbReserved = 0;
    }
    softpc_standalone_dib_record_palette();
    softpc_standalone_dib_invalidate_all();
}

int softpc_standalone_dib_take_dirty(long *left, long *top, long *right,
    long *bottom)
{
    if (!dib.published.flags) return 0;
    *left = dib.published.rect.Left;
    *top = dib.published.rect.Top;
    *right = dib.published.rect.Right;
    *bottom = dib.published.rect.Bottom;
    dib.published.flags = 0;
    return 1;
}
