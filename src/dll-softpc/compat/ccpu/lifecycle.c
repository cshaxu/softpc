#include "lifecycle_interface.h"
#include "abi_interface.h"

#include "lib/types/atomic_interface.h"

#if defined(_MSC_VER)
#define DLL_SOFTPC_COMPAT_CCPU_THREAD_LOCAL __declspec(thread)
#else
#define DLL_SOFTPC_COMPAT_CCPU_THREAD_LOCAL __thread
#endif

static DLL_SOFTPC_COMPAT_CCPU_THREAD_LOCAL dll_softpc_compat_ccpu_checkpoint_observer_fn dll_softpc_compat_ccpu_checkpoint_observer;
static DLL_SOFTPC_COMPAT_CCPU_THREAD_LOCAL void *dll_softpc_compat_ccpu_checkpoint_context;
static DLL_SOFTPC_COMPAT_CCPU_THREAD_LOCAL const softpc_ccpu_entry *dll_softpc_compat_ccpu_resume_entry;
static lib_atomic_i32 dll_softpc_compat_ccpu_checkpoint_observers;
static lib_atomic_i32 dll_softpc_compat_ccpu_exit_requested;

extern long simulate_level;

long dll_softpc_compat_ccpu_lifecycle_depth(void)
{
    return simulate_level;
}

void dll_softpc_compat_ccpu_lifecycle_observe(dll_softpc_compat_ccpu_checkpoint_observer_fn observer,
    void *context)
{
    int change = (observer != NULL) - (dll_softpc_compat_ccpu_checkpoint_observer != NULL);
    dll_softpc_compat_ccpu_checkpoint_observer = observer;
    dll_softpc_compat_ccpu_checkpoint_context = context;
    if (change != 0)
        (void)lib_atomic_i32_fetch_add_explicit(&dll_softpc_compat_ccpu_checkpoint_observers, change,
            LIB_MEMORY_ORDER_RELAXED);
}

void softpc_ccpu_lifecycle_checkpoint(int halted, unsigned long trap)
{
    const softpc_ccpu_entry entry = { halted, trap };
    /* Avoid emulated TLS lookup when no thread has an observer bound. */
    if (lib_atomic_i32_load_explicit(&dll_softpc_compat_ccpu_checkpoint_observers,
            LIB_MEMORY_ORDER_RELAXED) == 0) return;
    if (dll_softpc_compat_ccpu_checkpoint_observer == NULL) return;
    dll_softpc_compat_ccpu_checkpoint_observer(dll_softpc_compat_ccpu_checkpoint_context, (unsigned long)dll_softpc_compat_ccpu_lifecycle_depth(), &entry);
    /* A stop issued while the observer was parked must unwind before another
     * guest instruction, just like the existing executor callback exit. */
    if (softpc_ccpu_lifecycle_exit_requested())
        dll_softpc_compat_ccpu_lifecycle_return_outer();
}

int dll_softpc_compat_ccpu_entry_valid(unsigned long halted, unsigned long trap)
{
    return halted <= 1ul && trap <= halted;
}

int dll_softpc_compat_ccpu_lifecycle_resume(const softpc_ccpu_entry *entry)
{
    if (dll_softpc_compat_ccpu_lifecycle_depth() != 0 || entry == NULL ||
        !dll_softpc_compat_ccpu_entry_valid(entry->halted, entry->trap)) return 0;
    dll_softpc_compat_ccpu_resume_entry = entry;
    c_cpu_simulate();
    return 1;
}

int softpc_ccpu_lifecycle_take_entry(softpc_ccpu_entry *entry)
{
    if (dll_softpc_compat_ccpu_resume_entry == NULL) return 0;
    *entry = *dll_softpc_compat_ccpu_resume_entry;
    dll_softpc_compat_ccpu_resume_entry = NULL;
    return 1;
}

void dll_softpc_compat_ccpu_lifecycle_request_exit(void)
{
    lib_atomic_i32_store_explicit(&dll_softpc_compat_ccpu_exit_requested, 1,
        LIB_MEMORY_ORDER_RELEASE);
}

void dll_softpc_compat_ccpu_lifecycle_clear_exit(void)
{
    lib_atomic_i32_store_explicit(&dll_softpc_compat_ccpu_exit_requested, 0,
        LIB_MEMORY_ORDER_RELEASE);
}

void dll_softpc_compat_ccpu_lifecycle_clear_pending_interrupts(void)
{
    cpu_interrupt_map = 0;
}

int softpc_ccpu_lifecycle_exit_requested(void)
{
    return lib_atomic_i32_load_explicit(&dll_softpc_compat_ccpu_exit_requested,
        LIB_MEMORY_ORDER_ACQUIRE) != 0 &&
        dll_softpc_compat_ccpu_lifecycle_depth() != 0;
}

void dll_softpc_compat_ccpu_lifecycle_return_outer(void)
{
    simulate_level = 1;
    c_cpu_unsimulate();
}
