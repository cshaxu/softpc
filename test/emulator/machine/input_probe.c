#include "input_probe_interface.h"
#include "lib/types/test_interface.h"
#include "emulator/machine/input_queue.h"

static lib_size emulator_machine_test_count, emulator_machine_test_limit;
static lib_status emulator_machine_test_rejection;

static lib_status emulator_machine_test_push(emulator_machine_input_queue *queue,
    const kvm_types_input_event *event)
{
    ++emulator_machine_test_count;
    return emulator_machine_input_queue_push(queue, event);
}
#define emulator_machine_input_queue_push emulator_machine_test_push
#include "emulator/machine/machine.c"
#undef emulator_machine_input_queue_push

lib_size emulator_machine_test_attempts(void) { return emulator_machine_test_count; }

static void emulator_machine_test_wake(void *context)
{
    emulator_machine *machine = context;
    if (emulator_machine_test_rejection == LIB_STATUS_INVALID_STATE &&
        emulator_machine_test_count == emulator_machine_test_limit)
        emulator_machine_input_queue_admit(&machine->input_queue, LIB_FALSE);
}

/* With the executor stopped, only this test owns the pending input. */
void emulator_machine_test_admit(emulator_machine *machine, lib_size count, lib_status rejection)
{
    emulator_machine_input_queue *queue = &machine->input_queue;
    emulator_machine_input_queue_clear(queue);
    emulator_machine_test_count = 0;
    emulator_machine_test_limit = count;
    emulator_machine_test_rejection = rejection;
    machine->driver.context = machine;
    machine->driver.request_wake = emulator_machine_test_wake;
    emulator_machine_input_queue_admit(queue, (rejection != LIB_STATUS_INVALID_STATE || count != 0u) ? LIB_TRUE : LIB_FALSE);
    if (rejection == LIB_STATUS_LIMIT_EXCEEDED) {
        for (lib_size i = count + 1u; i < EMULATOR_MACHINE_INPUT_QUEUE_CAPACITY; ++i)
            lib_test_assert(emulator_machine_input_queue_push(queue, &(kvm_types_input_event){0}) == LIB_STATUS_OK);
    }
}

lib_bool emulator_machine_test_take(emulator_machine *machine, kvm_types_input_event *event)
{
    while (emulator_machine_input_queue_pop(&machine->input_queue, event))
        if (event->data.key.scan_code) return LIB_TRUE;
    return LIB_FALSE;
}

static void emulator_machine_test_idle(void *context) { (void)context; }
static _Thread_local emulator_machine_executor_callback emulator_machine_test_execute;
static _Thread_local void *emulator_machine_test_data;
static lib_bool emulator_machine_test_reset(void *context) { (void)context; return LIB_TRUE; }
static lib_bool emulator_machine_test_run(void *context)
{
    (void)context;
    emulator_machine_test_execute(emulator_machine_test_data);
    return LIB_TRUE;
}

static void emulator_machine_test_state(void *event, emulator_machine_state state, lib_u32 generation)
{
    (void)generation;
    if (state == EMULATOR_MACHINE_RESET_COMPLETED) lib_base_sync_event_signal(event);
}

void emulator_machine_test_reset_paused(emulator_machine *machine)
{
    lib_base_sync_event *ready;
    lib_test_assert(lib_base_sync_event_create(LIB_BASE_SYNC_EVENT_MANUAL_RESET, &ready) == LIB_STATUS_OK);
    emulator_machine_set_state_sink(machine, emulator_machine_test_state, ready);
    lib_test_assert(emulator_machine_reset(machine));
    lib_test_assert(lib_base_sync_event_wait(ready, 5000u) == LIB_BASE_SYNC_WAIT_SIGNALED);
    emulator_machine_set_state_sink(machine, LIB_NULL, LIB_NULL);
    lib_base_sync_event_destroy(ready);
}
static void emulator_machine_test_heartbeat(void *context, lib_bool on) { (void)context; (void)on; }
static void emulator_machine_test_callback(void *context, emulator_machine_executor_callback callback, void *data)
{ (void)context; emulator_machine_test_execute = callback; emulator_machine_test_data = data; }
static void emulator_machine_test_input(void *context, const kvm_types_input_event *event)
{ (void)context; (void)event; }
static lib_status emulator_machine_test_frame(void *context, kvm_types_window_frame_storage *frame, lib_bool *produced)
{ (void)context; (void)frame; *produced = LIB_FALSE; return LIB_STATUS_OK; }
static lib_status emulator_machine_test_capture(void *context, lib_u32 generation, kvm_types_frame_fill fill,
    void *source, const kvm_types_window_frame **frame)
{ (void)context; (void)generation; (void)fill; (void)source; *frame = LIB_NULL; return LIB_STATUS_OK; }

emulator_machine *emulator_machine_test_stopped(emulator_machine_driver driver)
{
    emulator_machine *machine;
    driver.reset = emulator_machine_test_reset;
    driver.run = emulator_machine_test_run;
    driver.request_stop = driver.request_wake = emulator_machine_test_idle;
    driver.set_heartbeat = emulator_machine_test_heartbeat;
    driver.set_executor_callback = emulator_machine_test_callback;
    driver.deliver_input = emulator_machine_test_input;
    driver.copy_frame = emulator_machine_test_frame;
    lib_test_assert(emulator_machine_create(&driver, (kvm_types_frame_output){
        .capture = emulator_machine_test_capture, .invalidate = emulator_machine_test_idle }, &machine) == LIB_STATUS_OK);
    return machine;
}
