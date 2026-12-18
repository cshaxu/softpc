#ifndef SOFTPC_TEST_PLATFORM_PROBE_INTERFACE_H
#define SOFTPC_TEST_PLATFORM_PROBE_INTERFACE_H

typedef void (*platform_action)(void *context);
void probe_host(void);
void probe_reset_failures(platform_action reject_reset, void *context);
void probe_clocks(platform_action run, platform_action reject_run, void *context);
void probe_halt(platform_action reject_run, void *context);
void probe_shutdown(void);
void probe_sound_start(platform_action reject_reset, void *context);
void probe_sound_stop(platform_action reject_run, void *context);

#endif
