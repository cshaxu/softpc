# T105 S5 ordinary mirror review

Review from 5645507f. Use the same [file order](m9-t103-s3-files.tsv)
and [prior control experiments](m9-t102-s4-rounds.md). Recompute every
physical interval from the fixed XP blobs. Exclude only the same six
whole deletions (967 lines, matching path and deleted payload digest)
after projection. All sites in each row are retained unless listed in
the DMA section. Unchanged paths contribute no intervals. No template
or peer change in this step.

| Batch | First through last | Files | U0 before / after | Lines before / after |
| --- | --- | ---: | ---: | ---: |
| 1 | reset.c through c_tlb.c | 10 | 74 / 74 | 175 / 175 |
| 2 | c_tsksw.c through printer.c | 10 | 39 / 39 | 184 / 184 |
| 3 | ev_glue.c through gvi.h | 10 | 34 / 34 | 198 / 198 |
| 4 | ica.h through ica.c | 10 | 38 / 30 | 306 / 280 |
| 5 | quick_ev.c through gfx_updt.c | 10 | 146 / 146 | 832 / 832 |
| 6 | v7_ports.c through nt_cga.c | 10 | 55 / 55 | 288 / 288 |
| 7 | nt_ega.c through nt_sound.c | 10 | 163 / 163 | 1631 / 1631 |
| 8 | nt_vga.c | 1 | 9 / 9 | 26 / 26 |

## Production consumers and build requirements

1. Reset owns the hardware mouse without a DOS driver and slave EOI
   reaches the PIC command port. c_bsic and debug declarations match
   interrupt dispatch. DR6 persists across delivery, pending does not.
   Privilege switches need the full ESP. c_main entry, halt and retire
   feed lifecycle, timer, IRQ and monitor. Keep operand fault order and
   conditional jump dispatch. NPX touches both page ends and signed
   bit indices can cross words. c_page feeds machine/debug.c on scalar
   and block access. compat/ccpu/archive.c captures TLB state.
2. Task switches reload debug state and real calls load ESP. SAS BIOS
   video access uses CPL3 permissions and V86 ROM returns above byte
   width. cpu4gen, ntstubs and zfrsrvd supply compiled types, linkage
   and interrupt acknowledgement. FISTP rounds before 64-bit conversion
   and MOV CR0 changes cached write permissions. COM and printer event
   identities are serialized by compat/devices/archive.c.
3. ev_glue and vglfunc require the selected GDP and compatible generated
   prototypes. BIOS CHS and capacity feed the real disk. fdisk command
   progress survives restore and callbacks. FDC handles programmed I/O
   data, IRQ release and media reset, including the empty drive result.
   dma, egaports, fla and gvi headers connect archive, pan, transfers
   and CHAIN2 plane offsets.
4. GCC consumes the PIC and tape headers through end of file. SAS length
   and sound status declarations match their definitions. Keyboard
   replay, mouse ports, PPI gate state, RTC disk geometry and PIC
   cascade and sequence all feed guest I/O or device snapshots.
5. Queue cancellation, handle wrap and rate conversion affect scheduled
   PIT and keyboard events. ROM segment setup, PIT delay, gate and wrap
   state and the compiled unexp_nt terminator remain required. EGA glue
   declarations still bind the C tables. Keep complete masks, V86 DAC
   state and rotation selection. The BIOS writers are live independently
   of EVID. video.c AH09 calls bios_ch2_word_wrt_fn with page times
   guest VID_LEN plus cell offset. A page size of 1001h selects the
   odd edge, including planes 2 and 3. AH0A selects the byte writer.
   gfx_updt consumes these lanes and maps dirty spans to wrapped,
   panned, split and pitched scanlines. Keep real display addresses
   distinct from packed shadow positions.
6. V7 mode selection and writes change chaining, pitch, cursor, pan
   and palette. BIOS text and graphics services share guest memory.
   cfpu_def supplies integer and floating layouts. host_def selects
   the standalone build. Graphics and sound headers match paint and
   status consumers. nt_cga maps text and interleaved pixels, including
   the last cell under the S4 test.
7. EGA clip and colour conversion feed the graphics surface. The machine
   input adapter preserves eight scan bits, so both shorter scan tables
   need their bounds. Sound uses the executor, SAS, mixer and event
   queue instead of NT wave threads. MIDI parser, active notes and
   restore share the output owner. PPI and compat/platform.c feed
   LazyBeep and PlayContinuousTone. InitSound has no caller but XP
   session expressions still require unavailable NT declarations in
   this compiled unit (round 120).
8. The VGA painters use the programmed pitch, actual window width,
   bank extent and remaining lines. Keep the last partial row and the
   Mode 13h nondefault stride (round 155).

## DMA decisions

Use at_dma.c IDs at 5645507f. Only compat/gfi_image.c calls dma_request
for data and format IDs on DMA_DISKETTE_CHANNEL 2. The Sound Blaster
sets VSB_DMA_CHANNEL 1 in nt_sb.c and uses its own sample path.

- Restore 1, 2, 7 to 11 for both signatures, calls and byte write loop.
  Restore 4 because the count port for channel 1 is 3. The peer's
  four-argument loops serve a wider contract.
- Narrow 12 to the two pointer directions on the XP loop. Memory
  decrements and the device buffer advances. Retain 3 for address
  port 2, 5 for the inclusive byte at zero and 6 for archive and DSP.
  Round 95 records the opposite-direction and missing-zero controls.
- Known unsupported cases after restoration are reverse word transfers
  and live DSP count sampling with an artificial channel 3. Revalidate
  before adding those devices. Keep forward word coverage, independent
  channel 3 PCM checks, negative port reads and the actual FDC fixture.
  Both CPU links pass FDC, DMA, SB DMA, commands and archive. The normal
  12-test device and FDC selection also passes.

Physical 550 sites (+2349/-1265). With templates 622 (+2416/-1485).
Raw 628 (+2416/-2452). Production +14/-14, no Compat change or
additional function. Test +4/-5. S2 lexical decisions 123 to 123 in
at_dma and 505 to 506 in the unit (two matrix bounds, one loop removed).

## Similar issue sweep

Search src/app-softpc with rg for dma_request, SbDmaChannel assignments,
DMA_DISKETTE_CHANNEL, VSB_DMA_CHANNEL, dmaGetAdaptor and both BIOS
writer pointers. The only DMA requests are the three GFI transfers
and there is one sound channel assignment. Read both address and count
ports on active and paused DMA. In S4 the ScreenX and ScreenY plus one
comparisons against the current extent had only the two nt_text hits.
The rectangle and DMA tests exercise the contracts without enforcing
a particular expression. No additional receiver or TODO transfer.
