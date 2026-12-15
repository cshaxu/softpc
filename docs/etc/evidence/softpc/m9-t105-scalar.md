# T105 S2 CHAIN2 scalar review

Compare b2a1bc90, XP template originals and NTVDM64 P182/P183.
The six actual calls use byte slot 1356 in 016, 017 twice, 018 and
019, and word slot 1360 in 019. No need to reload r21. Bulk slot
1364 and the length rewrites are outside scalar dispatch and go to S3.
The six restored XP exits in 017/018 are L21_19, 35, 53, 87, 103
and 121 (if_d). They return without consuming caller slots. Preserve
CopyLocalIUH. Each invocation now owns both its array and its binding
in those two units. No GDP, storage extent or external ABI changes.

## Controls

Rendered candidate units in isolation, compiled with the two release
compile commands and linked ahead of each machine archive with the
chain2 fixture. Restoring calls with static pointers failed on both
CPUs (0xc0000005). Reentry through 2649 -> 2643 and 2685 -> 2679
needs the outer binding. Both scalar matrices passed with automatic
bindings. The former compound test still failed on the first direct
DWORD case (mode 0, offset 100h, slot 2, flag 0). Do not reconnect
that slot without revisiting upper byte assembly. Production phy_w32
issues two WORDs. The replacement compares all planes against byte
writes for two values, five modes, eight offsets and two widths
through c_sas_storew and c_sas_storedw. Both profiles passed including
the variant that also restored L21_69. Replay of unselected private
slots is not an independent oracle.

## Timing limits

Discarded the first timing harness before measurement. The corrected
loop reloads r1, r2 and r3 on every iteration. QueryThreadCycleTime
medians over five alternating runs, eight measured rounds per run and
200000 odd writes per round. Numbers are cycles per direct call, not
guest workload speed. Restoring the mode 0 byte exit with static 016
cost 82.28 to 88.04 on SPC386 and 81.04 to 85.47 on SPC486 against
baseline. Keep L21_1 and its original binding. For mode 2, restoring
L21_69 against the seven-exit variant changed 78.81 to 78.41 on
SPC386 and 76.11 to 81.36 on SPC486. Keep that existing shortcut on
the shipped SPC486 path. The comparison includes code placement.
Mode 1 and 3 WORD medians on SPC486 decreased from 155.94 and
159.74 to 144.07 and 152.93 with seven returns. No claim that a
single statement accounts for the difference. The final six-return
combination is subject to the full release regression.

## Accounting

Four templates +20/-20. Git U0 against XP 262 to 258, +259/-1037,
1316 to 1296 lines. Effective total 814 sites / 4932 lines. Peer
comparison 202 to 188 U0, +821/-194. Compat unchanged. Unit +12/-75,
checks +6/-10. Counting if, while, for, case, ternary and short circuit
operators outside comments and strings gives unchanged template branch
counts and unit 154 to 119. The compound matrix replaces the separate
direct-slot replay function. The S3 restoration will cover bulk paths.
