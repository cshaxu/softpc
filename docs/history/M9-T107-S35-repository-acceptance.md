# Repository acceptance cost

## Scope and convergence ledger

P1 freezes the 07079726 global inventory at 254 cases. Keep all 140 embedded
shared units unchanged. The remaining 73 App units, 21 integrations and
20 checks are classified below. Accept a change only after isolated
measurement and comparison against existing assertions and failure paths.
All other cases stay intact. No modifications to the ten shared roots,
production, XP, user configuration or media.

P2 examines x86 mutations, P3 layer selection, P4 repository scanning,
P5 dual CPU units, P6 template generation, P7 integration scheduling.
P8 verifies the exact global inventory and publishes the final candidate.

## P1 observations

The last S34 full log and the configured CTest inventory establish
the baseline. Search the repository checks for checkBoundary, reuse,
execute_process, file reads and recursive globs. Inspect the CMake
registrations, CPU reset loops and actual resource assignments. Of 20
checks, four change below, one template check stays intact and the
other 15 retain separate subjects. Four App unit registrations change
setup, 69 stay intact including both VGA registrations. No integration
changes. Compare all names and results before delivery.

## P2 through P4 isolated verification

- For x86 boundaries, split file discovery from policy evaluation.
  Three real loads instead of 245. A valid fixture and two disk failures
  still cross discovery. Each in-memory mutation rebuilds all rule and
  include-search state. Naming consumes the same normalized input.
  Alternating seconds before 22.146, 21.483 and after 1.098, 1.482,
  0.984. Both normalized traces contained 14 successes and 231
  rejections with SHA-256
  62fe6bf0b2a4c068e0c7f0bab7905ee3404c15e331ee433fae0b5ad939fca735.
  Real Release compilation database and file-backed controls passed.
- Qualification uses six dirty suffixes and five exact disallowed
  prefix sets. Real CMake calls for this matrix fall from 31 to 11,
  Git queries from 26 to 10 and clean Ninja probes from 11 to 5.
  Matrix seconds before 3.953, 5.316 and after 2.014, 1.798.
  Complete isolated checks before 11.868, 14.715 and after 11.328,
  11.732. Both broadened and both narrowed scope mutations failed.
  Dirty graph, root, staged file, timestamp and publish cases stay.
- Inward checks skip regex work only when the required literal target
  prefix is absent from normalized text. Every current spelling includes
  that prefix, including app-softpc with softpc. Retain the independent
  negative suite. Paired seconds before 2.258/1.860/2.017/2.021 and after
  0.474/0.464/0.458/0.467. Standalone combines four source traversals
  into one without expanding the identity check to prose outside README.
  Thirteen paired scoped controls agreed. Seconds before
  3.929/4.397/4.160/4.131 and after 3.534/3.634/3.839/3.677.

## P5 through P7 decisions

- Each CPU profile still executes 768 branch traces. Reset once before
  the matrix and reload the program and relevant registers each time.
  Replace the repeated CS32 address with 0xfffe. For each CPU all 672
  previous unique inputs matched EIP, ECX and EFLAGS. First candidate
  medians in seconds for 386 and 486 respectively were 4.270 to 0.315
  and 4.266 to 0.315. Collapsing the identical address rows then passed
  both profiles in 0.599 and 0.591. A supplementary reversed-order
  experiment was not approved and was not run.
- Bit index still executes 288 cases per CPU, reinitializing descriptor
  tables, program, input registers and the entire 64 KiB operand segment
  before each case. One initial reset. Medians 1.761 to 0.050 and
  1.789 to 0.055. The test mirrors the XP directory layout only.
  No mirror source or generated input changed.
- VGA comparison duplicates occur on failure only in optimized code.
  Retain the diagnostic and both CPU runs. Keep all nine C-VID builds.
  Isolated seconds for clean, incremental, removal, modification,
  restoration, broken renderer, unknown token, absent fragment and
  missing unit were 1.471/0.162/2.156/1.403/1.493/0.291/0.308/0.640/0.278.
  XP rendering and configuration were 0.574 and 0.254.
- Preserve the restart two-slot early start, CPU idle sampling and
  retirement deadline. The ten interactive lock holders took 31.34 s
  before and 31.22 s after. Against 31.32 s final CTest elapsed time
  this leaves little scheduling headroom at those durations.

## P8 delivery and review

Windows x86 Release, CMake 4.4.1, normal eight slots. Global comparison
in seconds. These are individual full runs, not repeated performance
distributions. The concurrent case durations cannot be added as wall time.

| Case | S34 | S35 |
| --- | ---: | ---: |
| x86 boundary negatives | 18.43 | 1.19 |
| Qualification | 13.54 | 10.79 |
| Inward boundaries | 2.49 | 0.51 |
| Standalone boundaries | 4.13 | 3.11 |
| CPU profile 386 / 486 | 5.03 / 5.24 | 0.52 / 0.52 |
| Bit index 386 / 486 | 1.89 / 1.83 | 0.35 / 0.24 |
| Test stage | 40.83 | 31.42 |
| Full through technical recheck | 52.31 | 46.67 |

Eight-area review covers performance above, unchanged C control flow
and production complexity, five existing scripts plus two owning tests,
+84/-78 across those files, unchanged dependency direction, same test
owners and assertions plus 96 new branch inputs per CPU, reduced repeated
work and symmetric profile coverage. Script changes add fixture switching
and explicit path-set assertions. No second policy engine or persistent
cache. Both profiles use the same matrix and no production timing changed.

Baseline, selected and executed names match exactly. All 213 units,
21 integrations and 20 gates passed. Consecutive builds 4.966/2.435 s,
dual publication 1.469 s. Both INIs and media preserved. Published digest
20236a66905f2f6d7dad36709c36426fcb757e11d0317da160743fe6f6be7625.
