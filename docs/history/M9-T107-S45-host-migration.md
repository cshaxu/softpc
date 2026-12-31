# Host migration

Owner delegated sequential S39 through S45 with coordinated rule changes. Keep the executable and module together for qualification. See [S38](../history/M9-T107-S38-host-probe.md).

| Step | Scope and acceptance |
| --- | --- |
| S38 | Build a disposable x86 pair from pinned local inputs. Check loader failures, actual imports, firmware bytes, POST and guest progress. |
| S39 | Rename the application package to dll-softpc with source, tests, symbols and gates together. Require identical XP and template trees. |
| S40 | Import the host sources, ABI, service binding and host tests. Prove independent local build without peer paths. |
| S41 | Consume the host request, common controls and softpc section. Preserve monitor, snapshot hardware and media behavior. |
| S42 | Bind shared A services through nxvm32.exe. Verify PE width, query export, maps, DLL firmware and negative loader cases. |
| S43 | Adapt test packaging and isolated environments for the host and module. Preserve L0 and all L1/L2 obligations. |
| S44 | Publish both files together with rollback and verification at both destinations. Agree on configuration migration before changing any user file. |
| S45 | Run full delivery and Windows 3.1, 95 and Me regression. Review eight areas and frozen hashes before owner acceptance. |

## Migration ledger

[S39 outcome](../history/M9-T107-S39-package-identity.md)

[S40 outcome](../history/M9-T107-S40-host-import.md)

[S41 outcome](../history/M9-T107-S41-backend-request.md)

[S42 outcome](../history/M9-T107-S42-service-binding.md)

[S43 outcome](../history/M9-T107-S43-host-tests.md)

[S44 outcome](../history/M9-T107-S44-pair-publication.md)

## S45 qualification

Run run-29703-12764 from Lib on the final candidate. All 261 passed. L0 143 in 8.53 s parallel with checks 22 in 15.23 s. L1 74 and L2 22 together in 34.18 s including Windows 3.1, desktop, native audio and the loader. Shared packages in isolation passed 146/146 including the three checks delegated in embedded mode. Earlier failures caught CRLF in a generated package fixture, a redundant CRT include and the loader workspace suffix. Fixed all three without changing imported tests.

Both release directories matched by SHA-256. Host 6ac09c05205c7cee60f6b23b5d34fc64c40cfbfadd0219b48dcee3aed8ae9714 and backend 9a5819468474acaad72dddef3ed0f9633ce221d41e06d562e9860411f4bb768c. Converted both INIs before qualification, retained separate overlay paths and 16/48 MiB settings, retired the identified old executable and INI after verification. Isolated copies of the final pair with the external INI loaded snapshot.95 and snapshot.me. Both resumed, showed changing 640x480 client pixels over 1.3 s (95 b97009d8 to 7652ae38, Me b324b158 to 2060308c), paused via monitor, stopped and exited with code zero. This checks guest progress, not every device or subjective audio quality.

### Eight checks

- Performance. Verified live guest progress. No throughput claim. No additional guest execution loop or polling.
- Complexity. Local product C/H 342 to 307 lines. C functions 17 to 15. Lexical CC estimate (one per function plus if, for, while, case, logical operators and ternary) 68 to 59, peak 18 to 15.
- Composition. Host owns common options and loading. Backend owns machine, ROM and product settings.
- Simplicity. Removed standalone parser and duplicate banner. No legacy entry or configuration fallback.
- Dependencies. Ten shared directory trees and imported host, tests, ABI headers and CMake binding match NXVM 48aafd0e55 by Git object. No external build inputs. XP tree unchanged at 7be1817ef2862ccaf43350bdc15193f419fb98df. Templates unchanged.
- Correspondence. Host config and loader fixtures follow host ownership. Backend tests retain machine, monitor and package coverage. Negative checks reject host access to machine internals and reverse imports.
- Efficiency. Cached passes 3.64 and 3.21 s, publication 2.03 s, tests 49.47 s, technical wall 67.16 s. Combined handoff for the coupled replacement.
- Consistency. Matching source and test roots, owner prefixes and release checks at both destinations. Only the host displays its build stamp.

## S45 P2 public unit I/O

Owner admitted a follow-up at 237fe0be. The existing four-slot run produced 986 file creations per warm pass twice. Of these 969 were verifier and consumer work, 14 were native tests and three were CTest bookkeeping. Zero net new paths does not mean zero writes.

Classify each operation by the contract under test. Supply non-filesystem unit data in memory. Keep actual path, locking, stream and import checks where necessary, eliminating duplicate setup. Owner withdrew the RAM disk requirement. Keep existing scratch locations. Keep production and guest media unchanged. Verify equivalent membership, failure cases and actual write locations, then review all eight quality areas before acceptance.

The four independent consumer checks now configure minimal targets against the
repository sources in place. Only their drivers, generated build descriptions
and outputs live under the test build tree. Ninja records identify actual project
dependencies, with separate checks for the assembler and Linear. Hotkey header
probes and link maps remain independent. This checks real compiler and linker
inputs, not whether a physically incomplete checkout configures. Missing input
authorization and an explicitly forbidden Linear header both failed as expected.

S45 P2 verification on Windows with four public slots

- Full test run passed 217 units, 22 integration cases and 22 global checks in
  65.46 s including preparation. After tightening the two debug leaf checks,
  all 143 public cases passed again, including after removing the old copies.
- ReadDirectoryChangesW creation events in two clean warm observations dropped
  from 986 to 374 per run, directories from 148 to 62. Both runs removed 374
  files, with no net paths added. Times were 10.67 and 9.68 s against 10.62 and
  9.82 s previously. This measures directory events, not physical disk traffic.
- The 97 native cases created 11 files excluding CTest, down from 14. Storage
  read batching uses memory and failed lock probes no longer open real streams.
  Real stream, path, snapshot, layout mutation and configure tests retain disk
  access. In-memory ownership cases call the same rules as the file scanner.
- No product or ABI changes. Shared test support owns dependency inspection,
  each consumer declares its own providers. Test-only complexity increases
  for dependency inspection and bounded memory reads. Existing suite membership,
  owner boundaries and four-slot scheduling remain intact.

## S45 P3 public test filesystem review

Compare the same 143 public tests against P2 with four slots. Cover Types
layout, registration, KVM and Emulator scanners, both product consumers and
Storage. Pass only with the original cases and diagnostics, actual build
and file contracts, no production edits and complete repository delivery.
Track file creation separately from process-tree I/O and wall time.

### P3 delivery evidence

Baseline f0b3ee94, Windows x86 cached tree, four CTest slots. All four
measured runs passed the same 143 registered names. Windows directory
notifications count creation events, including files removed during the run.
Job object counters cover CTest and its children, including pipes and
cached access. They do not measure physical disk transfers.

| Per run | Before 1 | Before 2 | Final 1 | Final 2 |
| --- | ---: | ---: | ---: | ---: |
| File creations | 374 | 374 | 157 | 157 |
| Directory creations | 62 | 62 | 46 | 46 |
| Read operations | 44475 | 44758 | 36218 | 36426 |
| Write operations | 6129 | 6129 | 5377 | 5377 |
| Bytes read | 98017615 | 98031538 | 91619241 | 91623395 |
| Bytes written | 4231518 | 4231515 | 3301259 | 3301260 |
| Seconds | 11.60 | 11.20 | 9.48 | 9.12 |

- Performance and execution efficiency. Mean 11.40 to 9.30 seconds. First
  final run retired six obsolete KVM placeholders. The next created and
  deleted 157 files with zero net paths. No RAM disk or test result cache.
- Complexity and simplicity. Across the two changed C drivers, 11 functions,
  total 97 and peak 18 in medium fill unchanged, counting one per function
  plus branches, loops, cases, ternaries and short-circuit operators. The
  changed CMake scripts have 145 to 151 conditional and loop statements,
  including embedded scripts. Types peaks at 43 versus 38 for the file,
  including explicit missing-provider setup. This is a script count, not
  per-function CC. Git test delta across 19 files is +268/-327, production zero.
- Ownership and dependencies. Types checks use the production parsers, real
  signatures and empty filenames for missing-pair tests. Registration applies
  each label set to a real child and tests parent mutations. Both product
  consumers require the final illegal edge to fail configuration at the
  expected diagnostic. Real links still build. KVM and Emulator use the same
  in-memory ownership rules, retaining real cycle, directory, manifest and
  multi-file probes. No production or peer input changed.
- Correspondence and symmetry. Twelve scripts passed with fresh work roots.
  Registration and both product configurations also generated successfully
  with their last forbidden link replaced by a legal link in isolated checks.
  A prior forbidden-edge test failed when its injection was neutralized.
  The Storage boundary rejected a platform call in the first candidate.
  Reused the ordinary binary path instead. Five stale bytes test truncation
  by a four-byte write and EOF. The medium test reads larger blocks while
  still checking every byte and all write, flush and failure counts.
- Remaining cost. The 97 native cases create ten stream/path files plus
  three CTest files. The other 144 creations are verifier and tool fixtures,
  including real negative source trees for frozen scanners without an
  in-memory entry, layout failures and compiler/configure artifacts. The
  earlier estimate of fewer than 100 was not attained. No assertion was
  removed to reach a file count.
- Full delivery run 9403-24644. Cached builds 3.063 and 2.827 s, dual release
  2.098 s, public 10.169 s concurrent with global checks 12.631 s, App
  32.768 s. Technical wall time 59.888 s. Passed 217 units, 22 integrations
  including seven desktop and three native audio, and 22 checks. Both INIs
  unchanged. EXE SHA-256 62CCE57802523667E16A2CF6E1881B046226FCB4FACE103B942375E0267B931A
  and DLL SHA-256 9213A9525693EAA686B6B2E843B4889D5401B12774B3C4FABFC1A144337294FF
  matched both destinations.

## S45 P4 verifier review

Freeze the ee99e7a2 inventory. Measure manifest input, independent consumer
fingerprints, shared scanners, global checks, C-VID probes and delivery
hashes, then check the final candidate. Keep independent processes and
time-separated rechecks. Require equivalent valid and invalid cases, raw
template identity and a full repository delivery. Retain the original where
a candidate offers no net benefit. No product changes or persistent cache.

### P4 delivery evidence

1. The ten manifests cover 240 production-tree and 182 test-tree entries.
   Content reads fell from 844 to 422. Check byte length against file size
   and reject CR before hashing the string. The old checker accepted CRLF
   with an updated file hash. The permanent negative case rejects it.
   Isolated checks included LF, empty, semicolon, CR, NUL and changed bytes.
2. Four consumer probes had 471 input paths, 256 distinct across processes.
   Deduplication within each probe saves two Hotkey reads (2,102 bytes).
   Retain independent tool and source checks. Restoring timestamps after
   changing provider or tool bytes still invalidated the isolated probe.
3. Emulator, IBMPC Product and x86-debug reuse complete recursive listings.
   KVM's narrower list cannot substitute for portable tree discovery.
   Ten manifests plus three scanners interleaved on identical inputs took
   1.835/1.610/1.963 s before and 1.592/1.565/1.529 s after.
4. Retain the standalone boundary scan. Combining reads and enumeration
   took 2.678–3.002 s vs 2.584–2.615 s. Reusing include text also failed
   to improve consistently. Inactive source coverage, compiler resolution
   and document/configuration checks differ in scope.
5. Link 34 read-only C-VID templates in the fixture. Copy all three
   modified inputs, renderer and rule. Template copy bytes fell from
   6,123,713 to 355,911. Isolated seconds were 8.443/8.990/9.168 before
   and 7.744/8.305/8.876 after. Normal and forced EXDEV paths passed.
   All 74 source hashes, mtimes and link counts matched after cleanup.
   Output digests, no-op timestamps, regeneration, mutation, restoration,
   renderer failures, unresolved macros and local storage checks remain.
6. Delivery had 1,193 unique inputs in 1,193 paths. Removing existence
   probes took 192 vs 182 ms median over five runs. Retain current checks
   including rollback and drift detection across review, commit and push.
7. Same 143 L0 tests at four slots, ee99e7a2 vs candidate. Warm seconds
   8.46/7.93 vs 10.21/8.70/8.91 (first invalidation run 20.10 excluded).
   Mean job reads 36,224 to 34,858 and 91.63 to 88.80 MB. Writes 5,377
   to 5,381 and 3,301,260 to about 3,301,514 bytes. Job counters include
   pipes and cached I/O. Directory observation counted 157 creates and
   157 deletes on both sides. No physical disk or overall speedup claim.

Full run-13067-25732 took 61.26 s before Git. Cached builds 3.360/3.245 s,
dual publish 2.027 s with INIs unchanged. Tests 45.651 s including concurrent
L0 143 in 11.072 s and gates 22 in 13.136 s, then App 96 in 32.455 s.
All 217 unit, 22 integration and 22 gates passed including desktop 7 and
native audio 3. Both locations matched nxvm32.exe
F29DD9CF607A42A492530E339F7AC7D6AB1102D99A825EC78E6669D9123D5F9D
and softpc32.dll
A05D2012A41B7ED3250CD7646A5A72A90856CEB793E398D2A74797B4ABD116AC.

Quality review covers the timings above, unchanged product CC, checker
branch proxy 221 to 226 (file peak 33), unchanged component boundaries,
18 script/manifest files +81/-37, no new dependency or persistent cache,
matching source/test checks, isolated rejection of slower candidates and
consistent manifest rules. No product C/H, ABI or XP template change.

## S45 P5 I/O attribution

Audit only at 5a81c583. Freeze all public unit names from the Windows
x86 release tree. For every name measure its registered command in its
working directory with descendants in a private Windows Job. Reconcile
the set against CTest 4.4.1 at four slots, report the residual and classify
work as necessary, potentially reusable or unassigned. No production,
test, scheduling or gate edits. No product speed claim.

### Reconciliation

All four ordinary runs passed 143/143. First use after cleanup took 20.490 s
and 146,109 reads for 248,764,938 bytes. Warm runs took 10.404, 9.513 and
9.362 s with 34,753 / 34,849 / 34,914 operations and 88,811,743 /
88,826,217 / 88,811,903 bytes. Job counters include cached reads and pipes.
Two separate debug-event observations were interrupted after progress
stalled (one showed a 30 s consumer timeout). Exclude these perturbed runs.
The serial per-command replay passed all 143. Its difference from the warm
mean includes the CTest driver and run variation. No path attribution for
that residual or reconstruction of individual P4 operations is assumed.

| Role | Count | Read operations | Bytes |
| --- | ---: | ---: | ---: |
| Independent consumers | 4 | 19954 | 71601989 |
| Verifier self-tests and other contracts | 14 | 9919 | 8022375 |
| Manifests | 10 | 1439 | 2962753 |
| Corpus | 4 | 957 | 1539907 |
| Test Types boundaries | 5 | 888 | 1574848 |
| Test ownership | 5 | 833 | 1558884 |
| Lifetime wrappers | 4 | 77 | 42680 |
| Direct native tests | 97 | 262 | 1347630 |
| Replay | 143 | 34329 | 88651066 |
| Warm mean less replay | | 509.67 | 165555 |

### Findings and proposed order

1. CMake expanded trace of consumer.cmake showed 469 SHA inputs totaling
   67,647,840 bytes, 249 distinct resolved paths totaling 17,753,066.
   Each of four processes hashed CMake (13,469,264), GCC (2,542,094)
   and Ninja (409,614). Fixed-length loop probes comparing two and four
   iterations measured 3290, 622 and 102 additional reads per digest,
   respectively. The three tools explain roughly 16,056 operations.
   Four versus one pass cost 0.716 vs 0.219 s median serial in isolation.
   To save at most 49,262,916 bytes, evaluate computing these digests once
   per immutable toolchain per invocation. Require independent fallback
   and altered-tool rejection even with restored timestamps. Retain all
   four builds and their link, map and dependency checks. Avoid a persistent
   cache. If the suite cannot guarantee tool stability, keep revalidation.
   Other repeated fingerprint inputs account for just 631,858 bytes.
2. Trace found 64 inclusions of verify_test_boundaries.cmake by the Lib
   self-test. Evaluate one initialization per layer for pure content probes.
   Isolate mutable state and retain standalone CLI, diagnostic and real
   directory cases. Other negative suites merit the same distinction.
3. Emulator corpus and test boundaries overlap on 21 test C/H (314,755
   bytes). Verify equivalent platform assertions before removing any pass.
   Types and ownership each read 140 C/H (1,281,478 bytes per pass) with
   different rules. Reuse text only if both remain independently testable.
   Preserve separate manifest validation and legitimate real file tests.
4. Seven direct tests exercise storage, snapshot and debugger files.
   Storage medium verifies a 1,048,583 byte payload and overwrite edges.
   Retain this coverage. Extra process I/O is not necessarily test file I/O.
   The main opportunities are in verifier setup and fingerprints.

### Per-command job counters

| Registered name | Reads | Bytes |
| --- | ---: | ---: |
| `ibmpc-product.consumer-link` | 5685 | 19104826 |
| `kvm.session/frontend_link` | 5478 | 18379316 |
| `x86-debug.consumer-link` | 4628 | 17418207 |
| `emulator.consumer-link` | 4163 | 16699640 |
| `lib.test-boundaries-selftest` | 1534 | 1715453 |
| `emulator.verifier-negative` | 1594 | 1358039 |
| `kvm.corpus-selftest` | 1848 | 1330181 |
| `ibmpc-product.corpus-negative` | 1692 | 1210586 |
| `lib.storage/storage_medium` | 143 | 1059368 |
| `lib.types-layout-selftest` | 1227 | 978225 |
| `lib.test-manifest` | 309 | 625976 |
| `x86-debug.corpus-negative` | 923 | 594151 |
| `emulator.corpus` | 323 | 581126 |
| `x86-debug.corpus` | 255 | 581095 |
| `lib.test-types-boundary` | 309 | 551258 |
| `kvm.test-boundaries-selftest` | 638 | 547274 |
| `lib.test-boundaries` | 291 | 542993 |
| `x86-debug.manifest` | 157 | 514479 |
| `lib.manifest` | 301 | 426606 |
| `kvm.test-types-boundary` | 207 | 417608 |
| `kvm.test-boundaries` | 202 | 416910 |
| `kvm.test-manifest` | 164 | 403665 |
| `emulator.test-types-boundary` | 181 | 373429 |
| `emulator.test-boundaries` | 174 | 369590 |
| `emulator.test-manifest` | 132 | 351243 |
| `kvm.corpus` | 235 | 259981 |
| `kvm.manifest` | 148 | 229787 |
| `emulator.manifest` | 105 | 203280 |
| `x86-debug.test-types-boundary` | 101 | 139765 |
| `lib.test-types-boundary-selftest` | 177 | 137863 |
| `x86-debug.test-boundaries` | 88 | 136446 |
| `ibmpc-product.corpus` | 144 | 117705 |
| `lib.test-registration` | 139 | 100563 |
| `x86-debug.test-manifest` | 43 | 98942 |
| `ibmpc-product.test-boundaries` | 78 | 92945 |
| `ibmpc-product.test-types-boundary` | 90 | 92788 |
| `ibmpc-product.test-manifest` | 34 | 56959 |
| `ibmpc-product.manifest` | 46 | 51816 |
| `lib.window/win32/host` | 23 | 30690 |
| `lib.component-dag-relative-include` | 33 | 11746 |
| `lib.component-dag-forbidden-include` | 33 | 11740 |
| `lib.component-dag-unknown-include` | 33 | 11720 |
| `kvm.naming-forbidden` | 42 | 9452 |
| `lib.linux-build-contract` | 6 | 5382 |
| `kvm.console/kvm_shutdown_failure` | 22 | 4241 |
| `lib.console/win32/console_cancel` | 22 | 4218 |
| `kvm.window/kvm_input_admission` | 1 | 3948 |
| `kvm.window/kvm_frame_damage_mouse` | 1 | 3627 |
| `ibmpc-product.entry_policy` | 1 | 3599 |
| `kvm.window/kvm_window_capture_contract` | 1 | 3574 |
| `emulator.session/physical_key_identity` | 1 | 3536 |
| `lib.audio/pcm/stream` | 10 | 3531 |
| `emulator.session/session_monitor` | 1 | 3517 |
| `emulator.session/sync` | 1 | 3489 |
| `emulator.session/control_reconciler` | 1 | 3478 |
| `kvm.window/kvm_leaf_control_capacity` | 1 | 3477 |
| `kvm.console/kvm_console_retirement_barrier` | 1 | 3471 |
| `kvm.base/kvm_keyboard_lifetime` | 1 | 3468 |
| `lib.console-broker/broker_failure_output` | 1 | 3464 |
| `kvm.console/worker_unavailable` | 1 | 3459 |
| `kvm.base/input_delivery` | 1 | 3458 |
| `lib.console/win32/console_reader_failure` | 1 | 3456 |
| `lib.console/win32/console` | 1 | 3456 |
| `kvm.console/console_failure_output` | 1 | 3438 |
| `kvm.window/window_failure_output` | 1 | 3437 |
| `emulator.session/session_frame` | 1 | 3383 |
| `kvm.console/console_keyboard_lifetime` | 1 | 3382 |
| `kvm.window/window_keyboard_lifetime` | 1 | 3378 |
| `lib.console-broker/broker_blocking_gate` | 1 | 3360 |
| `kvm.window/component` | 1 | 3325 |
| `lib.base/keyboard_decode` | 1 | 3310 |
| `lib.storage/win32/file` | 1 | 3177 |
| `lib.base/sha256` | 1 | 3161 |
| `lib.storage/storage_read` | 1 | 3149 |
| `lib.storage/storage_utf8` | 6 | 3148 |
| `x86-debug.product/machine` | 5 | 3136 |
| `lib.storage/linux/file` | 1 | 3135 |
| `lib.storage/storage_file` | 12 | 3129 |
| `x86-debug.product/linear` | 1 | 2972 |
| `emulator.snapshot/snapshot` | 4 | 2970 |
| `kvm.window/geometry` | 1 | 2939 |
| `lib.storage/storage_failure_output` | 1 | 2925 |
| `emulator.session/session_queue_failure` | 1 | 2922 |
| `kvm.base/publisher` | 1 | 2909 |
| `emulator.product/machine` | 1 | 2907 |
| `x86-debug.product/output` | 1 | 2905 |
| `x86-debug.xasm32/xasm32_contract` | 1 | 2903 |
| `emulator.product/monitor` | 1 | 2898 |
| `kvm.base/text_cursor` | 1 | 2897 |
| `kvm.base/kvm_frame_lock` | 1 | 2897 |
| `emulator.session/reconciler` | 1 | 2891 |
| `kvm.session/session` | 1 | 2886 |
| `lib.base/win32/sync` | 1 | 2883 |
| `lib.audio/midi/win32/output` | 1 | 2878 |
| `emulator.machine/input_queue_mouse_fifo` | 1 | 2874 |
| `emulator.machine/input_queue_ownership` | 1 | 2872 |
| `kvm.base/frame_exchange` | 1 | 2871 |
| `ibmpc-product.command` | 1 | 2871 |
| `ibmpc-product.debug_result` | 1 | 2867 |
| `lib.types/types_contract` | 1 | 2861 |
| `lib.base/process_directory` | 1 | 2855 |
| `emulator.session/presentation_plan` | 1 | 2851 |
| `lib.base/linux/clock_failure` | 1 | 2845 |
| `emulator.product/composition` | 1 | 2843 |
| `emulator.session/presentation` | 1 | 2841 |
| `emulator.session/control_state_matrix` | 1 | 2839 |
| `lib.base/win32/clock_failure` | 1 | 2836 |
| `kvm.base/kvm_component_contract` | 1 | 2833 |
| `lib.window/win32/modifier_state` | 1 | 2831 |
| `lib.window/linux/component` | 1 | 2829 |
| `kvm.base/kvm_mailbox_selection` | 1 | 2825 |
| `lib.console/console_blocking_gate` | 1 | 2820 |
| `kvm.base/text_frame_contract` | 1 | 2819 |
| `lib.console-broker/console_broker` | 1 | 2818 |
| `lib.base/clock` | 1 | 2811 |
| `lib.console/lib_console_event_gate` | 1 | 2804 |
| `x86-debug.xasm32/xasm32` | 1 | 2800 |
| `lib.audio/midi/midi_output` | 1 | 2796 |
| `lib.base/base_text` | 1 | 2789 |
| `lib.base/linux/sync` | 1 | 2766 |
| `x86-debug.xasm32/xasm32_bounds` | 1 | 2761 |
| `emulator.machine/input_queue_capacity` | 1 | 2758 |
| `lib.base/linux/keyboard_decode` | 1 | 2756 |
| `emulator.machine/machine_wait` | 1 | 2756 |
| `lib.base/win32/keyboard_layout` | 1 | 2743 |
| `lib.base/win32/process_directory` | 1 | 2741 |
| `kvm.base/kvm_frame_copy` | 1 | 2735 |
| `lib.base/win32/keyboard_decode` | 1 | 2733 |
| `lib.audio/pcm/win32/stream` | 1 | 2723 |
| `lib.storage/storage_position` | 1 | 2720 |
| `lib.audio/pcm/linux/stream` | 1 | 2717 |
| `lib.console/linux/console` | 1 | 2713 |
| `emulator.control/control` | 1 | 2713 |
| `lib.ini/ini` | 1 | 2703 |
| `x86-debug.product/access` | 1 | 2699 |
| `ibmpc-product.floppy` | 1 | 2698 |
| `lib.console/lib_console` | 1 | 2697 |
| `lib.audio/midi/linux/output` | 1 | 2695 |
| `ibmpc-product.hotkey` | 1 | 2695 |
| `lib.base/sync` | 1 | 2692 |
| `lib.base/linux/process_directory` | 1 | 2681 |
| `kvm.base/hotkey_policy` | 1 | 2680 |
| `ibmpc-product.entry` | 1 | 2679 |

## S45 P6 through P11

Use the P5 inventory as the finite ledger. Evaluate Lib boundary initialization,
other corpus negatives, Types and ownership text reuse, Emulator overlap and
consumer tool hashes in order. Adopt only measured wins preserving standalone
diagnostics, drift detection and all 143 tests. Otherwise retain and document
the constraint. P11 compares job counters and timings before full delivery.

### Isolated decisions

- P6 group the Lib ownership examples by layer. The verifier loads six
  times including the owner pass, down from 64. Expanded assertion
  multisets matched (154 with owner, 65 without), including CLI rejection.
  Six interleaved samples gave median 0.517 to 0.288 s and job counters
  1,534 to 223 reads, 1,715,476 to 226,251 bytes. Use registered forward
  slash paths in manual CMake probes to avoid CMP0219 backslash parsing.
- P7 load each package's rules once and call the same scoped directory
  check from script mode and fixture tests. Five sets retained 257/64/177/
  22/44 diagnostic calls and four real CLI acceptance/rejection pairs.
  Three KVM text probes now use the existing in-memory rule. Interleaved
  per-case medians summed to 3.805 vs 3.408 s (CPU 3.297 vs 2.992 s).
  An earlier noisy grouped pass was 3.06 vs 3.63 s. Reads 6,693 to 2,051
  and bytes 5,028,799 to 1,363,142. Synchronize Lib test support with
  both PC package self-tests.
- P8 retain ten independent checks. One traversal reached both rules for
  75/30/21/7/7 files. The first merged variant reduced reads 1,721 to 1,193
  and bytes 3,133,732 to 1,851,260 but slowed four-slot execution. Without
  a switch, paired group medians were 1.076 vs 1.288 s. Avoid special
  treatment for small packages.
- P9 the Emulator test boundary already calls the same include and portable
  checks on 21 files. Remove the redundant registration argument, retain
  the standalone test-root option. Both routes matched a valid include and
  five rejections (platform symbol, native type, private platform header,
  Windows header and computed include). Median 0.769 to 0.613 s, 323 to
  214 reads and 581,126 to 266,371 bytes.
- P10 reject sharing unchecked tool digests. Four isolated fingerprint
  phases with actual providers took 1.022 vs 0.432 s median excluding
  digest setup. One shared pass would still read 16.42 MB. With the same
  path, size and restored timestamp, the original invalidated on replacement
  and restoration, while the candidate reused the old stamp on both.
  Checking again at suite end also misses a transient swap. Keep independent
  checks without introducing a locking service or persistent cache.

### P11 verification and eight-area review

Identical ordered CTest inventory, four slots, 143/143 on each run.
Windows Job logical counters include pipes and cached I/O. Compare
5a81c583 with the coordinated candidate after one invalidation run
(16.295 s, 90,915 reads, 212,047,972 bytes). No physical disk claim.

| Warm sample | Seconds | Reads | Read bytes | Writes | Write bytes |
| --- | ---: | ---: | ---: | ---: | ---: |
| Before 1 | 8.912 | 34650 | 88811975 | 5392 | 3344369 |
| Before 2 | 9.332 | 35221 | 88824394 | 5392 | 3344368 |
| Before 3 | 7.611 | 35063 | 88824233 | 5392 | 3344387 |
| After 1 | 8.287 | 28491 | 83348495 | 5328 | 3336838 |
| After 2 | 8.497 | 28491 | 83353473 | 5328 | 3336848 |
| After 3 | 8.574 | 28445 | 83352878 | 5328 | 3336846 |

1. Performance. Mean 8.618 to 8.453 s, within variation. Seven affected
   commands replayed separately dropped 8,550 to 2,488 reads and 7,326,040
   to 1,856,777 bytes. That single serial replay took 2.971 vs 4.278 s,
   so the I/O gain is clearer than the timing effect.
2. Complexity. No runtime CC change. Script branch/loop statement counts
   (if/elseif/while/foreach) across touched source gates 123 to 127
   (file peak 40 to 41), tests 82 to 87 (peak 20). Four CLI entry guards
   and layer-specific fixture selection replace repeated initialization.
3. Boundaries. Consumer and platform authorities remain separate. Files
   under src are CMake verifiers and digests only.
4. Size. git diff --numstat excluding manifests, assets and documentation
   gives four verifier scripts +274/-250 (+50/-26 ignoring whitespace),
   eight test scripts +85/-81. Product C/H and mirror delta zero.
5. Dependencies. No added tool, cache, shared mutable owner or runtime edge.
6. Correspondence. Identical registration, diagnostic cases and standalone
   command coverage. Product behavior remains frozen.
7. Execution. Qualify the combined candidate once. Retain parallel scans
   and independent tool checks where isolation disproved a safe speedup.
8. Symmetry. All four corpus checkers expose owner-prefixed scoped checks
   and the same script entry condition. Lib owns shared fixture mechanics.

Full run-17786-25147 took 68.124 s before Git. Builds 3.503/2.891 s
(Dec 30 2026 21:25:08 and 21:25:12), publish 2.110 s. Tests 53.112 s.
Concurrent L0 143 in 21.788 s, checks 22 in 14.729 s and App 96 in
38.326 s after checks. All 217 unit, 22 integration and 22 gates passed
including seven desktop and three native audio. The standalone warm results
do not imply faster full delivery. INIs unchanged and both releases matched
nxvm32.exe A63219D5242A907A1783823FB2FF523BCD384DF50979CF528B5E4502FBAF74B6
and softpc32.dll 4D9193A2608DE1B1D33C13DC306CDD2E79DFD4D90AB9C697EBB54CE7829A42B4.

## S45 P12 consumer inputs

The owner retired P10's same-path tool replacement requirement. Audit all
five public test packages for tool hashing and all four independent build
callers. Retain configuration identity, source edits with old timestamps,
real builds and dependency checks. Compare four-slot L0 job counters for
the same 143 names and qualify the final candidate.

### P12 measurements and review

Only test/lib/support/consumer.cmake hashed tool binaries. Its four callers
also supplied Ninja as an extra file. Remove those arguments and the
absolute launcher special case. The existing key records CMake path/version,
compiler, launcher, Ninja and environment. Tool bytes under an unchanged
selection no longer independently force a rebuild. There is no new cache,
API, shared state or dependency. Manifest, CRLF negative fixture and Base
SHA tests have separate purposes and stay intact.

Isolated stamp checks reused unchanged input and ignored same-path tool
replacements. Provider, generated source and driver edits with restored
mtimes, compiler/launcher/Ninja selection and CFLAGS changes invalidated.
CMake expanded trace retained 145/37/44/231 file hashes across KVM,
Emulator, x86-debug and IBMPC Product respectively, zero executables.
All four real builds, target graph and dependency probes remain registered.

| Four-slot L0 | Seconds | Job reads | Logical bytes |
| --- | ---: | ---: | ---: |
| Before refresh | 16.392 | 140056 | 243166431 |
| Before warm 1 | 8.575 | 28809 | 83333457 |
| Before warm 2 | 9.255 | 28581 | 83357649 |
| Before warm 3 | 8.932 | 28821 | 83340200 |
| After refresh | 17.965 | 124112 | 177557926 |
| After warm 1 | 8.611 | 12581 | 17660485 |
| After warm 2 | 9.274 | 12625 | 17700631 |
| After warm 3 | 9.046 | 12597 | 17685694 |

Identical 143/143 in every run. Mean warm time 8.921 to 8.977 s.
Logical I/O including pipes and cached data fell 56% by count and 79%
by volume. Writes stayed at 5,328 operations. No wall-time speedup claim.
Eight-area review found two fewer conditional branches, five test scripts
+6/-13 excluding manifests, identical inward ownership across four callers,
unchanged source-to-test coverage and no production, ABI or mirror changes.
The build entry retains tool discovery and CMake/CTest version checks.

Full run-19331-30103 passed 217 units, 22 integration and 22 gates.
Technical wall time 63.155 s. Two builds (21:33:01 and 21:33:05) took
3.553 and 3.387 s, publish 2.169 s and test wall time 46.835 s with L0
20.004 s concurrent with verification. Seven desktop and three native audio
cases passed. Both destinations preserved INIs and matched SHA-256
nxvm32.exe 3DB91403EE0039B20BF58E541808E585590877D0F9DC7824BD5864FA58788CF8
and softpc32.dll 5C4AA9A4CF6DF6F0CFC8701B0FBF52850199F89F2CD18D84AFDC78A6D610F668.

## S45 P13 host composition import

Compare all ten shared roots, exe-nxvm and the ABI at NXVM T623 S6
(7f074454db to 02a2b3b610). Import its product and host changes, keep
local verifier improvements and reconcile manifests. Exercise the new
host-owned configuration, SoftPC launch, teardown, error paths, service
boundary and full suite. Keep NXVM read-only and preserve both INIs.

### P13 results

ABI 0.5.623.6 replaces 0.5.620.7. Deploy the pair together. Of 24
upstream paths changed in scope, 19 match including one deletion.
The two IBMPC Product verifiers and their manifests retain local
in-memory checks. Host product.c uses the public os_window_interface.h
instead of reaching into Lib Types Win32. Also synchronized the host
test registration for presentation. No wholesale replacement of earlier
local test I/O work. All shared production C/H match the S6 pin.

The host owns common options, presentation and the first prompt.
The DLL interprets only its section, resolves paths from the supplied
directory and lends its command and hotkey contexts for synchronous run.
The machine driver replaces the redundant binding wrapper. No extra
thread, persistent state or dual ABI. The DLL drops four service imports.
The host test verifies startup choices and the loader checks the banner.
The shutdown integration driver alone may include the host product
interface. It now exercises the real host and backend with display faults.
The old command assertion expecting a DLL opener failed as expected,
now checks its absence. The platform gate caught the private include.
Both checks passed on rerun. No XP, firmware or user INI edits.

Eight-area review: no runtime speed claim or new hot loop. Changed C/H
lines 1022 to 1029 production and 2264 to 2266 tests. Raw decision tokens
(if, while, for, case, logical operators, ternary) 160 to 170 and 321 to
294 respectively, a branch proxy only. Host callbacks concentrate policy
at one boundary. Removed duplicate UI options, startup and binding glue.
Class B supplies commands without calling Product run. Tests follow
the new owners. Full run-23935-13773 took 58.90 s including build 2.93,
rebuild 2.82 and publication 2.00 s. All 262 passed (143 shared, 22 gates,
97 app including seven desktop and three native audio). Host names and
ABI match upstream. Both destinations matched SHA-256 for nxvm32.exe
1893D0A13B273C2480A4D2388AABEDBA64723BC562D0E7091F2004194CAB2CE1
and softpc32.dll
D60FE6A773D3462E558C7E4E8B76A29546A9CB66A962BBFC65C244EFE0DB6E2C.

Staging the two removed headers changed the indexed verification input
list. Review rejected reuse of the first run. Final run-24343-13835
passed 262/262 in 57.48 s (L0 9.01 s, checks 11.63 s, app 32.12 s,
75 local units and 22 integrations). Final publication SHA-256 in both
directories for nxvm32.exe and softpc32.dll respectively:
68A798FE7A9D765F9475117E1C065BF57A28DAE32DFD94432C6CF77D94786C6D
and 3842D2E742305F7F2CED8245C4AAE1C57D2EB72DB873102DF51860A73C70B065.

## S45 P14 through P21

After P13 acceptance, isolate Lib Types and KVM boundary initialization,
move text-only diagnostic cases into memory, evaluate shared vocabulary
and ownership reads, narrow independent consumer invalidation and measure
Ninja dependency reporting. Remove duplicate checks only where a real
caller already enforces the invariant. Retain file discovery, independent
imports, same-mtime changes, native tests and all 143 registrations.
Compare four-slot jobs and direct traces before full delivery. No product
logic, external checkout, new cache or runtime dependency changes.

### P14 through P21 results and Corpus decision

The five source and test pairs in this delivery define the frozen Corpus
baseline. No production or test C/H, platform implementation, ABI, XP
mirror, CPU profile or CTest registration changed. Keep separate processes,
including three vocabulary consumers per package. A global property holds
one alias pattern per process. Those fifteen processes legitimately read
27 headers each (47,099 bytes each set). These are explicit script inputs,
not physical disk transactions. No shared cache or generated index.

P14 initializes the Lib scanners once, checks header snippets in memory
and collects both Base provider lists in one pass. The full layout check
and CLI rejection still run. Two isolated intentionally wrong expectations
for the umbrella and Windows header cases failed at the diagnostic matcher.
Functions scope rejection returns so a macro cannot skip that comparison.
P15 feeds KVM test ownership cases to the same rules as real files. It
retains files for actual include lookup, target configuration and fixtures.
P16 separates build text checks from discovery in the three outer packages
and keeps nested, CLI, unowned paths and CRLF probes. KVM checks a forbidden
link in a nested session build description as well as at its root.

P17 shares build text between graph, layout and portability checks and
reuses C tokens within the same scan. Include spelling, action strings
and checks operating on stripped C have different lexical requirements.
P18 keeps process isolation, per-test timeouts and four-slot CTest. Joining
ten checks into five had medians 1.346 and 1.438 seconds respectively.
P19 limits fingerprints to provider code, actual configuration, driver
and header inputs. With original timestamps restored, changing Hotkey
invalidated its consumer and unrelated MIDI did not. A raw digest of
generated CRLF against LF caused warm recompiles in a rejected candidate.
Compare configured text and reuse its digest. Keep raw provider hashes.
All four warm Ninja consumers reported no work.
P20 retains Ninja deps and link maps. Substituting inputs missed compiler
headers (11 x86-debug, 53 KVM, 49 IBMPC Product and 7 Emulator).
P21 reconciles original registrations, release hashes and measured work.

| Isolated script, three runs per side | Job reads before / after | Median seconds before / after |
| --- | ---: | ---: |
| Lib Types layout self-test | 1227 / 304 | 0.718 / 0.589 |
| KVM test boundaries self-test | 535 / 160 | 0.447 / 0.358 |
| KVM corpus | 235 / 229 | 0.558 / 0.576 |
| KVM corpus self-test | 248 / 174 | 0.680 / 0.528 |
| Emulator verifier negative | 765 / 529 | 1.698 / 1.087 |
| x86-debug corpus negative | 230 / 192 | 0.298 / 0.237 |
| IBMPC Product corpus negative | 275 / 193 | 0.396 / 0.286 |

Development samples compare isolated revisions. Minor diagnostic and
scope changes followed. Do not infer a guest workload improvement.

Final expanded CMake trace across 39 source-reading L0 script registrations
found 1628 explicit READ, STRINGS or SHA256 operations on 431 distinct
shared paths. No shared path repeated within a traced process. Excludes
CMake loading its own scripts, nested processes, compiler activity and
generated fixtures. The other script entries exercise three DAG subprocess
failures and four lifetime cases. All seven passed in the full suite.

For a matched comparison, replayed the same 143 CTest registrations,
properties and binaries against isolated scripts from 169113c4 and the
final candidate. Used separate working directories for script fixtures.
Excluded first setup (different initial cache states). All ten runs
passed. Four warm samples per side in ABBA order starting with candidate.
Windows Job totals include child processes and pipes, not physical I/O.

| Version | Seconds | Mean reads | Mean bytes read | Mean writes |
| --- | --- | ---: | ---: | ---: |
| P13 | 8.7372, 9.0559, 8.7377, 8.5782 | 12615.75 | 17514785 | 5345 |
| P21 | 8.4387, 8.3317, 8.5733, 8.5169 | 10535.75 | 15610630 | 5235 |

Mean reads fell 16.5 percent and logical bytes 10.9 percent. Median
elapsed fell from 8.737 to 8.478 seconds. Shared host variability matters.
The earlier non-interleaved warm trial averaged 9.55 seconds against
8.70 earlier. Treat elapsed improvement as indicative only.

Eight-area review covers the verification workload above. Runtime code
and guest load are unaffected. Across touched CMake files the source
scripts grew 1344 to 1358 lines and tests shrank 1708 to 1694. The
repository caller stays 767. Static CMake decision estimate counts one
per script and function or macro plus line-leading if, elseif, while
and foreach, including embedded probes. Totals 304 to 312, 250 to 251
and 122 unchanged. Peaks remain 26 for lib_check_source, 42 for the
Types test script and 52 for the repository script. Eleven more callable
blocks separate discovery from reusable checks, with two fewer decision
sites overall. No product state, new target, external dependency or
cross-process cache. Each provider keeps its edge rules, with the same
shared lexical and portable checks. Native signature sets are checked
together and each host selects its own list. Linux was not compiled.
All ten manifests and existing test identities remain enforced.

Full run-128-16200 took 73.80 seconds with cached builds 3.504 and
3.565, publish 2.333, L0 22.945 including consumer rebuilds in the
delivery environment, gates 16.378 and application 40.773 seconds.
Parallel stages overlap. Passed 143 shared and 75 product units, 22
gates and 22 integrations including seven desktop and three native
audio. Both release locations rejected stale stamps, preserved their
INIs and matched the new pair. SHA-256 for nxvm32.exe and softpc32.dll
respectively was
1D0D1355932300CE2D04819BB2CE3B0423091F16BBAE061BBB51617F02B3D6CC
and 85C91841834228E35C5C210508569B9B56496A8A54EEA5B2133A110F6A295FBD.

### S45 P22 verification ownership

From 8c78bdfe, assign each identical positive check to one phase per
invocation. Reuse actual Lib configuration outputs. Keep hot and standalone
verification without relying on a prior run. Preserve fixture probes,
distinct assertions, native consumers, drift checks and registration.
Exercise fresh and hot paths and qualify globally. Freeze test/lib again
after verification. No changes to shared production code or guest media.

The audit covered all five shared packages, host, backend, both CPU builds,
test registration, packaging, publication and handoff. The full Ninja graph
does not run the standalone manifest, corpus, services or Types layout
scripts as build commands. Keep service import checks on linked images,
embedded firmware checks, C-VID mutation and regeneration cases, and unique
CTest invocation checks. They exercise different inputs or assertions from
source ownership, firmware input hashes, generation and label selection.

| Execution | Real Base check | Result |
| --- | --- | --- |
| Full run-3504-21700 | configure | 262/262 in 59.63 s |
| Hot L0 run-3730-9676 | Lib layout self-test | 143 units and 22 gates in 14.92 s |
| Hot L1 run-3779-7062 | standalone source boundary | 75 units and 22 gates in 21.79 s |

The generated boundary command received the covered argument once, once
and zero times respectively. CMake tracing counted zero real Types and
Base calls in the configured self-test and one each without configuration.
An incorrect Linux list failed with Wrong Base sources for linux. Independent
test/lib configuration passed both layout and manifest tests. Mutable
provider fixtures and signature failures still run on both paths.

Eight-area review

- Performance. Configure 2.435 s, cached builds 3.293 and 3.052 s, dual
  publish 1.185 s. L0 9.622 s overlapped preparation and 22 gates (13.364 s).
  L1 and L2 ran in 32.620 s. Single samples give no guest speed claim.
- Complexity. Across changed scripts, line-leading if, elseif and loop
  sites went from 317 to 324. This is a branch count. Production CC is unchanged.
- Boundaries. Configuration supplies both platform lists. Only test/lib
  configuration, self-test and manifest changed inside the shared tree.
- Size. Build, verifier, test and manifest changes total +68/-33 lines.
  No production source change. Plan once per invocation.
- Dependencies. Each link checks its own pair. Reuse the final timestamp
  and candidate digests, eliminating four CMake launches and four candidate
  hash reads on full delivery. Staging rejects an incorrect digest before
  replacement. Both destinations, INIs, rollback and drift remain covered.
- Correspondence. All 218 units and 22 integrations retained. Owner selection
  and failed staging have permanent cases. No additional test executable.
- Efficiency. Hot runs exercised different selections with no rebuild.
  No persistent skip flags or new cache. Handoff verifies later changes.
- Consistency. Both platforms and release destinations use the same rules.
  Direct entry points retain their own checks. Shared directories refrozen.

### S45 P23 independent consumer cold cost

Research only at 3aef6eed. No implementation approved. Run the four real
CTest commands separately in clean work directories, retaining the source
tree, binaries and shared ccache 4.13.6. Count child processes with a
Windows Job and classify calls using individual CCACHE_STATSLOG files.
Logical transfers include pipes, buffered data and instrumentation.
Cold means new probe paths, not a cleared compiler cache or a cold OS.

| Probe | New path s | Direct / preprocessed / miss | Read / write MB | Same path rebuild s | No change s |
| --- | ---: | --- | --- | ---: | ---: |
| KVM | 24.988 | 0 / 28 / 13 | 393.49 / 37.44 | 9.286 | 2.637 |
| Emulator | 3.314 | 2 / 0 / 0 | 12.07 / 1.09 | 3.354 | 0.294 |
| x86-debug | 7.146 | 6 / 0 / 0 | 26.88 / 4.04 | 4.727 | 1.087 |
| IBMPC | 16.246 | 0 / 17 / 6 | 173.81 / 16.87 | 7.563 | 2.675 |

Serial totals 51.694, 24.930 and 6.693 s. Moving aside just the four
provider build trees retained the negative projects. All 72 direct hits
on rebuild. No compiler launcher calls on unchanged runs. New paths cost
176745 reads and 142274 writes, 606.25 and 59.44 MB. Unchanged cost
3473 and 1750 operations, 5.22 and 0.88 MB. These are separate samples,
not additive parts of concurrent elapsed time.

- Six fresh configurations replayed separately took 13.754 s, 133719
  reads and 123102 writes (40.20 and 5.47 MB). These include the two
  expected link-edge rejections. Empty Ninja projects with NONE and C
  took 0.247 and 2.291 s, respectively 27 and 20503 writes. Reconfiguring
  the latter took 0.323 s and 27 writes. Compiler discovery dominates
  operation counts. It does not account for most read bytes.
- Actual objects 41/2/6/23, not all 112 declared edges. Of 72 calls,
  70 share paths with the main graph. 55 unique sources, 17 shared across
  probes (10 Lib Base, six KVM Base and Monitor). Only frontend.c and
  actual.c are new. Seven IBMPC syntax-only checks bypass the launcher.
- KVM missed on 13 Win32 providers. IBMPC missed on five Win32 providers
  and actual.c. GCC preprocessing of Win32 clock differed only in generated
  header path markers between roots. Neutral sync was identical. The
  existing KVM base covers the generated project but not its sibling build.
  IBMPC inherits no base in this environment.
- In scratch only, set CCACHE_BASEDIR to each KVM and IBMPC probe's common
  work root. The first pair still missed 13 and 6 times. A second pair
  at new paths hit directly 41/41 and 23/23. Ninja recorded relative
  generated header and frontend paths. Existing dependency checks passed.

| Four-slot L0 in new directories | Passed | Seconds | Reads / writes | Read / write MB | Direct / preprocessed / miss |
| --- | --- | ---: | --- | --- | --- |
| Current | 143/143 | 39.851 | 183915 / 145729 | 616.46 / 61.91 | 8 / 45 / 19 |
| Scratch after seeding relative keys | 143/143 | 20.307 | 165713 / 134174 | 187.91 / 15.12 | 72 / 0 / 0 |

Single paired observation, not a stable speed guarantee. KVM 23.45 to
9.46 s, IBMPC 16.56 to 10.34 s. No claim for empty caches, unchanged
work trees, full delivery time or guest throughput.

Main graph reuse experiment: relink the same frontend object with the
eight main archives in the original order. Link 0.444 s and all eight
archives contributed members in the map. All 40 object payloads matched
by archive order although archive files differed. Other 30 shared-source
calls have different flags and includes. Reuse cannot prove console-only,
runtime-off, assembler-only or command-off configuration, actual header
closure and forbidden target absence. Keep independent graphs. Prefer
the local path correction first. Before adoption test path relocation,
changed headers and restored timestamps, direct builds without ccache,
dependency output, independent import and rollback. Preserve both negative
configurations. Measure their C initialization separately before redesign.
No new permanent cache or provider state. No production, test or gate
changes, no complexity or ABI change. All shared roots remain frozen.

### P23 follow-up on proportionate coverage

The owner accepts narrower checks where they cover the intended risk.
This follow-up at 3aef6eed evaluates P24 through P27 options in scratch
only. The shared tree remains frozen.

- For the two link policy negatives, configure a NONE-language driver
  including the real test registrations in a child and the existing
  diagnostic cases. Both reached their final expected failures, xasm32
  to emulator/machine and ibmpc-product to lib/base. Fresh setup took
  0.617 and 0.220 s, 469 reads and 66 writes combined. The earlier two
  C projects took 4.511 s and 40996 writes. Four positive minimal projects
  with NONE instead failed during generation for unknown linker language.
  Do not accept that error as successful validation.
- Taking out four consumer tests leaves 139 cases. First sample 13.500 s
  and subsequent 5.087, 4.618 and 4.577 s. Dropping them without checking
  their distinct assertions would also drop the two negative controls.
- Build only the two dedicated C drivers against the existing main archives.
  The KVM front end linked in 0.797 s with all eight archive contributions.
  The IBMPC actual policy compiled and linked in 1.346 s, passed the map
  exclusions and ran successfully. Those costs are outside CTest.
- Replay the 139 original registrations plus the two real link rejection
  checks and the policy executable in four slots. First 6.253 s, then
  5.851, 5.837 and 5.851 s. A separate fresh fixture directory passed
  142/142 in 5.869 s with 7375 reads (10599082 bytes) and 3502 writes
  (2587001 bytes). Job counts include pipes. Existing program binaries,
  OS and build caches were warm. The three scratch additions do not model
  final owner labels, registration checks or cost tuning. No delivery claim.
- Prefer main graph drivers for everyday testing. Retain real negative
  controls and move independent public header checks to ordinary build
  dependencies. The scratch timing excludes these header checks. Keep
  optional build switches under separate standalone qualification if
  required. Daily tests would no longer exercise isolated provider builds,
  exact Ninja header closure, the independent chords map or OFF-specific
  compilation. No product changes, new persistent cache or release.

### S45 P24 through P27 shared test delivery

Owner approved proportionate coverage after P23. Global qualification
from 3aef6eed. Only the five shared test roots and CI changed alongside
governance and the normal release pair. No production source, XP, ABI,
product configuration or guest media changes.

P24 checks configured KVM links and moves the minimal frontend into the
Emulator Session tests, the owner allowed to combine Console Broker and
KVM Session. The GNU link map must extract all eight libraries. No GUI is
started. The existing Monitor unit owns Monitor behavior. P25 registers
the real policy driver alongside the chords test. The main GNU build checks
both maps and seven independent public header closures. GCC dependency
files feed both Ninja and the checks directly. Adding a Command include
to the exported Hotkey header failed the closure rule. Restoring it passed,
then Ninja had no work. P26 removes the independent builder, tool and path
keys, and per-consumer stamps. The two negative projects enable no compiler,
use real registration and require both the marker and the expected failure.
An exact support path and a near-name rejection cover the new shared checker.

P27 compared clean exports containing only the ten directories in the same
location. GNU x86 Release, Ninja, retained ccache, four CTest slots, first
test run per fresh binary tree and three unchanged repeats. Windows Job
logical counts include child processes and pipes. Builds excluded from
the following table. Each run passed 146/146. The importing repository
owns three of those checks globally, leaving 143 in embedded L0.

| Export | Seconds | Reads | Read MB | Writes | Write MB |
| --- | ---: | ---: | ---: | ---: | ---: |
| Before first | 40.552 | 186865 | 634.73 | 147018 | 66.07 |
| After first | 9.667 | 8878 | 13.19 | 3575 | 2.60 |
| Before repeats | 7.377 / 7.000 / 7.200 | 12087 | 17.96 | 5280 | 3.29 |
| After repeats | 5.071 / 5.027 / 5.114 | 8958 | 13.52 | 3507 | 2.40 |

Counts and MB for repeats are means. First configuration and build took
5.385 + 40.347 s before and 3.657 + 18.473 s after. Cache warming favors
the later build. Do not infer a compiler speedup. Daily CTest no longer
recompiles providers. Separate CI checks retain optional configurations.
Local GNU probes confirmed KVM console-only, Monitor without Runtime,
xasm32 and linear without Product and a no-Debug export building Hotkey
and Floppy. No hosted MSVC run. Four checks replaced four. The previous
per-consumer Ninja input scan and isolated runtime binaries are retired.

Eight-area review covers elapsed time above, control flow, boundaries,
size, inward links, test correspondence, execution efficiency and peer
symmetry. Across changed C and CMake tests, 1266 to 984 lines and 156 to
127 line-leading decisions or loops including embedded examples. Peak
file count 48 unchanged. This is a script proxy, production CC unchanged.
One owner per link check, one rejection runner and no new cache state.

Full run-10434-23290 passed 22 gates, 218 units and 22 integrations
including seven desktop and three native audio, both CPU profiles. Cached
builds 3.921 and 2.687 s, publication 1.011 s. Embedded L0 5.647 s overlapped
gates 11.061 s, application 38.004 s, tests 49.129 s. Technical wall
71.436 s versus P22 59.634 s. Inventory 7.817 s was not reproduced in three
direct listings (0.169, 0.129, 0.153 s). No full delivery speedup claim.
Both INIs preserved. Both published SHA-256 pairs matched.

- nxvm32.exe B628C910E2FBF6354D23E44A597F15B6A6CB1A5561206CB8B74FB868C02ABA88
- softpc32.dll 8B6BC23DD39BA419FECA39D2DB3C91054256ABE969CEF7128288AA497B7FA4F4

Review after staging deletions changed the Git input list and invalidated
the first run for handoff. Requalified the staged inputs in run-11002-25737.
262/262 passed in 54.986 s (inventory 0.373, L0 5.790, gates 10.979,
application 31.658 s). The second pair supersedes the previous release.

- nxvm32.exe 427DAA74B625B6D0745C96D2782837264D68D2187B461ECD36255BCC4CE5D073
- softpc32.dll E7206631CAFA893A6DE604C922020D6A30345A99C511502EC7C1EDA82A81BC23

### S45 P28 remove the artificial frontend and narrow policy tests

At 2b34c6cc the owner authorized retiring the dedicated frontend program,
its map assertion and CI entry. Keep configured KVM dependency checks
and the product integration. The chords unit owns paused Alt+Tab and
injection failures. Policy owns exact registration status, malformed
identifiers, modifiers and release behavior, help table, extensions and
pause/resume. Entry keeps configuration rejection, callback integration
and rendered help. Each link probe now exercises package mapping directly
before a real registration failure. Keep an indirect alias in Debug,
the Machine-only Lib exception boundary and the PC Session alias.
No new verification framework, compilation cache or runtime state.

Eight-area review. The five focused checks passed. The standalone
ten-directory export passed 145/145 on four runs using the P27 method.
First 9.394 s, 8722 reads (12.64 MB), 3557 writes (2.60 MB). Warm
5.327 / 4.925 / 5.105 s, mean 8823 reads (13.03 MB) and 3489 writes
(2.40 MB). P28 alone has no demonstrated warm speed benefit over P27.
From 3aef6eed the changed C and CMake test files fell from 1435 to
1092 lines. Line-leading branch and loop sites fell from 188 to 152.
Production CC, interfaces and guest behavior unchanged. Test tree
including manifests and documentation +204/-551 across 24 paths.
Removed the stale generated probe trees and dedicated frontend outputs.
No hosted CI or physical disk measurement.

Global run-11887-22203 passed 261/261 in 53.682 s before Git. Configure
2.185, consecutive cached builds 2.657 and 2.665, dual publication
0.822 and tests 42.392 s. Embedded L0 142 in 5.098 s, 22 gates in
10.266 s, 75 nonshared units and 22 integrations in 32.060 s including
the real kvm_frontend_smoke (0.87 s). Both CPU profiles and native
resource classes retained, both INIs unchanged. Matching SHA-256 pairs

- nxvm32.exe 59F30A2D3D8168932E570E731F0CE21E484A2CA3F902BFFD6A951B7B86F253AE
- softpc32.dll 66E012B25939869979FA3C5561268C4BC7BFECA2CDA4B2EF3FD97D65D9B0C5B7

## Closure at 67da0f8a

Owner accepted S45 through P28. T107 remains open.

审计最新公共十组件看看是否可以原样导入 然后导入exe-nxum，并且开始按照你的路线适配实现重构。授权整轮推进并同步规范。现有的softpc.ini不用保留了，直接给我转换成新的nxvm.ini。P2 我的目标是：非文件系统的单元测试，输入输出应当使用内存而不是文件系统；文件系统的单元测试也应当删减不必要的文件读写。对；然后，文件系统的真实操作，全部使用ramdisk，不要写入我的真实本地磁盘。准入新P任务治理。后续修订：算了别搞RAM盘了，就和现在一致。真要验证单独编译的能力，为什么非要复制？不能直接原地测试？你把它改成这个方案。P3 生产代码保持冻结，不降低任何有效测试和门禁覆盖，目标是每轮创建文件数降至仅文件系统必要的测试。严格落实八项质量规范，实测优化前后的文件读写和耗时变化，老规矩大全套。P4 在S45追加P任务，按照你的建议从内到外依次治理这七项问题。先隔离实测，确认有收益且不降低任何有效验证要求后再实施，严格落实八项质量规范，避免引入额外的缓存框架和状态复杂度，老规矩大全套。P5 采用多agent并行进行公共十组件测试的I/O归因审计，查清楚这34858次读取和88.80MB到底用在哪里，哪些属于重复和不必要的读取，给我完整的实测报告和优化建议，暂不实施。P6至P11 采用多agent并行执行，生产代码保持冻结，先隔离实测，确认有收益且不降低任何有效测试和门禁覆盖后再实施。严格落实八项质量规范，避免引入额外的缓存框架和状态复杂度，实测优化前后的I/O和耗时变化，老规矩大全套。P12 删除公共测试的工具二进制摘要检查，保留源码、编译配置和链接契约。你把它给我处理干净。P13 还有，nxvm的S6对公共十组件和exe-nxvm做了改动，需要你审计并导入。P14–P21 按照你说的做。彻底清理防御式编程的遗毒。保留独立验证进程，清理各进程内部的重复读取和计算，严格落实八项质量规范，不降低有效验证覆盖，老规矩大全套。完成后将公共十组件认定为Corpus基线并重新冻结。P22 前一个阶段验证过的内容，后一个阶段不得再验；对于热执行，如果本次未验过，才能再验。加入P任务去做！仅解冻 test/lib 对应脚本和清单。好。不仅公共组件，外层所有组件一起纳入审计！S45追加P23，采用多agent并行调查四个独立消费端的冷启动成本，重点核实ccache命中情况、重复编译和I/O来源，看看能否直接复用已有构建图。先隔离实测，给我完整的调查报告和优化建议，暂不实施。好，批准S45追加P24至P27，按照修订后的方案依次实施。相关公共组件仅限本次整改解冻，生产代码保持冻结，采用多agent并行执行，严格落实八项质量规范，删除不必要的重复验证和缓存管理，保留必要的功能及依赖门禁覆盖，实测整改前后的冷热运行时间和I/O变化，老规矩大全套。好，授权你转交主会话，S45追加P28，按照你的建议删除Frontend Link，重新划分Hotkey Policy和Entry Policy的测试职责，精简两项Forbidden Link，保留必要的依赖门禁覆盖，严格落实八项质量规范，老规矩大全套。
