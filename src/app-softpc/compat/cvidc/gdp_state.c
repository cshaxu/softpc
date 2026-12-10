#include "lib/types/types_interface.h"
#include "mirror_types.h"
#include "evid_c.h"
#include "gdp_state.h"


extern IHP Gdp;

/* Selected GDP field offsets fit below 4 KiB. Index every byte offset:
 * generated subfields need not be aligned. Field storage remains independent. */
#define SOFTPC_GDP_SLOT_COUNT 4096u
#define SOFTPC_GDP_MAGIC 0x47504453u

typedef struct softpc_gdp_slot_record {
    lib_size native_width;
    void *storage;
} softpc_gdp_slot_record;

typedef struct softpc_gdp_state {
    lib_u32 magic;
    softpc_gdp_slot_record slots[SOFTPC_GDP_SLOT_COUNT];
} softpc_gdp_state;

static lib_size softpc_gdp_vga_native_offset(unsigned int original_offset)
{
    switch (original_offset) {
    case 1280u: return offsetof(struct VGAGLOBALSETTINGS, latches);
    case 1284u: return offsetof(struct VGAGLOBALSETTINGS, VGA_rplane);
    case 1288u: return offsetof(struct VGAGLOBALSETTINGS, VGA_wplane);
    case 1292u: return offsetof(struct VGAGLOBALSETTINGS, scratch);
    case 1296u: return offsetof(struct VGAGLOBALSETTINGS, sr_masked_val);
    case 1300u: return offsetof(struct VGAGLOBALSETTINGS, sr_nmask);
    case 1304u: return offsetof(struct VGAGLOBALSETTINGS, data_and_mask);
    case 1308u: return offsetof(struct VGAGLOBALSETTINGS, data_xor_mask);
    case 1312u: return offsetof(struct VGAGLOBALSETTINGS, latch_xor_mask);
    case 1316u: return offsetof(struct VGAGLOBALSETTINGS, bit_prot_mask);
    case 1320u: return offsetof(struct VGAGLOBALSETTINGS, plane_enable);
    case 1324u: return offsetof(struct VGAGLOBALSETTINGS, plane_enable_mask);
    case 1328u: return offsetof(struct VGAGLOBALSETTINGS, sr_lookup);
    case 1332u: return offsetof(struct VGAGLOBALSETTINGS, fwd_str_read_addr);
    case 1336u: return offsetof(struct VGAGLOBALSETTINGS, bwd_str_read_addr);
    case 1340u: return offsetof(struct VGAGLOBALSETTINGS, dirty_total);
    case 1344u: return offsetof(struct VGAGLOBALSETTINGS, dirty_low);
    case 1348u: return offsetof(struct VGAGLOBALSETTINGS, dirty_high);
    case 1352u: return offsetof(struct VGAGLOBALSETTINGS, video_copy);
    case 1356u: return offsetof(struct VGAGLOBALSETTINGS, mark_byte);
    case 1360u: return offsetof(struct VGAGLOBALSETTINGS, mark_word);
    case 1364u: return offsetof(struct VGAGLOBALSETTINGS, mark_string);
    case 1368u: return offsetof(struct VGAGLOBALSETTINGS, read_shift_count);
    case 1372u: return offsetof(struct VGAGLOBALSETTINGS, read_mapped_plane);
    /* Generated suffixes denote low-order subfields, not native byte offsets.
     * Keep their storage identical to the existing full-width field. */
    case 1378u:
    case 1379u:
    case 1376u: return offsetof(struct VGAGLOBALSETTINGS, colour_comp);
    case 1382u:
    case 1383u:
    case 1380u: return offsetof(struct VGAGLOBALSETTINGS, dont_care);
    case 1384u: return offsetof(struct VGAGLOBALSETTINGS, v7_bank_vid_copy_off);
    /* The original 32-bit C-VID name at this offset is
     * video_base_lin_addr.  The selected CCPU owns the shared aggregate and
     * represents the same slot as video_base_ls0 at native pointer width. */
    case 1388u: return offsetof(struct VGAGLOBALSETTINGS, video_base_ls0);
    case 1392u: return offsetof(struct VGAGLOBALSETTINGS, route_reg1);
    case 1396u: return offsetof(struct VGAGLOBALSETTINGS, route_reg2);
    case 1400u: return offsetof(struct VGAGLOBALSETTINGS, screen_ptr);
    case 1407u:
    case 1404u: return offsetof(struct VGAGLOBALSETTINGS, rotate);
    case 1408u: return offsetof(struct VGAGLOBALSETTINGS, calc_data_xor);
    case 1412u: return offsetof(struct VGAGLOBALSETTINGS, calc_latch_xor);
    case 1416u: return offsetof(struct VGAGLOBALSETTINGS, read_byte_addr);
    case 1420u: return offsetof(struct VGAGLOBALSETTINGS, v7_fg_latches);
    case 1424u: return offsetof(struct VGAGLOBALSETTINGS, GCRegs);
    case 1428u: return offsetof(struct VGAGLOBALSETTINGS, lastGCindex);
    case 1429u: return offsetof(struct VGAGLOBALSETTINGS, dither);
    case 1430u: return offsetof(struct VGAGLOBALSETTINGS, wrmode);
    case 1431u: return offsetof(struct VGAGLOBALSETTINGS, chain);
    case 1432u: return offsetof(struct VGAGLOBALSETTINGS, wrstate);
    default: return (lib_size)-1;
    }
}

void *softpc_gdp_create(void)
{
    softpc_gdp_state *state = (softpc_gdp_state *)lib_allocate_zero(1u, sizeof(*state));

    if (state != NULL) state->magic = SOFTPC_GDP_MAGIC;
    return state;
}

void softpc_gdp_destroy(void *value)
{
    softpc_gdp_state *state = (softpc_gdp_state *)value;
    unsigned int index;

    if (state == NULL || state->magic != SOFTPC_GDP_MAGIC) return;
    for (index = 0u; index < SOFTPC_GDP_SLOT_COUNT; ++index) lib_release(state->slots[index].storage);
    state->magic = 0u;
    lib_release(state);
}

void softpc_gdp_destroy_global(void)
{
    softpc_gdp_destroy(Gdp);
    Gdp = (IHP)0;
}

void *softpc_gdp_slot(const void *value, unsigned int original_offset,
    lib_size native_width)
{
    softpc_gdp_state *state = (softpc_gdp_state *)value;
    softpc_gdp_slot_record *slot;

    if (state == NULL || state->magic != SOFTPC_GDP_MAGIC || native_width == 0u ||
        original_offset >= SOFTPC_GDP_SLOT_COUNT)
        return NULL;
    slot = &state->slots[original_offset];
    if (slot->storage != NULL)
        return slot->native_width == native_width ? slot->storage : NULL;
    slot->storage = lib_allocate_zero(1u, native_width);
    if (slot->storage == NULL) return NULL;
    slot->native_width = native_width;
    return slot->storage;
}

void *softpc_gdp_rule_slot(void *state, unsigned int original_offset,
    lib_size native_width)
{
    lib_size member_offset = softpc_gdp_vga_native_offset(original_offset);

    if (member_offset != (lib_size)-1) {
        void *vga = softpc_gdp_slot(state, 1280u,
            sizeof(struct VGAGLOBALSETTINGS));
        if (vga == NULL) return NULL;
        return (unsigned char *)vga + member_offset;
    }
    return softpc_gdp_slot(state, original_offset, native_width);
}
