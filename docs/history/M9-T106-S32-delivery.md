# Build, test and delivery commands

## Coverage ledger

Freeze the three Windows entries, the cached x86 product and test presets,
two publication destinations, all configured CTest identities by execution
class and the explicit Git handoff. Each entry needs a real run and its
forbidden side effects checked. Each target needs matching digest and
compiler timestamp with unchanged configuration. Count every test once as
passed, failed, skipped or outside the selected tier. Full permits only
passed. Reject bad tools, partial results and failed transactions in
isolation. Complete after seven reviews and remote verification.

## P1 evidence and review

- Performance and execution. The product remains unchanged apart from
  timestamp. Standalone full took 95.65 s in CTest. Small took 30.43 s
  (189 units and 20 checks). The phase chain rebuilt twice, published
  twice, then ran 210 cases in 37.40 s including exactly one integration,
  package_smoke, to exercise the executable binding. Final full took
  2.104 s configure, 5.39 and 5.35 s cached
  builds, 3.955 s for publication, 79.377 s test stage.
  These are individual samples, not a speedup claim. Single-writer phases
  reuse the tree. No additional rebuild for publication or verification.
- Complexity. For named JS functions count a base plus if, for, while,
  case, catch, logical and/or and conditional expressions. New modules
  total 66, peak 10 in main. Separating inventory validation from selection
  and simplifying argument parsing reduced coverage.mjs from 31 to 26
  and peak 14 to 8. Batch if/for/or tokens increased from 11 to 26 for
  version discovery and stage selection. These are lexical estimates.
- Boundaries and simplicity. Git numstat from 019bbd31 for root CMake
  and tools excluding the new check is +370/-38. The check adds 46 lines.
  Product and component tests have zero source changes. The common entry
  selects tools, CMake exports product locations, coverage owns selection,
  qualification orchestrates and handoff checks the reviewed tree.
  No parallel test runner, package writer or implicit staging.
- Dependencies. Product needs no new Node or Git prerequisite. Test
  configuration replaced a stale cached Node path. Both installed EXEs
  and INIs were unchanged across product and standalone full runs.
  WinLibs 4.3.3 alone failed before configure. A test publication request
  and a stale phased build both failed before writing any installed file.
- Source and tests. The added checks/qualification exercises scope,
  missing classes, omitted/skipped/failed results and isolated invalid
  and valid PE publication. Both CPUs, desktop and native audio ran.
  Exact full result: 189 unit, 16
  integration, 20 checks. No skipped cases.
- Failure review. The first full attempt stopped before CTest when the
  second destination could not remove its old EXE after placement.
  The committed journal was recovered with the existing publisher.
  The temporary cause was not identified. The next complete run rejected
  stale timestamps, verified both fresh copies and preserved both INIs.
  SHA-256 `1667072388ddadbab1de479fc2a2fd5eba41fce7b6cb1a19bfbba78fa34c0bc1`.

## Closure

Owner accepted T106 S32 P1 at 97f45030 after the separate
[Td S32 rules update](M9-Td-S32-delivery-rules.md). Review confirmed the
published candidate and remote commit, no product source changes and
no disposable build residue. T106 remains open.
