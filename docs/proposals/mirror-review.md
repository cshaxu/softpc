# Three-way XP mirror review

## Scope

Freeze SoftPC abf3d293, NTVDM64 30a2351d7 and XP SP1 a2f6d7c93.
Inventory the union of both mirror trees. Account separately for each
unpaired file, asset, unaligned path, template and selected XP edit.
Compare changes by original coordinates. Record exact matches, mismatches
and unilateral changes. Require production evidence before recommending
restoration or adoption. No changes to runtime or other repositories.

## P1 evidence and decision

Keep the current SoftPC mirror. Test the PIC poll ordering independently
before considering a port. No guest regression or performance improvement
is claimed by this source audit. T107 remains open.

- [File ledger](../etc/evidence/softpc/m9-t107-s36-files.tsv)
- [XP coordinate ledger](../etc/evidence/softpc/m9-t107-s36-groups.tsv)

### Accounting

SoftPC abf3d29395459ed3715eacb5c0655a1d4c25f7a5 and NTVDM64
30a2351d7e6cd4c867847ec1311d0febcaf28a02 were compared with Windows XP
SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89. Use Git blobs, excluding
unrelated peer worktree edits. Strip src/app-softpc/softpc.new/ and the
peer src/mvdm-host/softpc.new/ and src/mvdm-guest/softpc.new/ prefixes.
Join by path under Source/XPSP1/NT/base/mvdm/softpc.new/.

The union has 598 files. Of 433 shared files, 266 text and four binary
files match exactly and 163 text files differ. Nine files occur only here
and 156 only in the peer (eight binary). Both sets of 37 original and 37
adapted template inputs and tools/mvdm-templates/render.cmake match byte
for byte. Only the adapted set counts towards the official path total.

Run node tools/Audit-MirrorDiff.mjs --selected-original-repository
O:/repos.external/winxpscodes --work build/s36. Result 479 paths, 82
changed, 662 U0 and 470 U3, +2578/-2509. Exclude only the six historical
whole deletions recorded as disconnected (967 lines). Effective U0 is
656, +2578/-1542, 4120 changed lines. Against T106 S8 (630, +2480/-1514)
the increase is 26 points and 126 lines. No change in this audit.

For each text pair apply selectedBodies in tools/mirror_projection.mjs
to XP and each derivative separately. Run git diff --no-index --no-renames
-U0 with autocrlf disabled on those projected trees. SoftPC U0 counts
match the official rows per file. Use originalLines and currentLines for
physical anchors. A deletion uses its preceding local anchor. In joint
rows an insertion after XP line N sits at N.5. Keep a replacement if at
least one removed line is common and an insertion if its preceding line
is common or it starts the file. Merge overlapping intervals transitively.
Four peer whitespace deletions span mixed arms (keybd_io.c 1997,
time_day.c 986, ica.c 1813 and timer.c 2489). Same requires the same
ordered XP intervals, counts and change text after line normalization.
This lexical view includes code outside the actual SPC386/486 builds.
Do not compare group totals with earlier compiled-branch surveys or
infer execution, whole-file equality or functional equivalence.

| Scope | Same | Different overlap | SoftPC only | Peer only |
| --- | ---: | ---: | ---: | ---: |
| Shared text | 211 | 39 | 282 | 235 |
| Adapted templates | 70 | 0 | 0 | 0 |
| Total | 281 | 39 | 282 | 235 |

Of 211 matching edits, 13 only delete lines. Comparing the actual
inserted lines reveals one EOL discrepancy at ega_read.c after XP 896
(LF here, CRLF there). Avoid a file-wide newline rewrite. Of 235 peer
groups, 123 are blank-only, leaving 112 for semantic triage.

Outside joint rows, s means SoftPC and n means peer. SoftPC accounts
for 532 joint hunks, 42 on unpaired files, 5 gap anchors, 7 other-arm,
6 disconnected and 70 template hunks. Peer unpaired projections cover
191 edits. Peer gaps and other arms contribute 19 and 32 hunks.
Missing values are not zero. Six peer-only files could not be aligned
with this projection (emm_mngr.c, mouse_io.c, nt_cpu.c, nt_event.c,
nt_fulsc.c, nt_msscs.c). No equivalence verdict applies to them.
Conditional directives sit outside the edit counts. SoftPC changes
ios.h XP 23. The paired peer changes concern evidgen.h local 94, ica.h
XP 86, video.c XP 2258/2372/2929 and host_def.h XP 39. Retain diagnostic
line controls separately.

### SoftPC-only restoration checks

No unilateral group has sufficient evidence for immediate restoration.
The ledger records a hold where reachability or equivalence is unproven.
Representative checks follow.

- The XP end markers in ica.h 263, tape_io.h 118 and unexp_nt.c 96
  look cosmetic. With i686-w64-mingw32-gcc -x c -fsyntax-only, a disk
  file containing int x; and LF passed. Appending byte 0x1A with or
  without a final LF failed with a stray character. Standard input
  truncated the control byte and gave a false pass.
- Keep fdisk.c XP 785-786. The phase must precede add_q_event_i because
  fdisk_pause can run inline (m9-t102-s4-rounds.md line 6519).
- Keep CCPU nesting for the 20-level INT10 test and NpxExceptionEIP
  for compat/ccpu/archive.c lines 117 and 192. Keep video pitch and
  panning fixes with their VGA frame tests. A peer without this machine
  or snapshot owner cannot establish redundancy.
- Of nine unpaired files only ntstubs.c (4), cmos.c (5) and quick_ev.c
  (33) carry projected changes. They provide local CPU bindings, CMOS
  state and event scheduling. No peer replacement was established.

### Peer changes

Test OCW3 Poll first. SoftPC base/system/ica.c lines 688-689 retains XP
777-778. It accepts the IRQ then clears the CPU request. The peer at
699 clears only the master request before acceptance. Poll at 947 can
enter ica_accept, automatic EOI (553-556), rescan (385-386), reassert
(614), compat/platform.c 441 and c_main.c 4491/4500. The trailing clear
can erase that new request. Ordinary INTA ordering fixed in T106 S7
does not cover this path. Peer 9a4d4f8e18 and ccpu_halt_reset_test.c
265-277 provide a lead, not local runtime evidence.

Proposed experiment in irq_smoke.c and irq_probe.c on both CPUs:
with IF clear queue IRQ5 and IRQ6 in AEOI, write 0Ch to port 20h,
read 85h, enable interrupts and require IRQ6 exactly once. Include slave
poll with a pending master, empty poll, explicit EOI, cascade and normal
INTA. The peer edit is one insertion and one deletion in two U0 hunks.
Measure the local delta only if the failure reproduces.

Defer the WORD/DWORD narrowing fixes at ccpusas4.c XP 1673/1737.
The protected-mode BIOS fallback requires selectors_set. No normal
SoftPC registration was found. Check restored selector state before
changing it. ICW1 cancellation at ica.c 898/914 has no proven benefit
for the sole local EOI hook which rejects negative counts. Leave NT
thread APIs, physical mapping, console input and mouse callbacks with
their owners. Do not reinstate the option ROM and EGA rotate edits
retired in m9-t106-s29-mirror.md without new reachable cases.

### All 39 differing overlaps

| XP file and coordinates | Groups | Reason to keep distinct |
| --- | ---: | --- |
| c_main.c 51,225,467,4010 | 4 | Host bindings, atomic events, calibration and wait ownership |
| ccpusas4.c 63,609 | 2 | Physical map and XOR eligibility, no local guest gain established |
| fpu.c 1828,1839,1848,4848,4850,4861,4870 | 7 | fpgetsticky versus MSVC _statusfp |
| fdisk.c 1921 | 1 | Snapshot versus blank removal |
| ppi.c 204 | 1 | Speaker reset and saved gate state |
| nt_cga.c 424,437 | 2 | Dynamic columns versus shared console stride |
| nt_graph.c 1007,2146 | 2 | STREAM and palette ownership, direct AC10 versus cached intensity |
| nt_sbdsp.c 25,138,341,389,522,689,1303,1367,1468,1493,2149 | 11 | Virtual PCM progress versus WaveOut, locks and DSP MIDI |
| nt_sbmid.c 309,317,343,368,510,514,631,761 | 8 | Parser and saved state versus WinMM |
| nt_sbmxr.c 329 | 1 | PCM and MIDI share local gain calculation |

AC10 is a real behavioral distinction. SoftPC reads the register at
nt_graph.c 1712 because cached intensity can be stale across restoration
(m9-t106-s7-delivery.md lines 74-80 and vga_frame_smoke.c 2119).
The peer uses get_intensity at 1765. Do not infer a peer snapshot bug.
DAC conversions, both nt_vga width clips, DMA channel decoding and the
DMA copy loop (SoftPC nt_sbdsp.c 1493-1499, peer 1530-1536) already align.
Do not import the peer DSP 38h parser as an isolation fix. SoftPC tests
unsupported DSP MIDI and independent MPU playback in device_contract_smoke.c
around 882. Keep local polling behavior per T106 S62. Product capability
changes would need a separate decision.

## P2 PIC OCW3 poll

Owner approved the minimal peer change after local reproduction. This
decision supersedes the P1 hold for XP 776/778 only. L3 hardware proof
uses the existing machine IRQ boot fixture. A guest at 7E00h executes
MOV AL,0Ch, OUT, IN and JMP $ with IF clear. Both builds return 85h.
After IF is set the IVT counters must show no second delivery of the
polled line and exactly one delivery of the independent IRQ6.

| Isolated case | SPC386 before / after | SPC486 before / after |
| --- | --- | --- |
| Master IRQ5 + IRQ6, AEOI | 0 / 1 IRQ6 | 0 / 1 IRQ6 |
| Slave line 5, cascade masked, master IRQ6, explicit EOI | 0 / 1 IRQ6 | 0 / 1 IRQ6 |

The initial master failure stops the assertion run, so the slave
counterexample was run independently. Both ordinary and automatic EOI
combinations pass after correction. The permanent cases also check empty
poll, pending mask before explicit EOI and no remaining CPU request.
Existing ordinary INTA, shared cascade, spurious and reset cases remain.
This demonstrates a guest-visible delivery error, not a diagnosis of
a particular operating system failure.

Only the master owns the CPU notification. Consume it before ica_accept
can reassert it. The other mask and cancellation sites already distinguish
the master and perform no trailing clear after acceptance. No changes to
the normal CPU acknowledge path, port registration, hooks or state layout.
The two statements match the peer. No diagnostic line offset changes.
Official U0 662 to 664, U3 470 to 471, +2579/-2510 raw, 658 effective
points and +2579/-1543 after the same six exclusions.

### Review

- Performance. Matched SPC486 boot fixture with 500 iterations of ordinary
  master polls, empty polls, EOI and guest IRQ6 handling. Process times
  in ms, old 219.11, 60.69, 53.89, 56.34 and new 202.71, 54.12, 52.54,
  52.75 (ABBA twice). Cold starts dominate. No speedup claim. The broken
  AEOI case cannot serve as an equivalent performance baseline.
- Complexity. Lexical C function bodies excluding comments, strings and
  directives, base one plus if, for, while, case, ternary and logical
  operators. ica.c total 138 to 139, peak 34 unchanged, SWPIC_inb 5 to 6.
  The extra decision protects master ownership. irq_smoke.c 21 to 32,
  peak 16 unchanged.
- Components and simplicity. Git numstat since 6e662e35 shows one
  production file +1/-1 and one test +41/-0. No new production state,
  helpers, API or target.
- Dependencies and coverage. Existing Machine tests own the guest
  program and retain the PIC fixture, counters and both CPU registrations.
  No peer dependency. No public package changes.
- Symmetry. The master-only rule matches pending interrupt masking and
  the peer implementation. One matrix covers both adapters and EOI modes.
- Execution efficiency. Full delivery from app-softpc reused the five
  unchanged inner packages. First attempt 111/114 (symlink EPERM,
  frontend failure and package stage 16). Normal host rerun 113/114
  (compact console stage 3 timeout). Desktop failures were transient
  with no confirmed cause. Both CPU IRQ cases passed every run.
  Unchanged final candidate run-2428-2703 passed all 114 in one run
  (73 units, 21 integrations including desktop and native audio, 20
  checks). Cached builds 2.302 and 2.247 s, publish 1.492 s, CTest
  33.14 s, technical total 46.97 s. Both assets/binary and the Win95
  package retained their INIs and received the same executable dated
  Dec 27 2026 00:07:54 with SHA-256
  2d2ae2b4031137bb790cf237cfd617ee3cacd9e259f49f77631fbf12c5215487.
