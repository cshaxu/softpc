# Directory 358 through 476

Frozen SoftPC b6960bfb. File numbers match the current sorted ledger.
Both object databases yielded the recorded normalized hashes for all
119 paths. All 26 identical paths include the four ROM/RAM assets at
473-476. The 93 differing paths have +5138/-26631 and 1222 Git U3 hunks.

## How to read the tables

Each hunks.tsv row links to guards.tsv by local_error, to selected.tsv
by file and residual ordinal, and to the C and header location records
in the S23 proposal by physical line. For header projections use the
P46 and P48 removal lists to translate positions. LOCATION identifies
a control to check against those witnesses. OPEN and PARTIAL do not
establish retention. Status for an individual operand needs the actual
consumer even where another part of its block already has evidence.

Both conditional stacks were matched from the outside in. At each
excluded arm the pinned XP body runs from the line after XP_control
through XP_last. The original adjacent directive survives. The added
CPU guard in ica.h, selection changes in ios.h and ppi.c, V7 blocks
in vga_vide.c and nt_graph.c and word selection in insignia.h were
accounted for separately. The 155 distinct expressions cover 1311
terminals. Using the same quoted include order and GCC defines in a
scratch copy, markers just before the opening directive recorded each
expression and operand for 551 translation commands per architecture.
All 1311 markers were observed on both architectures. No excluded
expression was true. A one denotes definedness for defined operands
and truth for bare numeric predicates. The literal 0 needs no macro.
Each exclusion therefore follows the outer-arm rule in docs/rules/CODING.md.

Remove these arms and local line directives for a second comparison
of the remaining tokens including whitespace. It finds 503 changed
ranges in selected.tsv. ALIGN means Git chose different matches for
repeated lines. In vgaports.h the selected text matches entirely
after removing excluded arms and line controls. cfpu_def.h and
host_cpu.h also have actual field order edits, listed separately.
Review ranges by ordinal even when Git treated part of a move as
unchanged. The original Git counts include all whitespace.

## Independent witnesses

- Compiler EOF probe. Restoring XP byte 0x1a at the end of each of
  ica.h, tape_io.h and unexp_nt.c produced a stray character error
  in the corresponding ica.c, tape_io.c and unexp_nt.c file-based
  GCC syntax checks on x86 and x64. Six unmodified controls passed.
  A stdin probe silently treated the byte as EOF and was discarded.
- Scan tables. Correction to the earlier 128-entry claim. The actual
  preprocessed BYTE arrays have 133 and 84 entries on both CPU models
  and both architectures. win32/component.c 414 in kvm-window and
  console-broker/win32/console.c 189 carry an eight-bit scan or a
  console record. base/win32/input.c 75-81 preserves the low byte of
  any nonzero scan with a mapped virtual key. kvm-base/input.c sends
  this via kvm_keyboard_emit. machine/input.c 57 forwards that byte
  to KeyMsgToKeyCode. With VK_A, scan 133 ordinary or scan 84 enhanced
  reaches index equal to length and bypasses the XP greater-than
  check. The independent compat/keyboard.c 7-bit mask does not bound
  the window and console path.
- Scroll. video.c 1274 uses the BDA offset at VID_ADDR. gvi.h 287
  uses the CRTC start address instead. Guest CRTC writes can select
  start 1 with BDA offset 0, column and row zero. The test at 1283
  skips the host callback. The memory copy at 1312 or fill at 1340
  still reads screen_updated, so it must start false.
- Queue. compat/platform.c 645 calls c_cpu_q_calib_read, whose
  c_main.c 4416 body consumes the counter and clears it. Calls with
  ignored returns reset a sampling interval. For a calibrated queue
  quick_ev.c 1343,1345,1349 and 1376-1382 divide by the archived
  usec, real rate, ideal rate and restart value. The uncalibrated
  -1 sentinel bypasses the restart divisor. Queue counts bound
  the supplied record arrays before list reconstruction at 1180-83.
- PIT. Program counter zero in rate mode with divisor two. At 110000
  elapsed ticks, timer.c 1997-2056 computes 55000 wraps and 1768
  forwards them. Both 54925/55000 and 54925/55001 are zero. Zero
  delay enters the immediate callback in quick_ev.c 340. Repeating
  timer_multiple_ints at 1904 would recursively drain the backlog.
  Keep both minimum delays. Estimated ticks at 2032 must not inject
  real IRQs for an unchanged timestamp.
- DSP. ResetState feeds equality against Reset1Written. Other values
  do not start the reset transition. GetSamplingRate clamps raw
  TimeConstant to 1..234 before division. The 0xffff sentinel selects
  the separately checked DspOutputRate. See the later withdrawal
  record for exact locations when delivered.
- MIDI. The next data index feeds appends at nt_sbmid.c 491, 497,
  573 and 580. LastCommandLength is decremented at 563 and BytesLeft
  at 582. The two unsigned 32-bit archive counters can wrap when
  added at 304, so that equality alone does not establish a bound.
  The F7 terminator check indexes next_data minus one. The remaining
  state predicates need independent witnesses.

These are frozen audit records. Each later delivery records what
actually changed in its own parent coordinates.
