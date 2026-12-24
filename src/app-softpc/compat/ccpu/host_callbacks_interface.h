#ifndef APP_SOFTPC_COMPAT_CCPU_HOST_CALLBACKS_H
#define APP_SOFTPC_COMPAT_CCPU_HOST_CALLBACKS_H

int softpc_platform_has_pending_executor_event(void);
void softpc_platform_dispatch_pending_events(void);
void softpc_platform_wait_for_executor_event(void);
int softpc_host_debug_begin(void);
void softpc_host_debug_retired(void);
void softpc_host_debug_access(unsigned long, unsigned long, int,
                             const unsigned char *, int);
unsigned long softpc_host_debug_read(unsigned long, unsigned long, unsigned long);

#endif
