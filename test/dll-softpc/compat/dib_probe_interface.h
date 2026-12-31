#ifndef DLL_SOFTPC_COMPAT_TEST_DIB_PROBE_INTERFACE_H
#define DLL_SOFTPC_COMPAT_TEST_DIB_PROBE_INTERFACE_H

#include "lib/types/scalar_interface.h"

void dll_softpc_compat_test_verify_pointer_update_pixels(void);
void dll_softpc_compat_test_verify_dib_generation_readiness(void);
void dll_softpc_compat_test_verify_text_clear(void);
void dll_softpc_compat_test_verify_cursor_metadata(void);

typedef struct {
    lib_u8 *pixels;
    int width, height;
} dll_softpc_compat_test_painter;

dll_softpc_compat_test_painter dll_softpc_compat_test_current_painter(void);
const lib_u8 *dll_softpc_compat_test_pixels(unsigned long *width, unsigned long *height);
lib_u32 dll_softpc_compat_test_rgb(unsigned index);
void dll_softpc_compat_test_damage(long left, long right, long bottom);
void dll_softpc_compat_test_flip_red(void);
void dll_softpc_compat_test_drain_damage(void);
void dll_softpc_compat_test_expect_damage(long right, long bottom);
void dll_softpc_compat_test_prepare_paint(void);
void dll_softpc_compat_test_prepare_text(unsigned width, unsigned height);
void dll_softpc_compat_test_begin_character(lib_u8 value);
void dll_softpc_compat_test_end_character(void);
void dll_softpc_compat_test_attribute(lib_u8 value);

/* The observer checks the consumer while the injected surface is live. */
void dll_softpc_compat_test_padded(void (*observe)(void *, lib_status, const lib_u32 *),
    void *context);

#endif
