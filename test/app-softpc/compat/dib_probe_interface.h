#ifndef APP_SOFTPC_COMPAT_TEST_DIB_PROBE_INTERFACE_H
#define APP_SOFTPC_COMPAT_TEST_DIB_PROBE_INTERFACE_H

#include "lib/types/scalar_interface.h"

void app_softpc_compat_test_verify_pointer_update_pixels(void);
void app_softpc_compat_test_verify_dib_generation_readiness(void);
void app_softpc_compat_test_verify_text_clear(void);
void app_softpc_compat_test_verify_cursor_metadata(void);

typedef struct {
    lib_u8 *pixels;
    int width, height;
} app_softpc_compat_test_painter;

app_softpc_compat_test_painter app_softpc_compat_test_current_painter(void);
const lib_u8 *app_softpc_compat_test_pixels(unsigned long *width, unsigned long *height);
lib_u32 app_softpc_compat_test_rgb(unsigned index);
void app_softpc_compat_test_damage(long left, long right, long bottom);
void app_softpc_compat_test_flip_red(void);
void app_softpc_compat_test_drain_damage(void);
void app_softpc_compat_test_expect_damage(long right, long bottom);
void app_softpc_compat_test_prepare_paint(void);
void app_softpc_compat_test_prepare_text(unsigned width, unsigned height);
void app_softpc_compat_test_begin_character(lib_u8 value);
void app_softpc_compat_test_end_character(void);
void app_softpc_compat_test_attribute(lib_u8 value);

/* The observer checks the consumer while the injected surface is live. */
void app_softpc_compat_test_padded(void (*observe)(void *, lib_status, const lib_u32 *),
    void *context);

#endif
