#ifndef SOFTPC_CCPU_HOST_CALLBACKS_H
#define SOFTPC_CCPU_HOST_CALLBACKS_H

int softpc_platform_has_pending_executor_event(void);
void softpc_platform_dispatch_pending_events(void);
void softpc_platform_wait_for_executor_event(void);

/* The executor binds one opaque state only while debugging. */
extern struct softpc_debug_state *softpc_active_debug;
int softpc_debug_begin(struct softpc_debug_state *);
void softpc_debug_retired(struct softpc_debug_state *);
void softpc_debug_access(struct softpc_debug_state *, unsigned long, unsigned long,
                         int, const unsigned char *, int);

static inline int softpc_host_debug_begin(void)
{
    return softpc_active_debug && softpc_debug_begin(softpc_active_debug);
}

static inline void softpc_host_debug_retired(void)
{
    if (softpc_active_debug) softpc_debug_retired(softpc_active_debug);
}

static inline void softpc_host_debug_access(unsigned long address, unsigned long bytes,
    int write, const unsigned char *data, int reversed)
{
    if (softpc_active_debug)
        softpc_debug_access(softpc_active_debug, address, bytes, write, data, reversed);
}

static inline unsigned long softpc_host_debug_read(unsigned long address,
    unsigned long bytes, unsigned long data)
{
    softpc_host_debug_access(address, bytes, 0, (const unsigned char *)&data, 0);
    return data;
}

#endif
