#ifndef EMULATOR_SESSION_TEST_COMPOSITION_PROBE_H
#define EMULATOR_SESSION_TEST_COMPOSITION_PROBE_H

#include "../../lib/console/probe_interface.h"

static inline void emulator_session_test_fail_cleanup(lib_status status)
{ lib_console_test_probe.destroy_status = status; }

static inline lib_u32 emulator_session_test_disposals(void)
{ return lib_console_test_probe.destroys; }

#endif
