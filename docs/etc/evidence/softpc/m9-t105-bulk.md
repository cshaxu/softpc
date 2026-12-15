# T105 S3 unused entries

Against 85482e6e, replayed the original XP intervals at each unused
and scalar-exit coordinate in the [S1 list](m9-t105-cvid.tsv). No
whole-file substitution. Edits below are Git changes to SoftPC.
Positive net size is expected when restoring generated XP bodies.

| sevid | Removed U0 | Added lines | Deleted lines |
| --- | ---: | ---: | ---: |
| 000 | 42 | 57 | 47 |
| 001 | 26 | 33 | 30 |
| 016 | 3 | 28 | 2 |
| 017 | 25 | 120 | 19 |
| 018 | 32 | 152 | 22 |
| 019 | 45 | 363 | 57 |
| 020 | 13 | 64 | 15 |

Total 186 U0 and 1009 fewer XP difference lines. Templates 72
(+67/-220). Effective project 628 (+2427/-1496), 3923 lines, 82 paths.
Peer new differs only at the two [timed exits](m9-t105-scalar.md),
two U0, +4/-2 from SoftPC to peer. No renderer or original changes.

## Test ownership

Replace direct DWORD and string reads with SAS loads and DWORD reads.
Retain the mapped-plane, latch, 16 by 16 compare/care and whole-plane
oracles. Use 288 byte, word and DWORD fills including zero and odd
length controls. Exercise ascending SAS copy and descending scalar
elements. Backward SAS block moves are unused stubs. Verify dirty
groups with actual stores at the bank boundaries. The SAS source gate
flags new use of legacy bulk read selectors for review. It does not
infer the absence of future aliases.

Direct-only expectations retired here include the T102 S4 known
defects in S_2698 and S_2729, bulk masks and joins, dirty spans,
nested continuations and last-byte guards. Do not reconnect without
retesting the original negative cases. Registration remains unchanged.
The temporary dual-profile links of both real units passed. Each
profile reported 0/8193, 0/14336 and 0/14336 mask failures.

## Complexity

No Compat or other production change. Tests +53/-290, checks +16/-25.
With the S2 lexical branch metric the seven templates go from 2422
to 2509. The increase restores original control flow in unselected
bodies. VGA unit 607 to 600 and rule unit 119 to 46.
