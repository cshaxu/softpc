# Foundation cost attribution

T107 S49 P1. Research only. Compare S48 and ordinary selection in the existing four-job test foundation.

## Baseline and method

S48 recorded 0.300 s CTest inventory, 0.026 s setup and 17.196553
summed case seconds in 5.040 s of gate wall time. Thus 17.523 slot
seconds and 5.366 s elapsed. Individual S48 logs were removed at closure.
The following per-case measurements are new, not reconstructed.

After preset configuration on 843db9e5, use the existing release tree,
real CTest commands, test_queue preparation, fresh work directories and
four slots. Replay selectChecks with the actual S48 path set (F), then
with a single product source path (A), alternating three times. Only
the gate selection varies. Reconcile all six JUnit result sets. No
product launch, publication or production edit. One inventory took
0.447 s. Setup averaged 0.025 s F and 0.020 s A, outside gate times.

| Pair | F slot s | F wall s | A slot s | A wall s |
| --- | ---: | ---: | ---: | ---: |
| 1 | 21.643 | 6.383 | 7.483 | 3.050 |
| 2 | 23.425 | 6.810 | 7.376 | 2.984 |
| 3 | 22.350 | 6.502 | 7.249 | 2.896 |

| Gate | F mean slot s | A mean slot s |
| --- | ---: | ---: |
| qualification | 4.192 | omitted |
| build_cleanup/selftest | 3.010 | omitted |
| standalone_source_boundary | 2.503 | 2.353 |
| documentation_links | 2.485 | omitted |
| services/dll-softpc-product | 2.068 | 2.083 |
| x86_boundary_negative | 1.917 | omitted |
| documentation_governance/selftest | 1.284 | omitted |
| cvid_templates | 1.053 | omitted |
| lib_types_base_convergence | 0.716 | 0.702 |
| cvid_local_storage | 0.682 | 0.647 |
| inward_component_boundaries | 0.666 | 0.639 |
| xp_mirror | 0.497 | 0.466 |
| inward_component_boundaries/selftest | 0.354 | omitted |
| win32_presentation_manifest | 0.229 | 0.211 |
| build_ownership_negative | 0.161 | omitted |
| xp_mirror/selftest | 0.153 | omitted |
| test_registration | 0.142 | 0.142 |
| mirror_projection | 0.141 | 0.127 |
| documentation_governance | 0.130 | omitted |
| lib_types_base_convergence_negative | 0.091 | omitted |

## Findings

The broad CMake/qualification trigger admits all nine tool probes
(12.215 slot s). Markdown admits two document checks (2.615). Nine
regular checks cost 7.643 under F and 7.369 when scheduled alone.
F averaged 22.473 slot s in 6.565 wall s, A 7.369 in 2.977.
These are occupied slot durations, not CPU seconds.

Separate focused traces, not additive to the sample above:

- Qualification made seven Publish.cmake calls (3.424 s) for failure,
  replacement and recovery cases and two timestamp calls (0.315 s).
  Keep the distinct transaction assertions.
- Cleanup made 36 cmd.exe launches (2.478 s) for real directory and
  reparse checks across fixtures. Separate pure argument cases from
  OS-dependent fixtures without reusing stale filesystem results.
- Documentation links read 1,051 Markdown files (1.422 s) and obtained
  Git inventory once (0.127 s). Retain incoming links and anchor checks.
- DLL services spent 1.525 s in objdump. Its 3,589,880 bytes included
  86,042 relocation rows out of 87,128 split lines. Prefer narrower
  extraction if width, runtime, ordinal, export and map checks survive.
  Host and backend check different artifacts.
- Audit the broad selector before optimizing individual negative cases.
  The dependency between the new preset assertion and the preset file
  is real. Narrow only proven unrelated triggers and retain CI coverage.

## Approved follow-up

Evaluate DLL inspection (P2), source scanning (P3), tool selection (P4), cleanup fixtures (P5), publication fixtures (P6) and Markdown links (P7) in isolation. Keep only measured improvements with intact checks. P8 reviews quality and delivers the full four-job isolated run.

## Results and decisions

- P2 retained GNU objdump. Discarding stdout still cost 1.324 s.
  Section filtering did not avoid relocations. LLVM readobj took
  0.043 s for extraction alone but would require another tool and a
  different parser. Preserve width, runtime, import, ordinal, export and
  link-map checks. No public package changed.
- P3 combined three CMake passes on 74 owned files (281 to 74 reads).
  Storage bypass, unsupported Emulator header, private header, leaf
  contract and implementation references failed in isolated memory
  probes. A literal implementation include failed first on the header
  policy. A bare reference isolated the implementation diagnostic.
  CMake averaged 1.582 to 1.501 s. Already resolved paths inside the
  source root use prefix removal. Other paths retain relative resolution.
  Node source checks averaged 0.808 to 0.600 s. Keep disk discovery
  and two real file rejections, then reuse mutable fixture inputs, never
  results. Negative checks averaged 1.495 to 0.772 s.
- P4 a preset, coverage or qualification edit selects qualification
  alone among nine optional probes. VmBackend binding is verified by
  the real build and service checks. Binding list edits now select x86
  negatives. Selector assertions cover both directions. Keep broad
  triggers for top-level registration, shared diagnostics and fixtures.
  Forced runs keep every probe. Markdown checks still require edits.
- P5 all 13 argument cases already reject before shell invocation.
  Test nested junction preview before creating 65 siblings. Apply still
  covers the batch boundary. Combine successful output removal with the
  other safe paths. Real directory checks used 36 then 33 cmd launches
  (2.207/2.195 to 2.073/2.067 s).
- P6 reuse the verified host and module buffers and one host digest
  in the interruption fixture. Node PE reads fell from 28 to 22 and
  10,856,124 to 6,537,933 bytes (3.021/2.992 to 2.880/2.856 s).
  Keep independent destinations, seven publication calls, two timestamp
  calls and fresh post-mutation checks. No transaction code changed.
- P7 skip inline link parsing on lines without an opening bracket after
  processing fences and headings. Three in-memory scans took 154–169
  then 74–78 ms with 6,896 headings and 2,674 links in 1,051 files.
  Preserve reverse references, live worktree reads and exact spelling.

## P8 verification and eight-area review

Same P1 four-job gate replay, forcing all 20 in F to eliminate selection
bias. Every JUnit name reconciled. Inventory 0.198 s, setup 0.016/0.017 s
on average, excluded below.

| Pair | F slot s | F wall s | A slot s | A wall s |
| --- | ---: | ---: | ---: | ---: |
| 1 | 15.512 | 4.861 | 5.314 | 2.291 |
| 2 | 14.851 | 4.528 | 5.416 | 2.291 |
| 3 | 14.873 | 4.540 | 5.181 | 2.212 |
| Mean | 15.079 | 4.643 | 5.304 | 2.265 |

Full delivery run-9657-27143 forced all probes. Both published pairs
verified at Dec 31 2026 13:27:04 with unchanged INIs. Four jobs,
isolated desktop, 263/263, no retry. Times follow S48 conventions.

| Stage | S48 slot / wall s | S49 slot / wall s |
| --- | ---: | ---: |
| Configure and eight cached build steps | 4.750 / 3.414 | 5.602 / 3.832 |
| Inventory, setup and 20 gates | 17.523 / 5.366 | 16.125 / 5.255 |
| L0 150 | 19.552 / 5.196 | 33.617 / 10.729 |
| L1 73 | 27.307 / 10.017 | 25.689 / 9.799 |
| L2 20 | 38.760 / 17.108 | 39.971 / 18.245 |

1. Performance improved for the affected gate workload. Even unchanged
   DLL inspection fell from 2.068 to 1.555 s in replay. Environment
   variance contributes to these differences. No guest execution change.
2. Acorn counts one per JS function or module plus decisions, loops,
   catches, logical expressions and non-default cases. Six scripts
   went from 528 to 531, peak unchanged at 66 in allowed. Added a
   path fast path, link skip and selector test loop. CMake file proxy
   (one plus if/elseif/foreach/while) went from 117 to 116.
3. Existing validators own their scans. No new files or cache layer.
4. Git numstat against 843db9e5 under tools gives +56/-58 across
   seven scripts. Production and test directories unchanged.
5. No toolchain addition or dependency changes. Keep the original
   OS path fallback and real filesystem checks.
6. P3 to P7 exercised existing owner tests and new selector assertions.
   The full run includes desktop and native audio. No cases removed.
7. Total technical wall rose from 37.829 to 47.012 s. L0 alone added
   5.533 s with unchanged package sources. L1/L2 overlap fell from
   6.419 to 4.784 s. Local CTest took 23.402 s. Longest L2 was restart
   at 18.136 s. No attribution of unrelated variance to script gains.
8. Kept the same naming, one selector and matching positive/negative
   paths. No separate fast suite. Public packages remain frozen.

## P9 through P12 follow-up

Owner requested direct app-softpc alignment and public import after
c3a02aa2. P9 moved the App, P10 aligned tests, targets, bindings, checks
and current references, P11 imported NXVM fa8914c034 and P12 verified
the composed Windows release. Historical test names above refer to P1.

- Ownership and simplicity. All 690 moved files matched the old Git blobs
  after substituting the App path and identifier spellings. No forwarding
  aliases or App decisions added. The 442-file mirror tree remains
  7be1817ef2862ccaf43350bdc15193f419fb98df. C-VID inputs remain
  76ae5437ddb2ce2ca1e28874719c967c37489099.
- Dependency and symmetry. The twelve src/test trees and 450 checkout
  files matched upstream. Only Lib and exe-nxvm changed (25 files,
  src +308/-75 and test +65/-34 including manifests). Platform module
  loading belongs to Lib Base. The host owns module naming and export
  format. Existing Windows service definitions and ABI layout stay intact.
  The upstream host link exclusion now matches the local app-* tree.
- Complexity and correspondence. The App control flow is unchanged.
  Keep the imported platform implementations verbatim. The local scanner
  recognizes Linux's GNU feature macro alongside POSIX and allows host
  suffix/export preprocessor directives only at their two owners.
  Negative tests still reject native calls, foreign owners and suffixes.
  Run 11973-12819 stopped on the host suffix directive. A focused rerun
  also identified the GNU macro. Run 12567-2949 rejected the new loader
  diagnostic. Updated the external test wording while retaining exit
  status, error 2 and 193, mismatch message and ABI rejection.
- Performance and execution. Initial migration build took 58.989 s.
  Final cached run 12858-9285 took 43.694 s with four jobs and isolated
  desktop. Both publication pairs matched, stamped Dec 31 2026 13:43:25.
  Both INIs and media stayed unchanged. The host links imm32. Real
  frontend tests cover CAI, CAF, freeze and destruction. No specific
  Chinese IME composition, Linux execution or guest speed claim.

| Stage | Count | Slot s | Wall s |
| --- | ---: | ---: | ---: |
| Configure and build | 8 Ninja commands | 6.288 | 4.718 |
| Inventory, setup and checks | 20 | 20.377 | 6.569 |
| L0 | 150 | 26.047 | 6.925 |
| L1 | 73 | 29.670 | 10.703 |
| L2 | 20 | 38.995 | 17.239 |

L1 and L2 overlap. All 263 passed on the final candidate.

## L0 follow-up

P13 retires migration-only spelling checks. P14 consolidates the DAG scan. P15 and P16 examine test boundaries and Types vocabulary. P17 and P18 profile Emulator negatives and Debug corpus. P19 evaluates scheduling weights. P20 reviews coverage and delivers.

### Changes and verification against 61a3178e

- P13 removed the KVM spelling scan (300 files), its fixture runner,
  old tokens and the App copy of the scan. Removed historical Base,
  Host, Types, app-utils, Machine, Session and folder name lists.
  Keep owner-based include, symbol, platform, portable tree, dependency,
  mirror and link checks. Mixed-case and traversal negatives target
  actual packages. KVM checks the current mailbox Event creation and
  the record entry at the leaf. Keyboard delivery tests own KEY behavior.
  The presentation manifest wrapper duplicated lib.manifest and the
  existing source path rule against internal directories and suffixes.
  The registration gate requires lib.manifest and kvm.corpus. Layered
  runs that exclude unchanged Lib no longer rehash its manifest.
- P14 lib.types-layout already performs the full component DAG pass.
  Both paths had the same 203 traced dependency-check calls. Removed
  one registration and unused embedded override. Retained standalone
  CLI and all three forbidden, relative and unknown include negatives.
  Three serial pairs averaged 1.443 to 1.165 s, saving 101 reads.
- P15 and P16 merged test vocabulary into the five owning boundary
  scans. Keep the independent CLI, original negatives, uppercase file
  extensions and a raw scalar rejection for each package. The merged
  pass saves five processes and 141 reads and tokenizations across
  Lib/KVM/Emulator/Debug/IBMPC (75/30/21/7/8). Three serial pairs
  averaged 4.034 to 3.512 s. The nine independent consumers still
  derive Types aliases once each from 27 headers. No cache, shared
  generated data or cross-process state was introduced.
- P17 and P18 cut nested negative directory scans across Emulator,
  x86-debug and ibmpc-product from 24 to six. Each package still
  discovers both nested filenames, checks three alternative link forms
  directly and validates CLI diagnostics. Emulator averaged 1.074 to
  0.873 s. Debug checks tokens after collapsing horizontal padding,
  preserving original includes, literals and line boundaries. The
  vocabulary negative exercises mixed spaces and tabs. Three runs
  averaged 0.817 to 0.731 s.
- P19 replayed 142 registered commands at four jobs in fresh CTest
  queues, preserving arguments and working directories. Existing
  weights took 4.448 and 4.567 s, removing them took 4.631 and
  4.716 s. Retain existing weights. Replay timings are isolated
  observations, separate from the live build tree.

### P20 eight-area review and full delivery

1. Performance. Real L0 entry 6.821 to 5.557 s. Four additional warm
   runs 6.099/5.941/6.469/6.002 to 5.582/5.266/5.421/5.452 s,
   mean 6.128 to 5.430 s. Mean slot seconds 22.581 to 20.436.
   The earlier 4 to 5 second estimate was not reached consistently.
   The measurements describe verification, not guest performance.
2. Complexity. Same Acorn method as P8 across changed JS files,
   421 to 417, peak allowed 66 to 65. Changed CMake files counted
   as one plus if/elseif/foreach/while per file, 654 to 603, largest
   standalone source boundary 116 to 104. This is a script proxy.
3. Ownership. Keep each package's own registration, independent
   verifier entry points and existing source/test boundaries.
4. Simplicity. Git numstat excluding manifests, docs and binaries
   gives src verification +10/-92, test +54/-133, tools +14/-130
   and root build +1/-3. Production code and ABI unchanged.
5. Dependencies. No new tools, cross-repository input or extra target.
   Public validation files now differ from the upstream P12 baseline.
6. Correspondence. L0 retains 104 functional cases and 38 gates.
   Two migration tests removed, six checks folded into existing
   owners. L1 and L2 registrations unchanged. The first full attempt
   19337-2155 caught one mixed-case App-Utils fixture. Replaced it with
   the actual Lib INI source, then passed the targeted check and full run.
7. Efficiency. Run 19490-15810 forced all applicable gates, four
   jobs with isolated desktop. All 254 passed. Technical wall 39.431 s,
   down from 43.694 s. L1 and L2 overlapped by 6.645 s. Other stages
   vary with host load. No parallel suite runs or repeated cached build
   within the delivery. Both destinations verified with INIs preserved,
   host stamp Dec 31 2026 14:17:16 and backend 14:17:15.
8. Consistency. One shared test scan for the five existing consumers.
   The independent host retains its own tests. All affected manifests
   refreshed. No production edits or external repository writes.

| Stage | Count | Slot s | Wall s |
| --- | ---: | ---: | ---: |
| Configure and build | 8 Ninja commands | 5.480 | 3.888 |
| Inventory, setup and checks | 19 | 17.606 | 5.505 |
| L0 | 142 | 21.162 | 5.605 |
| L1 | 73 | 28.881 | 10.509 |
| L2 | 20 | 37.584 | 17.033 |

### Staged release

Review 19823-30804 correctly stopped on a different build input list.
Before staging, Git still listed four removed paths with absent contents.
After staging, the paths disappeared from the inventory. Requalified the
staged inputs in 19882-27667. Both images stamped Dec 31 2026 14:19:15
passed dual publication and INI checks. Full technical time was 35.741 s
for 254/254. This is one sample. Do not attribute build or guest timing
variation to the gate changes. L1 and L2 overlapped for 5.467 s.

| Stage | Count | Slot s | Wall s |
| --- | ---: | ---: | ---: |
| Configure and build | 8 Ninja commands | 4.505 | 3.240 |
| Inventory, setup and checks | 19 | 15.085 | 4.762 |
| L0 | 142 | 17.614 | 4.669 |
| L1 | 73 | 24.016 | 8.739 |
| L2 | 20 | 38.291 | 16.882 |

## Owner acceptance

The owner accepted P1 through P20 at 886d63dd and closed S49. T107 remains open. The four-job isolated desktop delivery passed 254/254. Public packages remain frozen.

Tracked tree counts use git diff -M --numstat 843db9e5 886d63dd for each path below, excluding Markdown and generated artifacts. Counts include build and verification scripts and manifests.

- src added 3823, removed 3673, net 150.
- test added 6624, removed 6674, net -50.
- tools added 681, removed 789, net -108.

Runtime ownership stayed with the existing production components. Package checks enforce current contracts. Repository checks cover cross-package composition. Migration-only name lists and their exclusive probes were retired.
