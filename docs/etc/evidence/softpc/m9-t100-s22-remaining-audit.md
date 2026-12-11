# T100 S22: remaining three-way differences

## Baseline and limits

SoftPC baseline: `fe4d5d7101e77e62f916a86421333e9c05462049` (owner accepted P2).
XP baseline: `a2f6d7c93aa4f11efc51147566d5961c59a8ef89`, original XP SP1
softpc.new blobs. NTVDM64 HEAD: `21c171e43934c214d0b9ee87ef242dc6a9c3a114`,
including its compared worktree files. No NTVDM64 file was modified or built.
Its other dirty assets/Compat work is not an approved upstream delivery.

The refreshed dir-order inventory contains 476 files: 248 text and four binary
files identical to XP in both projects; 99 exclusion/text-only candidates;
15 common-patch token matches; seven NT-only, 30 SoftPC-only and 65 two-sided
review candidates; eight without a same-path NT counterpart. The last three
review categories total 102 files, not 102 bugs. These are analytical screening
categories, not acceptance of all branches. Existing excluded bodies are not
reviewed. Compound conditions, ABI mappings and macro behavior need source
review beyond the screen. The accompanying [frozen inventory](m9-t100-s22-remaining-inventory.tsv)
records compared content hashes, order and screening class.

This report distinguishes source proof, existing SoftPC regression evidence,
and verification still required. It does not report new runtime tests, new
Win98 acceptance, or completed NTVDM64 qualification. No production change is
made in this audit. P1's executed tests remain prior evidence, not fresh runs.

## Necessary runtime boundaries: preserve, do not synchronize blindly

| ID | Files / owner | Actual difference and reason | Minimal disposition |
| --- | --- | --- | --- |
| B1 | c_main.c, c_debug.c, ccpusas4.c, c_page.c, c_tlb.c, zfrsrvd.c; device sources and quick_ev.h | SoftPC captures/restores whole-machine CPU, SAS, debug, PIC/PIT/DMA, storage, serial, video and audio state. NTVDM64's host execution/context facilities are not this snapshot contract. | Retain capture/restore at the state owner; do not copy the snapshot schema to NTVDM64 or delete fields to force matching text. |
| B2 | c_main.c, ntthread.c/h | SoftPC lifecycle checkpoints return to its executor for pause/stop/restore and DEBUG trace. NTVDM64 has completed-host-instruction unwinds, host interrupt hooks and debug-context handoff. | Keep each existing entry/exit contract. Neither completion flags nor outer unwinds can be copied in isolation. The common TLS cleanup defects are separately listed below. |
| B3 | c_main.c, keyba.c, ica.c | NTVDM64 atomically raises/takes CPU event bits. SoftPC's platform pending atomics deliver events on the executor; its mirror CPU bitmap is executor-owned. Keyboard-origin history and host interrupt interception are also NT-side contracts. | Do not add a second atomic bitmap/queue/history to SoftPC. Preserve its existing platform-to-executor handoff. |
| B4 | ccpusas4.c, c_bsic.c | NTVDM64 adds physical remaps, checked guest-memory leases, guest-location copies and descriptor access for its host services. SoftPC has its own contiguous machine/SAS ownership. | Keep these host-facing providers separate; do not import their API/framework to minimize textual differences. |
| B5 | insignia.h, egacpu.h, ev_glue.c, sevid/sinit, vglfunc.c | SoftPC has native-pointer-sized generated carriers and typed GDP slots; NTVDM64 retains original offset/vector binding. Width, slot byte lanes and compiler declaration rules differ. | Preserve correct native-pointer/guest-width boundaries. Normalize them only for analysis, never as a source rewrite. A constant such as 1407 versus 1404 is not independently a transferable bug fix. |
| B6 | nt_graph.c, nt_cga.c, nt_ega.c, nt_vga.c, nt_keycd.c | SoftPC publishes owned dynamic frames; NTVDM64 retains console/native publication and keyboard provenance paths. | Preserve allocation, stride, ownership and publication checks. Share hardware-address fixes only after removing the host-buffer assumptions from their test oracle. |
| B7 | nt_sb*, nt_sound.c, ppi.c | SoftPC uses Lib PCM/MIDI, executor service, pause/snapshot reconstruction and failure returns; NTVDM64 includes native driver/thread/service paths and different quick-event failure handles. | Do not copy thread code, return types or event-handle sentinels between projects. Protocol parsing and DMA arithmetic need separate review from host lifetime. |
| B8 | ica.c ICW1 / EOI cancellation | NTVDM64 cancels prior IRR/ISR device waits through count=-1 hooks. SoftPC's actual AutoInitEoiHook ignores negative counts; it has no corresponding NT timer waiter. | Do not transplant cancellation/locking merely because files match. Require a real SoftPC device waiter before changing this contract. |
| B9 | quick-event calibration | Both count executed work and use host time, but SoftPC restored its non-NT XP queue calibration; NTVDM64 exposes its own calibration provider through C-VID bindings. | Agree on units and reset/pause semantics; do not unify the surrounding queue or host service. No same-path quick_ev.c counterpart exists in the overlap inventory. |

## Shared defect repairs: current asymmetry and proposed receiver

All paths below are relative to softpc.new. A proposed NTVDM64 receiver must
confirm its selected build and use its own tests; SoftPC results do not prove
NTVDM64 runs the affected path.

| ID | Point and concrete failure | Current state / evidence | Smallest unification |
| --- | --- | --- | --- |
| F1 | bios/reset.c, BLOCK_MOVE and JMP_DWORD_NOICA: saved return IP is adjusted by HOST_BOP_IP_FUDGE=-2 | SoftPC excludes only CPU_30_STYLE; CPU_40 uses CCPU BOP dispatch, which already updates IP before calling BIOS and cancels cached host IP afterward. NTVDM64 excludes both CPU styles. A stored 1234h would become 1232h on SoftPC's selected branch. This is source proof, not a newly executed reset regression. | SoftPC: change the two conditions to exclude CPU_40_STYLE too (+2/-2 body lines). Verify both shutdown routes with real reset/BOP and exact CS:IP/SP assertions before merging. Do not change the global fudge for unrelated CPU families. |
| F2 | video/video.c, sensible_text_scroll_down: source below get_screen_base skips assignment to screen_updated, then uses it | NTVDM64 initializes FALSE; SoftPC still has an uninitialized local. The guarded assignment and two later reads are directly visible. No new guest reproduction performed. | SoftPC: initialize the existing local to FALSE (+1/-1). Use the real BIOS scroll entry with logical/physical base mismatch and confirm memory fallback; retain normal accelerated case. |
| F3 | ccpu386/ccpusas4.c, phyR: memory-end validation | SoftPC uses addr >= length or size > length-addr. NTVDM64 retains addr+size+1 >= length, rejecting valid trailing reads and permitting arithmetic wrap in the check. | NT: reuse the one subtraction-based predicate. Verify last valid byte/word/dword and out-of-range inputs; do not import guest-memory leases. |
| F4 | ccpu386/fpu.c, CVTFPHI64 | SoftPC copies representation into FPHOST with memcpy; NT aliases FPH through an incompatible structure pointer. The numerical conversion is otherwise the same. | NT: adopt only the representation copy if its optimizer/aliasing contract requires it. This is portability, not proof of a visible NT x87 crash. |
| F5 | cvidc/sevid000.c, mode 0/1 CHAIN2 DWORD reads | SoftPC reads the second word at +2 and explicitly combines high/low words; current NT counterpart still has +4 and does not combine the second result correctly. SoftPC chain2_rule_smoke directly asserts DWORD values. | NT: apply the same two function-body fixes, excluding GDP adapter changes. Four bytes 11 22 33 44 must yield 44332211h. Historical sibling claims do not override the current file contents. |
| F6 | cvidc/sevid000.c, mode 0/1 unchained DWORD reads | SoftPC uses the next word's guest offset +2; NT still uses +8. Existing SoftPC test includes independent byte expectations at multiple addresses. | NT: change only the two second-read offsets after verifying its word-reader address units. |
| F7 | video/egwrtm12.c, ega_mode2_chn_b_write | SoftPC tests plane 2 enable with bit 4; NT tests bit 8 before writing plane 2. | NT: one literal replacement, verify plane-2-only and plane-3-only masks using actual controller/write path. |
| F8 | disks/diskbios.c, read_dasd | SoftPC returns a 32-bit sector count in CX:DX using /65536 and %65536. NT uses /256, %256 and UCHAR casts. For 12345678h sectors these yield 0056:0078 rather than 1234:5678. | NT: adopt the two assignments. SoftPC device_contract_smoke already exercises capacity and missing-drive dispatch. |
| F9 | system/rom.c, do_search_for_roms | NT casts the option-ROM segment to UCHAR; C000h becomes 00h. SoftPC removed the truncation. | NT: remove this cast only. Existing SoftPC fixture executes a ROM which records CS, rather than only checking a helper's arithmetic. |
| F10 | system/at_dma.c address/count reads | NT compares I/O port numbers directly to SbDmaChannel. SoftPC converts address/count register ports to channel index. | NT: adopt the two index expressions, check channel 0-3 and the byte flip-flop. Do not import snapshot accessors. |
| F11 | system/at_dma.c decrement boundary and copy units | SoftPC includes offset zero in the first descending span and copies one controller transfer unit at a time. NT excludes the last unit and its old from-memory loop advances source while decrementing destination; 16-bit byte order is also not represented by the old byte loop. | NT: adopt offset+1 split and size-aware descending copies as one coherent change. Existing SoftPC device tests cover both controllers, both directions, wrap, ROM behavior and transfer widths. |
| F12 | disks/gfi_mpty.c, SENSE DRIVE STATUS | SoftPC returns selected unit/head and SUCCESS for an absent drive; NT counterpart does not. This reports controller status, not successful media I/O. | NT: three assignments only if this empty-drive provider is selected; test all drive/head combinations and no-media flags. SoftPC's prior Win98 diagnosis is not a new NT reproduction. |
| F13 | ccpu386/ntthread.c exit and error returns | SoftPC clears TLS before freeing its simulation stack, and returns a typed null from failing pointer-valued queries. NT still frees without clearing and has bare returns in those queries. | NT: use the same clear-before-free ownership order and null returns; test repeated close/re-entry and no initialized context. Keep NT's completed-instruction mechanism. |
| F14 | video/vga_prts.c cursor | SoftPC uses inclusive end (+1), honors disable/start-out-of-range, and hides VGA end<start. NT keeps exclusive height and old end==0/full-tail and wrap interpretation. | Align VGA hardware semantics and test start==end, end==0, disable, end<start. Do not flatten distinct EGA behavior or import shared-library cursor state. SoftPC verify_cursor_metadata is the existing consumer check. |
| F15 | video/vga_prts.c underline and pan changes | SoftPC requests refresh when underline scanline, pel-panning or pan-reset mode changes; NT lacks those invalidations. A register-only change need not modify VRAM. | NT: carry over only changed-state invalidation plus its necessary renderer data flow. Existing SoftPC panning refresh/pixel tests provide the portable cases. |
| F16 | gfx_updt.c / nt_ega.c / nt_vga.c / nt_munge.c | SoftPC fixes odd pitch/start alignment, V7 dirty coverage, wrap/split rendering, pan neighbours, and source-span clipping. NT retains quarter-stride/sentinel assumptions and several fixed-size rendering limits. | This is a coherent pixel/dirty contract, not a two-line patch. Preserve SoftPC; port one tested feature at a time on NT with raw VRAM-to-pixel oracles. Do not replace NT publication or copy the whole file. |
| F17 | CHAIN2/CHAIN4 C-VID byte lanes, fills and dirty marking | sevid000/001/004/016-020/024/025 and ev_glue differ in logical offsets, latch lanes, mask width and dirty spans; SoftPC CHAIN4 compare masks use all 32 bits, NT uses 0xff. Some literal offsets encode different GDP representations. | Unify the guest-visible byte/plane result with chain2_rule_smoke and vga_frame_smoke-style tests first. Transfer expressions through each GDP mapping; never copy numeric offsets independently. Full per-rule NT dynamic equivalence is still unverified. |
| F18 | device reinitialization and canceled IRQ | SoftPC mouse_init resets device fields; timer_post drives gate 2 low; ppi_init resets gate history; SWPIC_clear_int withdraws a stale CPU assertion when appropriate. NT differs in all four locations. | Separate repeated standalone reset requirements from common controller correctness. Port only a failed hardware-contract case, not SoftPC's snapshot/lifecycle machinery. No new NT runtime failure is claimed. |

## Same fix or non-issue: avoid artificial extra repair

| ID | Point | Finding / minimal direction |
| --- | --- | --- |
| E1 | c_oprnd.h, c_debug.c/h, c_tsksw.c, mov.c, ega_vide.c | P1 aligned x87 widths/page spans, signed bit addressing, sticky DR6/pending separation, CR0.WP flush and virtual CRTC reads. Remaining snapshot/context edges and explanatory text do not mean these bugs remain unfixed. |
| E2 | c_main.c conditional transfer macro | Both separate sequential EIP from taken branch targets. SoftPC passes handler and operand; NT uses ops[0] internally and expands LOOP address-size selection at the caller. This is the same fix written differently. Prefer the smaller explicit SoftPC call shape if agreeing on common spelling; no new counter or execution path. |
| E3 | c_debug.c pending assignment; v7_ports.c boolean ordering | Assignment order for independent pending/DR6 fields and pure getter order differ. No demonstrated semantic defect. Restore common XP-near placement rather than inventing additional logic. |
| E4 | c_xcptn.c trace_file guard | NT adds a guard; SoftPC machine initialization explicitly sets trace_file=stderr before c_cpu_init. The nullable definition alone does not prove a normal SoftPC crash. No import recommended for the supported machine path. |
| E5 | c_main.c/zfrsrvd.c IRQ sentinel | SoftPC checks narrowed IU16 against (IU16)-1; NT checks IS32 against -1 before narrowing. Both distinguish valid 0..255 from refusal. P1 tested rejection, zero and 255. Keep existing SoftPC form; host_hwint_hook remains an NT boundary. |
| E6 | nt_sbmxr.c zero gain | The two expressions look different, but current unsigned 32-bit arithmetic followed by IU16 conversion gives the same zero output when either channel gain is zero. Existing exhaustive SoftPC mixer coverage passes. Do not call this a missing correctness patch. |
| E7 | com.c intptr_t, timeval.h time_t, vglfunc.c prototypes | SoftPC's native pointer/time width and compiler-correct declarations must remain. A 32-bit-only consumer need not acquire these changes merely for visual identity. Any shared portability change must include its declaration/caller ABI. |

## Recommended next delivery

Update: owner approved F1/F2 as S22 P4. The three-line repair and same-fixture
x86/x64 negative/positive controls are recorded in the
[P4 delivery](m9-t100-s22-p4-reset-scroll.md). F1 excludes CPU_40 only from
the legacy IP compensation, not from the product's enabled CPU implementation.
The original source-only findings below remain the audit-time record.

First verify F1/F2 using existing reset/video fixtures. If their negative
controls fail and the minimal changes pass, SoftPC production changes are
only two reset conditions and one initializer: approximately +3/-3, before
necessary diagnostic line control. Tests should extend current fixtures,
not add a second BIOS implementation. No snapshot or public-eight ABI change
is required. These are candidates, not silently approved source edits.

Send F3/F5-F15 and F13's ownership fixes to NTVDM64 as independent review
items, preserving this report's build/reproduction limitations. F4 is compiler
portability; F16/F17 require feature-level pixel/plane comparison before a
larger import. B1-B9 remain intentionally different. F18 must be split by
actual reset/IRQ ownership. Do not turn this source audit into blanket
permission to import SoftPC's full video/audio/lifecycle implementation.

The 102-file review universe is accounted for by the frozen screening ledger,
but this report does not mark every residual generated-rule expression or
every compound conditional dynamically qualified. Remaining proof obligations
are named above, rather than being classified as necessary merely by default.
