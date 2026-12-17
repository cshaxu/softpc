# M9 T104 completion audit

The owner delegated the full [shared component review](M9-T104-shared-component-simplification-proposal.md)
and approved the five-step sequence. The request covered source and tests,
simpler decisions, single ownership of transitions and cleanup, and inward
dependencies. This audit closes T104 through the S5 P2 release at a18ee906.

| Step | Paths | Code deliveries | Result |
| --- | ---: | ---: | --- |
| [S1 Lib](M9-T104-S1-lib.md) | 201 | 21 | PCM cleanup, output locking, input transitions and isolation checks. |
| [S2 Emulator](M9-T104-S2-emulator.md) | 51 | 6 | Session transitions and executor notification. Rechecked the first batch under the expanded scope. |
| [S3 Lib layering](M9-T104-S3-lib.md) | 204 | 3 | Removed the header cycle and Console return dependency. Shared keyboard test layout. |
| [S4 x86-debug](M9-T104-S4-x86-debug.md) | 24 | 3 | Unified register editing, typed dispatch and address formatting with differential evidence. |
| [S5 x86-ibmpc](M9-T104-S5-x86-ibmpc.md) | 20 | 2 | Separated Monitor registration from key delivery and verified refusal ordering. |

## Coverage and results

Compared the five ordered ledgers with the trees at 39dd22cd and a18ee906.
All 296 original paths and three additions are accounted for. S3 rechecks
Lib in dependency groups. Cross-batch headers and the paired MOV test count
once in the final comparison. No changed source or test lies outside the
four components. No XP, template or NXVM change. No pending T104 queue or
TODO transfer.

The proposal's C/H counts across both platform sources give production
CCN 8158 to 7355 (peak 383 to 263) and tests 3778 to 3660 (peak 131 to
123). Production functions above 15 fell from 84 to 77 and test functions
from 52 to 50. Large grammar and native event dispatch functions remain.
Using `git diff --shortstat 39dd22cd a18ee906 -- 'src/*.c' 'src/*.h'` and
the corresponding test paths gives 38 production files +1175/-2967 and
26 test files +438/-362. No branch was moved into another component to
reduce these counts.

## Qualification

Each step links its evidence. Matched the SHA-256 of every committed
`assets/binary/softpc32.exe` against the 35 delivery records in commit
order. The first 12 runs passed 184 units each. The other 23 passed 185.
All passed 15 integrations and 17 checks after full cached x86 builds.
The final package and both publication paths match. Configuration,
snapshots and guest media were preserved. S1 P7, S1 P13 and S2 P1 had
intermittent console input anomalies before successful unchanged reruns.
Their cause remains unknown. Windows x86 was qualified, native Linux was
not exercised. The closing change only updates governance records.

## Reopened scope and final acceptance

The owner closes the reopened task at 5482705d. The five reviews above,
[S6](M9-T104-S6-shared-guards.md) and [S7](M9-T104-S7-ack.md) cover
all admitted steps. S6 enforces inward boundaries and scalar ownership.
Against acdb5d87 S7 changes five production C/H files (+25/-9), three
test C files (+151/-58) and their manifests. Window alone handles ACK
in the existing FIFO. Both steps passed the x86 full suites, including
native input and audio. The driver asset updates do not change this path.
No queue or debt transfer. Peer adoption remains independent.
