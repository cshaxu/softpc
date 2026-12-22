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

struct softpc_device_archive {
    Q_EVENT_SNAPSHOT_STATE events;
    Q_EVENT_SNAPSHOT_ENTRY *quick_entries;
    Q_EVENT_SNAPSHOT_ENTRY *tick_entries;
    unsigned long quick_capacity;
    unsigned long tick_capacity;
    softpc_device_dma_state dma;
    softpc_device_pic_state pic;
    softpc_device_pit_state pit;
    softpc_device_cmos_state cmos;
    softpc_device_fdc_state fdc;
    softpc_device_floppy_host_state floppy_host;
    softpc_device_hdd_state hdd;
    softpc_device_ppi_state ppi;
    softpc_device_inport_mouse_state inport_mouse;
    softpc_device_keyboard_state keyboard;
    softpc_device_video_memory_state video_memory;
    softpc_device_video_controller_state video_controller;
    softpc_device_serial_controller_state serial_controller;
    softpc_device_serial_host_state serial_host;
    softpc_device_parallel_controller_state parallel_controller;
    softpc_device_parallel_host_state parallel_host;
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
extern Q_CALLBACK_FN const softpc_event_delayed_irq;

static Q_CALLBACK_FN const *const queue_callbacks[] = {
    [SOFTPC_DEVICE_QUEUE_TIMER_MULTIPLE_INTERRUPTS] = &softpc_event_timer_multiple_interrupts,
    [SOFTPC_DEVICE_QUEUE_RTC_PERIODIC] = &softpc_event_rtc_periodic,
    [SOFTPC_DEVICE_QUEUE_RTC_ALARM] = &softpc_event_rtc_alarm,
    [SOFTPC_DEVICE_QUEUE_RTC_SYNC] = &softpc_event_rtc_sync,
    [SOFTPC_DEVICE_QUEUE_KEYBOARD_REFILL] = &softpc_event_keyboard_refill,
    [SOFTPC_DEVICE_QUEUE_SERIAL_RECEIVE] = &softpc_event_serial_receive,
    [SOFTPC_DEVICE_QUEUE_SERIAL_SEND] = &softpc_event_serial_send,
    [SOFTPC_DEVICE_QUEUE_PRINTER_OUT] = &softpc_event_printer_out,
    [SOFTPC_DEVICE_QUEUE_PRINTER_OUT_ACK] = &softpc_event_printer_out_ack,
    [SOFTPC_DEVICE_QUEUE_SB_COMPLETION] = &softpc_event_sb_completion,
    [SOFTPC_DEVICE_QUEUE_DELAYED_IRQ] = &softpc_event_delayed_irq,
};

void softpc_device_snapshot_capture_dma(softpc_device_dma_state *state)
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

int softpc_device_snapshot_restore_dma(const softpc_device_dma_state *state)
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

static int encode_callback(Q_CALLBACK_FN callback, unsigned long *callback_id)
{
    unsigned long id;
    for (id = 1; id < sizeof(queue_callbacks) / sizeof(queue_callbacks[0]); ++id) {
        if (queue_callbacks[id] && *queue_callbacks[id] == callback) {
            *callback_id = id;
            return TRUE;
        }
    }
    return FALSE;
}

static Q_CALLBACK_FN decode_callback(unsigned long id)
{
    if (id >= sizeof(queue_callbacks) / sizeof(queue_callbacks[0]) || !queue_callbacks[id])
        return NULL;
    return *queue_callbacks[id];
}

static softpc_device_archive *softpc_device_archive_create(void)
{
    return (softpc_device_archive *)lib_allocate_zero(1, sizeof(softpc_device_archive));
}

LOCAL int
resize_entries(entries, capacity, required)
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
softpc_device_archive_dispose(archive)
softpc_device_archive *archive;
{
    if (archive == NULL) return;
    lib_release(archive->quick_entries);
    lib_release(archive->tick_entries);
    lib_release(archive);
}

static int capture_devices(softpc_device_archive *archive)
{
    Q_EVENT_SNAPSHOT_STATE measured;

    q_event_snapshot_measure(&measured);
    if (!resize_entries(&archive->quick_entries, &archive->quick_capacity,
            measured.quick_entries) ||
        !resize_entries(&archive->tick_entries, &archive->tick_capacity,
            measured.tick_entries))
        return FALSE;
    q_event_snapshot_capture(&archive->events, archive->quick_entries,
        archive->tick_entries, encode_callback);
    softpc_device_snapshot_capture_pic(&archive->pic);
    softpc_device_snapshot_capture_pit(&archive->pit);
    /* SCPW stores a flag. The queue owns the live timer handle. */
    archive->pit.active_interrupt_event = archive->pit.active_interrupt_event != 0;
    softpc_device_snapshot_capture_dma(&archive->dma);
    softpc_device_snapshot_capture_cmos(&archive->cmos);
    softpc_device_snapshot_capture_fdc(&archive->fdc);
    softpc_device_snapshot_capture_floppy_host(&archive->floppy_host);
    softpc_device_snapshot_capture_ppi(&archive->ppi);
    softpc_device_snapshot_capture_inport_mouse(&archive->inport_mouse);
    softpc_device_snapshot_capture_keyboard(&archive->keyboard);
    if (!softpc_device_snapshot_capture_video_memory(&archive->video_memory))
        return FALSE;
    softpc_device_snapshot_capture_video_controller(&archive->video_controller);
    softpc_device_snapshot_capture_serial_controller(&archive->serial_controller);
    if (!softpc_device_snapshot_capture_serial_host(&archive->serial_host))
        return FALSE;
    softpc_device_snapshot_capture_parallel_controller(&archive->parallel_controller);
    if (!softpc_device_snapshot_capture_parallel_host(&archive->parallel_host))
        return FALSE;
    softpc_device_snapshot_capture_hdd(&archive->hdd);
    return softpc_device_snapshot_capture_sb(&archive->sb);
}

int softpc_device_archive_capture(softpc_device_archive **slot)
{
    if (*slot == NULL) *slot = softpc_device_archive_create();
    if (*slot == NULL) return FALSE;
    if (capture_devices(*slot)) return TRUE;
    softpc_device_archive_dispose(*slot);
    *slot = NULL;
    return FALSE;
}

/* Recover device ownership from the queue before touching live devices. */
static int device_queue_events(const softpc_device_archive *archive,
    lib_u32 delayed[16], q_ev_handle *completion, lib_i32 *timer)
{
    unsigned long i;
    for (i = 0; i < archive->events.quick_entries + archive->events.tick_entries; ++i) {
        const Q_EVENT_SNAPSHOT_ENTRY *entry = i < archive->events.quick_entries ?
            &archive->quick_entries[i] : &archive->tick_entries[i - archive->events.quick_entries];
        if (entry->callback_id != SOFTPC_DEVICE_QUEUE_TIMER_MULTIPLE_INTERRUPTS &&
            entry->callback_id != SOFTPC_DEVICE_QUEUE_SB_COMPLETION &&
            entry->callback_id != SOFTPC_DEVICE_QUEUE_DELAYED_IRQ) continue;
        if (i >= archive->events.quick_entries || entry->handle <= 0 ||
            entry->handle > 0xfffe) return FALSE;
        if (entry->callback_id == SOFTPC_DEVICE_QUEUE_TIMER_MULTIPLE_INTERRUPTS) {
            if (*timer) return FALSE;
            *timer = entry->handle;
        } else if (entry->callback_id == SOFTPC_DEVICE_QUEUE_SB_COMPLETION) {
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

lib_u8 softpc_device_archive_sb_resources(const softpc_device_archive *archive)
{
    /* Bit zero describes the MPU, not a selectable SB resource. */
    return archive->sb.resources & ~1u;
}

int
softpc_device_archive_restore(archive)
softpc_device_archive *archive;
{
    lib_u32 delayed[16] = {0};
    q_ev_handle completion = 0;
    softpc_device_pit_state pit = archive->pit;
    pit.active_interrupt_event = 0;
    if (!device_queue_events(archive, delayed, &completion, &pit.active_interrupt_event) ||
        !softpc_device_snapshot_prepare_sb(&archive->sb) ||
        !softpc_device_snapshot_restore_dma(&archive->dma) ||
        !softpc_device_snapshot_restore_pit(&pit) ||
        !softpc_device_snapshot_restore_cmos(&archive->cmos) ||
        !softpc_device_snapshot_restore_fdc(&archive->fdc) ||
        !softpc_device_snapshot_restore_floppy_host(&archive->floppy_host))
        return FALSE;
    softpc_device_snapshot_restore_ppi(&archive->ppi);
    if (!softpc_device_snapshot_restore_inport_mouse(&archive->inport_mouse) ||
        !softpc_device_snapshot_restore_keyboard(&archive->keyboard) ||
        !softpc_device_snapshot_restore_video_memory(&archive->video_memory) ||
        !softpc_device_snapshot_restore_video_controller(
            &archive->video_controller) ||
        !softpc_device_snapshot_restore_hdd(&archive->hdd) ||
        !q_event_snapshot_restore(&archive->events, archive->quick_entries,
            archive->quick_capacity, archive->tick_entries,
            archive->tick_capacity, decode_callback))
        return FALSE;
    /* The DSP rearms from consumed samples on resume. */
    if (completion) delete_q_event(completion);
    softpc_device_snapshot_restore_eoi(delayed);
    if (!softpc_device_snapshot_restore_sb(&archive->sb)) return FALSE;
    if (!softpc_device_snapshot_rebuild_video_presentation()) return FALSE;
    if (!softpc_device_snapshot_restore_serial_controller(
            &archive->serial_controller) ||
        !softpc_device_snapshot_restore_serial_host(&archive->serial_host))
        return FALSE;
    softpc_device_snapshot_restore_parallel_controller(&archive->parallel_controller);
    if (!softpc_device_snapshot_restore_parallel_host(&archive->parallel_host))
        return FALSE;
    /* Register replay may change IRQ lines; restore saved PIC state last. */
    softpc_device_snapshot_restore_pic(&archive->pic);
    return TRUE;
}

/* The supported x86 host stores fixed-width integer fields in wire order.
 * Transfer named fields only, never structure padding or host pointers. */
typedef struct softpc_device_wire_field {
    lib_size offset, bytes;
} softpc_device_wire_field;

#define DEVICE_FIELD(type, member) \
    { offsetof(type, member), sizeof(((type *)0)->member) }
#define DEVICE_FIELD_COUNT(fields) (sizeof(fields) / sizeof((fields)[0]))

static const softpc_device_wire_field dma_fields[] = {
    DEVICE_FIELD(softpc_device_dma_state, base_address),
    DEVICE_FIELD(softpc_device_dma_state, base_count),
    DEVICE_FIELD(softpc_device_dma_state, current_address),
    DEVICE_FIELD(softpc_device_dma_state, current_count),
    DEVICE_FIELD(softpc_device_dma_state, temporary_address),
    DEVICE_FIELD(softpc_device_dma_state, temporary_count),
    DEVICE_FIELD(softpc_device_dma_state, status),
    DEVICE_FIELD(softpc_device_dma_state, command),
    DEVICE_FIELD(softpc_device_dma_state, temporary),
    DEVICE_FIELD(softpc_device_dma_state, mode),
    DEVICE_FIELD(softpc_device_dma_state, mask),
    DEVICE_FIELD(softpc_device_dma_state, request),
    DEVICE_FIELD(softpc_device_dma_state, first_last),
    DEVICE_FIELD(softpc_device_dma_state, page)
};

static const softpc_device_wire_field pic_adapter_fields[] = {
    DEVICE_FIELD(softpc_device_pic_adapter_state, sequence),
    DEVICE_FIELD(softpc_device_pic_adapter_state, irr),
    DEVICE_FIELD(softpc_device_pic_adapter_state, isr),
    DEVICE_FIELD(softpc_device_pic_adapter_state, imr),
    DEVICE_FIELD(softpc_device_pic_adapter_state, ssr),
    DEVICE_FIELD(softpc_device_pic_adapter_state, base),
    DEVICE_FIELD(softpc_device_pic_adapter_state, hipri),
    DEVICE_FIELD(softpc_device_pic_adapter_state, mode),
    DEVICE_FIELD(softpc_device_pic_adapter_state, count),
    DEVICE_FIELD(softpc_device_pic_adapter_state, interrupt_line),
    DEVICE_FIELD(softpc_device_pic_adapter_state, cpu_interrupt)
};

static const softpc_device_wire_field cmos_fields[] = {
    DEVICE_FIELD(softpc_device_cmos_state, bytes),
    DEVICE_FIELD(softpc_device_cmos_state, selected_index),
    DEVICE_FIELD(softpc_device_cmos_state, reset_alarm),
    DEVICE_FIELD(softpc_device_cmos_state, cmos_count),
    DEVICE_FIELD(softpc_device_cmos_state, host_time),
    DEVICE_FIELD(softpc_device_cmos_state, periodic_milliseconds),
    DEVICE_FIELD(softpc_device_cmos_state, periodic_event_handle)
};

static const softpc_device_wire_field floppy_host_fields[] = {
    DEVICE_FIELD(softpc_device_floppy_host_state, drive_type),
    DEVICE_FIELD(softpc_device_floppy_host_state, cylinder),
    DEVICE_FIELD(softpc_device_floppy_host_state, changed)
};

static const softpc_device_wire_field fdc_fields[] = {
    DEVICE_FIELD(softpc_device_fdc_state, command),
    DEVICE_FIELD(softpc_device_fdc_state, result),
    DEVICE_FIELD(softpc_device_fdc_state, sense),
    DEVICE_FIELD(softpc_device_fdc_state, ndma),
    DEVICE_FIELD(softpc_device_fdc_state, status),
    DEVICE_FIELD(softpc_device_fdc_state, current_command),
    DEVICE_FIELD(softpc_device_fdc_state, interrupt_line),
    DEVICE_FIELD(softpc_device_fdc_state, dor),
    DEVICE_FIELD(softpc_device_fdc_state, drive_selected),
    DEVICE_FIELD(softpc_device_fdc_state, interrupt_pending),
    DEVICE_FIELD(softpc_device_fdc_state, busy),
    DEVICE_FIELD(softpc_device_fdc_state, ndma_enabled),
    DEVICE_FIELD(softpc_device_fdc_state, command_count),
    DEVICE_FIELD(softpc_device_fdc_state, result_count),
    DEVICE_FIELD(softpc_device_fdc_state, ndma_count),
    DEVICE_FIELD(softpc_device_fdc_state, ndma_sector_size)
};

static const softpc_device_wire_field hdd_drive_fields[] = {
    DEVICE_FIELD(softpc_device_hdd_drive_state, max_head),
    DEVICE_FIELD(softpc_device_hdd_drive_state, max_cylinder),
    DEVICE_FIELD(softpc_device_hdd_drive_state, sectors_per_track),
    DEVICE_FIELD(softpc_device_hdd_drive_state, wired_up)
};

static const softpc_device_wire_field hdd_fields[] = {
    DEVICE_FIELD(softpc_device_hdd_state, taskfile),
    DEVICE_FIELD(softpc_device_hdd_state, sector),
    DEVICE_FIELD(softpc_device_hdd_state, fixed_disk_register),
    DEVICE_FIELD(softpc_device_hdd_state, digital_input_register),
    DEVICE_FIELD(softpc_device_hdd_state, sector_index),
    DEVICE_FIELD(softpc_device_hdd_state, selected_drive),
    DEVICE_FIELD(softpc_device_hdd_state, active_command)
};

static const softpc_device_wire_field ppi_fields[] = {
    DEVICE_FIELD(softpc_device_ppi_state, register_value)
};

static const softpc_device_wire_field inport_mouse_fields[] = {
    DEVICE_FIELD(softpc_device_inport_mouse_state, button_left),
    DEVICE_FIELD(softpc_device_inport_mouse_state, button_right),
    DEVICE_FIELD(softpc_device_inport_mouse_state, delta_x),
    DEVICE_FIELD(softpc_device_inport_mouse_state, delta_y),
    DEVICE_FIELD(softpc_device_inport_mouse_state, data_1),
    DEVICE_FIELD(softpc_device_inport_mouse_state, data_2),
    DEVICE_FIELD(softpc_device_inport_mouse_state, status),
    DEVICE_FIELD(softpc_device_inport_mouse_state, mode),
    DEVICE_FIELD(softpc_device_inport_mouse_state, address),
    DEVICE_FIELD(softpc_device_inport_mouse_state, startup_interrupt_bursts),
    DEVICE_FIELD(softpc_device_inport_mouse_state, id_toggle)
};

static const softpc_device_wire_field keyboard_fields[] = {
    DEVICE_FIELD(softpc_device_keyboard_state, fifo),
    DEVICE_FIELD(softpc_device_keyboard_state, set_3_key_state),
    DEVICE_FIELD(softpc_device_keyboard_state, key_down_count),
    DEVICE_FIELD(softpc_device_keyboard_state, held_key),
    DEVICE_FIELD(softpc_device_keyboard_state, held_type),
    DEVICE_FIELD(softpc_device_keyboard_state, fifo_count),
    DEVICE_FIELD(softpc_device_keyboard_state, sent_overrun),
    DEVICE_FIELD(softpc_device_keyboard_state, anomalous_bytes),
    DEVICE_FIELD(softpc_device_keyboard_state, anomalous_size),
    DEVICE_FIELD(softpc_device_keyboard_state, anomalous_key),
    DEVICE_FIELD(softpc_device_keyboard_state, anomalous_active),
    DEVICE_FIELD(softpc_device_keyboard_state, held_count),
    DEVICE_FIELD(softpc_device_keyboard_state, scan_set),
    DEVICE_FIELD(softpc_device_keyboard_state, waiting_for_next_code),
    DEVICE_FIELD(softpc_device_keyboard_state, waiting_for_next_8042_code),
    DEVICE_FIELD(softpc_device_keyboard_state, num_lock_on),
    DEVICE_FIELD(softpc_device_keyboard_state, left_shift_on),
    DEVICE_FIELD(softpc_device_keyboard_state, right_shift_on),
    DEVICE_FIELD(softpc_device_keyboard_state, left_ctrl_on),
    DEVICE_FIELD(softpc_device_keyboard_state, right_ctrl_on),
    DEVICE_FIELD(softpc_device_keyboard_state, left_alt_on),
    DEVICE_FIELD(softpc_device_keyboard_state, right_alt_on),
    DEVICE_FIELD(softpc_device_keyboard_state, waiting_for_upcode),
    DEVICE_FIELD(softpc_device_keyboard_state, next_code_sequence),
    DEVICE_FIELD(softpc_device_keyboard_state, next_8042_sequence),
    DEVICE_FIELD(softpc_device_keyboard_state, set_3_key_type_change_destination),
    DEVICE_FIELD(softpc_device_keyboard_state, keyboard_disabled),
    DEVICE_FIELD(softpc_device_keyboard_state, interrupt_enabled),
    DEVICE_FIELD(softpc_device_keyboard_state, output_full),
    DEVICE_FIELD(softpc_device_keyboard_state, output_contents),
    DEVICE_FIELD(softpc_device_keyboard_state, status),
    DEVICE_FIELD(softpc_device_keyboard_state, output_port_bits),
    DEVICE_FIELD(softpc_device_keyboard_state, command_byte),
    DEVICE_FIELD(softpc_device_keyboard_state, refill_event_handle)
};

static const softpc_device_wire_field video_memory_fields[] = {
    DEVICE_FIELD(softpc_device_video_memory_state, plane),
    DEVICE_FIELD(softpc_device_video_memory_state, dac)
};

static const softpc_device_wire_field video_controller_fields[] = {
    DEVICE_FIELD(softpc_device_video_controller_state, display_disabled),
    DEVICE_FIELD(softpc_device_video_controller_state, clocking_mode),
    DEVICE_FIELD(softpc_device_video_controller_state, plane_enable),
    DEVICE_FIELD(softpc_device_video_controller_state, character_map_select),
    DEVICE_FIELD(softpc_device_video_controller_state, memory_mode),
    DEVICE_FIELD(softpc_device_video_controller_state, crtc),
    DEVICE_FIELD(softpc_device_video_controller_state, graphics),
    DEVICE_FIELD(softpc_device_video_controller_state, attribute),
    DEVICE_FIELD(softpc_device_video_controller_state, v7),
    DEVICE_FIELD(softpc_device_video_controller_state, sequencer_extension_control),
    DEVICE_FIELD(softpc_device_video_controller_state, miscellaneous_output),
    DEVICE_FIELD(softpc_device_video_controller_state, feature_control),
    DEVICE_FIELD(softpc_device_video_controller_state, sequencer_index),
    DEVICE_FIELD(softpc_device_video_controller_state, crtc_index),
    DEVICE_FIELD(softpc_device_video_controller_state, graphics_index),
    DEVICE_FIELD(softpc_device_video_controller_state, attribute_index),
    DEVICE_FIELD(softpc_device_video_controller_state, dac_mask),
    DEVICE_FIELD(softpc_device_video_controller_state, dac_read_address),
    DEVICE_FIELD(softpc_device_video_controller_state, dac_write_address),
    DEVICE_FIELD(softpc_device_video_controller_state, dac_component),
    DEVICE_FIELD(softpc_device_video_controller_state, dac_state),
    DEVICE_FIELD(softpc_device_video_controller_state, cvid_latches),
    DEVICE_FIELD(softpc_device_video_controller_state, cvid_v7_foreground_latches)
};

static const softpc_device_wire_field serial_port_fields[] = {
    DEVICE_FIELD(softpc_device_serial_port_state, rx_buffer),
    DEVICE_FIELD(softpc_device_serial_port_state, divisor_latch),
    DEVICE_FIELD(softpc_device_serial_port_state, int_enable),
    DEVICE_FIELD(softpc_device_serial_port_state, int_id),
    DEVICE_FIELD(softpc_device_serial_port_state, line_control),
    DEVICE_FIELD(softpc_device_serial_port_state, modem_control),
    DEVICE_FIELD(softpc_device_serial_port_state, line_status),
    DEVICE_FIELD(softpc_device_serial_port_state, modem_status),
    DEVICE_FIELD(softpc_device_serial_port_state, scratch),
    DEVICE_FIELD(softpc_device_serial_port_state, receiver_line_status_interrupt),
    DEVICE_FIELD(softpc_device_serial_port_state, data_available_interrupt),
    DEVICE_FIELD(softpc_device_serial_port_state, tx_empty_interrupt),
    DEVICE_FIELD(softpc_device_serial_port_state, modem_status_interrupt),
    DEVICE_FIELD(softpc_device_serial_port_state, baud_index),
    DEVICE_FIELD(softpc_device_serial_port_state, had_first_read)
};
static const softpc_device_wire_field serial_controller_fields[] = {
    DEVICE_FIELD(softpc_device_serial_controller_state, critical),
    DEVICE_FIELD(softpc_device_serial_controller_state, transmit_pacing)
};
static const softpc_device_wire_field serial_host_port_fields[] = {
    DEVICE_FIELD(softpc_device_serial_host_port_state, rx),
    DEVICE_FIELD(softpc_device_serial_host_port_state, rx_count),
    DEVICE_FIELD(softpc_device_serial_host_port_state, tx_count),
    DEVICE_FIELD(softpc_device_serial_host_port_state, baud),
    DEVICE_FIELD(softpc_device_serial_host_port_state, data_bits),
    DEVICE_FIELD(softpc_device_serial_host_port_state, stop_bits),
    DEVICE_FIELD(softpc_device_serial_host_port_state, parity),
    DEVICE_FIELD(softpc_device_serial_host_port_state, break_enabled),
    DEVICE_FIELD(softpc_device_serial_host_port_state, dtr),
    DEVICE_FIELD(softpc_device_serial_host_port_state, rts),
    DEVICE_FIELD(softpc_device_serial_host_port_state, opened),
    DEVICE_FIELD(softpc_device_serial_host_port_state, xon_enabled),
    DEVICE_FIELD(softpc_device_serial_host_port_state, modem),
    DEVICE_FIELD(softpc_device_serial_host_port_state, last_msr)
};
static const softpc_device_wire_field parallel_controller_fields[] = {
    DEVICE_FIELD(softpc_device_parallel_controller_state, output),
    DEVICE_FIELD(softpc_device_parallel_controller_state, control),
    DEVICE_FIELD(softpc_device_parallel_controller_state, status),
    DEVICE_FIELD(softpc_device_parallel_controller_state, state),
    DEVICE_FIELD(softpc_device_parallel_controller_state, out_event),
    DEVICE_FIELD(softpc_device_parallel_controller_state, out_ack_event),
    DEVICE_FIELD(softpc_device_parallel_controller_state, retry_error_count)
};
static const softpc_device_wire_field parallel_host_port_fields[] = {
    DEVICE_FIELD(softpc_device_parallel_host_port_state, buffer),
    DEVICE_FIELD(softpc_device_parallel_host_port_state, port_status),
    DEVICE_FIELD(softpc_device_parallel_host_port_state, inactive_counter),
    DEVICE_FIELD(softpc_device_parallel_host_port_state, inactive_trigger),
    DEVICE_FIELD(softpc_device_parallel_host_port_state, bytes_in_buffer),
    DEVICE_FIELD(softpc_device_parallel_host_port_state, flush_threshold),
    DEVICE_FIELD(softpc_device_parallel_host_port_state, active),
    DEVICE_FIELD(softpc_device_parallel_host_port_state, direct_access),
    DEVICE_FIELD(softpc_device_parallel_host_port_state, no_device_attached)
};
static const softpc_device_wire_field pit_counter_fields[] = {
    DEVICE_FIELD(softpc_device_pit_counter_state, mode), DEVICE_FIELD(softpc_device_pit_counter_state, bcd),
    DEVICE_FIELD(softpc_device_pit_counter_state, read_load), DEVICE_FIELD(softpc_device_pit_counter_state, state),
    DEVICE_FIELD(softpc_device_pit_counter_state, action_on_wait_complete), DEVICE_FIELD(softpc_device_pit_counter_state, action_on_gate_enabled),
    DEVICE_FIELD(softpc_device_pit_counter_state, output_lsb), DEVICE_FIELD(softpc_device_pit_counter_state, output_msb),
    DEVICE_FIELD(softpc_device_pit_counter_state, latch_value_lsb), DEVICE_FIELD(softpc_device_pit_counter_state, latch_value_msb), DEVICE_FIELD(softpc_device_pit_counter_state, latch_status),
    DEVICE_FIELD(softpc_device_pit_counter_state, initial_count), DEVICE_FIELD(softpc_device_pit_counter_state, read_state),
    DEVICE_FIELD(softpc_device_pit_counter_state, count_latched), DEVICE_FIELD(softpc_device_pit_counter_state, count),
    DEVICE_FIELD(softpc_device_pit_counter_state, new_count), DEVICE_FIELD(softpc_device_pit_counter_state, tick_adjust),
    DEVICE_FIELD(softpc_device_pit_counter_state, activation_age_microseconds), DEVICE_FIELD(softpc_device_pit_counter_state, terminal_count),
    DEVICE_FIELD(softpc_device_pit_counter_state, freeze_counter), DEVICE_FIELD(softpc_device_pit_counter_state, last_ticks),
    DEVICE_FIELD(softpc_device_pit_counter_state, microtick), DEVICE_FIELD(softpc_device_pit_counter_state, time_frig),
    DEVICE_FIELD(softpc_device_pit_counter_state, saved_count), DEVICE_FIELD(softpc_device_pit_counter_state, guesses_per_host_tick),
    DEVICE_FIELD(softpc_device_pit_counter_state, guesses_so_far),
    DEVICE_FIELD(softpc_device_pit_counter_state, gate),
    DEVICE_FIELD(softpc_device_pit_counter_state, waveform_low),
    DEVICE_FIELD(softpc_device_pit_counter_state, waveform_high),
    DEVICE_FIELD(softpc_device_pit_counter_state, waveform_start_level)
};
static const softpc_device_wire_field pit_fields[] = {
    DEVICE_FIELD(softpc_device_pit_state, timer_interrupt_enabled), DEVICE_FIELD(softpc_device_pit_state, maximum_backlog),
    DEVICE_FIELD(softpc_device_pit_state, more_timer_multiple), DEVICE_FIELD(softpc_device_pit_state, timer_multiple_delay),
    DEVICE_FIELD(softpc_device_pit_state, active_interrupt_event)
};

static lib_status
device_write_queue(const softpc_device_archive *archive,
    softpc_snapshot_bytes_write write, void *context)
{
    const Q_EVENT_SNAPSHOT_STATE *state = &archive->events;
    unsigned long index;
    lib_status status;
#define QUEUE_U32(value) do { \
    status = softpc_snapshot_stream_write_u32(write, context, (lib_u32)(value)); \
    if (status != LIB_STATUS_OK) return status; \
} while (0)
    QUEUE_U32(state->next_quick_handle); QUEUE_U32(state->next_tick_handle);
    QUEUE_U32(state->quick_delay_us); QUEUE_U32(state->tick_count);
    QUEUE_U32(state->calibration_usec);
    QUEUE_U32(state->calibration_real); QUEUE_U32(state->calibration_ideal);
    QUEUE_U32(state->quick_entries); QUEUE_U32(state->tick_entries);
    for (index = 0u; index < 16u; ++index) { QUEUE_U32(state->quick_hash_head[index]); }
    for (index = 0u; index < 16u; ++index) { QUEUE_U32(state->tick_hash_head[index]); }
    for (index = 0u; index < state->quick_entries + state->tick_entries; ++index) {
        const Q_EVENT_SNAPSHOT_ENTRY *entry = index < state->quick_entries ?
            &archive->quick_entries[index] : &archive->tick_entries[index - state->quick_entries];
        QUEUE_U32(entry->time_from_last); QUEUE_U32(entry->original_time);
        QUEUE_U32(entry->handle); QUEUE_U32(entry->param);
        QUEUE_U32(entry->callback_id); QUEUE_U32(entry->hash_next_index);
    }
#undef QUEUE_U32
    return LIB_STATUS_OK;
}

static lib_status
device_read_queue(softpc_device_archive *archive, softpc_snapshot_bytes_read read,
    void *context)
{
    Q_EVENT_SNAPSHOT_STATE *state = &archive->events;
    lib_u32 value;
    unsigned long index;
    lib_status status;
#define READ_QUEUE_U32(target) do { \
    status = softpc_snapshot_stream_read_u32(read, context, &value); \
    if (status != LIB_STATUS_OK) return status; (target) = (unsigned long)value; \
} while (0)
    READ_QUEUE_U32(state->next_quick_handle); READ_QUEUE_U32(state->next_tick_handle);
    READ_QUEUE_U32(state->quick_delay_us); READ_QUEUE_U32(state->tick_count);
    READ_QUEUE_U32(state->calibration_usec);
    READ_QUEUE_U32(state->calibration_real); READ_QUEUE_U32(state->calibration_ideal);
    READ_QUEUE_U32(state->quick_entries); READ_QUEUE_U32(state->tick_entries);
    if (state->quick_entries > 65536u || state->tick_entries > 65536u)
        return LIB_STATUS_INVALID_ARGUMENT;
    for (index = 0u; index < 16u; ++index) { READ_QUEUE_U32(state->quick_hash_head[index]); }
    for (index = 0u; index < 16u; ++index) { READ_QUEUE_U32(state->tick_hash_head[index]); }
    if (!resize_entries(&archive->quick_entries, &archive->quick_capacity, state->quick_entries) ||
        !resize_entries(&archive->tick_entries, &archive->tick_capacity, state->tick_entries))
        return LIB_STATUS_NO_MEMORY;
    for (index = 0u; index < state->quick_entries + state->tick_entries; ++index) {
        Q_EVENT_SNAPSHOT_ENTRY *entry = index < state->quick_entries ?
            &archive->quick_entries[index] : &archive->tick_entries[index - state->quick_entries];
        READ_QUEUE_U32(entry->time_from_last); READ_QUEUE_U32(entry->original_time);
        READ_QUEUE_U32(entry->handle); READ_QUEUE_U32(entry->param);
        READ_QUEUE_U32(entry->callback_id); READ_QUEUE_U32(entry->hash_next_index);
    }
#undef READ_QUEUE_U32
    return LIB_STATUS_OK;
}


static const softpc_device_wire_field sb_mixer_fields[] = {
    DEVICE_FIELD(softpc_device_sb_mixer_state, selected),
    DEVICE_FIELD(softpc_device_sb_mixer_state, master),
    DEVICE_FIELD(softpc_device_sb_mixer_state, fm),
    DEVICE_FIELD(softpc_device_sb_mixer_state, cd),
    DEVICE_FIELD(softpc_device_sb_mixer_state, voice),
};

static const softpc_device_wire_field sb_fm_fields[] = {
    DEVICE_FIELD(softpc_device_sb_fm_state, selected),
    DEVICE_FIELD(softpc_device_sb_fm_state, status),
};

static const softpc_device_wire_field sb_midi_fields[] = {
    DEVICE_FIELD(softpc_device_sb_midi_state, buffer),
    DEVICE_FIELD(softpc_device_sb_midi_state, running_status),
    DEVICE_FIELD(softpc_device_sb_midi_state, realtime),
    DEVICE_FIELD(softpc_device_sb_midi_state, notes),
    DEVICE_FIELD(softpc_device_sb_midi_state, sustain),
    DEVICE_FIELD(softpc_device_sb_midi_state, sostenuto),
    DEVICE_FIELD(softpc_device_sb_midi_state, next_data),
};

static const softpc_device_wire_field sb_dsp_fields[] = {
    DEVICE_FIELD(softpc_device_sb_dsp_state, buffer),
    DEVICE_FIELD(softpc_device_sb_dsp_state, blockSize),
    DEVICE_FIELD(softpc_device_sb_dsp_state, dma_status),
    DEVICE_FIELD(softpc_device_sb_dsp_state, dma_mode),
    DEVICE_FIELD(softpc_device_sb_dsp_state, IdentByte),
    DEVICE_FIELD(softpc_device_sb_dsp_state, ReservedRegister),
    DEVICE_FIELD(softpc_device_sb_dsp_state, TableMungeData),
    DEVICE_FIELD(softpc_device_sb_dsp_state, TableMungeFirstByte),
    DEVICE_FIELD(softpc_device_sb_dsp_state, ResetState),
    DEVICE_FIELD(softpc_device_sb_dsp_state, DSPWriteState),
    DEVICE_FIELD(softpc_device_sb_dsp_state, DSPReadState),
    DEVICE_FIELD(softpc_device_sb_dsp_state, DspMode),
    DEVICE_FIELD(softpc_device_sb_dsp_state, bDspPaused),
    DEVICE_FIELD(softpc_device_sb_dsp_state, bExitAuto),
    DEVICE_FIELD(softpc_device_sb_dsp_state, bHighSpeedMode),
    DEVICE_FIELD(softpc_device_sb_dsp_state, DspSpeakerEnabled),
    DEVICE_FIELD(softpc_device_sb_dsp_state, StartingDmaAddr),
    DEVICE_FIELD(softpc_device_sb_dsp_state, StartingDmaCount),
    DEVICE_FIELD(softpc_device_sb_dsp_state, dma_addr),
    DEVICE_FIELD(softpc_device_sb_dsp_state, TimeConstant),
    DEVICE_FIELD(softpc_device_sb_dsp_state, SBBlockSize),
    DEVICE_FIELD(softpc_device_sb_dsp_state, DspTransferSize),
    DEVICE_FIELD(softpc_device_sb_dsp_state, DspTransferConsumed),
    DEVICE_FIELD(softpc_device_sb_dsp_state, DspOutputRate),
    DEVICE_FIELD(softpc_device_sb_dsp_state, DspNumberDmaQueries),
    DEVICE_FIELD(softpc_device_sb_dsp_state, DspVirtualInc),
};

static const softpc_device_wire_field sb_fields[] = {
    DEVICE_FIELD(softpc_device_sb_state, resources),
    DEVICE_FIELD(softpc_device_sb_state, mpu_mode),
    DEVICE_FIELD(softpc_device_sb_state, mpu_input),
};

/* Array elements are interleaved on the wire in declaration order. */
typedef struct {
    lib_size offset, count, stride;
    const softpc_device_wire_field *fields;
    lib_size field_count;
} device_section;

#define SECTION(member, map) \
    { offsetof(softpc_device_archive, member), 1, 0, map, DEVICE_FIELD_COUNT(map) }
#define SECTIONS(member, map) \
    { offsetof(softpc_device_archive, member), \
      DEVICE_FIELD_COUNT(((softpc_device_archive *)0)->member), \
      sizeof(((softpc_device_archive *)0)->member[0]), map, DEVICE_FIELD_COUNT(map) }

static const device_section device_layout[] = {
    SECTION(dma, dma_fields),
    SECTIONS(pic.adapter, pic_adapter_fields),
    SECTIONS(pit.counter, pit_counter_fields),
    SECTION(pit, pit_fields),
    SECTION(cmos, cmos_fields),
    SECTION(fdc, fdc_fields),
    SECTIONS(hdd.drive, hdd_drive_fields),
    SECTION(hdd, hdd_fields),
    SECTION(ppi, ppi_fields),
    SECTION(inport_mouse, inport_mouse_fields),
    SECTION(keyboard, keyboard_fields),
    SECTION(video_memory, video_memory_fields),
    SECTION(video_controller, video_controller_fields),
    SECTIONS(serial_controller.port, serial_port_fields),
    SECTION(serial_controller, serial_controller_fields),
    SECTIONS(serial_host.port, serial_host_port_fields),
    SECTION(parallel_controller, parallel_controller_fields),
    SECTIONS(parallel_host.port, parallel_host_port_fields),
    SECTION(floppy_host, floppy_host_fields),
    SECTION(sb, sb_fields),
    SECTION(sb.mixer, sb_mixer_fields),
    SECTION(sb.fm, sb_fm_fields),
    SECTION(sb.midi, sb_midi_fields),
    SECTION(sb.dsp, sb_dsp_fields),
};

static lib_status device_fields(const softpc_device_archive *source,
    softpc_device_archive *destination, softpc_snapshot_bytes_write write,
    softpc_snapshot_bytes_read read, void *context)
{
    lib_size i, j, k;
    for (i = 0; i < DEVICE_FIELD_COUNT(device_layout); ++i) {
        const device_section *section = &device_layout[i];
        for (j = 0; j < section->count; ++j) {
            lib_size base = section->offset + j * section->stride;
            for (k = 0; k < section->field_count; ++k) {
                const softpc_device_wire_field *field = &section->fields[k];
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

lib_status softpc_device_archive_write(const softpc_device_archive *archive,
    softpc_snapshot_bytes_write write, void *context)
{
    lib_status status = device_write_queue(archive, write, context);
    if (status != LIB_STATUS_OK) return status;
    return device_fields(archive, NULL, write, NULL, context);
}

lib_status softpc_device_archive_read(softpc_device_archive **out_archive,
    softpc_snapshot_bytes_read read, void *context)
{
    softpc_device_archive *archive = softpc_device_archive_create();
    if (archive == NULL) return LIB_STATUS_NO_MEMORY;
    lib_status status = device_read_queue(archive, read, context);
    if (status == LIB_STATUS_OK)
        status = device_fields(NULL, archive, NULL, read, context);
    if (status == LIB_STATUS_OK) *out_archive = archive;
    else softpc_device_archive_dispose(archive);
    return status;
}
