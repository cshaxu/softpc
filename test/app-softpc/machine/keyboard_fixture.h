#ifndef APP_SOFTPC_MACHINE_TEST_KEYBOARD_FIXTURE_H
#define APP_SOFTPC_MACHINE_TEST_KEYBOARD_FIXTURE_H

#include <assert.h>
#include "insignia.h"
#include "host_def.h"
#include "ios.h"
#include "quick_ev.h"

extern void continue_output(void);

static inline half_word app_softpc_machine_test_keyboard_read(void)
{
    half_word status, value;
    unsigned events;
    continue_output();
    inb(0x64u, &status);
    /* Consecutive bytes use the original delayed-refill/interrupt queue,
       unlike a single controller command's immediate acknowledgement. */
    for (events = 0; !(status & 1u) && events != 64; ++events) {
        dispatch_q_event();
        inb(0x64u, &status);
    }
    assert((status & 1u) != 0u);
    inb(0x60u, &value);
    return value;
}

static inline void app_softpc_machine_test_keyboard_expect(half_word expected)
{
    assert(app_softpc_machine_test_keyboard_read() == expected);
}

#endif
