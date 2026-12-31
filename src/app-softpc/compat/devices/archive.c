#include "lib/types/memory_interface.h"
#include "archive_interface.h"
#include "snapshot_interface.h"

#include <limits.h>

#include "mirror_types_interface.h"
#include "host_def.h"
#include "xt.h"
#include "dma.h"
#include "quick_ev.h"
#include "quick_snapshot_interface.h"

struct app_softpc_compat_devices_device_archive {
    Q_EVENT_SNAPSHOT_STATE events;
    Q_EVENT_SNAPSHOT_ENTRY *quick_entries;
    Q_EVENT_SNAPSHOT_ENTRY *tick_entries;
    unsigned long quick_capacity;
    unsigned long tick_capacity;
    app_softpc_compat_devices_device_dma_state dma;
    softpc_device_pic_state pic;
    softpc_device_pit_state pit;
    softpc_device_cmos_state cmos;
    softpc_device_fdc_state fdc;
    app_softpc_compat_devices_device_floppy_host_state floppy_host;
    softpc_device_hdd_state hdd;
    softpc_device_ppi_state ppi;
    softpc_device_inport_mouse_state inport_mouse;
    softpc_device_keyboard_state keyboard;
    app_softpc_compat_devices_device_video_memory_state video_memory;
    softpc_device_video_controller_state video_controller;
    softpc_device_serial_controller_state serial_controller;
    app_softpc_compat_devices_device_serial_host_state serial_host;
    softpc_device_parallel_controller_state parallel_controller;
    app_softpc_compat_devices_device_parallel_host_state parallel_host;
    softpc_device_sb_state sb;
};

/* Legacy base_def.h erases const. The mirror bindings use GCC __const__. */
extern Q_CALLBACK_FN const softpc_event_timer_multiple_interrupts;
extern Q_CALLBACK_FN const softpc_event_rtc_periodic;
extern Q_CALLBACK_FN const softpc_event_rtc_alarm;
extern Q_CALLBACK_FN const softpc_event_rtc_sync;
extern Q_CALLBACK_FN const softpc_event_keyboard_refill;
extern Q_CALLBACK_FN const softpc_event_serial_receive;
extern Q_CALLBACK_FN const softpc_event_serial_send;
extern Q_CALLBACK_FN const softpc_event_printer_out;
extern Q_CALLBACK_FN const softpc_event_printer_out_ack;
extern Q_CALLBACK_FN const softpc_event_sb_completion;
extern Q_CALLBACK_FN const app_softpc_compat_devices_event_delayed_irq;

static Q_CALLBACK_FN const *const app_softpc_compat_devices_queue_callbacks[] = {
    [APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_TIMER_MULTIPLE_INTERRUPTS] = &softpc_event_timer_multiple_interrupts,
    [APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_RTC_PERIODIC] = &softpc_event_rtc_periodic,
    [APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_RTC_ALARM] = &softpc_event_rtc_alarm,
    [APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_RTC_SYNC] = &softpc_event_rtc_sync,
    [APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_KEYBOARD_REFILL] = &softpc_event_keyboard_refill,
    [APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_SERIAL_RECEIVE] = &softpc_event_serial_receive,
    [APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_SERIAL_SEND] = &softpc_event_serial_send,
    [APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_PRINTER_OUT] = &softpc_event_printer_out,
    [APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_PRINTER_OUT_ACK] = &softpc_event_printer_out_ack,
    [APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_SB_COMPLETION] = &softpc_event_sb_completion,
    [APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_DELAYED_IRQ] = &app_softpc_compat_devices_event_delayed_irq,
};

void app_softpc_compat_devices_device_snapshot_capture_dma(app_softpc_compat_devices_device_dma_state *state)
{
    const DMA_ADAPT *dma = dmaGetAdaptor();
    unsigned i, j, k;

    for (i = 0; i < DMA_ADAPTOR_CONTROLLERS; ++i) {
        const DMA_CNTRL *controller = &dma->controller[i];
        for (j = 0; j < DMA_CONTROLLER_CHANNELS; ++j) {
            for (k = 0; k < 2; ++k) {
                state->base_address[i][j][k] = controller->base_address[j][k];
                state->base_count[i][j][k] = controller->base_count[j][k];
                state->current_address[i][j][k] = controller->current_address[j][k];
                state->current_count[i][j][k] = controller->current_count[j][k];
                state->temporary_address[i][j][k] = controller->temporary_address[j][k];
                state->temporary_count[i][j][k] = controller->temporary_count[j][k];
            }
            state->mode[i][j] = controller->mode[j].all;
        }
        state->status[i] = controller->status.all;
        state->command[i] = controller->command.all;
        state->temporary[i] = controller->temporary;
        state->mask[i] = controller->mask;
        state->request[i] = controller->request;
        state->first_last[i] = controller->first_last;
    }
    for (i = 0; i < DMA_PAGE_CHANNELS; ++i)
        state->page[i] = dma->pages.page[i];
}

int app_softpc_compat_devices_device_snapshot_restore_dma(const app_softpc_compat_devices_device_dma_state *state)
{
    DMA_ADAPT *dma = dmaGetAdaptor();
    unsigned i, j, k;

    for (i = 0; i < DMA_ADAPTOR_CONTROLLERS; ++i)
        if (state->first_last[i] > 1u) return FALSE;
    for (i = 0; i < DMA_ADAPTOR_CONTROLLERS; ++i) {
        DMA_CNTRL *controller = &dma->controller[i];
        for (j = 0; j < DMA_CONTROLLER_CHANNELS; ++j) {
            for (k = 0; k < 2; ++k) {
                controller->base_address[j][k] = state->base_address[i][j][k];
                controller->base_count[j][k] = state->base_count[i][j][k];
                controller->current_address[j][k] = state->current_address[i][j][k];
                controller->current_count[j][k] = state->current_count[i][j][k];
                controller->temporary_address[j][k] = state->temporary_address[i][j][k];
                controller->temporary_count[j][k] = state->temporary_count[i][j][k];
            }
            controller->mode[j].all = state->mode[i][j];
        }
        controller->status.all = state->status[i];
        controller->command.all = state->command[i];
        controller->temporary = state->temporary[i];
        controller->mask = state->mask[i];
        controller->request = state->request[i];
        controller->first_last = state->first_last[i];
    }
    for (i = 0; i < DMA_PAGE_CHANNELS; ++i)
        dma->pages.page[i] = state->page[i];
    return TRUE;
}

static int app_softpc_compat_devices_encode_callback(Q_CALLBACK_FN callback, unsigned long *callback_id)
{
    unsigned long id;
    for (id = 1; id < sizeof(app_softpc_compat_devices_queue_callbacks) / sizeof(app_softpc_compat_devices_queue_callbacks[0]); ++id) {
        if (app_softpc_compat_devices_queue_callbacks[id] && *app_softpc_compat_devices_queue_callbacks[id] == callback) {
            *callback_id = id;
            return TRUE;
        }
    }
    return FALSE;
}

static Q_CALLBACK_FN app_softpc_compat_devices_decode_callback(unsigned long id)
{
    if (id >= sizeof(app_softpc_compat_devices_queue_callbacks) / sizeof(app_softpc_compat_devices_queue_callbacks[0]) || !app_softpc_compat_devices_queue_callbacks[id])
        return NULL;
    return *app_softpc_compat_devices_queue_callbacks[id];
}

static app_softpc_compat_devices_device_archive *app_softpc_compat_devices_device_archive_create(void)
{
    return (app_softpc_compat_devices_device_archive *)lib_allocate_zero(1, sizeof(app_softpc_compat_devices_device_archive));
}

LOCAL int
app_softpc_compat_devices_resize_entries(entries, capacity, required)
Q_EVENT_SNAPSHOT_ENTRY **entries;
unsigned long *capacity;
unsigned long required;
{
    Q_EVENT_SNAPSHOT_ENTRY *replacement;

    if (required <= *capacity) return TRUE;
    replacement = (Q_EVENT_SNAPSHOT_ENTRY *)lib_reallocate(*entries,
        required * sizeof(*replacement));
    if (replacement == NULL) return FALSE;
    *entries = replacement;
    *capacity = required;
    return TRUE;
}

void
app_softpc_compat_devices_device_archive_dispose(archive)
app_softpc_compat_devices_device_archive *archive;
{
    if (archive == NULL) return;
    lib_release(archive->quick_entries);
    lib_release(archive->tick_entries);
    lib_release(archive);
}

static int app_softpc_compat_devices_capture_devices(app_softpc_compat_devices_device_archive *archive)
{
    Q_EVENT_SNAPSHOT_STATE measured;

    q_event_snapshot_measure(&measured);
    if (!app_softpc_compat_devices_resize_entries(&archive->quick_entries, &archive->quick_capacity,
            measured.quick_entries) ||
        !app_softpc_compat_devices_resize_entries(&archive->tick_entries, &archive->tick_capacity,
            measured.tick_entries))
        return FALSE;
    q_event_snapshot_capture(&archive->events, archive->quick_entries,
        archive->tick_entries, app_softpc_compat_devices_encode_callback);
    softpc_device_snapshot_capture_pic(&archive->pic);
    softpc_device_snapshot_capture_pit(&archive->pit);
    /* SCPW stores a flag. The queue owns the live timer handle. */
    archive->pit.active_interrupt_event = archive->pit.active_interrupt_event != 0;
    app_softpc_compat_devices_device_snapshot_capture_dma(&archive->dma);
    softpc_device_snapshot_capture_cmos(&archive->cmos);
    softpc_device_snapshot_capture_fdc(&archive->fdc);
    app_softpc_compat_devices_device_snapshot_capture_floppy_host(&archive->floppy_host);
    softpc_device_snapshot_capture_ppi(&archive->ppi);
    softpc_device_snapshot_capture_inport_mouse(&archive->inport_mouse);
    softpc_device_snapshot_capture_keyboard(&archive->keyboard);
    if (!app_softpc_compat_devices_device_snapshot_capture_video_memory(&archive->video_memory))
        return FALSE;
    softpc_device_snapshot_capture_video_controller(&archive->video_controller);
    softpc_device_snapshot_capture_serial_controller(&archive->serial_controller);
    if (!app_softpc_compat_devices_device_snapshot_capture_serial_host(&archive->serial_host))
        return FALSE;
    softpc_device_snapshot_capture_parallel_controller(&archive->parallel_controller);
    if (!app_softpc_compat_devices_device_snapshot_capture_parallel_host(&archive->parallel_host))
        return FALSE;
    softpc_device_snapshot_capture_hdd(&archive->hdd);
    return softpc_device_snapshot_capture_sb(&archive->sb);
}

int app_softpc_compat_devices_device_archive_capture(app_softpc_compat_devices_device_archive **slot)
{
    if (*slot == NULL) *slot = app_softpc_compat_devices_device_archive_create();
    if (*slot == NULL) return FALSE;
    if (app_softpc_compat_devices_capture_devices(*slot)) return TRUE;
    app_softpc_compat_devices_device_archive_dispose(*slot);
    *slot = NULL;
    return FALSE;
}

/* Recover device ownership from the queue before touching live devices. */
static int app_softpc_compat_devices_device_queue_events(const app_softpc_compat_devices_device_archive *archive,
    lib_u32 delayed[16], q_ev_handle *completion, lib_i32 *timer)
{
    unsigned long i;
    for (i = 0; i < archive->events.quick_entries + archive->events.tick_entries; ++i) {
        const Q_EVENT_SNAPSHOT_ENTRY *entry = i < archive->events.quick_entries ?
            &archive->quick_entries[i] : &archive->tick_entries[i - archive->events.quick_entries];
        if (entry->callback_id != APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_TIMER_MULTIPLE_INTERRUPTS &&
            entry->callback_id != APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_SB_COMPLETION &&
            entry->callback_id != APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_DELAYED_IRQ) continue;
        if (i >= archive->events.quick_entries || entry->handle <= 0 ||
            entry->handle > 0xfffe) return FALSE;
        if (entry->callback_id == APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_TIMER_MULTIPLE_INTERRUPTS) {
            if (*timer) return FALSE;
            *timer = entry->handle;
        } else if (entry->callback_id == APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_SB_COMPLETION) {
            if (*completion || entry->param) return FALSE;
            *completion = entry->handle;
        } else {
            if ((unsigned long)entry->param >= 16u || delayed[entry->param])
                return FALSE;
            delayed[entry->param] = (lib_u32)entry->handle;
        }
    }
    return TRUE;
}

lib_u8 app_softpc_compat_devices_device_archive_sb_resources(const app_softpc_compat_devices_device_archive *archive)
{
    /* Bit zero describes the MPU, not a selectable SB resource. */
    return archive->sb.resources & ~1u;
}

int
app_softpc_compat_devices_device_archive_restore(archive)
app_softpc_compat_devices_device_archive *archive;
{
    lib_u32 delayed[16] = {0};
    q_ev_handle completion = 0;
    softpc_device_pit_state pit = archive->pit;
    pit.active_interrupt_event = 0;
    if (!app_softpc_compat_devices_device_queue_events(archive, delayed, &completion, &pit.active_interrupt_event) ||
        !softpc_device_snapshot_prepare_sb(&archive->sb) ||
        !app_softpc_compat_devices_device_snapshot_restore_dma(&archive->dma) ||
        !softpc_device_snapshot_restore_pit(&pit) ||
        !softpc_device_snapshot_restore_cmos(&archive->cmos) ||
        !softpc_device_snapshot_restore_fdc(&archive->fdc) ||
        !app_softpc_compat_devices_device_snapshot_restore_floppy_host(&archive->floppy_host))
        return FALSE;
    softpc_device_snapshot_restore_ppi(&archive->ppi);
    if (!softpc_device_snapshot_restore_inport_mouse(&archive->inport_mouse) ||
        !softpc_device_snapshot_restore_keyboard(&archive->keyboard) ||
        !app_softpc_compat_devices_device_snapshot_restore_video_memory(&archive->video_memory) ||
        !softpc_device_snapshot_restore_video_controller(
            &archive->video_controller) ||
        !softpc_device_snapshot_restore_hdd(&archive->hdd) ||
        !q_event_snapshot_restore(&archive->events, archive->quick_entries,
            archive->quick_capacity, archive->tick_entries,
            archive->tick_capacity, app_softpc_compat_devices_decode_callback))
        return FALSE;
    /* The DSP rearms from consumed samples on resume. */
    if (completion) delete_q_event(completion);
    app_softpc_compat_devices_device_snapshot_restore_eoi(delayed);
    if (!softpc_device_snapshot_restore_sb(&archive->sb)) return FALSE;
    if (!app_softpc_compat_devices_device_snapshot_rebuild_video_presentation()) return FALSE;
    if (!softpc_device_snapshot_restore_serial_controller(
            &archive->serial_controller) ||
        !app_softpc_compat_devices_device_snapshot_restore_serial_host(&archive->serial_host))
        return FALSE;
    softpc_device_snapshot_restore_parallel_controller(&archive->parallel_controller);
    if (!app_softpc_compat_devices_device_snapshot_restore_parallel_host(&archive->parallel_host))
        return FALSE;
    /* Register replay may change IRQ lines; restore saved PIC state last. */
    softpc_device_snapshot_restore_pic(&archive->pic);
    return TRUE;
}

/* The supported x86 host stores fixed-width integer fields in wire order.
 * Transfer named fields only, never structure padding or host pointers. */
typedef struct app_softpc_compat_devices_device_wire_field {
    lib_size offset, bytes;
} app_softpc_compat_devices_device_wire_field;

#define APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(type, member) \
    { offsetof(type, member), sizeof(((type *)0)->member) }
#define APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD_COUNT(fields) (sizeof(fields) / sizeof((fields)[0]))

static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_dma_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_dma_state, base_address),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_dma_state, base_count),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_dma_state, current_address),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_dma_state, current_count),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_dma_state, temporary_address),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_dma_state, temporary_count),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_dma_state, status),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_dma_state, command),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_dma_state, temporary),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_dma_state, mode),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_dma_state, mask),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_dma_state, request),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_dma_state, first_last),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_dma_state, page)
};

static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_pic_adapter_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pic_adapter_state, sequence),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pic_adapter_state, irr),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pic_adapter_state, isr),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pic_adapter_state, imr),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pic_adapter_state, ssr),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pic_adapter_state, base),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pic_adapter_state, hipri),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pic_adapter_state, mode),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pic_adapter_state, count),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pic_adapter_state, interrupt_line),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pic_adapter_state, cpu_interrupt)
};

static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_cmos_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_cmos_state, bytes),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_cmos_state, selected_index),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_cmos_state, reset_alarm),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_cmos_state, cmos_count),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_cmos_state, host_time),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_cmos_state, periodic_milliseconds),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_cmos_state, periodic_event_handle)
};

static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_floppy_host_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_floppy_host_state, drive_type),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_floppy_host_state, cylinder),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_floppy_host_state, changed)
};

static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_fdc_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_fdc_state, command),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_fdc_state, result),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_fdc_state, sense),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_fdc_state, ndma),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_fdc_state, status),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_fdc_state, current_command),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_fdc_state, interrupt_line),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_fdc_state, dor),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_fdc_state, drive_selected),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_fdc_state, interrupt_pending),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_fdc_state, busy),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_fdc_state, ndma_enabled),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_fdc_state, command_count),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_fdc_state, result_count),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_fdc_state, ndma_count),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_fdc_state, ndma_sector_size)
};

static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_hdd_drive_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_hdd_drive_state, max_head),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_hdd_drive_state, max_cylinder),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_hdd_drive_state, sectors_per_track),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_hdd_drive_state, wired_up)
};

static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_hdd_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_hdd_state, taskfile),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_hdd_state, sector),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_hdd_state, fixed_disk_register),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_hdd_state, digital_input_register),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_hdd_state, sector_index),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_hdd_state, selected_drive),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_hdd_state, active_command)
};

static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_ppi_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_ppi_state, register_value)
};

static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_inport_mouse_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_inport_mouse_state, button_left),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_inport_mouse_state, button_right),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_inport_mouse_state, delta_x),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_inport_mouse_state, delta_y),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_inport_mouse_state, data_1),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_inport_mouse_state, data_2),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_inport_mouse_state, status),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_inport_mouse_state, mode),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_inport_mouse_state, address),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_inport_mouse_state, startup_interrupt_bursts),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_inport_mouse_state, id_toggle)
};

static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_keyboard_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, fifo),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, set_3_key_state),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, key_down_count),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, held_key),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, held_type),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, fifo_count),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, sent_overrun),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, anomalous_bytes),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, anomalous_size),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, anomalous_key),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, anomalous_active),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, held_count),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, scan_set),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, waiting_for_next_code),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, waiting_for_next_8042_code),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, num_lock_on),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, left_shift_on),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, right_shift_on),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, left_ctrl_on),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, right_ctrl_on),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, left_alt_on),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, right_alt_on),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, waiting_for_upcode),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, next_code_sequence),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, next_8042_sequence),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, set_3_key_type_change_destination),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, keyboard_disabled),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, interrupt_enabled),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, output_full),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, output_contents),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, status),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, output_port_bits),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, command_byte),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_keyboard_state, refill_event_handle)
};

static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_video_memory_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_video_memory_state, plane),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_video_memory_state, dac)
};

static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_video_controller_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, display_disabled),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, clocking_mode),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, plane_enable),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, character_map_select),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, memory_mode),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, crtc),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, graphics),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, attribute),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, v7),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, sequencer_extension_control),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, miscellaneous_output),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, feature_control),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, sequencer_index),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, crtc_index),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, graphics_index),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, attribute_index),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, dac_mask),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, dac_read_address),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, dac_write_address),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, dac_component),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, dac_state),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, cvid_latches),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_video_controller_state, cvid_v7_foreground_latches)
};

static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_serial_port_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_port_state, rx_buffer),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_port_state, divisor_latch),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_port_state, int_enable),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_port_state, int_id),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_port_state, line_control),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_port_state, modem_control),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_port_state, line_status),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_port_state, modem_status),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_port_state, scratch),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_port_state, receiver_line_status_interrupt),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_port_state, data_available_interrupt),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_port_state, tx_empty_interrupt),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_port_state, modem_status_interrupt),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_port_state, baud_index),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_port_state, had_first_read)
};
static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_serial_controller_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_serial_controller_state, critical),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_serial_controller_state, transmit_pacing)
};
static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_serial_host_port_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_host_port_state, rx),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_host_port_state, rx_count),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_host_port_state, tx_count),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_host_port_state, baud),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_host_port_state, data_bits),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_host_port_state, stop_bits),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_host_port_state, parity),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_host_port_state, break_enabled),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_host_port_state, dtr),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_host_port_state, rts),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_host_port_state, opened),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_host_port_state, xon_enabled),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_host_port_state, modem),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_serial_host_port_state, last_msr)
};
static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_parallel_controller_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_parallel_controller_state, output),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_parallel_controller_state, control),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_parallel_controller_state, status),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_parallel_controller_state, state),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_parallel_controller_state, out_event),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_parallel_controller_state, out_ack_event),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_parallel_controller_state, retry_error_count)
};
static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_parallel_host_port_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_parallel_host_port_state, buffer),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_parallel_host_port_state, port_status),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_parallel_host_port_state, inactive_counter),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_parallel_host_port_state, inactive_trigger),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_parallel_host_port_state, bytes_in_buffer),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_parallel_host_port_state, flush_threshold),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_parallel_host_port_state, active),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_parallel_host_port_state, direct_access),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_parallel_host_port_state, no_device_attached)
};
static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_pit_counter_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, mode), APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, bcd),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, read_load), APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, state),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, action_on_wait_complete), APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, action_on_gate_enabled),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, output_lsb), APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, output_msb),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, latch_value_lsb), APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, latch_value_msb), APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, latch_status),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, initial_count), APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, read_state),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, count_latched), APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, count),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, new_count), APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, tick_adjust),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, activation_age_microseconds), APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, terminal_count),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, freeze_counter), APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, last_ticks),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, microtick), APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, time_frig),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, saved_count), APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, guesses_per_host_tick),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, guesses_so_far),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, gate),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, waveform_low),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, waveform_high),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_counter_state, waveform_start_level)
};
static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_pit_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_state, timer_interrupt_enabled), APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_state, maximum_backlog),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_state, more_timer_multiple), APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_state, timer_multiple_delay),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_pit_state, active_interrupt_event)
};

static lib_status
app_softpc_compat_devices_device_write_queue(const app_softpc_compat_devices_device_archive *archive,
    app_softpc_compat_snapshot_bytes_write write, void *context)
{
    const Q_EVENT_SNAPSHOT_STATE *state = &archive->events;
    unsigned long index;
    lib_status status;
#define APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32(value) do { \
    status = app_softpc_compat_snapshot_stream_write_u32(write, context, (lib_u32)(value)); \
    if (status != LIB_STATUS_OK) return status; \
} while (0)
    APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32(state->next_quick_handle); APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32(state->next_tick_handle);
    APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32(state->quick_delay_us); APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32(state->tick_count);
    APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32(state->calibration_usec);
    APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32(state->calibration_real); APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32(state->calibration_ideal);
    APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32(state->quick_entries); APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32(state->tick_entries);
    for (index = 0u; index < 16u; ++index) { APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32(state->quick_hash_head[index]); }
    for (index = 0u; index < 16u; ++index) { APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32(state->tick_hash_head[index]); }
    for (index = 0u; index < state->quick_entries + state->tick_entries; ++index) {
        const Q_EVENT_SNAPSHOT_ENTRY *entry = index < state->quick_entries ?
            &archive->quick_entries[index] : &archive->tick_entries[index - state->quick_entries];
        APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32(entry->time_from_last); APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32(entry->original_time);
        APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32(entry->handle); APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32(entry->param);
        APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32(entry->callback_id); APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32(entry->hash_next_index);
    }
#undef APP_SOFTPC_COMPAT_DEVICES_QUEUE_U32
    return LIB_STATUS_OK;
}

static lib_status
app_softpc_compat_devices_device_read_queue(app_softpc_compat_devices_device_archive *archive, app_softpc_compat_snapshot_bytes_read read,
    void *context)
{
    Q_EVENT_SNAPSHOT_STATE *state = &archive->events;
    lib_u32 value;
    unsigned long index;
    lib_status status;
#define APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32(target) do { \
    status = app_softpc_compat_snapshot_stream_read_u32(read, context, &value); \
    if (status != LIB_STATUS_OK) return status; (target) = (unsigned long)value; \
} while (0)
    APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32(state->next_quick_handle); APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32(state->next_tick_handle);
    APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32(state->quick_delay_us); APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32(state->tick_count);
    APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32(state->calibration_usec);
    APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32(state->calibration_real); APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32(state->calibration_ideal);
    APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32(state->quick_entries); APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32(state->tick_entries);
    if (state->quick_entries > 65536u || state->tick_entries > 65536u)
        return LIB_STATUS_INVALID_ARGUMENT;
    for (index = 0u; index < 16u; ++index) { APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32(state->quick_hash_head[index]); }
    for (index = 0u; index < 16u; ++index) { APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32(state->tick_hash_head[index]); }
    if (!app_softpc_compat_devices_resize_entries(&archive->quick_entries, &archive->quick_capacity, state->quick_entries) ||
        !app_softpc_compat_devices_resize_entries(&archive->tick_entries, &archive->tick_capacity, state->tick_entries))
        return LIB_STATUS_NO_MEMORY;
    for (index = 0u; index < state->quick_entries + state->tick_entries; ++index) {
        Q_EVENT_SNAPSHOT_ENTRY *entry = index < state->quick_entries ?
            &archive->quick_entries[index] : &archive->tick_entries[index - state->quick_entries];
        APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32(entry->time_from_last); APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32(entry->original_time);
        APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32(entry->handle); APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32(entry->param);
        APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32(entry->callback_id); APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32(entry->hash_next_index);
    }
#undef APP_SOFTPC_COMPAT_DEVICES_READ_QUEUE_U32
    return LIB_STATUS_OK;
}


static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_sb_mixer_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_mixer_state, selected),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_mixer_state, master),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_mixer_state, fm),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_mixer_state, cd),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_mixer_state, voice),
};

static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_sb_fm_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_sb_fm_state, selected),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(app_softpc_compat_devices_device_sb_fm_state, status),
};

static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_sb_midi_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_midi_state, buffer),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_midi_state, running_status),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_midi_state, realtime),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_midi_state, notes),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_midi_state, sustain),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_midi_state, sostenuto),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_midi_state, next_data),
};

static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_sb_dsp_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, buffer),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, blockSize),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, dma_status),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, dma_mode),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, IdentByte),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, ReservedRegister),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, TableMungeData),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, TableMungeFirstByte),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, ResetState),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, DSPWriteState),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, DSPReadState),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, DspMode),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, bDspPaused),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, bExitAuto),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, bHighSpeedMode),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, DspSpeakerEnabled),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, StartingDmaAddr),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, StartingDmaCount),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, dma_addr),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, TimeConstant),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, SBBlockSize),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, DspTransferSize),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, DspTransferConsumed),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, DspOutputRate),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, DspNumberDmaQueries),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_dsp_state, DspVirtualInc),
};

static const app_softpc_compat_devices_device_wire_field app_softpc_compat_devices_sb_fields[] = {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_state, resources),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_state, mpu_mode),
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD(softpc_device_sb_state, mpu_input),
};

/* Array elements are interleaved on the wire in declaration order. */
typedef struct {
    lib_size offset, count, stride;
    const app_softpc_compat_devices_device_wire_field *fields;
    lib_size field_count;
} app_softpc_compat_devices_device_section;

#define APP_SOFTPC_COMPAT_DEVICES_SECTION(member, map) \
    { offsetof(app_softpc_compat_devices_device_archive, member), 1, 0, map, APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD_COUNT(map) }
#define APP_SOFTPC_COMPAT_DEVICES_SECTIONS(member, map) \
    { offsetof(app_softpc_compat_devices_device_archive, member), \
      APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD_COUNT(((app_softpc_compat_devices_device_archive *)0)->member), \
      sizeof(((app_softpc_compat_devices_device_archive *)0)->member[0]), map, APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD_COUNT(map) }

static const app_softpc_compat_devices_device_section app_softpc_compat_devices_device_layout[] = {
    APP_SOFTPC_COMPAT_DEVICES_SECTION(dma, app_softpc_compat_devices_dma_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTIONS(pic.adapter, app_softpc_compat_devices_pic_adapter_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTIONS(pit.counter, app_softpc_compat_devices_pit_counter_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTION(pit, app_softpc_compat_devices_pit_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTION(cmos, app_softpc_compat_devices_cmos_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTION(fdc, app_softpc_compat_devices_fdc_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTIONS(hdd.drive, app_softpc_compat_devices_hdd_drive_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTION(hdd, app_softpc_compat_devices_hdd_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTION(ppi, app_softpc_compat_devices_ppi_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTION(inport_mouse, app_softpc_compat_devices_inport_mouse_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTION(keyboard, app_softpc_compat_devices_keyboard_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTION(video_memory, app_softpc_compat_devices_video_memory_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTION(video_controller, app_softpc_compat_devices_video_controller_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTIONS(serial_controller.port, app_softpc_compat_devices_serial_port_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTION(serial_controller, app_softpc_compat_devices_serial_controller_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTIONS(serial_host.port, app_softpc_compat_devices_serial_host_port_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTION(parallel_controller, app_softpc_compat_devices_parallel_controller_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTIONS(parallel_host.port, app_softpc_compat_devices_parallel_host_port_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTION(floppy_host, app_softpc_compat_devices_floppy_host_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTION(sb, app_softpc_compat_devices_sb_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTION(sb.mixer, app_softpc_compat_devices_sb_mixer_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTION(sb.fm, app_softpc_compat_devices_sb_fm_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTION(sb.midi, app_softpc_compat_devices_sb_midi_fields),
    APP_SOFTPC_COMPAT_DEVICES_SECTION(sb.dsp, app_softpc_compat_devices_sb_dsp_fields),
};

static lib_status app_softpc_compat_devices_device_fields(const app_softpc_compat_devices_device_archive *source,
    app_softpc_compat_devices_device_archive *destination, app_softpc_compat_snapshot_bytes_write write,
    app_softpc_compat_snapshot_bytes_read read, void *context)
{
    lib_size i, j, k;
    for (i = 0; i < APP_SOFTPC_COMPAT_DEVICES_DEVICE_FIELD_COUNT(app_softpc_compat_devices_device_layout); ++i) {
        const app_softpc_compat_devices_device_section *section = &app_softpc_compat_devices_device_layout[i];
        for (j = 0; j < section->count; ++j) {
            lib_size base = section->offset + j * section->stride;
            for (k = 0; k < section->field_count; ++k) {
                const app_softpc_compat_devices_device_wire_field *field = &section->fields[k];
                lib_size offset = base + field->offset;
                lib_status status = read ?
                    read(context, (lib_u8 *)destination + offset, field->bytes) :
                    write(context, (const lib_u8 *)source + offset, field->bytes);
                if (status != LIB_STATUS_OK) return status;
            }
        }
    }
    return LIB_STATUS_OK;
}

lib_status app_softpc_compat_devices_device_archive_write(const app_softpc_compat_devices_device_archive *archive,
    app_softpc_compat_snapshot_bytes_write write, void *context)
{
    lib_status status = app_softpc_compat_devices_device_write_queue(archive, write, context);
    if (status != LIB_STATUS_OK) return status;
    return app_softpc_compat_devices_device_fields(archive, NULL, write, NULL, context);
}

lib_status app_softpc_compat_devices_device_archive_read(app_softpc_compat_devices_device_archive **out_archive,
    app_softpc_compat_snapshot_bytes_read read, void *context)
{
    app_softpc_compat_devices_device_archive *archive = app_softpc_compat_devices_device_archive_create();
    if (archive == NULL) return LIB_STATUS_NO_MEMORY;
    lib_status status = app_softpc_compat_devices_device_read_queue(archive, read, context);
    if (status == LIB_STATUS_OK)
        status = app_softpc_compat_devices_device_fields(NULL, archive, NULL, read, context);
    if (status == LIB_STATUS_OK) *out_archive = archive;
    else app_softpc_compat_devices_device_archive_dispose(archive);
    return status;
}
