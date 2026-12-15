# T105 S1 production entry audit

Frozen input 5482705d matches the SoftPC column of the T103 S3 identity
list on all 479 paths. NTVDM64 f031dc7d47 is comparison material only.
All 37 original templates and the renderer agree byte for byte.
Git diff --no-index --no-renames -U0 on original and new gives 262 sites
(+269/-1047). Physical effective remainder 556 sites / 3636 lines.

## Dispatch proof

Both x86 profiles use base/ccpu386/ccpusas4.c. phyR dispatches b_read
or w_read at 518 and 576–603. DWORD reads issue two separate WORDs.
The write tables at 794 and 852 select byte and word. The glue table
in ega_writ.c and ega_read.c also lists bulk slots. Listing them does
not call them. Searching src/app-softpc C files for S_ rule names,
read_pointers, the write table and ev_glue found no separate direct
bulk consumer. The bulk operations in ev_glue.c are providers. The two
ccpusas4 objects both reference read_pointers. phy_w32 splits into
phy_w16 calls. Lines 948–1094 loop over scalar stores. The four
move and fill tables at 1214–1217 receive handlers but have no call
site. Preserve declarations and table layouts.

Count innermost initializers of base/cvidc/evidfunc.c. The 53 write
groups of 12, eight read groups of five and four mark groups of four
contain 692 slots. Conservatively include the first two entries of
each group. Deduplication gives 129 roots. Split all sevid bodies at
case S_..._id labels and follow calls through local labels to the
next rule. Across 982 bodies the fixed point adds 2625, 2631, 2643,
2649, 2661, 2667, 2679 and 2685 only. This is an upper bound on
production use, not a claim that a guest exercised every scalar mode.

## Candidate accounting

The [point table](m9-t105-cvid.tsv) uses original U0 coordinates at admission. Peer P186
and P187 references identify matching decisions, not source inputs.
X12337 maps to insertion after 2190. X12469 is a potential binding
change introduced in the peer's intermediate revision only.
No SoftPC point exists to retire for that binding.
X12044 and X12066 are in scalar rules 2088 and 2100. Their only
generated parents are 2089 and 2101. The latter are DWORD entries
outside the closure. Verify the standalone WORD exits without the
parent. No cross-call binding change in 000.

The 184 sites outside scalar rules include three further local tail
jumps at XP 968 and 1858 in 000 and 1540 in 019. Their direct timing
benefit does not establish production use. S3 owns the 184 and both
WORD exits. S2 reviews active continuation ownership first, skipping
superseded marker, length and tail changes. Reconcile on the frozen
coordinates to avoid double counting. Frame and scalar sites require
separate production review.

Before reconnecting a bulk entry, revisit the T102 S4 rounds 66–77
and 147 direct controls. XP can lose nested locals, assemble partial
DWORDs, select the wrong lane, miscount odd tails or mark the wrong
range. Validate those cases before widening the supported contract.

## Independent recount

The pinned selected audit returned 479 paths, 84 different, 824 U0
(+2629/-3290). The six complete deletions still match path and SHA-256
of each LF-terminated XP payload in the T102 S4 ledger (967 lines).
That leaves 818 U0 (+2629/-2323). All 479 local digests match the
T103 S3 list. The ordinary portion spans 71 changed files in eight
ordered batches. The template table has 73 live, three frame, two
scalar exits and 184 unused points. The latter two sets account for
1009 lines before any adjacent regrouping.

Of the 184 peer references, 181 are unused rules, two are scalar
exits and one has no current SoftPC difference. P178 and P185 edits
are superseded by restoring original bulk code. P183 separately
shortens six scalar marker calls at slots 1356 and 1360. Review those
with P182 in S2. No source change or credit for the candidates here.
