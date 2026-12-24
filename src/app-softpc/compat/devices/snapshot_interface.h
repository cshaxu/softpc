#ifndef APP_SOFTPC_COMPAT_DEVICES_DEVICE_SNAPSHOT_H
#define APP_SOFTPC_COMPAT_DEVICES_DEVICE_SNAPSHOT_H

#include <stdint.h>

/*
 * Fixed-width private state boundary for machine-device archives.  It is not
 * an on-disk format and must never acquire host pointers, callbacks, native
 * handles, or raw legacy structs.
 */
enum {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CONTROLLER_COUNT = 2,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CHANNEL_COUNT = 4,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_PAGE_COUNT = 16,
    SOFTPC_DEVICE_PIC_COUNT = 2,
    SOFTPC_DEVICE_PIC_LINE_COUNT = 8,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_CMOS_SIZE = 64,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FDC_COMMAND_BYTES = 9,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FDC_RESULT_BYTES = 7,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FDC_DRIVE_COUNT = 4,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_FDC_NDMA_BYTES = 8192,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_HDD_DRIVE_COUNT = 2,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_HDD_SECTOR_WORDS = 256,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_PIT_COUNTER_COUNT = 3,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_KEYBOARD_FIFO_COUNT = 63,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_KEYBOARD_KEY_COUNT = 127,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_KEYBOARD_HELD_EVENT_COUNT = 16,
    /* The selected V7 build has four 128 KiB physical EGA/VGA planes. */
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_VIDEO_PLANE_BYTES = 0x80000,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_VIDEO_DAC_COUNT = 256,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_VIDEO_DAC_COMPONENT_COUNT = 3,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_SERIAL_PORT_COUNT = 4,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_SERIAL_RX_COUNT = 256,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_PARALLEL_PORT_COUNT = 3,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_PARALLEL_BUFFER_BYTES = 1024
};

enum {
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_TIMER_MULTIPLE_INTERRUPTS = 2,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_RTC_PERIODIC,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_RTC_ALARM,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_RTC_SYNC,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_KEYBOARD_REFILL = 10,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_SERIAL_RECEIVE,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_SERIAL_SEND,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_PRINTER_OUT,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_PRINTER_OUT_ACK,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_SB_COMPLETION,
    APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_DELAYED_IRQ
};

/* COM/LPT queues belong to the guest. Output paths and files stay on the host. */
typedef struct app_softpc_compat_devices_device_serial_port_state {
    uint16_t rx_buffer, divisor_latch;
    uint16_t int_enable, int_id, line_control, modem_control;
    uint16_t line_status, modem_status, scratch;
    uint8_t baud_index, had_first_read;
    int32_t receiver_line_status_interrupt, data_available_interrupt;
    int32_t tx_empty_interrupt, modem_status_interrupt;
} app_softpc_compat_devices_device_serial_port_state;

typedef struct softpc_device_serial_controller_state {
    app_softpc_compat_devices_device_serial_port_state port[APP_SOFTPC_COMPAT_DEVICES_DEVICE_SERIAL_PORT_COUNT];
    int32_t critical[APP_SOFTPC_COMPAT_DEVICES_DEVICE_SERIAL_PORT_COUNT];
    int32_t transmit_pacing;
} softpc_device_serial_controller_state;

typedef struct app_softpc_compat_devices_device_serial_host_port_state {
    uint8_t rx[APP_SOFTPC_COMPAT_DEVICES_DEVICE_SERIAL_RX_COUNT];
    uint32_t rx_count, tx_count;
    int32_t baud, data_bits, stop_bits, parity, break_enabled;
    int32_t dtr, rts, opened, xon_enabled, modem;
    uint16_t last_msr;
} app_softpc_compat_devices_device_serial_host_port_state;

typedef struct app_softpc_compat_devices_device_serial_host_state {
    app_softpc_compat_devices_device_serial_host_port_state port[APP_SOFTPC_COMPAT_DEVICES_DEVICE_SERIAL_PORT_COUNT];
} app_softpc_compat_devices_device_serial_host_state;

typedef struct softpc_device_parallel_controller_state {
    uint8_t output[APP_SOFTPC_COMPAT_DEVICES_DEVICE_PARALLEL_PORT_COUNT];
    uint8_t control[APP_SOFTPC_COMPAT_DEVICES_DEVICE_PARALLEL_PORT_COUNT];
    uint8_t status[APP_SOFTPC_COMPAT_DEVICES_DEVICE_PARALLEL_PORT_COUNT];
    uint8_t state[APP_SOFTPC_COMPAT_DEVICES_DEVICE_PARALLEL_PORT_COUNT];
    int64_t out_event[APP_SOFTPC_COMPAT_DEVICES_DEVICE_PARALLEL_PORT_COUNT];
    int64_t out_ack_event[APP_SOFTPC_COMPAT_DEVICES_DEVICE_PARALLEL_PORT_COUNT];
    uint8_t retry_error_count;
} softpc_device_parallel_controller_state;

typedef struct app_softpc_compat_devices_device_parallel_host_port_state {
    uint8_t buffer[APP_SOFTPC_COMPAT_DEVICES_DEVICE_PARALLEL_BUFFER_BYTES];
    uint32_t port_status;
    int32_t inactive_counter, inactive_trigger, bytes_in_buffer;
    int32_t flush_threshold, active, direct_access, no_device_attached;
} app_softpc_compat_devices_device_parallel_host_port_state;

typedef struct app_softpc_compat_devices_device_parallel_host_state {
    app_softpc_compat_devices_device_parallel_host_port_state port[APP_SOFTPC_COMPAT_DEVICES_DEVICE_PARALLEL_PORT_COUNT];
} app_softpc_compat_devices_device_parallel_host_state;

void softpc_device_snapshot_capture_serial_controller(
    softpc_device_serial_controller_state *state);
int softpc_device_snapshot_restore_serial_controller(
    const softpc_device_serial_controller_state *state);
int app_softpc_compat_devices_device_snapshot_capture_serial_host(
    app_softpc_compat_devices_device_serial_host_state *state);
int app_softpc_compat_devices_device_snapshot_restore_serial_host(
    const app_softpc_compat_devices_device_serial_host_state *state);
void softpc_device_snapshot_capture_parallel_controller(
    softpc_device_parallel_controller_state *state);
void softpc_device_snapshot_restore_parallel_controller(
    const softpc_device_parallel_controller_state *state);
int app_softpc_compat_devices_device_snapshot_capture_parallel_host(
    app_softpc_compat_devices_device_parallel_host_state *state);
int app_softpc_compat_devices_device_snapshot_restore_parallel_host(
    const app_softpc_compat_devices_device_parallel_host_state *state);

typedef struct app_softpc_compat_devices_device_dma_state {
    uint8_t base_address[APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CONTROLLER_COUNT]
        [APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CHANNEL_COUNT][2];
    uint8_t base_count[APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CONTROLLER_COUNT]
        [APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CHANNEL_COUNT][2];
    uint8_t current_address[APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CONTROLLER_COUNT]
        [APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CHANNEL_COUNT][2];
    uint8_t current_count[APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CONTROLLER_COUNT]
        [APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CHANNEL_COUNT][2];
    uint8_t temporary_address[APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CONTROLLER_COUNT]
        [APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CHANNEL_COUNT][2];
    uint8_t temporary_count[APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CONTROLLER_COUNT]
        [APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CHANNEL_COUNT][2];
    uint8_t status[APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CONTROLLER_COUNT];
    uint8_t command[APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CONTROLLER_COUNT];
    uint8_t temporary[APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CONTROLLER_COUNT];
    uint8_t mode[APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CONTROLLER_COUNT]
        [APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CHANNEL_COUNT];
    uint8_t mask[APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CONTROLLER_COUNT];
    uint8_t request[APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CONTROLLER_COUNT];
    uint32_t first_last[APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_CONTROLLER_COUNT];
    uint8_t page[APP_SOFTPC_COMPAT_DEVICES_DEVICE_DMA_PAGE_COUNT];
} app_softpc_compat_devices_device_dma_state;

typedef struct app_softpc_compat_devices_device_floppy_host_state {
    uint32_t drive_type[2];
    uint8_t cylinder, changed;
} app_softpc_compat_devices_device_floppy_host_state;

void app_softpc_compat_devices_device_snapshot_capture_floppy_host(app_softpc_compat_devices_device_floppy_host_state *state);
int app_softpc_compat_devices_device_snapshot_restore_floppy_host(const app_softpc_compat_devices_device_floppy_host_state *state);

void app_softpc_compat_devices_device_snapshot_capture_dma(app_softpc_compat_devices_device_dma_state *state);
int app_softpc_compat_devices_device_snapshot_restore_dma(const app_softpc_compat_devices_device_dma_state *state);

typedef struct softpc_device_pic_adapter_state {
    int32_t sequence;
    uint8_t irr, isr, imr, ssr;
    uint16_t base, hipri, mode;
    int32_t count[SOFTPC_DEVICE_PIC_LINE_COUNT];
    uint32_t interrupt_line, cpu_interrupt;
} softpc_device_pic_adapter_state;

typedef struct softpc_device_pic_state {
    softpc_device_pic_adapter_state adapter[SOFTPC_DEVICE_PIC_COUNT];
} softpc_device_pic_state;

void softpc_device_snapshot_capture_pic(softpc_device_pic_state *state);
void softpc_device_snapshot_restore_pic(const softpc_device_pic_state *state);

typedef struct softpc_device_cmos_state {
    uint8_t bytes[APP_SOFTPC_COMPAT_DEVICES_DEVICE_CMOS_SIZE];
    int32_t selected_index;
    int32_t reset_alarm, cmos_count;
    int32_t host_time[7];
    uint32_t periodic_milliseconds;
    int64_t periodic_event_handle;
} softpc_device_cmos_state;

void softpc_device_snapshot_capture_cmos(softpc_device_cmos_state *state);
int softpc_device_snapshot_restore_cmos(const softpc_device_cmos_state *state);

typedef struct softpc_device_fdc_state {
    uint8_t command[APP_SOFTPC_COMPAT_DEVICES_DEVICE_FDC_COMMAND_BYTES];
    uint8_t result[APP_SOFTPC_COMPAT_DEVICES_DEVICE_FDC_RESULT_BYTES];
    uint8_t sense[APP_SOFTPC_COMPAT_DEVICES_DEVICE_FDC_DRIVE_COUNT][3];
    uint8_t ndma[APP_SOFTPC_COMPAT_DEVICES_DEVICE_FDC_NDMA_BYTES];
    uint8_t status, current_command, interrupt_line, dor, drive_selected;
    uint8_t interrupt_pending, busy, ndma_enabled;
    uint32_t command_count, result_count;
    int32_t ndma_count, ndma_sector_size;
} softpc_device_fdc_state;

void softpc_device_snapshot_capture_fdc(softpc_device_fdc_state *state);
int softpc_device_snapshot_restore_fdc(const softpc_device_fdc_state *state);

typedef struct app_softpc_compat_devices_device_hdd_drive_state {
    int32_t max_head, max_cylinder, sectors_per_track, wired_up;
} app_softpc_compat_devices_device_hdd_drive_state;

typedef struct softpc_device_hdd_state {
    app_softpc_compat_devices_device_hdd_drive_state drive[APP_SOFTPC_COMPAT_DEVICES_DEVICE_HDD_DRIVE_COUNT];
    uint8_t taskfile[10];
    uint16_t sector[APP_SOFTPC_COMPAT_DEVICES_DEVICE_HDD_SECTOR_WORDS];
    uint8_t fixed_disk_register, digital_input_register, sector_index;
    int32_t selected_drive, active_command;
} softpc_device_hdd_state;

void softpc_device_snapshot_capture_hdd(softpc_device_hdd_state *state);
int softpc_device_snapshot_restore_hdd(const softpc_device_hdd_state *state);

typedef struct softpc_device_ppi_state {
    uint8_t register_value;
} softpc_device_ppi_state;

void softpc_device_snapshot_capture_ppi(softpc_device_ppi_state *state);
void softpc_device_snapshot_restore_ppi(const softpc_device_ppi_state *state);

/*
 * Microsoft InPort hardware state only.  The DOS INT 33h driver has a
 * separate continuation and remains outside this receiver until its guest
 * callback and cursor backing state have their own fixed-width map.
 */
typedef struct softpc_device_inport_mouse_state {
    uint8_t button_left, button_right;
    int8_t delta_x, delta_y;
    uint8_t data_1, data_2, status;
    uint8_t mode, address;
    uint8_t startup_interrupt_bursts, id_toggle;
} softpc_device_inport_mouse_state;

void softpc_device_snapshot_capture_inport_mouse(
    softpc_device_inport_mouse_state *state);
int softpc_device_snapshot_restore_inport_mouse(
    const softpc_device_inport_mouse_state *state);

typedef struct softpc_device_keyboard_state {
    uint8_t fifo[APP_SOFTPC_COMPAT_DEVICES_DEVICE_KEYBOARD_FIFO_COUNT], fifo_count;
    uint8_t set_3_key_state[APP_SOFTPC_COMPAT_DEVICES_DEVICE_KEYBOARD_KEY_COUNT];
    uint8_t anomalous_bytes[3], anomalous_size, anomalous_active;
    int32_t key_down_count[APP_SOFTPC_COMPAT_DEVICES_DEVICE_KEYBOARD_KEY_COUNT];
    int32_t held_key[APP_SOFTPC_COMPAT_DEVICES_DEVICE_KEYBOARD_HELD_EVENT_COUNT];
    int32_t held_type[APP_SOFTPC_COMPAT_DEVICES_DEVICE_KEYBOARD_HELD_EVENT_COUNT];
    int32_t sent_overrun;
    int32_t anomalous_key;
    int32_t held_count, scan_set;
    int32_t waiting_for_next_code, waiting_for_next_8042_code, num_lock_on;
    int32_t left_shift_on, right_shift_on;
    int32_t left_ctrl_on, right_ctrl_on;
    int32_t left_alt_on, right_alt_on;
    int32_t waiting_for_upcode, next_code_sequence, next_8042_sequence;
    int32_t set_3_key_type_change_destination;
    int32_t keyboard_disabled, interrupt_enabled, output_full;
    uint8_t output_contents, status;
    uint8_t output_port_bits, command_byte;
    uint32_t refill_event_handle;
} softpc_device_keyboard_state;

void softpc_device_snapshot_capture_keyboard(softpc_device_keyboard_state *state);
int softpc_device_snapshot_restore_keyboard(
    const softpc_device_keyboard_state *state);

/*
 * Guest video memory and the programmable DAC are fixed-size semantic data.
 * Controller registers, C-VID state and renderer resources deliberately have
 * separate receivers: they contain a mixture of values and process bindings.
 */
typedef struct app_softpc_compat_devices_device_video_memory_state {
    uint8_t plane[APP_SOFTPC_COMPAT_DEVICES_DEVICE_VIDEO_PLANE_BYTES];
    uint8_t dac[APP_SOFTPC_COMPAT_DEVICES_DEVICE_VIDEO_DAC_COUNT]
        [APP_SOFTPC_COMPAT_DEVICES_DEVICE_VIDEO_DAC_COMPONENT_COUNT];
} app_softpc_compat_devices_device_video_memory_state;

int app_softpc_compat_devices_device_snapshot_capture_video_memory(
    app_softpc_compat_devices_device_video_memory_state *state);
int app_softpc_compat_devices_device_snapshot_restore_video_memory(
    const app_softpc_compat_devices_device_video_memory_state *state);
int app_softpc_compat_devices_device_snapshot_rebuild_video_presentation(void);

/*
 * Controller state is a register-value map, never a copy of the original
 * bitfield carriers or C-VID GDP allocation.  The V7 array uses the explicit
 * selector order owned by the original video hook.
 */
enum {
    SOFTPC_DEVICE_VIDEO_CRTC_REGISTER_COUNT = 25,
    SOFTPC_DEVICE_VIDEO_GRAPHICS_REGISTER_COUNT = 9,
    SOFTPC_DEVICE_VIDEO_ATTRIBUTE_REGISTER_COUNT = 21,
    SOFTPC_DEVICE_VIDEO_V7_REGISTER_COUNT = 27
};

typedef struct softpc_device_video_controller_state {
    uint8_t display_disabled, clocking_mode, plane_enable, character_map_select, memory_mode;
    uint8_t crtc[SOFTPC_DEVICE_VIDEO_CRTC_REGISTER_COUNT];
    uint8_t graphics[SOFTPC_DEVICE_VIDEO_GRAPHICS_REGISTER_COUNT];
    uint8_t attribute[SOFTPC_DEVICE_VIDEO_ATTRIBUTE_REGISTER_COUNT];
    uint8_t v7[SOFTPC_DEVICE_VIDEO_V7_REGISTER_COUNT];
    uint8_t sequencer_extension_control;
    uint8_t miscellaneous_output, feature_control;
    uint8_t sequencer_index, crtc_index, graphics_index, attribute_index;
    uint8_t dac_mask, dac_read_address, dac_write_address, dac_component,
        dac_state;
    uint32_t cvid_latches, cvid_v7_foreground_latches;
} softpc_device_video_controller_state;

void softpc_device_snapshot_capture_video_controller(
    softpc_device_video_controller_state *state);
int softpc_device_snapshot_restore_video_controller(
    const softpc_device_video_controller_state *state);

/*
 * The PIT uses function pointers and host clock timestamps internally.  The
 * archive stores only the finite state-machine identities and elapsed phase;
 * restore rebinds the functions and rebases that phase on the new host clock.
 */
typedef struct softpc_device_pit_counter_state {
    int32_t mode, bcd, read_load;
    uint32_t state;
    uint32_t action_on_wait_complete, action_on_gate_enabled;
    uint8_t output_lsb, output_msb, latch_value_lsb, latch_value_msb;
    uint8_t latch_status;
    uint32_t initial_count;
    int32_t read_state, count_latched;
    uint16_t count, new_count, tick_adjust;
    int64_t activation_age_microseconds;
    int32_t terminal_count, freeze_counter;
    uint32_t last_ticks;
    int32_t microtick, time_frig;
    uint16_t saved_count;
    int32_t guesses_per_host_tick, guesses_so_far;
    uint16_t gate;
    int32_t waveform_low, waveform_high;
    int32_t waveform_start_level;
} softpc_device_pit_counter_state;

typedef struct softpc_device_pit_state {
    softpc_device_pit_counter_state counter[APP_SOFTPC_COMPAT_DEVICES_DEVICE_PIT_COUNTER_COUNT];
    int32_t timer_interrupt_enabled;
    uint32_t maximum_backlog, more_timer_multiple, timer_multiple_delay;
    int32_t active_interrupt_event;
} softpc_device_pit_state;

void softpc_device_snapshot_capture_pit(softpc_device_pit_state *state);
int softpc_device_snapshot_restore_pit(const softpc_device_pit_state *state);

/* T93: selected XP sound-device values, not native audio resources. */
typedef struct softpc_device_sb_mixer_state {
    uint8_t selected, master, fm, cd, voice;
} softpc_device_sb_mixer_state;

typedef struct app_softpc_compat_devices_device_sb_fm_state {
    uint8_t selected, status;
} app_softpc_compat_devices_device_sb_fm_state;

typedef struct softpc_device_sb_midi_state {
    uint8_t buffer[4096];
    uint32_t next_data;
    uint8_t running_status, realtime;
    uint8_t notes[16][128][3], sustain[16], sostenuto[16];
} softpc_device_sb_midi_state;

typedef struct softpc_device_sb_dsp_state {
    uint8_t buffer[65536];
    uint32_t DspTransferSize, DspTransferConsumed, DspOutputRate;
    uint32_t DspNumberDmaQueries, DspVirtualInc;
    uint16_t TimeConstant, SBBlockSize, StartingDmaAddr, StartingDmaCount, dma_addr;
    uint8_t blockSize, dma_status, dma_mode;
    uint8_t IdentByte, ReservedRegister, TableMungeData, TableMungeFirstByte;
    uint8_t ResetState, DSPWriteState, DSPReadState, DspMode;
    uint8_t bDspPaused, bExitAuto, bHighSpeedMode, DspSpeakerEnabled;
} softpc_device_sb_dsp_state;

typedef struct softpc_device_sb_state {
    uint8_t resources, mpu_mode, mpu_input;
    softpc_device_sb_mixer_state mixer;
    app_softpc_compat_devices_device_sb_fm_state fm;
    softpc_device_sb_midi_state midi;
    softpc_device_sb_dsp_state dsp;
} softpc_device_sb_state;

int softpc_device_snapshot_capture_sb(softpc_device_sb_state *state);
int softpc_device_snapshot_prepare_sb(const softpc_device_sb_state *state);
int softpc_device_snapshot_restore_sb(const softpc_device_sb_state *state);

int softpc_device_snapshot_capture_sb_dsp(softpc_device_sb_dsp_state *state);
int softpc_device_snapshot_restore_sb_dsp(const softpc_device_sb_dsp_state *state);
void app_softpc_compat_devices_device_snapshot_restore_eoi(const uint32_t delayed[16]);

void softpc_device_snapshot_capture_sb_mixer(softpc_device_sb_mixer_state *state);
void softpc_device_snapshot_restore_sb_mixer(const softpc_device_sb_mixer_state *state);
void softpc_device_snapshot_capture_sb_midi(softpc_device_sb_midi_state *state);
int softpc_device_snapshot_restore_sb_midi(const softpc_device_sb_midi_state *state);

#endif
