#ifndef SOFTPC_GDP_STATE_H_H
#define SOFTPC_GDP_STATE_H_H

#include <stddef.h>

/*
 * Private to the selected CCPU/CVIDC mirror.  GDP fields are native SoftPC
 * controller state, not guest addresses or externally visible identities.
 * Offsets are original GDP byte addresses below 4096; fields are allocated
 * on first access, retain their width and remain valid until destruction.
 */
void *softpc_gdp_create(void);
void softpc_gdp_destroy(void *state);
/* Release the C-VID global-data carrier owned by setup_global_data_ptr(). */
void softpc_gdp_destroy_global(void);
void *softpc_gdp_slot(const void *state, unsigned int original_offset,
    size_t native_width);

#endif
