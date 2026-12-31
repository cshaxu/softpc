# Contract review

Owner approved T107 S47 P1–P9 against aeca4578. Follow the existing dependency order.
P1 reviews Storage and Console output validity. P2 isolates KVM validation cost and checks producers before deciding. P3 removes redundant private Window guards. P4 aligns live Presentation calls. P5 checks Session and Product result initialization. P6 preserves independent Debug and PC interfaces. P7 reviews host and snapshot preconditions. P8 reviews tests and delivery proof. P9 verifies the changed owners together and reports the eight areas.

Keep public error semantics, publisher rejection, generation checks, partial cleanup and pre-truncation checks. No new execution path or change to guest behavior. Stop on drift or reduced coverage. Use only disposable build/s47 and run directories for probes. Re-freeze on delivery.

## P1–P9 disposition and evidence

The review covers the nine approved groups against aeca4578. Search tracked C/H for NULL conditions, repeated result assignments and immediate callers with rg, including tests and sibling consumers where applicable. Review scripts for repeated hash reads. No claim about unexamined input combinations.

- P1. Broker checks out_completed once and clears it before validating the binding. Tests cover missing output, missing broker and wrong current console. Storage must reject invalid bytes before truncation. Its exact writer has other callers. Keep both checks. Console event admission handles externally delivered records.
- P2. Isolated x86 GCC 16.1 -O3 C11 probes used actual window_frame_interface.h, 80 by 25 narrow cells and tightly packed graphics. Five runs per variant, 20000, 1000 and 400 calls respectively. Median microseconds per call 3.35, 169 and 425. Removing content scans fell below clock resolution but accepted a surrogate and a nonzero high pixel byte in the last position. SoftPC constructs RGB from palette channels. NXVM includes indexed, direct and native producers in PC, RunOS, NES and Raiden II. No equivalent direct graphics preparation hit in NTVDM64 outside KVM in this scan. Keep validation at the shared publisher. Diagnostic copies also accept separate sources.
- P2 alternatives. Independent executable ABBA repeated three times (50000, 700 and 400 calls). Four-pixel OR grouping reduced graphics medians from 166.43 to 92.14 and 435 to 227.5 microseconds but raised text from 3.47 to 4.93. Text-first and separate graphics helper still had higher median text costs. No variant adopted. These isolated timings do not measure guest throughput.
- P3. Window worker checks mailbox input and passes valid local dimension addresses. Keep graphics and text selection, reject missing payloads and retain native dimension and allocation bounds. First run-13591-4821 failed kvm_frame_damage_mouse after removing empty-frame rejection. Restored this behavior in the selection branch without changing the test.
- P4. Session creation admits a live Presentation before delivering state or frames. Observe already requires it. Removed four inconsistent null fallbacks on that path. Preserve partial destroy and the three Monitor adapter argument errors tested in presentation_smoke.
- P5. Session now passes empty terminated strings, null detail and neutral scalar fields. Callers may only consume strings to their terminator. Existing Monitor, PC debug and hotkey entry points can be invoked independently and retain output initialization. Keep monitor line length protection before writing a terminator. The fixture supplies dirty fields before reuse. Six alternating x86 samples of 300000 resets on a 16460-byte result, full clear 43–95 ms (median 54.5), field reset 1–2 ms (median 1). No end-to-end latency inference.
- P6. Preserve independent x86 Debug close and PC hotkey dispatch and injection API checks. No new wrappers. Keep partial debug reply validation and idempotence tests.
- P7. Host consumes Session's NONE on non-toggle states, still asking Monitor to handle pause when resume is inapplicable. Existing presentation tests cover running, paused, stopped, error and unknown identifier. Internal DLL composition consumes concrete addresses, driver description requires storage but still accepts no driver. Snapshot write follows successful capture with a writer previously admitted by Machine. Retain separate decode and restore validation, section sizing and error propagation. Count sink does not read RAM payload. No format changes.
- P8. Optional input and INI hashing share one read and handle only ENOENT. Probe checked present, absent and directory errors. Keep installed timestamp checks required by execution rules, phase drift checks and repeated-operation tests with distinct state assertions.

## P9 eight areas

1. Performance. P2 and P5 measured above. No additional persistent memory or worker.
2. Complexity. Changed C files only, named functions plus branch and boolean token estimate. Production 101 functions, 527 to 512, peak 22 in emulator_session_run. Tests 43 functions, 162 unchanged, peak 28. This is a source estimate, not a compiler CFG.
3. Boundaries. No file split, new component or public symbol. Ownership stays with the existing layers.
4. Size. Production C +13/-17, header comments +8/-5, tests +17/-0, manifests +8/-8, qualification +10/-10.
5. Dependency direction. No new includes, links or sibling build dependencies. No changes to XP or templates. The host still uses the Session selector.
6. Coverage. Independent support project, four slots, 145/145 in 9.87 s. Embedded L0 142, L1 75, L2 20 including desktop and native audio, checks 22. Both CPU profiles retained. All 259 passed in run-13983-16677, including the previously failing unchanged Window test.
7. Efficiency. Final full technical wall 27.909 s versus prior 27.455 s. Configure 2.521, cached build 2.233, publish 0.939 and tests 19.643 including concurrent L0 6.466 and local 19.578 seconds. First attempt is excluded. No delivery speedup claimed.
8. Consistency. Product presentation, command strings and cancellation have explicit contracts and focused assertions. Both destinations verified with unchanged INIs. SHA-256 host 7e1e831a4034af871ea26bec3360a20ab18749825955a3b41eb8123afa7958be and backend 112266effbf054aac92807ad9d6462e848884e87fed857bdc033d9788218fe39.

## P10–P15 host review

Owner approved host-only corrections on dcaa4476. Keep shared directories frozen and NXVM read-only. P10 narrows the pause callback. P11 reproduces loader diagnostics before correction. P12 measures isolated linkage before adoption. P13 covers independent options and failures. P14 probes service enforcement before changing it. P15 qualifies the final tree.

### P11 and P12 experiments

The real x86 loader was exercised with controlled Win32 success results because creating symlinks was unavailable. With last error seeded to 193, both a reparse flag and a mismatched loaded path produced a false bitness hint. Both now report 5. A failed comparison keeps the API error. Missing and malformed images still report 2 and 193, and the fixture returns 37. The integration check now requires those two system diagnostics. A dual-width caller may supply OTHER_BACKEND. SoftPC does not supply it or claim that coverage.

Removing the Session library lost the real pause selector. Replacing it reduced median presentation link time from 206.1 to 165.45 ms over six samples per variant (192.7–221.9 and 153.0–171.6 ms), but would duplicate behavior or introduce test state. Retain real dispatch. Instead, identical object bytes across host and test builds allowed reuse. Four isolated cold compile rounds excluding the first gave median redundant costs of 830.4 and 895.5 ms for Product, 328.1 for Config and 167.1 for Storage. Two object targets and the existing Storage archive linked all four consumers. The remaining four backend fixture variants exercise distinct loader contracts.

### P14 service checks

Isolated mutations of real image copies and link maps passed before correction. Unknown name prefix, decorated name suffix and ordinal-only import now fail as undeclared services. A backslash path to private Lib code now fails the implementation check. Both unmodified service checks passed. The parser targets the repository toolchain's objdump import columns.

## P15 eight areas

1. Performance. No new runtime state. No change to successful launch policy. The cold estimate of 2.22 s is serial work saved, not elapsed delivery or guest speed. No guest performance claim.
2. Complexity. Recounted all explicit C function bodies including pointer returns and exported fixture variants, excluding macro-generated bodies. One per body plus if, for, while, case, short-circuit and ternary operators. Production 21 functions, 111 to 112, peak 15. The loader distinguishes comparison errors from mismatches. Tests 15 to 16 functions, 77 to 84, peak 17. Extra choices exercise previously untested outcomes.
3. Boundaries. The launch callback is the sole consumer of the private pause handler. The host owns loader rejection, backend policy remains external. No ABI or package changes.
4. Size. Against dcaa4476, git diff --numstat for src/exe-nxvm C/H +14/-13, test/exe-nxvm C +70/-20, root and host CMake including checks +23/-15. No file split.
5. Dependencies. Four host C files compile once each in compile_commands.json. Real Session, Monitor and KVM behavior retained. Both object targets added to DLL exclusions. Frozen shared trees and XP unchanged.
6. Correspondence. Config tests exercise 512 and 513 pairs in memory. Presentation uses independent inputs, both startup policies, exact errors and handler retention. Loader and PE checks retain actual artifacts. Full run-10841-8652 passed 142 L0, 75 L1, 20 L2 (6 desktop and 2 native audio), 22 gates, both CPU profiles.
7. Efficiency. First full passed in 37.574 s. Independent scaling and capture inputs replaced correlated values after review. Final full 25.189 s before Git, configure 1.890, cached build 1.504, publish 0.905, tests 18.753 s. No attribution of wall variation to compilation alone.
8. Consistency. Host naming and original file layout retained. Both releases verified, INIs unchanged. SHA-256 host 85638421dd2944cb51456124bbcdd9b67792dfc8e0304dc8d7ef1e31a9cd5df0 and backend 5527c5b81a034c46b391d0890f3139e6771b313a31624e1934d9fbac09a9b77b.

## P16 layered test audit

Owner authorized [layered regression responsibility](../rules/ARCHITECTURE.md#layered-regression-responsibility)
in S47. Scope is the rule and audit only. Production, tests, registrations,
execution scopes and shared packages remain unchanged.

At 985afe5c, CTest 4.4.1 --show-only=json-v1 in the configured x86 release
tree reports 259 registrations. Group by LABELS as in tools/coverage.mjs.
L0 comprises Lib 56, KVM 33, Emulator 25, x86-debug 14 and ibmpc-product
14, including package self-checks. L1 comprises Compat 12, softpc.new 21,
Machine 38, Product 2 and host 2. L2 has 20 product integrations. The
22 global checks are independent. tools/layers.txt selects packages and
outward consumers. It does not select individual L0 subcomponents. L3–L5
are not executable selectors. The mirror evidence levels in Coding have
a separate meaning. Registration checks establish scope, not assertion
ownership. This audit inventories all registrations and samples contracts
in depth, without claiming exhaustive assertion coverage.

### Findings in owner order

- L0 x86-debug/product/access_smoke.c already checks excessive transfer
  length and overlap direction. Compare with ordered_transfers in
  test/integration/dll-softpc/command_provider_smoke.c. Consolidate pure
  argument checks inward. Keep real page faults, partial writes and a
  representative successful command through the adapter.
- L1 dll-softpc/machine/driver.c owns the exact debug request size and
  response capacity. Four invalid_shapes cases in synchronous_access are
  currently checked through a leased live machine at L2. Exercise the driver
  boundary directly first. Preserve response length and untouched output
  checks at their respective owners, including one lease propagation case.
- L1 Machine snapshot_image.c owns image decoding. The transaction driver
  starts reading four bytes into the stream. That shifts the header, it
  does not prove a short read or isolate a version mismatch. Cover those
  distinct inputs in memory at Machine. Retain transaction rollback, retry
  and cross-process persistence at L2.
- L1 host.config rejects malformed settings in memory. L2 host loader
  repeats five malformed documents but also checks stderr and exit codes.
  Consolidate only after moving distinct diagnostic assertions. Preserve
  real loader, ABI and working-directory behavior. The P11 controlled
  policy rejection probes are not permanent tests.
- Keep real desktop, native audio, guest reboot, process and package
  workflows in L2. Preserve presentation_shutdown failure cases that verify
  product cleanup and exit reporting. Do not infer redundancy from the
  number of error paths or from sharing a test executable.

No cases were removed or moved. Proposed follow-up starts with missing
owner regressions, then trims duplicate outer assertions after verification.

## P17–P23 regression ownership

Owner authorized test changes only on 3f09af86. Preserve functional coverage and production files. P17 verifies shared access, P18 the driver, P19 the image decoder and P20 the host parser. P21 and P22 narrow integration assertions after verifying their owners. P23 compares costs and qualifies the final candidate.

### P17–P22 assertion mapping

- P17. x86-debug.product/access owns linear.c validation. Existing cases
  reject a zero search window, zero dump length and excessive transfer.
  Add the upper search bound, overflowing compare second address and
  overflowing dump address. All six require zero bus calls.
- P18. dll-softpc/machine/machine_smoke uses the real driver on its existing
  reset machine. Reject zero and short request or response buffers and an
  excessive byte count. Require empty response length, untouched sentinel
  and a successful exact-size register query. Shared machine_wait_smoke
  retains variable length and cancellation coverage.
- P19. checkpoint_smoke already changed W to V and checked RAM consistency.
  Reuse that serialized image for a three-byte header and a four-byte
  offset. Require rejection at offsets zero and eight respectively, then
  keep the normal decode and byte comparison. No new media or allocation.
- P20. host.config intercepts fprintf only in the GNU test target. Assert
  stderr, full messages and invalid status for display=window, repeated
  common section, second backend and unknown key. Reuse the real parser.
- P21. command_provider_smoke drops six linear and four driver round trips.
  Keep one short response through the lease, actual overlapping transfers,
  partial writes, page faults, instruction effects and command sessions.
- P22. snapshot_transaction_smoke retains valid image decoding, rollback,
  retry and persistence. host.integration/loader now starts the host ten
  times instead of fourteen without OTHER_BACKEND. Missing INI and a decoy
  path retain exit 2. Keep actual loader, ABI, backend replacement and
  process results. Four per-message process exits are now asserted as
  parser errors in memory with representative process propagation at L2.

### P23 verification and eight areas

1. Performance. Serial CTest commands with isolated working directories
   in inventory order (machine, debug_watch, checkpoint, snapshot transaction,
   command provider, host.config, loader). Excluding one warm-up each, sums
   in ms were 4072/4200/4055 before and 3454/3934/3777 after. Median 4072
   to 3777. Host noise also affected unchanged cases. Separately ran both
   loader scripts against the same final binaries in ABBAABBAAB order.
   A from 3f09af86 took 858/806/845/836/916 ms. B took 671/662/704/710/660.
   Median 845 to 671 ms. No claim of guest or full-suite acceleration.
2. Complexity. Same P15 source estimate across the six changed C files.
   114 to 116 functions, 425 to 433, peak 21 unchanged. Access +3 counts
   assertions that no bus callback fired. Machine +4, config +2 and command
   provider -1. Production unchanged.
3. Boundaries. No new file, test executable or runtime service. Reuse
   the owning drivers, streams and parser. Shared edits limited to
   test/x86-debug/product/access_smoke.c and its manifest.
4. Size. git diff --numstat 3f09af86 for test paths gives C +82/-36,
   scripts +2/-8 and manifest +1/-1. Outer tests net -36 lines.
5. Dependencies. Existing Machine driver interface, no new linked library.
   Link interception applies only to the host config unit. Shared standalone
   and embedded manifest, ownership and negative gates pass.
6. Correspondence. Mapping above. Other L2 registrations retain distinct
   audio delivery, device lifetimes, native MIDI, disk, cross-process,
   boot, input, frontend, shutdown and package behavior. No removed test
   identities. Shared standalone 145/145 in 10.20 s at four slots.
7. Efficiency. Scoped preflight stopped before compilation because the
   layer path filter excludes test/exe-nxvm from the selected owners.
   Global run-13629-12751 qualified 142 L0, 75 L1, 20 L2 and 22 checks,
   including six desktop and two native audio cases, both CPU profiles.
   259/259 in 28.047 s before Git. Configure 2.022, build 3.454,
   publish 0.853 and tests 19.467 seconds. L0 overlapped local work.
8. Consistency. Owner naming, test registration and production contracts
   unchanged. No production or mirror edits. Both destinations verified
   with unchanged INIs. SHA-256 host
   43439778a9ef76b52e0025145e19beae37fbc964f3308f83f51a73cb864874b2
   and DLL dcef86070fabbf403eeba2df4c798dc3c7d9e85d25d2befae331e791d0dafdfe.

## P24 host package and layer ownership

Owner authorized a six-package corpus and layer correction. Reuse existing tests, guard, packaging and CTest entry points. Preserve production behavior.

The old scope guard rejected host test edits even with the host selected
and missed changes under cmake/. The revised selection checks both trees,
includes cmake/ and distinguishes the two integration roots, a similarly
named foreign folder, owner changes, stale providers and unrelated inputs.
The host is Class A and independent of B. Select the global scope for mixed
branch changes. The two ABI headers moved byte-for-byte under src/exe-nxvm.
Importers should qualify both include paths with exe-nxvm/.

### P24 verification and eight areas

1. Runtime and memory. No change to product algorithms or state. Ninja
   dependency inspection of separate binary directories using the original
   source tree found exactly the four A owners and six A+B owners. On x86
   MinGW the four-slot suites passed 122/122 in 8.88 s and 150/150 in
   11.55 s. Test names matched the embedded inventory exactly by owner.
2. Complexity. Production control flow and CC unchanged. The selector
   expands L0 into L0-0 and L0-1 and rejects overlaps and retired levels.
3. Files and boundaries. Host configuration, presentation, services and
   both manifests travel with exe-nxvm. The loader belongs to product
   integration. No ABI changes or mirror edits.
4. Simplicity. No source staging. Lib probes use the real scanner in
   memory and Linux test includes use hard links to the original headers.
   C-VID checks real outputs and drives the original rule with synthetic
   failure inputs. Loader aliases use hard links. Build and tests need
   same-volume hard link support. Release installation remains transactional.
5. Dependencies. Negative cases cover wrong-way imports, target and source
   ownership, ABI scope and tier leakage. Only the Lib test entry, bindings,
   negative probe and manifest changed in the original shared pairs.
6. Correspondence. The old 259 registrations became 263. Three embedded
   positives returned to L0-0, two host manifests were added, and duplicate
   global KVM naming was removed. Services moved with the host. L0-1 passed
   73 units and 20 gates in 13.14 s. A prior run detected input drift during
   documentation edits and was discarded. L1 passed 20/20 in 17.53 s.
7. Delivery. Full run-18316-2986 passed 263/263 in 31.441 s. Cached build
   2.714 s after configure 3.353 s, publish 1.394 s, tests 20.806 s
   including concurrent L0-0 9.746 s and local 20.752 s. Both destinations
   matched, both INIs preserved. SHA-256 host
   f3b62f965be3440e2475d50fe723b9f74f4fd75065f488a438c5232ea860e3b2
   and backend 30669e971c0749b8f4bd3fefb69482c894cab7e1c0a64cdd515eae4e09354dbf.
8. Symmetry. Both public classes have paired source/test roots. All six
   register their units and gates in the same CTest tree. Product resource
   locks, one-slot cases, desktop and native audio remain in L1.

## P25 four-stage qualification

Owner replaced the P24 numbering. Test foundation prepared selected
local fixtures in 0.025 s. L0 ran the 150 independent public
units and gates in 7.420 s. The local queue ran 20 repository checks,
73 L1 units and 20 L2 integrations in 18.972 s. Full run-18998-21179
passed 263/263 in 27.772 s with both releases verified and INIs preserved.
Host SHA-256 5f5e822c295111910fabfec716d2f1cbee98689d433655f627b5a8d3e82a4f77
and backend ca25fad225fcf0b51adcb5d97a812104bc1c5d19d8c107c5983265e6bcebd91e.

Eight-area review found no runtime, production CC or component changes.
The direct level selector removes alias expansion. Preparation and suite
execution keep separate responsibilities and no new dependencies. Existing
tests cover retired selectors, duplicate levels, selection and admission
order. Independent public execution and local parallelism remain intact.
CLI names, queue labels, summary and architecture now agree.

## P26 external tools and repository self-tests

Owner requested removal of tests of third-party behavior. Review covered
test and tools/checks invocations, CTest registration, scope and delivery.
Use external tools as drivers. Assert SoftPC behavior only. The public
test invoking CMake with an expanded outward dependency asserts Lib's
rejection. Native cases exercise project adapters, lifecycle and IO.

1. Performance. On 06d7e944 a hot run spent 31.35 slot seconds on checks.
   The isolated qualification probe launched Git directly 45 times, the
   layer script 14 times and the publisher seven times. C-VID configured
   a separate project and requested nine builds.
2. Complexity. Removed both disposable project lifecycles. Selection is
   a path filter with no retained state. Production control flow unchanged.
3. Boundaries. Check actual layer pathspecs and provider lists directly.
   Keep release transaction, cleanup, generated output and diagnostic
   contracts. Dropped isolated index drift, Git path matching and Ninja
   rebuild demonstrations. Real index and provider checks still apply.
4. Size. No changes to products or public packages. Removed the second
   build graph and Git fixture rather than maintaining emulators for tools.
5. Dependencies. One local status query selects owner probes. No extra
   toolchain or persistent cache. Clean committed revisions need CI or
   explicit opt-in for the eight tool probes.
6. Coverage. Preserve all 243 public, local and integration cases plus
   twelve current repository gates. Probe selection tests include empty,
   local, checker, publisher, cleanup and global changes.
7. Execution. Full run-21326-17081 qualified all 263 in 25.914 s with
   both releases and unchanged INIs. Slot seconds / wall seconds from
   JUnit and first-start to last-finish observations: setup 0.017/0.017,
   gates 22.64/8.78, L0 23.83/6.19, L1 28.48/8.70, L2 40.39/17.03.
   Concurrent test stage 18.756 s. Qualification 4.19 and templates 1.58
   slot seconds, previously 9.57 and 5.92. Host SHA-256
   b217c4a27a5b39f1514b7d78951ff39c2964493283bcc0cf7b12344ca20e326f
   and backend c074191355150f1a53dde6937ee0e594cbcd63effc0ac029cd867474a00124e3.
8. Consistency. Both delivery scopes and standalone local test runs
   use the same selector. Unselected probes are listed separately.

## P27 repository gate ownership

1. Performance. Clean f7f9bf8c full test run-21950-5643, 255/255.
   Setup, gates, L0, L1 and L2 slot/wall seconds respectively
   0.020/0.020, 11.39/5.99, 23.39/6.04, 27.69/8.50, 38.78/16.67.
   Markdown links 2.52 and template replay 1.56. Skip unchanged inputs.
2. Complexity. One existing status query, no retained validation state.
   Skip tokenization when the shared source contains no relevant word.
3. Ownership. Build renders current C-VID once. One generated-file pass
   checks names, LF, hashes, CHAIN2 markers and 1062 local entries.
   Only the renderer probe needs the XP replay and malformed inputs.
4. Size. Removed the second current render and five marker file reads.
   Reuse the shared scan for both neutral platform checks. No runtime delta.
5. Dependencies. Retain actual DLL imports, exports and link map verification
   (2.37 slot seconds). Declaring targets cannot establish final PE contents.
   Source ownership still needs the actual compile commands. The existing
   Base check has one owner per run.
6. Coverage. Selector cases cover empty, Markdown, forced probes, templates,
   ledger and mixed changes. Documentation inventory includes new Markdown
   and excludes deleted paths. Direct checks retain their full scope.
7. Execution. Final run-24298-499 passed 263/263 with both releases.
   Setup 0.056/0.056, gates 27.13/9.88, L0 33.14/8.57, L1 35.72/10.58,
   L2 43.38/18.37. Concurrent tests 20.760 s, qualification 29.676 s
   including configuration 2.963 s. All tool and documentation probes ran.
   P26 formal qualification was faster. No guaranteed wall gain.
   Host b15326b25a562b8e777cfb853e4a87c063cdebabb89f010c7a24add9326aaeeb
   and backend 2ba907c58a40c14511d4ba923d97c7d01f1d7dbaa82630b4f84268b11be6884b.
8. Symmetry. The owner included two shared test entry points and manifests.
   Discover packages in dependency order without class flags. One-sided
   packages fail add_subdirectory, missing x86-debug fails the real PC
   command dependency. Directory junctions broke source ownership checks,
   so positive configurations used hard links to original files without
   copying code. Lib/KVM, plus Emulator/host, plus debug, plus PC registered
   92/122/136/150 respectively. Standalone host built and passed 5/5.
   The complete repository still requires all six. No changes to production
   source, XP mirror or INI.

## P28 package restart Stage 20 investigation

At ae48aa0b the original test reached Machine stopped, then reported
Stage 20, error 87. This step precedes the next start. It was introduced
with the combined compact and full-size case in 603721c4. The failure
dump opens the active buffer and reads its contents, not the original
handle's viewport. It cannot identify which resize failed.

Run the original package_smoke.c in place with its compilation flags,
a disposable forced-include header around both resize calls and the
existing run_package_test.cmake supervisor. Use an isolated build directory
with the actual nxvm32.exe and softpc32.dll and the test INI. Record
GetLastError immediately, buffer dimensions, inclusive viewport, cursor
and active CONOUT$. Do not change the product or tracked test driver.

| Condition | Result |
| --- | --- |
| No geometry injection | 17/17 isolated and 4/4 alongside small passed |
| At Stage 20 set visible grid to 120x30, 80x30 or 120x25 | All three failed on SetConsoleScreenBufferSize, error 87 |
| Keep 120x30 visible for another 250 ms | Same failure |
| Restore 120x30 immediately after Stage 19 before first start | Same failure after stop, both handles still 120x30 |
| 80x25 visible at Stage 20 | Passed |
| 120x30 backing, 30x12 visible | Passed |

The first operation at package_smoke.c lines 548-549 asks for an 80x25
buffer before fitting the visible rectangle. Either oversized axis suffices
to reproduce the driver defect. A large backing buffer alone does not.
On PseudoConsoleWindow the observed initial 120x30 became 30x12 at Stage 19.
The original spontaneous transition was not captured. Neither the responsible
writer nor the original failing call can be identified retrospectively.

CAP already returns to the cooked buffer. lib/console/win32/output.c
select_output leaves the current output alone. No evidence calls for changing
the broker, guest lifecycle, or locks. Stage 19 and the isolated viewport
check already shrink the view first. Recommend a common fitting rectangle
at Stage 20, then the target buffer and viewport. Keep independent diagnostics
for each failing operation. Avoid sleeps, retries and a second product path.
Validate both axes and the existing two boots before accepting a fix.
No implementation or release in this investigation.

## P29 fit the restart viewport

1. Performance. Six consecutive native package runs with the published pair
   passed in 10.435, 10.450, 10.428, 10.441, 8.975 and 10.683 s. P27 hot
   package samples took 10.430 to 10.689 s under suite load. No production
   execution path changed. These timings do not establish a speedup.
2. Complexity. Count functions plus if, for, while, case, logical AND/OR
   and conditional operators after excluding comments and literals, before
   macro expansion. The test file has 31 functions, total 241 to 243,
   peak 20 unchanged, restart_console 16 to 18.
3. Ownership. Only the existing Win32 package driver changes geometry.
   The viewport-only fixture and first compact boot already fit their
   rectangles before changing buffer dimensions. Compat uses a different
   model. No changes to the Console broker or guest.
4. Simplicity. Test +10/-4, production zero. One size query and one
   intermediate rectangle. No retries, sleeps, persistent flags or helpers.
5. Dependencies. Existing Win32 calls and headers suffice. All public
   directories, XP sources and build definitions are unchanged.
6. Correspondence. At the stop message an isolated diagnostic header set
   120x30, 120x12 and 30x30 visible grids. The original failed all three
   at Stage 20 with error 87. The corrected driver passed those and 80x30,
   120x25, 80x25, large backing with compact view and natural compact
   restart. All eight reached buffer 80x25 and rectangle (0,0)-(79,24)
   and completed the existing package assertions. No permanent injection.
7. Efficiency. Full run-29422-21997 passed 254/254 on first attempt.
   Configure/build/publish 2.885/4.772/1.159 s. Slot/wall seconds:
   setup 0.028/0.028, 11 gates 10.56/4.02, L0 150 24.81/6.45,
   L1 73 29.42/9.11, L2 20 39.44/17.25. Tests 19.027 s, total 30.515 s.
   Nine unchanged probes unselected. Both INIs preserved. Both releases
   have host 6ce1a156823d546d0db90d44f3fcf62bf9c6fe85b5f2bc19ab8e7bef4934fe22
   and backend dff54a137254cd1a7c1a5003b86821066879496cfc552bfb45822c20d04a29fc.
8. Consistency. Apply the same minimum on both axes and keep the original
   second boot and debugger checks. Stages 23/24/20/25 distinguish query,
   intermediate viewport, buffer and final viewport errors. The writer of
   the original spontaneous resize remains unknown.
