#include "lib/types/memory_interface.h"
#include "kvm/types/frame_interface.h"
#include "mirror_types_interface.h"
#include "host_def.h"
#include "platform_interface.h"
#include "devices/snapshot_interface.h"


#include "gmi.h"
#include "xt.h"
#include "config.h"
#include "gfx_upd.h"
#include "gvi.h"
#include "egaports.h"
#include "egamode.h"
#include "egagraph.h"
#include "egavideo.h"
#include "video.h"
#include "conapi.h"
#include "dib_surface_interface.h"
#include "nt_graph.h"


int app_softpc_compat_platform_presentation_is_graphics(void)
{
    return sc.ModeType == GRAPHICS;
}

void app_softpc_compat_platform_presentation_request_refresh(void)
{
    if (app_softpc_compat_platform_presentation_is_graphics())
        nt_mark_screen_refresh();
    else
        app_softpc_compat_standalone_text_damage();
}

void app_softpc_compat_platform_presentation_text_style(kvm_types_text_frame *frame)
{
    /* Consume the original calculated shape, before NT's percentage conversion.
       Device registers and split/hide semantics remain owned by the core. */
    frame->cursor_column = get_cur_x();
    frame->cursor_row = get_cur_y();
    frame->cursor_mode = is_cursor_visible() ? KVM_TYPES_CURSOR_HOST : KVM_TYPES_CURSOR_DISABLED;
    frame->cursor_phase = LIB_TRUE;
    frame->cursor[0] = (kvm_types_text_cursor_span){
        (lib_u32)get_cursor_start(),
        get_cursor_height() > 0 ? (lib_u32)get_cursor_height() : 0u };
    frame->cursor[1] = (kvm_types_text_cursor_span){
        (lib_u32)get_cursor_start1(),
        get_cursor_height1() > 0 ? (lib_u32)get_cursor_height1() : 0u };
    frame->underline_row = (lib_u32)get_underline_start();
}

lib_u8 app_softpc_compat_platform_text_underline(lib_u8 attribute)
{
    return (video_adapter == EGA || video_adapter == VGA) &&
        (attribute & UL_ATTR_MASK) == UL_ATTR;
}

int app_softpc_compat_platform_presentation_text_extent(unsigned long *out_columns,
    unsigned long *out_rows)
{
    extern int now_width, now_height;
    if (get_display_disabled() || get_mode_change_required() ||
        now_width <= 0 || now_height <= 0)
        return 0;
    /* textResize commits these dimensions for the selected text painter.
       Live controller registers may already describe the next graphics mode
       while the renderer still presents the preceding text surface. */
    *out_columns = (unsigned long)now_width;
    *out_rows = (unsigned long)now_height;
    return 1;
}

int app_softpc_compat_platform_presentation_fonts(lib_u8 *out_primary, lib_u8 *out_secondary,
                                       lib_u32 *out_height, lib_u32 *out_attribute_select)
{
    static const unsigned long font_offsets[8] = {
        0u, 0x4000u, 0x8000u, 0xc000u, 0x2000u, 0x6000u, 0xa000u, 0xe000u};
    unsigned long height;
    unsigned long character, bank;
    lib_u8 *fonts[] = {out_primary, out_secondary};
    unsigned long indices[2];

    if (EGA_planes == NULL) return 0;
    height = get_char_height();
    indices[0] = get_prim_font_index() & 7u;
    indices[1] = get_sec_font_index() & 7u;
    *out_height = height;
    *out_attribute_select = get_attrib_font_select() ? 1u : 0u;
    /* Preserve unsupported metadata for the receiving frame validator. No
       glyph may be copied beyond the fixed destination bank. Zero means the
       existing default height, not an unsupported font. */
    if (height == 0u) height = 16u;
    unsigned long banks = 1u + (indices[0] != indices[1]);
    for (bank = 0; bank < banks; ++bank) {
        byte *source = EGA_planes + FONT_BASE_ADDR + (font_offsets[indices[bank]] << 2);
        lib_memory_set(fonts[bank], 0, 256u * FONT_MAX_HEIGHT);
        if (height > FONT_MAX_HEIGHT) continue;
        for (character = 0; character < 256; ++character) {
            unsigned long row;
            for (row = 0; row < height; ++row) {
                unsigned long index = character * FONT_MAX_HEIGHT + row;
                fonts[bank][index] = source[index << 2];
            }
        }
    }
    if (banks == 1u) lib_memory_copy(out_secondary, out_primary, 256u * FONT_MAX_HEIGHT);
    return 1;
}

int app_softpc_compat_platform_video_buffers_init(void)
{
    if (!app_softpc_compat_standalone_dib_init()) return 0;
    host_init_screen();
    return video_copy != NULL && EGA_planes != NULL && DAC != NULL;
}

_Static_assert(APP_SOFTPC_COMPAT_DEVICES_DEVICE_VIDEO_PLANE_BYTES == 4u * EGA_PLANE_SIZE,
    "Archive must contain all four video planes");
_Static_assert(APP_SOFTPC_COMPAT_DEVICES_DEVICE_VIDEO_DAC_COUNT == VGA_DAC_SIZE,
    "Archive must contain the hardware palette");

int app_softpc_compat_devices_device_snapshot_capture_video_memory(
    app_softpc_compat_devices_device_video_memory_state *state)
{
    unsigned long index;

    if (EGA_planes == NULL || DAC == NULL)
        return 0;
    lib_memory_copy(state->plane, EGA_planes, sizeof(state->plane));
    for (index = 0u; index < APP_SOFTPC_COMPAT_DEVICES_DEVICE_VIDEO_DAC_COUNT; ++index) {
        state->dac[index][0] = (lib_u8)DAC[index].red;
        state->dac[index][1] = (lib_u8)DAC[index].green;
        state->dac[index][2] = (lib_u8)DAC[index].blue;
    }
    return 1;
}

int app_softpc_compat_devices_device_snapshot_restore_video_memory(
    const app_softpc_compat_devices_device_video_memory_state *state)
{
    unsigned long index;

    if (EGA_planes == NULL || DAC == NULL)
        return 0;
    lib_memory_copy(EGA_planes, state->plane, sizeof(state->plane));
    for (index = 0u; index < APP_SOFTPC_COMPAT_DEVICES_DEVICE_VIDEO_DAC_COUNT; ++index) {
        DAC[index].red = (half_word)state->dac[index][0];
        DAC[index].green = (half_word)state->dac[index][1];
        DAC[index].blue = (half_word)state->dac[index][2];
    }
    flag_palette_change_required();
    return 1;
}

int app_softpc_compat_devices_device_snapshot_rebuild_video_presentation(void)
{
    if (!app_softpc_compat_standalone_dib_init()) return 0;
    /* The archive restores controller registers directly.  Unlike normal
       port writes, that does not select the original painter or recreate its
       DIB.  Select the restored mode unconditionally: ModeType itself is
       derived by that original path, so it cannot decide whether to call it.
       An initial 1280x768 blank allocation is not a restored frame. */
    /* The original host caches geometry to avoid resize work on ordinary
       mode changes.  Those caches describe the pre-load surface, so reset
       them before the original selector derives the restored one. */
    resetWindowParams();
    if (choose_display_mode == NULL || !(*choose_display_mode)()) {
        return 0;
    }
    /* This direct selection consumes the pending register-mode change; leave
       the original painter eligible for the one full repaint below. */
    set_mode_change_required(FALSE);
    host_mark_screen_refresh();
    /* The normal graphics tick applies the restored indexed DAC before it
       paints.  Snapshot rebuilding paints synchronously instead, so perform
       that one required palette step here rather than publishing pixels
       through the still-zero default palette. */
    set_the_vlt();
    host_flush_screen();
    if (app_softpc_compat_platform_presentation_is_graphics())
        app_softpc_compat_standalone_dib_invalidate_all();
    return 1;
}
