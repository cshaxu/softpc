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
