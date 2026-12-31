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

/* Painter entry points only. video_probe.c checks these declarations against
 * the original host header, whose screen structure needs native handles. */
typedef void app_softpc_video_painter(int, int, int, int, int);
extern app_softpc_video_painter nt_cga_colour_med_graph_std;
extern app_softpc_video_painter nt_ega_lo_graph_std, nt_ega_med_graph_std, nt_ega_hi_graph_std;
extern app_softpc_video_painter nt_vga_graph_std, nt_vga_med_graph_std, nt_vga_hi_graph_std;
extern app_softpc_video_painter nt_v7vga_hi_graph_std;
extern void nt_init_ega_lo_graph(void);
extern int get_screen_scale(void);
extern void set_the_vlt(void);

void verify_painter_bounds(void);
void verify_bios_chain2_writers(void);
void verify_chain2_dirty_entries(void);
void verify_mode2_plane_enable(void);
void verify_cvid_accessors(void);
void verify_chain4_mode2_planes(void);
unsigned verify_video_masks(void);

#endif
