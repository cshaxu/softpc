#ifndef APP_SOFTPC_COMPAT_CCPU_LIFECYCLE_H
#define APP_SOFTPC_COMPAT_CCPU_LIFECYCLE_H

/* This standalone port-ABI boundary owns lifecycle-only access to the
   original CCPU. It does not interpret BOP/device behavior or express
   product lifecycle policy. */
void app_softpc_compat_ccpu_install_video_vector(void);
/* Bound and invoked only on the executor. The observer sees a precise CPU
 * phase and recursion depth; it decides whether a pending capture may stop.
 * Neither native stack addresses nor product state cross this port. */
typedef struct softpc_ccpu_entry {
    int halted;
    unsigned long trap;
} softpc_ccpu_entry;
typedef void (*app_softpc_compat_ccpu_checkpoint_observer_fn)(void *context,
    unsigned long depth, const softpc_ccpu_entry *entry);
/* Bind on the executing thread; clear its binding before that thread exits. */
void app_softpc_compat_ccpu_lifecycle_observe(app_softpc_compat_ccpu_checkpoint_observer_fn observer,
    void *context);
void softpc_ccpu_lifecycle_checkpoint(int halted, unsigned long trap);
/* Executor-only access to the original CPU recursion depth. */
long app_softpc_compat_ccpu_lifecycle_depth(void);
/* Only a halted entry can carry a pending trap. */
int app_softpc_compat_ccpu_entry_valid(unsigned long halted, unsigned long trap);
/* Resume only at an outer, previously captured entry on the executor.
 * CPU/device state must already be installed. No reset or new executor. */
int app_softpc_compat_ccpu_lifecycle_resume(const softpc_ccpu_entry *entry);
int softpc_ccpu_lifecycle_take_entry(softpc_ccpu_entry *entry);
void app_softpc_compat_ccpu_lifecycle_request_exit(void);
void app_softpc_compat_ccpu_lifecycle_clear_exit(void);
/* Clear asynchronous CCPU event bits only at the completed-run -> new-cold-run
   boundary. The original reset routine leaves this private map untouched. */
void app_softpc_compat_ccpu_lifecycle_clear_pending_interrupts(void);
int softpc_ccpu_lifecycle_exit_requested(void);
void app_softpc_compat_ccpu_lifecycle_return_outer(void);
/* Executor-only CCPU event bits shared with keyba and the state archive. */
extern unsigned long cpu_interrupt_map;

#endif
