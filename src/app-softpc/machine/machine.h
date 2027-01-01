#ifndef APP_SOFTPC_MACHINE_H
#define APP_SOFTPC_MACHINE_H

#include "machine_interface.h"

app_softpc_machine_result app_softpc_machine_reset_for_image(app_softpc_machine *machine,
    const struct app_softpc_machine_snapshot_image *image);
app_softpc_machine_result app_softpc_machine_instruction_pointer(
    const app_softpc_machine *machine, lib_u16 *cs, lib_u32 *eip);
app_softpc_machine_result app_softpc_machine_key_scancode(app_softpc_machine *machine,
    lib_u8 scan_code);
/* Deliver an original SoftPC keyboard key number after host mapping. */
app_softpc_machine_result app_softpc_machine_key_number(app_softpc_machine *machine,
    lib_u8 key_number, lib_u8 released);
/* The standalone runtime owns the original host heartbeat.  Direct
 * test calls may keep it disabled; the product executor enables it only after
 * reset has returned to the public machine boundary. */
void app_softpc_machine_set_heartbeat(app_softpc_machine *machine, int enabled);
/* Inject relative host-pointer movement into the original Microsoft Bus
 * Mouse adapter. Button values are zero (up) or nonzero (down). */
app_softpc_machine_result app_softpc_machine_mouse_input(app_softpc_machine *machine,
    lib_i32 delta_x, lib_i32 delta_y, lib_u8 left_down, lib_u8 right_down);

int app_softpc_machine_presentation_is_graphics(const app_softpc_machine *machine);

/* Consume completed host-text update readiness on the executor only. */
int app_softpc_machine_presentation_take_text_dirty(const app_softpc_machine *machine);

/* Borrow the original nt_cga text-presenter surface.  Cells are four bytes
 * wide in this standalone build: the character and attribute occupy the
 * first two bytes, followed by the original renderer's padding.  The caller
 * must not mutate the surface or retain it after machine destruction. */
lib_status app_softpc_machine_presentation_text(const app_softpc_machine *machine,
    const void **out_cells, lib_u32 *out_columns, lib_u32 *out_rows,
    lib_u32 *out_stride, lib_u32 *out_cell_bytes, lib_bool *out_available);

/* The original VGA attribute controller may select a second character map
   through attribute bit 3.  Presentation consumers need both loaded maps;
   they must not substitute a host font for either one. Each glyph occupies
   its original 32-byte slot, with unused rows zeroed. */
int app_softpc_machine_presentation_fonts(const app_softpc_machine *machine,
    lib_u8 out_primary[256u * 32u], lib_u8 out_secondary[256u * 32u],
    lib_u32 *out_height, lib_u32 *out_attribute_select);

/* Paused-executor debugger preflight; no partial write on invalid ranges. */
lib_status app_softpc_machine_debug_memory(void *context, lib_u32 address,
    lib_u8 *data, lib_u8 bytes, lib_bool write);

#endif
