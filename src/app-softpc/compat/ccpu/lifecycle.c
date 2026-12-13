#include "lifecycle.h"
#include "abi.h"

#include "lib/types/atomic.h"

#if defined(_MSC_VER)
#define SOFTPC_CCPU_THREAD_LOCAL __declspec(thread)
#else
#define SOFTPC_CCPU_THREAD_LOCAL __thread
#endif

static SOFTPC_CCPU_THREAD_LOCAL softpc_ccpu_checkpoint_observer checkpoint_observer;
static SOFTPC_CCPU_THREAD_LOCAL void *checkpoint_context;
static SOFTPC_CCPU_THREAD_LOCAL const softpc_ccpu_entry *resume_entry;
static lib_atomic_i32 checkpoint_observers;
static lib_atomic_i32 softpc_ccpu_exit_requested;

extern long simulate_level;

long softpc_ccpu_lifecycle_depth(void)
{
    return simulate_level;
}


void softpc_ccpu_lifecycle_observe(softpc_ccpu_checkpoint_observer observer,
    void *context)
{
    int change = (observer != NULL) - (checkpoint_observer != NULL);
    checkpoint_observer = observer;
    checkpoint_context = context;
    if (change != 0)
        (void)lib_atomic_i32_fetch_add_explicit(&checkpoint_observers, change,
            LIB_MEMORY_ORDER_RELAXED);
}

void softpc_ccpu_lifecycle_checkpoint(int halted, unsigned long trap)
{
    const softpc_ccpu_entry entry = { halted, trap };
    /* Avoid emulated TLS lookup when no thread has an observer bound. */
    if (lib_atomic_i32_load_explicit(&checkpoint_observers,
            LIB_MEMORY_ORDER_RELAXED) == 0) return;
    if (checkpoint_observer == NULL) return;
    checkpoint_observer(checkpoint_context, (unsigned long)softpc_ccpu_lifecycle_depth(), &entry);
    /* A stop issued while the observer was parked must unwind before another
     * guest instruction, just like the existing executor callback exit. */
    if (softpc_ccpu_lifecycle_exit_requested())
        softpc_ccpu_lifecycle_return_outer();
}

int softpc_ccpu_lifecycle_resume(const softpc_ccpu_entry *entry)
{
    if (softpc_ccpu_lifecycle_depth() != 0 || entry == NULL ||
        (entry->halted != 0 && entry->halted != 1) || entry->trap > 1ul ||
        (!entry->halted && entry->trap != 0ul)) return 0;
    resume_entry = entry;
    c_cpu_simulate();
    resume_entry = NULL;
    return 1;
}

int softpc_ccpu_lifecycle_take_entry(softpc_ccpu_entry *entry)
{
    if (resume_entry == NULL) return 0;
    *entry = *resume_entry;
    resume_entry = NULL;
    return 1;
}

void softpc_ccpu_lifecycle_request_exit(void)
{
    lib_atomic_i32_store_explicit(&softpc_ccpu_exit_requested, 1,
        LIB_MEMORY_ORDER_RELEASE);
}

void softpc_ccpu_lifecycle_clear_exit(void)
{
    lib_atomic_i32_store_explicit(&softpc_ccpu_exit_requested, 0,
        LIB_MEMORY_ORDER_RELEASE);
}

void softpc_ccpu_lifecycle_clear_pending_interrupts(void)
{
    unsigned long *interrupt_map = softpc_ccpu_interrupt_map_address();
    if (interrupt_map != NULL) *interrupt_map = 0u;
}

int softpc_ccpu_lifecycle_exit_requested(void)
{
    return lib_atomic_i32_load_explicit(&softpc_ccpu_exit_requested,
        LIB_MEMORY_ORDER_ACQUIRE) != 0 &&
        softpc_ccpu_lifecycle_depth() != 0;
}

void softpc_ccpu_lifecycle_return_outer(void)
{
    simulate_level = 1;
    c_cpu_unsimulate();
}
