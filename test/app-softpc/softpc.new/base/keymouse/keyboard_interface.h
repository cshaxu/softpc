#ifndef SOFTPC_TEST_KEYBOARD_INTERFACE_H
#define SOFTPC_TEST_KEYBOARD_INTERFACE_H

/* Poll once. No pending output is represented by -1. */
int softpc_test_keyboard_output(void);
void softpc_test_keyboard_pulse_reset(void);
void softpc_test_verify_keyboard(void);
void softpc_test_verify_keyboard_irq(void);

#endif
