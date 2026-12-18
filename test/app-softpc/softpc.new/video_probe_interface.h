#ifndef SOFTPC_VIDEO_PROBE_INTERFACE_H
#define SOFTPC_VIDEO_PROBE_INTERFACE_H

extern unsigned char *EGA_planes;
extern void outb(io_addr port, half_word value);
extern void host_timer_event(void);
extern EVID_WRT_POINTERS c_ev_write_ptr;
extern void c_setAL(unsigned char value);
extern void c_setAH(unsigned char value);
extern void c_setBX(unsigned short value);
extern void c_setCX(IU16 value);
extern void c_setDX(IU16 value);
extern void write_byte_ev_glue(IU32 address, IU8 value);

void verify_painter_bounds(void);
void verify_bios_chain2_writers(void);
void verify_chain2_dirty_entries(void);
void verify_mode2_plane_enable(void);
void verify_cvid_accessors(void);
void verify_chain4_mode2_planes(void);
unsigned verify_video_masks(void);

#endif
