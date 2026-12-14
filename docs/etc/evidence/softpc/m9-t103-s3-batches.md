# T103 S3 three-way comparison

[File identities](m9-t103-s3-files.tsv) use SoftPC e127f509 directory order
and NTVDM64 911444610 working bytes refreshed at 97da7e86e. Match exact relative paths in the
host (430) and guest (4) against XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89
under Source/XPSP1/NT/base/mvdm/softpc.new. Eight paths have no counterpart.
Same basenames in other XP directories are not equivalent baselines.
The 37 template pairs use byte-identical original trees and render.cmake.
Compare new against original exactly, never count generated C again.

[Point coordinates](m9-t103-s3-points.tsv) use Git no-index U0 without
rename detection after tools/mirror-projection.mjs selectedBodies on each
pair. Preserve binary bytes. Apply the six existing SoftPC disconnected
deletion exclusions by file and deleted text hash from the T102 S4 ledger.
Use the intersection of compiled arms below. Each side lists physical XP start, local start, removal
and addition counts. Zero-length ranges use the preceding line.
Group intersecting XP intervals or insertions at the same gap. IDs restart
per file. Shared exact changes require identical ranges and text. Adjacent
insertions and alternate host surfaces need separate semantic review.

Of 471 pairs, 386 have no difference in scope. The remaining 85 split
into 55 both, 25 SoftPC alone and five peer alone. SoftPC contributes
772 sites (+2304/-2270), peer 540 (+1288/-1418). Across 857 coordinate
groups, 413 match, 37 differ, 320 are SoftPC only and 87 peer only.
The wider SoftPC inventory stays at 818 sites and 4952 lines.

## Common compilation scope

This record supersedes the union used in P1 and P2. Discard their
out-of-scope conclusions. Refill both batches in path order from the
same unchanged source baseline. Skip clean pairs and unilateral branches.
Attach each change to its enclosing XP arm by ordinal alignment in
selectedBodies. Probe arm entry in disposable copies with GCC -E using
SoftPC compile_commands.json and MSVC /EP using peer x86 worker Ninja
flags. Require a common SPC386 or SPC486 profile for the same XP arm.
The joint_cpu column records this intersection. Only six shared c_main.c operand-order edits require SPC486.
Include header consumers through the Compat overlays. Drop nine SoftPC
and 47 peer hunks from the initial textual projection. No retained hunk
straddles an excluded arm. Count comments and macro arguments within
common arms even when they emit no tokens. Templates have no conditional
arms and both products compile the generated units. A common arm does
not imply an identical host service or runtime consumer.

Each delivery includes cached x86 release and repeat, stale timestamp
rejection, both CPU profiles and both softpc32.exe publications at the
verified SHA-256 below. Protected INIs and snapshots remain unchanged.
These are audit recommendations, not results of unperformed peer tests.

## P1 base/bios/slave_bs.c through base/ccpu386/c_tlb.c

Files both/SoftPC/peer 7/2/1. SoftPC 73 (+140/-33), peer 64 (+147/-39).
Groups same/different/SoftPC/peer 30/7/36/27.

- slave_bs.c must send EOI to the PIC command port on both sides.
- c_bsic.c exposes descriptor fields for the peer DPMI binding. Standalone has no matching consumer.
- c_bsic.h groups 1 and 2 declare the same IU32 c_getEFLAGS one blank line apart. Prefer the SoftPC placement next to getFLAGS on the next peer edit. Neither side should fall back to implicit int.
- c_debug.c and c_debug.h keep debug delivery pending independently of sticky DR6. c_intr.c must load the full new ESP across a stack switch. c_oprnd.h checks both ends of x87 operands through 94/108 bytes and preserves signed bit offsets and address wrapping.
- c_main.c 1–11, 13–16, 25–26, 30–46 and 49–66 separate standalone checkpoints, dispatch and debug retirement from NT event atomics, waits, hooks and exception unwinding. Keep FRAMES=20 on the standalone jump stack to match the prior NT depth. NT uses its thread stack. Groups 51–52 both consume a stale IRQ without vector dispatch. Group 10 increments an unused-result counter equivalently. Prefix spelling would align text without saving an XP edit. Keep 12, 17–24, 27–29 and 47–48 together for conditional EIP width, operand ordering and pending debug delivery. No joint rollback identified.
- c_page.c reports original linear addresses, widths and values for normal and split accesses. Moving this down to physical memory loses the guest address. c_tlb.c captures cached translations for standalone resume. Neither service belongs in the NT worker by default.

Passed 184 units and 17 checks. Both publications match be815dc01500f03714dae80c6a10482e9f335fa6131ee8e42cfa8c8a77f578d9.

## P2 base/ccpu386/c_tsksw.c through base/cvidc/ev_glue.c

Files both/SoftPC/peer 7/3/0. SoftPC 36 (+148/-29), peer 25 (+275/-17).
Groups same/different/SoftPC/peer 12/4/20/9.

- c_tsksw.c group 2 is a peer adoption candidate. SET_DR in peer c_reg.h only assigns. Clearing LOCAL_BRK_ENABLE leaves c_debug.c instruction/data tables stale. Rebuild once with setup_breakpoints, as MOV_DR does. Reproduce T102 S4 P12 local versus global TSS switches on both peer profiles before accepting. Group 3 T-bit delivery already agrees modulo comment.
- call.c must load the full new ESP across a stack switch.
- ccpusas4.c keeps width-aware physical bounds, CPL checks and VM word/dword results. Peer protected-selector returns fix IU8 truncation. Do not import the two casts. Standalone publishes c_SasRegisterVirtualSelectors in sascdef.c but no production caller sets selectors_set (T102 S4 P15). External remap and guest range services follow peer ownership. No standalone import.
- cpu4gen.h has 13 peer signature candidates. Its IUH segment setter and IBOOL flag getter declarations disagree with ISM32 definitions in c_reg.c (unsigned int or int versus long in insignia.h). Match definitions even on ILP32 after checking peer callback types. fpu.c agrees on rounding before CVTFPHI64. Retain XP comment where present.
- mov.c should converge on SoftPC CR0_VALID_BITS filtering. SPC386 discards WP, so the peer needlessly evicts a warm translation. SPC486 needs the flush. See the warm-map and unchanged-write controls in the T102 S4 record near line 785.
- zfrsrvd.c agrees on rejecting a stale IRQ acknowledgement. The peer routes valid vectors through its hook. Standalone exports NpxExceptionEIP for CPU snapshots. com.c and printer.c similarly expose event identities and state for serial and printer resume. Keep these local.
- ev_glue.c has distinct vector setup owners. The peer binds selected providers. Standalone removes the XP globals store with incompatible pointer types and no field reader (T102 S4 round 118). Verify peer field reads and layout before proposing the same removal. Restoring the store alone is unwarranted.

Passed 184 units and 17 checks. Both publications match 7b84f70022a3f2b7dd05d76ea5bcda4de7509e237e969029478d751d8ffc7449.

## P3 base/cvidc/vglfunc.c through base/inc/ica.h

Files both/SoftPC/peer 2/8/0. SoftPC 34 (+175/-23), peer 2 (+3/-2).
Groups same/different/SoftPC/peer 2/0/32/0.

- vglfunc.c needs the local IFN1 spelling for generated setters. Peer ANSI selection is not a drop-in replacement. The paired ANSI experiment increased diagnostics from 39 to 78 in T102 S4 round 118.
- diskbios.c agrees on splitting the AH=15 sector count at 65536. Keep head and cylinder translation together on standalone. The BIOS cannot recover a masked head later. Recommend the three changes as a set only for a peer exposing translated CHS above 1024 usable cylinders, with threshold and head 127/128 controls.
- fdisk.c makes in-flight progress and the queued pause restorable. Retain with the snapshot owner. Do not export that state to a worker without this save path.
- fla.c groups 1 and 3 cover state. The remaining controller changes and fla.h belong with Compat gfi_image.c for non-DMA byte exchange, final CHRN and interrupt progression. nt_rflop.c uses dma_enquire/dma_request. A controller-only port would not deliver the bytes. Test the whole path if the peer exposes non-DMA transfers.
- gfi_mpty.c supplies unit/head status for an empty drive. Peer XP SENSE_DRIVE_STATUS breaks without populating status. Check whether its result is initialized by the caller and test nonzero head/unit before adopting.
- dma.h types the adaptor getter for nt_sbdsp.c. Peer already declares the pointer return. egaports.h declares the line panning query for gfx_updt.c and nt_ega.c. Keep with the consumers. Both gvi.h copies expand CHAIN2 group spacing while preserving plane bits. ica.h removes DOS EOF for GCC, unnecessary on MSVC.

Passed 184 units and 17 checks. Both publications match c9fe93551d2e07917dc8887c1eb459873bd622f4743beb1dec0d92f732e9af59.

## P4 base/inc/mouse_io.h through base/system/ica.c

Files both/SoftPC/peer 4/4/2. SoftPC 28 (+224/-25), peer 27 (+53/-18).
Groups same/different/SoftPC/peer 9/3/16/15.

- mouse_io.h stores cursor kind and text location for mouse_io.c restore in the peer. The standalone InPort path has no such owner. sas.h follows the backing memory type at Length_of_M_area. Peer EGA_ROM_END bounds the 32 KiB reservation in nt_umb.c, which standalone lacks.
- sndblst.h follows the actual SbTerminate definitions (IBOOL versus void). Keep time_t host_time on standalone and long on the peer. tape_io.h strips the DOS EOF byte for GCC like ica.h.
- keyba.c group 9 agrees on returning input_port_val. Keep the peer input history through held events and prefixes separate from standalone snapshot callback identity. mouse.c initialization prevents stale motion and button state, with an empty-port default for unhandled reads. Test peer reinitialization and caller-provided read defaults before transferring these two changes. ppi.c restores edge history on reset and resume.
- at_dma.c 10 and 12 are equivalent full-element backward loops for byte and word transfers. Prefer the two compact SoftPC loops on peer review, retaining type size, direction and sub-element termination. Both need channel selection and inclusive wrap arithmetic. The standalone getter supplies sound DMA.
- ica.c 1–2 and 6 expose initialization sequence and PIC state for resume. Peer 3–4 cancel EOI owners on ICW reset. Standalone AutoInitEoiHook is the only registered device handler and returns immediately for negative counts. Do not import a notification with no effect. Conversely standalone group 5 drops a stale master request. Test the peer pending bit after withdrawal before adopting, since its CCPU host_clear_hw_int body is empty. Keep the public NT interrupt bridge local.

Passed 184 units and 17 checks. Both publications match 4d67329378a58bf0bd9c41840164f313a14655be838f9fee5f79b253a9804997.

## P5 base/system/rom.c through base/video/gfx_updt.c

Files both/SoftPC/peer 7/2/1. SoftPC 114 (+380/-140), peer 56 (+71/-59).
Groups same/different/SoftPC/peer 51/2/61/3.

- rom.c shifts the upper address into a real-mode CS on both sides. unexp_nt.c drops a DOS EOF byte for GCC. timer.c restores timer state and starts gate 2 low with standalone PPI edge history. Check peer gate and PPI reset together before importing.
- ega_prts.c is a peer rollback candidate. Its GC8 change substitutes SetWritePointers for obsolete glue. Both products select VGA (peer host/src/config.c C_GFX_ADAPTER). T102 S4 round 106 found vga_init takes over before guest use. Verify no peer EGA handler call during connect, restore or disconnect, then revert just XP 3026. Retain the live vga_prts.c change.
- ega_read.c keeps IU32 return contracts and full CHAIN2/4 masks. ega_vide.c VM scan-line logic agrees token for token including index restore. Only indentation differs. ega_writ.c keeps IU16 fills and rotated dispatch. egawrtm0.c and egwrtm12.c agree on preserving A0, plane selection and the second byte at +8.
- gfx_updt.c 10–14 walk eight bytes per text cell on both sides. Prefer the typed SoftPC USHORT[4] step to the peer IU32 pair and mask if peer consumers use the same layout. Groups 15–48 otherwise largely agree on CHAIN2 and marking. Test 34–37 on the peer first. The full repaint still reads get_screen_ptr and steps two USHORTs, while its incremental path must agree with the eight-byte layout. Compare both sides of the 1500 threshold at a nonzero origin.
- gfx_updt.c 1–9 and 49–89 need actual pitch, residue, split and panning tests before porting. The standalone path accounts for a dirty byte covering four addresses and row starts sharing a byte. Test two-row odd pitches, wrapped split and neighbour damage with the peer painter. Keep coordinate conversion paired with its host. No evidence for restoring XP on standalone.

Passed 184 units and 17 checks. Both publications match 71e26ea058818c52f68df17a3b8703c46ed37ff9cf0529033918cfbef24f919d.

## P6 base/video/v7_ports.c through host/inc/nt_sb.h

Files both/SoftPC/peer 7/2/1. SoftPC 46 (+177/-40), peer 36 (+44/-29).
Groups same/different/SoftPC/peer 28/1/17/7.

- v7_ports.c and v7_video.c agree on sequencer selection and mode validation. Peer mouse mode notifications belong with its saved cursor. vga_mode.c group 1 shares the CHAIN4 predicate. Prefer recomputing memory_chained once as on SoftPC if the peer verifies CHAIN2 to 256-colour and back with both register orders. This replaces the two reader guards at 492 and 519 and also determines what later readers observe.
- vga_prts.c keeps SetWritePointers on the actual GC8 path. Test peer cursor heights with equal start/end, inclusive end, disabled and reversed ranges. Its host nt_graph.c uses height for visibility and size. Carry panning invalidation with a painter that samples the offset. Leave snapshot selectors local.
- vga_vide.c peer DAC save/unlock/write/relock sequence can be shortened only if its mode caller already owns the unlocked window. Verify C1 bit 0 before relock and compare indices and palettes for modes 03h, 63h and 13h (T102 S4 round 110). Reverting the width change itself would darken text.
- video.c places the same vd_text_mode access behind both sets of text operations. Keep common page and cursor addressing. Recommend the two SoftPC vd_write_dot expressions at XP 2539 and 2559 on the peer. For offset 2 the XP shift yields 4 instead of CHAIN2 offset 8. Verify XOR and replace at 2 and 3 and untouched neighbours. Keep stream buffering tied to its host.
- cfpu_def.h agrees on fixed-width fields and high words. host_def.h removes different feature selections for the two environments. Do not equate the standalone NTVDM exclusion with the peer CPU style. nt_graph.h matches the panning painter ABI and nt_sb.h the standalone status and save interfaces.

Passed 184 units and 17 checks. Both publications match 0f44c235a13983b9e17b1273068df32c13ced877d494807e477b1306e9254fea.

## P7 host/src/nt_cga.c through host/src/nt_sbmxr.c

Files both/SoftPC/peer 7/3/0. SoftPC 161 (+768/-891), peer 71 (+429/-214).
Groups same/different/SoftPC/peer 23/19/117/26.

- nt_cga.c shares CHAIN2 addressing and alternating 1/7 advances. Both copy cells rather than a packed row. Keep standalone text preparation and the removed surplus macro argument (XP 486) for GCC. nt_ega.c and nt_munge.c carry clipping and panned group reads together. Test the peer with a partial final group and split panning before transferring either.
- nt_graph.c 18–19 produce the same six-bit times four and eight-bit identity mapping. Prefer a single scale per palette pass if peer DAC width is stable during the pass. Presentation begin/end, stream suppression, palette delivery and text configuration belong to different console owners. nt_keycd.c agrees on bounds before both Scan-1 table reads. NT includes follow the compile environment.
- nt_sb.c uses standalone device and snapshot lifetime. nt_sbdsp.c agrees on direction-aware DMA progress, transfer length and virtual increments even where their placement differs (34, 58–61, 67). Retain completion scheduling with the respective PCM owner. Do not import thread guards into single-owner playback. Auto registration uses IRQ 5 and stop, reset, single mode and restore preparation release the hook. A competing owner is not a standalone production path. Groups 39, 51 and 53 write one byte. Compare peer mapping callbacks before preferring sas_PW8.
- nt_sbdsp.c 55 is a real comment difference. Both handlers reject negative CallCount. SoftPC retains the incorrect XP “not use” note. The peer comment is more accurate. Keep its explanation there and document the cancellation here under the SoftPC policy of retaining XP comments. No change to the guard.
- nt_sbfm.c checks NT service success on the peer, with standalone headers supplied separately. nt_sbmid.c 29 aligns and wraps the peer queue. Standalone submits messages directly and restores notes, with no corresponding circular cursor.
- nt_sbmxr.c keeps voice and MIDI under one standalone gain helper. Enumerating 8 master steps by 4 voice and 8 MIDI steps found zero mismatches between explicit zero handling and the unsigned 32-bit product divided by 65535 then narrowed to 16 bits. No correctness reason to copy the peer branch. Apply mixer updates at the local device boundary.

Passed 184 units and 17 checks. Both publications match 3d5ddd60c59e39c8fba16657e6a0a638470e37930e82d963d807e4e227195d7b.

## P8 host/src/nt_sound.c through templates/cvidc/sevid017.c.in

Files both/SoftPC/peer 9/1/0. SoftPC 162 (+170/-404), peer 142 (+145/-357).
Groups same/different/SoftPC/peer 141/1/20/0.

- nt_sound.c keeps programmable speaker control on the standalone audio endpoint instead of NT session and beep device calls. Transferring either host protocol would add a second owner.
- nt_vga.c 2 is a strong peer adoption candidate. At XP 108 the peer still advances rows by visible width. Test Mode 13h with a CRTC offset that makes stride exceed visible bytes and paint the second row. Prefer get_offset_per_line as in SoftPC (T102 S4 round 155). Groups 1 and 3–9 bound source and destination. A size check against screen dimensions alone misses a nonzero origin. Exercise partial right and bottom edges and the last plane row before unifying.
- enter.tpl, frame.tpl and leave.tpl replace per-entry heap operations as a unit. Both sides retain the active frame through nested rules. Do not restore malloc/free in isolation. sevid000 and sevid001 keep byte lanes, latches, DWORD assembly and stepping. sevid004, sevid016 and sevid017 keep correct widths, address steps and live parent exits.
- sevid000 groups 12 and 50 at XP 968 and 1858 are S_2090 and S_2102 tail exits. Peer T495 S17 P67 observed no live parent to lose. XP is functionally usable for these two. SoftPC T102 S4 tested 32 paired batches of 96000 calls per leg. XP cost 1.02–16.40 more thread cycles per call across modes and builds.
- sevid017 group 37 at XP 3194 is S_2661. Peer P68 observed S_2660 consumes no lost local. SoftPC native odd-write controls favor the goto on SPC486 by 3.54 adjusted cycles. SPC386 changed sign. Keep for measured local benefit, without claiming general guest speed or a peer functional defect.

Passed 184 units and 17 checks. Both publications match 75fe974e44aea698d75b457e9b66b65b7d17b0503601dfc02d5fc9d297a2f18e.

## P9 templates/cvidc/sevid018.c.in through templates/cvidc/sevid025.c.in

Files both/SoftPC/peer 5/0/0. SoftPC 118 (+122/-685), peer 117 (+121/-683).
Groups same/different/SoftPC/peer 117/0/1/0.

- sevid018 preserves odd DWORD fill tails and independent plane advances. sevid019 and sevid020 keep the paired S_2698 and S_2729 forward and backward odd-count corrections. Consume the initial byte only once, preserve the remaining count and match the dirty interval to actual writes. Live nested continuations still need the parent frame.
- sevid019 group 13 at XP 1540 is the fourth peer difference. The S_2698 one-byte continuation can return through XP without a subsequent local read by the wrapper (peer T495 S17 P68). SoftPC T102 S4 isolated 200 pairs of 32000 calls. XP cost an additional median 1.544–4.204 thread cycles per call across CPU and link orders. Retain as a local optimization. Benchmark on MSVC before requesting convergence.
- sevid024 and sevid025 use the address residue to select the source byte of the DWORD. Repeating the low byte fails unequal-lane values. Both sides agree at all twelve stores.
- All 37 original templates and render.cmake match. Of 37 new files, 34 match. Reinstating the four XP calls in an in-memory comparison alone makes all 37 identical. SoftPC versus original is 262 sites (+269/-1047), peer 258 (+265/-1039). No functional divergence established in these four differences.

## Reconciliation

P9 refreshed the peer at 97da7e86e. Only host/src/nt_graph.c changed
within the compared tree since admission. The peer now owns text flush
and sync routing locally, removing three provider callbacks. Keep this
within the peer console. P7 peer totals change from 70 (+443/-214)
to 71 (+429/-214). Neither the file order nor the joint arms changed.

No common rollback or standalone import was demonstrated as necessary.
First peer checks are the cached DR7 table, CR0.WP, CHAIN2 BIOS dots
and Mode 13h pitch. Treat the EGA-only GC8 substitution as a rollback
candidate pending peer dispatch evidence. Other convergence proposals
above depend on the named callers or measurement. No source edits, XP
savings, performance changes or peer deliveries are claimed.

Passed 184 units and 17 checks and 15 integrations. Both publications match a2cb9c32197cb5e44d411383a7e91b2dddcfe8647d7392e6f2d5d61906b742ca.
