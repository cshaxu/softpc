# S23 directory pass, rows 300 to 357

Frozen SoftPC b6960bfb versus winxpscodes a2f6d7c93aa4f11efc51147566d5961c59a8ef89
under Source/XPSP1/NT/base/mvdm/softpc.new. Both SHA-256 columns match
xp-sp1-current-manifest.tsv after the documented text LF normalization.
Rows use case-insensitive path order, one-based after the two opening lines.
Native Git no-index U3 comparisons retain whitespace. 58 files, eight equal,
50 different, +13,870/-20,441 in 3,146 hunks. All positions refer to this
freeze. Later withdrawals are separate. There is no execution or release
claim here.

## Reading the records

* index.md and summary.tsv enumerate every file. Group memberships overlap.
  The 1-based hunk ordinal resets at each file. RESTORE applies only to the
  named statement within that hunk. hunks.tsv lists physical witnesses.
  A pair i=j means the new line i reproduces XP line j after reversing only
  the typed GDP access and whitespace. That check never adjusts raw metrics.
* rules.tsv joins each S entry to its hunk ordinals, call or registration,
  allocation and zero-fill evidence. routes.tsv includes incoming generated
  calls. CALL means an identified source call, not a runtime trace.
  REGISTERED means a table entry without a proved product caller. NESTED
  means an incoming rule call without a proved product root. OPEN includes
  S_0441 to S_0443 which have wrappers but do not appear in the C_Video
  initializer ending at vglfunc.c 171. A NO-CALL hunk contains at least one
  entry without an identified product root, even if it also contains
  independent, proved changes. The source search identified 111 call paths,
  374 registrations, 192 nested-only entries and three unresolved entries.
  The 2,742 NO-CALL hunks remain open for reachability. An installed table,
  a test or an identical arithmetic transform alone cannot settle that.
* gdp.tsv records each new slot line, original line where matched, width,
  register and its local offset assignment. frames.tsv, zeros.tsv and
  bytes.tsv give the local index, byte positions, definition and use sites.
  uses.tsv follows each first exposed IUH read to its immediate consumer.
  joins.tsv gives same-activation jump, destination, wrapper and restore.
* conditions.tsv enumerates 238 excluded terminals, including all operands
  of seven compound expressions. A one denotes a defined macro, even for
  FALSE. The product defines come from CMakeLists.txt 269–281 and host_def.h
  19/25/26. The x86 and x64 device profiles both use CPU_40_STYLE, CCPU,
  C_VID, V7VGA and PROD. BIT_ORDER2, EGG and VGG come from host_def.h.
  SUBSET retains the outer XP frame and single excluded terminal under
  docs/rules/CODING.md 18–74. No new negative-profile compilation was run.
* MAP refers to a retained source line independently matched byte-for-byte
  against XP using the P44 C witness ledger and the header location pass.
  locations.tsv lists 148 matched witnesses and one open position after
  removing the P46/P48 projections from this count. Header witness numbers
  are translated back to the frozen tree. P46/P48 remove superseded header
  resets and the DMA comment. P49/P50 cover marker and fill comments.
  Nothing in those projections is counted again below.

## Generated source evidence

CPU writes reach ccpusas4.c 840/898 via phy_w8/phy_w16. phy_w32 at 914
splits into two words. ega_writ.c 94–107 and 218 installs Glue_writes,
copied by ccpusas4.c 1258–1263. ev_glue.c 104–131 loads guest address,
value and Gdp into jccc_parm1/2 and jccc_gdp before calling the selected
byte or word handler. j_c_lang.h 16–23 aliases r2/r3. ega_writ.c 462–541
sets the mode including CHAIN2 copy mode 4 for mode zero and state zero,
then calls SetWritePointers. vga_prts.c 1973/2018/2171/2327 supplies write
state. ev_glue.c 558–659 maps dither, chain, rotate, mode and state to
evidfunc.c. In mode zero lookup skips table indices 4 and 5. Modes one,
two and three start at indices 12, 13 and 17 per evid_c.h 54–56.
In particular ccpusas4.c 997/1024/1037/1050/1098/1119/1140 loops through
stores. Merely installing fill/move slots at 1260–1263 fails to prove calls.
closure.tsv follows incoming edges across all generated units for the 569
entries without a product call. MOVE alone accounts for 368 and FILL alone
for 90. LOOKUP alone accounts for 44, DWORD alone for 28 and ACCESSOR alone
for 27. Four have DWORD plus FILL, two FILL plus LOOKUP, two FILL plus MOVE
and one all of FILL, LOOKUP and MOVE. The three selectors have no registration.
The table identifies the ancestor slots for each. A search of all product C/H
under src/app-softpc found no additional S or j_S use for the 680 entries
outside wrappers, declarations, generated calls and registration. For DWORD
the wrapper at ev_glue.c 146 is defined without a source caller. The only
fill/move registrations outside that unit are ega_writ.c 104–107, two fills
and two forward moves. For LOOKUP, ev_glue.c 562–566 and 594–625 select
actual mode-zero indices 0–3 and 6–11, and other modes start at 12 or above.
For ACCESSOR there is a vector slot but no located expansion at a use site.
Those facts characterize the static evidence gap. They cannot establish
a runtime call or authorize incompatible live table entries.

The separate vector is copied by machine.c 154 and compat/ccpu/facade.c 16.
evidgen.h 93–170 dispatches its accessors. egacpu.h 239–247 redirects
latches to C_Video and pointer selection to ev_glue.

ABI and SLOT concern the actual owner. ev_glue.c 792/796 creates Gdp and
publishes j_Gdp. compat/cvidc/gdp_state.c 14–22 puts magic and records
there. Offsets 8/12/16 represent the subroutine ring cursor, lower bound
and upper bound initialized at ev_glue.c 767–770. Offset zero records state.
A raw store there overwrites magic. The independent slots and VGA mapping
at gdp_state.c 24–80, 108–138 preserve x64 pointers inside the shared
1280 aggregate, including planes 1284/1288, scratch 1292, masks 1296–1328,
dirty fields 1340–1348, mark callbacks 1356–1364 and mode bytes 1428–1432.
Across 12,174 changed slot lines, 12,134 reverse exactly to an XP line in
the same hunk. The other 40 comprise 28 selected markers and 12 plane
writes. This establishes address shape. The 399 dead state writes in
dead.tsv have no need for address adaptation.

FRAME binds an activation-local array and removes the paired XP free.
630 of 680 entries touch bytes beyond XP's byte count at x64 width.
The other 50 have no such size proof. Their frame ownership is coupled to
the selected invocation model and the per-unit crules storage. JOIN avoids
a fresh crules frame whose CopyLocalIUH starts at zero instead of the
saved outer value. The targeted destination and restore are recorded for
all 32 jumps. The initializer and matching free must change together.
Keep reachability and actual nested use separate from the size proof.

ZERO examines the union of preceding explicit writes in each S body.
All 150 first uncovered reads load a native IUH. Bytes 4–7 were missing
at 148 sites. One site lacks 1–7 and one lacks 2–7. No unmatched LocalIUH
access remains. Numbers such as 0123 list four little-endian byte positions.
The analysis records source order, not proof of all branch paths, loop
iterations or aliases. The first uses break down as follows.

| First use | CALL | REGISTERED | NESTED |
| --- | ---: | ---: | ---: |
| Native pointer offset | 39 | 4 | 38 |
| Native return to a scalar getter | 9 | 12 | 0 |
| Generated copy taking r3 at full width | 0 | 44 | 0 |
| Restored r3 followed by a continuation | 0 | 4 | 0 |

The 39 pointer sites have a concrete address use in addition to a source
caller. For the 21 getters a narrow public result does not remove the raw
native-width local read. The 44 nested copies each pass the exposed r3 to
a full-width slot save in the next rule. The last four are S_2697, S_2700,
S_2702, S_2703. Revisit their zero-fill only together with the post-call
r3 question. Substituting an uninitialized LocalStorage pointer directly
changes no XP diff line count and leaves the native read.

PLANE handles S_2877–2880 and S_2893–2896, the mode-two CHAIN4 byte and
word table entries 13–16. Each enabled lane uses its own byte of the
expanded pixel. In sevid024.c 2306–2312, GDP 1320 gates the write and
r22 supplies the address into GDP 1288. XP always takes the low byte.
In sevid025.c 1788/1807 the second byte uses (address + 1) & 3 and
the next expanded value. Distinct per-plane bits require distinct bytes.
STRIDE tracks CHAIN2 parity. Adjacent addresses map to offsets 0,1,8,9,
so address pairs advance by 8, within-pair and across-pair steps are 1
and 7 and the toggle uses 6. DWORD records the odd head, rotation and tail.
For a low-to-high A B C D pattern, the head consumes A, the first pair
needs B C and the next D A. The final D is one byte only when the remaining
count is zero AND the initial address was odd. The earlier COUNT checks
skip a zero-size odd head before decrementing, and skip marker dispatch
when byte length is zero. The separate data check observes original count
before multiplication. BACK adjusts a descending nonempty range by byte
length minus element width. These effects are local evidence only when
the route remains NO-CALL.

## Statement-level withdrawals

* dead.tsv lists 387 constant GDP0 writes immediately after unconditional
  return and 12 after switch(id) before its first case. Only comments
  intervene and no label can receive control. Each following S case
  identifies a unique XP original. Exact replacement alone removes 399
  added and 399 deleted lines. The resulting U3 hunk count for these 22
  units grows from 2,965 to 3,352 because 387 joined hunks split. The
  12 switch-only replacements remove 24 lines with no increase in hunks.
* pre.tsv lists 22 redundant low-32-bit r2 reloads, each immediately
  after saving the same 32 bits to slot zero. Intervening stores write
  distinct slots 1–3 only. Nine adjacent count comparisons match byte for
  byte. Only the r2 subtraction intervenes. Keep the original one- or
  two-byte adjustment inside the first if and remove the second comparison.
  S_2702 loads r3 with four at 1878, so remove 1879/1880/1884 and keep the
  call. In isolation the 34 added lines vanish with unchanged U3.
* post.tsv identifies 13 additional r2 reloads removable after the selected
  marker. ega_prts.c 1368 initializes markset zero. gfx_updt.c
  3639/3656/3683/3689/3702 selects 0–3. egacpu.h 247 and ev_glue.c
  673–704 select exactly the four evidfunc.c 833–864 tables. S_0423 in
  sinit013.c 697–698 writes GDP 1364. S_0443 contains four more writes
  but has no product caller or vector slot. SET_VGLOBS_MARK_STRING at
  gfx_updt.c 168 has no expansion site and update_alg is separate.
  In sevid001.c S_2126 leaves r2 alone, S_2130 and S_2134 read it at
  2164/2424, S_2138 copies it at 2605/2608 and invokes S_2134 at 2612.
  No alternate product callback registration was found. A zero count
  skips the call with r2 unchanged. The 13 removals alone save +13/-0
  lines and no hunks. The extended analysis below supersedes the OPEN entries
  for S_2729 and for the 22 restored r3 registers.
  No dedicated test was found for the redundant comparisons or reloads.
  Preserve the existing chain2_rule_smoke data and dirty coverage.
* REVIEW covers sevid019.c 2023/2026, XP 2162/2165. r22 is eight at
  2021. Both original and current bound and nonzero checks evaluate to
  false and true. No branch enters between. Restoring just these checks
  saves +2/-2 with no U3 change but mixes 16-bit checks with the required
  DWORD rotation. Keep the 32-bit data computation either way.

## Native-width supplement

insignia.h 72/77/123 defines IHPE and IUH as UINT_PTR and SAVED as static.
j_c_lang.h 38–40 locates each low field at byte zero. S rules own new
automatic LocalStorage. L wrappers enter crules without a new S binding
and continue through the saved pointer. The external marker targets live
in sevid001.c and own a different static LocalIUH. Their arguments are
register values. No caller-local address passes through those arguments.
A slot result copied into an ordinary register retains its width until
a new write, as verified at the named use sites.

* native102.tsv records 64 CHAIN4 writes to GDP 1288, one CHAIN2 write
  to a plane pointer derived from GDP 1288, 16 scratch reads from GDP 1292
  and 21 native returns. The pointer expressions use the full r22 on the
  very next line. Every getter returns the full r20 four lines after the
  read, with only the leave comment, dormant LocalFPH free and pointer
  restoration between. The marker, guest count, mode and plane-selection
  guards remain in force. The public VideoVector accessor may narrow a
  result but the actual expression already read all eight bytes.
* nested44.tsv records each r3 transfer to an eventual native byte load.
  The root writes four bytes of slot 1 and calls GDP 1364. The marker
  neither receives the slot address nor shares the caller's LocalIUH.
  Nonzero srcInRAM enters a full-width slot 1 read, followed by a nested
  generated call with no intervening r3 definition. Twenty-two paths go
  directly to a four-plane copy, and twenty-two select plane zero in an
  intermediate rule before a one-plane copy. nested-guards.tsv verifies
  count and flag transfer through r4/r5, slots 2/3, r5/r6 and slots 3/4.
  The nested copy saves all of r3 to its own slot 1, copies all eight
  bytes to the named pointer slot and for a positive count uses an IHPE
  address to load an IU8. These are conditional reads on the actual
  generated path. The CCPU root for these move slots remains unproved.
  The XP input narrowing from native IHPE to IU32 is independent. Zeroing
  produces a zero-extended value and cannot reconstruct a high address.
* post4.tsv and post4-reads.tsv record the remaining four. Each S entry
  was analyzed from its own bind with an initially empty defined-byte set.
  An explicit store adds the exact written bytes. At a join the set is
  intersected across incoming edges and loops iterate to stability.
  Conditional goto takes both paths. A continuation wrapper returning
  immediately is modeled as an edge to its label using the same active
  slot pointer. An extra conservative branch through a runtime-error
  check does not authorize any slot read. No unmatched LocalIUH use or
  address escape occurs within these entries. Every surviving local read
  of S_2697, S_2700 and S_2703 is covered on every path only after removing
  their post-marker r3 reloads. Replace the binds at 1300/1677/1968 with
  the existing direct LocalStorage binding in that same patch. S_2702
  still needs its zeroing at 1863 because slot 3 is written at 32 bits
  and read at 64 bits at 1903/1911/1925/1939/1950 as a plane offset.

post22.tsv lists 22 post-marker r3 reloads. The four above plus S_2698
and S_2729 have no read after the reload. The other 16 independently
overwrite the low byte or word before every corresponding byte or word
write. Their callee reads just that width. The byte/word marker family
in sevid001.c 1951–2620 does not read r3. Every indirect GDP 1332 transfer
reloads r3 at full width from its original slot immediately before use.
No external register observer is required by the write protocol.

marker-callers.tsv gives the incoming generated edges. Across the closure
of 58 rules and 34 table entries all S and j_S references in production
C/H were accounted for. After each call the parent returns without reading
r2 or r3. One additional hop in sevid020.c reaches the same return via
1343 to 1368. The public write handlers return void. ev_glue.c writes
jccc_parm2 before dispatch at 107/128/149/170/192/214/236/261/286/311/336/
361/385/407/429/452/475/713/723. The sinit units do not use r3. The
snapshot and host code do not read the generated r3. S_2729 also has no
read of r2 after its restoration, so 1124 may be removed. Eight other adjusted
post-r2 cases have a separate product-only result below. The abstract
callback boundary alone cannot prove those restores redundant.
The 22 r3 withdrawals change the final scratch register without changing
the payload, callback arguments, return interface or later read inputs.

marker-deltas.tsv compares scratch projections with XP. The combined
version removes 22 pre-r2, nine repeated count checks, three constant
guard lines, 14 post-r2 and 22 post-r3 lines. It binds three already
fully defined frames without memset. The net savings are 70 XP-added
lines, no deleted lines and no U3 changes, distributed as 3/9/12/39/7
for sevid016–020. This excludes the P49/P50 comments, dead GDP candidates
and optional constant rotation checks. No source or test edit is part
of the projection.

## Product-only post-r2 result

The remaining eight backward transfers have a conditional boundary.
post8.tsv follows every nested write to the r2 low field that dominates
it and the matching first register read in the callee. In each source-RAM
branch the previous low field is overwritten before use. Each marker
adjustment and reload also touches just that field. On the other branch
there is an indirect call via GDP 1332 and a copy of r2 into GDP 1292
afterward. That branch cannot be treated as equivalent for an arbitrary
injected callback.

The selected product has no such callback installation. fwdaddr.tsv
resolves all 34 generated translation units for both 1332 and 1336.
There are 188 indirect calls, two getters and two writes. Both writes
occur in sinit013.c 402/439, the accessor vector slots at vglfunc.c
146/147. No source call to either setter or assignment through the
aggregate appears in product code. gdp_state.c 40/41 maps the fields
into the 1280 record allocated zero at 120/132. ev_glue.c 508/519/529/539
instead installs forward reads on c_ev_read_ptr. ccpusas4.c 212–217
defines page/move/fill pointer readers without a use and 1260–1263
installs the arrays. This confirms the source boundary described in
m9-t100-progress.md 4985–5010 for the freeze. No dispatch on this branch
returns with a product observer of the adjusted r2.

marker-final.tsv combines the 70-line unconditional result and the eight
additional product-only withdrawals. marker78-deltas.tsv gives the
alternative 78-line projection for sevid016–020, distributed 3/9/12/46/8.
Git deleted counts and U3 stay fixed. The two projections overlap.
No existing test checks the specific register restores. Keep the data and
dirty-region assertions at chain2_rule_smoke.c 135–234. The existing S4 P98
approval in m9-t100-owner-decisions.md 7957 applies to the unused S_0441,
S_0442 and S_0443 ABI. The selected egacpu.h 244/246/248 routes to ev_glue
instead. A search of src, test and tools found no reference to those
wrappers or L30 continuations outside sinit013.c. The three NO-CALL
statuses are intentional. Approval does not supply a product caller.

supplement.tsv gives the consolidated 150 native reads with byte offsets,
action and caller. It references native102, nested44 and post4 for the
respective per-use proofs. runtime.tsv lists changed conditions and loops
other than the mechanically matched frame and slot accesses recorded in
frames.tsv and gdp.tsv.

## Disk and header evidence

IFN1 in insignia.h 171–172 emits the old parameter-name list followed by
parameter declarations. vglfunc.c 51–89 uses the macro in extern
declarations, requiring the declaration form at 9–10 for the setters
installed at 133–171. VGA covers egacpu.h 111. ev_glue.c 766 assigns
the address of GLOBAL_VGAGlobals, defined as VGAGLOBALSETTINGS by
compat/cvidc/gdp_slots.h 632. XP's distinct VGA_GLOBALS pointer does
not match that type. DMA connects nt_sbdsp.c 697 with at_dma.c 824.
XP places this pointer-returning declaration under NTVDM only, which is
excluded in the selected build. PAN connects gfx_updt.c 1802 and
nt_ega.c 621/1065/1301 to vga_prts.c 2528.

INT13 covers diskbios.c 412/501 to read_dasd 854. The cylinder, head
and sector product at 876 is a 32-bit count returned as CX then DX.
XP 1663–1664 splits at 256 and truncates both halves to bytes.
At 65,536 sectors this would return zero in both registers. ST3 records
floppy.c 3158 and fla.c 827 to gfi.c 175, with the empty device installed
at gfi.c 348 and gfi_mpty.c 122. The XP case exits with FAILURE, leading
to timeout handling at fla.c 828–839. The selected case returns unit and
head and completes with SUCCESS for an empty drive. gfi_mpty.c 201 maps
three locally supplied response lines ahead of the original break. The
break at 205 corresponds to XP 206 but maps to 209. Dropping the reset
alone would map the break to 208. Leave this line OPEN for separate
source-position handling.

HDD and FDC are fed by compat/devices/archive.c 151/166 on capture,
214/223 on restore, and wire fields 429–467. Callback identities flow
through archive.c 64–65 and 89–91. fdisk.c 769/1346 enqueue fdisk_pause
and disk_int_call_back, while fla.c 850 queues fla_int_call_back. A
nonmatching callback must decline so the remaining owners can decode it.
The runtime operand table gives each separate value source and sink.
No test-only branch justified a new mirror guard.
