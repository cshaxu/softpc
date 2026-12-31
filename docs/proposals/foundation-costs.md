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
