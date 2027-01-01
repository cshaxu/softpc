# T106 completion audit

Closed at S80 under owner authorization. See [global verification](#global-verification) and [coordinator review](#coordinator-review) for the final disposition.

## P1 decision

Hold T106 open. The owner accepted S79 at 2b1cf608. S80 P1 covers evidence and recommendations only. It makes no implementation change and authorizes no final qualification. The [latest plan](../history/M9-T106-S75-pc-policy.md#remaining-plan) requires real guests and global delivery on the final corrected candidate.

## Scope and convergence

Freeze Git 540adadc (parent of S1) through 2b1cf608 inclusive of the latter. The 343 commits include 324 T106 and 19 concurrent Td subjects. The table below indexes each S by its record and latest numbered work or closure commit. A link is an evidence receiver, not a claim of owner acceptance. Compare git diff --numstat with rename detection, git ls-tree, raw C/H blobs, Release build records and both deployed files. Three independent reviews covered shared production, App and mirrors, and tests and delivery. Targeted control-flow inspection supplements inventory counts. No exhaustive dynamic or line-by-line correctness claim.

| Path group | Paths | Added | Removed |
| --- | ---: | ---: | ---: |
| src | 390 | 13572 | 14159 |
| test | 308 | 23540 | 16986 |
| tools | 39 | 1798 | 500 |
| docs | 268 | 21757 | 510 |
| assets | 4 | 0 | 1 |
| root and CI | 4 | 362 | 361 |
| Total | 1013 | 61029 | 32517 |

Binary changes count as paths only. Assets include the package, user display setting removal and two driver readmes. The snapshot asset is unchanged across these endpoints. The 29 physical mirror paths (+271/-147) and two new template paths (+4/-2) are changes during T106, not differences against XP. The 442 current mirror digests agree under the project's text and binary rules. Template original and renderer identities agree. Eleven of 37 template pairs differ. All 34 existing generated C digests match. No regeneration, new XP effective count or peer synchronization was attempted.

Permitted outcomes are retain with an evidence receiver, correct and recheck, or obtain explicit disposition. Close only after all rows have a receiver, unresolved scope is decided, each accepted correction is verified, and the candidate passes final guest, package and delivery checks. Preserve the user's restriction against temporary snapshot files.

## Priority findings

1. **Product correctness.** At first STOPPED, [floppy insert](../../src/app-softpc/product/extensions.c#L100) reaches [Machine](../../src/emulator/machine/machine.c#L663), then [the driver](../../src/app-softpc/machine/driver.c#L375). [Before initialization](../../src/app-softpc/machine/machine.c#L253) a read-only open accepts an accessible 513-byte file and replaces the configured path. Only [mount](../../src/app-softpc/machine/machine.c#L118) checks the [sector contract](../../src/app-softpc/compat/gfi_image.c#L306) on first start. A rejected reset can yield ERROR. After initialization rejection occurs before replacement. This is a static counterexample, not a new observed guest failure. Extend [dual media](../../test/app-softpc/machine/dual_media_smoke.c#L29) before first reset with empty and unaligned files, an unavailable direct-write mode and a successful start from the original disk. Reuse the existing size rule. Avoid a second live Direct handle or a destructive write probe. Confirm command feedback and revalidation on open.
2. **Delivery identity.** [Review](../../tools/handoff.mjs#L9) compares the explicit staged list and input roots. [Transfer](../../tools/qualify.mjs#L161) checks disk binaries. Neither binds the staged package blob to the tested digest. A memory-only Git substitute allowed omitted EXE, INI and Win31 input independently while rejecting an omitted source. No evidence of a wrong package on main. Compare index EXE bytes to the verified digest at review and commit, reject unstaged user INI changes without editing it, and fingerprint only consumed tracked guest fixtures separately from output. Test missing, partial, changed and unchanged cases. Do not auto-stage assets.
3. **Build ownership.** [Current checker](../../tools/checks/build_ownership.cmake#L4) returns early on every generator expression and protects only two of five public roots from direct private compilation. In script mode softpc-runtime-tests rejected a literal Emulator source but accepted its conditional wrapper and literal Lib, PC and Debug implementations. No current violation found among 553 existing Release commands. Narrow the exception to legitimate object reuse. Check actual source owners after generation for all five roots, with a positive object-composition case and negative conditional and helper cases.
4. **Standalone proof.** The [assembler probe](https://github.com/cshaxu/softpc/blob/b955b968825fc042c13bdcbfa771a9f6d6200cdf/test/x86-debug/verify_negative.cmake#L69) stops at configuration. The [Hotkey probe](https://github.com/cshaxu/softpc/blob/b955b968825fc042c13bdcbfa771a9f6d6200cdf/test/ibmpc-product/verify_negative.cmake#L79) links a stub with broader include visibility than the minimal export. S79 demonstrated real builds separately. Preserve the fast controls and qualify restricted exports with actual smoke executables and a real Machine link in the independent suite. Reject a deliberately unavailable sibling include. [CI](../../.github/workflows/lib.yml#L39) should reject zero Lib tests and separately cover the [GNU/Ninja frontend](../../test/kvm/CMakeLists.txt#L73) where desktop support is available. Keep MSVC coverage and record unavailable desktop capacity explicitly.
5. **Naming and evidence.** Review private key_transition and send_keys in [PC Hotkey](../../src/ibmpc-product/hotkey.c#L3) against local prefix scope. They are private, with no demonstrated collision. Reconcile [research handoff](../history/M9-T106-S46-research-handoff.md) and the [S55 record](../history/M9-T106-S55-library.md) before closure. S46 was research only. Do not turn this into a native port. The [Me queue](M9-T106-S80-me-vkd-plateau.md) explicitly requests a later T106 step. One incomplete boot and three subsequent progress probes do not establish cause. Capture the frame, progress, guest clock, input queue and IRQ delivery before input if it recurs. Owner disposition is needed before transferring it beyond T106. The [three TODOs](../states/TODO.md) cover desktop interference, shared prerequisites and the first CLS. Revisit the second with standalone proof and the third with the restart test. Preserve input and prompt expectations.

## Eight-area appraisal

1. Performance. Historical S23, S25–S29, S38, S45 and S62 are workload evidence for their own revisions. S79's 717 to 40.5 ms isolated Storage invalidation result does not measure guest throughput. Repeat comparable 95 and Me cold boots, desktop operations, file copies, audio, pause and resume on matched hardware, images and disposable overlays. Record raw repeated samples, medians, spread, timeouts and failed starts separately. Include Win95 navigation during playback and Me cold startup. Do not pool superseded versions.
2. Complexity. The following is a matched lexical screen, not preprocessed CFG analysis. Count physical C/H lines and matched function bodies with conventional signatures, comments and literals stripped, directives removed and column-zero closing braces. Count one plus if, while, for, case, logical operators and ternaries. XP macro declarations and inactive branches make mirror values descriptive only. Do not compare to different per-S methods.

| Area | Files | Lines | Lexical CC | Peak |
| --- | --- | --- | --- | --- |
| Public src | 148 → 178 | 33809 → 32300 | 7278 → 7047 | 263 → 263 |
| App outside mirror | 68 → 75 | 8785 → 8675 | 1639 → 1574 | 30 → 35 |
| Physical mirror | 437 → 437 | 134051 → 134175 | 7146 → 7193 | 133 → 133 |
| Tests | 162 → 217 | 36989 → 42068 | 6845 → 7877 | 113 → 71 |

   Separate the assembler's gettoken and parsearg_mem decision tables from avoidable branches. Keep [S71 limits](../history/M9-T106-S71-xasm32-review.md). App debugger dispatch includes 22 protocol cases. Review exceptional exits and state ownership before splitting by count. The largest test body is linear_smoke main. Check setup duplication while retaining each distinct partial-access oracle.
3. Components. Keep independent Hotkey, peer policy contexts, KVM selection and nested leaf options. Preserve Machine guest I/O, Control cooked input, Product policy and Session coordination. Review native event, worker shutdown and presentation error paths together on actual owner changes.
4. Simplicity. Non-mirror production C/H shrank by 1619 lines and 296 lexical points. Tests grew by 5079 lines and 1032 points. Preserve separate fault injection, command and device behavior, and process isolation. Avoid deleting physical fault cases to match a line target.
5. Dependencies. Keep mode and result contracts at their existing owners, the digest width at Base, and the pause toggle used by peer applications. Prioritize build ownership and export isolation above further splitting. The Entry white-box target inherits real Command dependencies deliberately.
6. Correspondence. [S78 ledger](../history/M9-T106-S78-test-review.md#coverage-ledger) and [S79 reconciliation](../history/M9-T106-S79-build-verification-review.md#p2-p8-verification) account for 245 to 242 registrations. Three embedded duplicate positives moved to mandatory checks. Confirm both profile variants and independent negative probes on the corrected tree.
7. Efficiency. S79 warm technical time was 43.427 s and the changed-header run took 74.843 s, including 30.524 s first build and 35.384 s tests. Different workloads prevent a regression inference. Keep native locks, perform layer-local proof before one final full pass and report review, Git and cleanup separately.
8. Consistency. Keep owner-nested options, platform mechanics in Lib and shared semantics at each root. Treat private naming and independent CI parity as targeted issues. No Linux implementation or live peer qualification implied.

## Recommended sequence

P2 repair the pre-start media contract and its consumer tests. P3 close the package and input identity gap. P4 enforce build ownership including actual generated sources. P5 qualify independent leaves and CI coverage. P6 resolve the guest and evidence questions with matched runs. P7 repeat the cumulative review, independent import and global large five on the final candidate. These are recommendations only.

At review the repository EXE blob matched HEAD and both deployed SHA-256 values matched 1433bb08f3378bf7d9de0327db374423f7dd4b0ff51c2cc9d92d2fa91ccde60e. S79 passed 20 checks, 202 units and 20 integrations plus 138 standalone cases. No new product execution, integration run, publication or CI run occurred in P1.

## Step evidence index

Latest commit labels identify records, including later archive commits. They are not necessarily the build that produced the evidence.

| Step | Accountability | Last labeled commit | Disposition |
| --- | --- | --- | --- |
| [S1](../history/M9-T106-S1-review.md) | XP and peer comparison | aa91c3f3 | retain evidence |
| [S2](../history/M9-T106-S2-measurement.md) | Windows Me SAS measurements | d8aff7da | retain evidence |
| [S3](../history/M9-T106-S3-sas.md) | page-bounded transfer | eace188c | retain evidence |
| [S4](../history/M9-T106-S4-sb.md) | SB resources and DMA ports | f35860f8 | guest recheck |
| [S5](../history/M9-T106-S5-chain2.md) | CHAIN2 exits | 3402fa57 | retain evidence |
| [S6](../history/M9-T106-S6-alignment.md) | CPU, DAC and UART | cdfd43b8 | retain evidence |
| [S7](../history/M9-T106-S7-interrupts.md) | PIC and VGA AC10 | 21e2c775 | retain evidence |
| [S8](../history/M9-T106-S8-convergence.md) | DSP and VGA convergence | 0f3f0dc3 | retain evidence |
| [S9](../history/M9-T106-S9-quality.md) | firmware and registrations | 81e9bb8d | retain evidence |
| [S10](../history/M9-T106-S10-quality.md) | memory and text frames | 56fc697d | retain evidence |
| [S11](../history/M9-T106-S11-quality.md) | dual CPU and SB recovery | de0de3ef | retain evidence |
| [S12](../history/M9-T106-S12-quality.md) | mirror guard accounting | cbd0c054 | retain evidence |
| [S13](../history/M9-T106-S13-snapshot-hardware.md) | snapshot hardware | ddb4dba9 | guest recheck |
| [S14](../history/M9-T106-S14-sb-resource-boundary.md) | SB contract | ce2be0fb | retain evidence |
| [S15](../history/M9-T106-S15-header-migration.md) | header ownership | 0ff23afa | qualification recheck |
| [S16](../history/M9-T106-S16-snapshot-load.md) | snapshot load | ff68642e | retain evidence |
| [S17](../history/M9-T106-S17-reuse.md) | reuse audit | a0f21724 | retain evidence |
| [S18](../history/M9-T106-S18-reuse.md) | frame and media work | 4e817219 | retain evidence |
| [S19](../history/M9-T106-S19-reuse.md) | repeat-work probes | 0a8ebf3a | retain evidence |
| [S20](../history/M9-T106-S20-contract-review.md) | defensive checks | bcd7598a | retain evidence |
| [S21](../history/M9-T106-S21-debug-transfers.md) | debug transfers | 9f4d22cd | retain evidence |
| [S22](../history/M9-T106-S22-guest-profile.md) | guest profile | 7eed3f51 | retain evidence |
| [S23](../history/M9-T106-S23-guest-throughput.md) | guest throughput | 6f71205f | retain evidence |
| [S24](../history/M9-T106-S24-pit.md) | boot timing | 7b8b7384 | retain evidence |
| [S25](../history/M9-T106-S25-pit.md) | PIT phase and IRQ | 97253c2f | retain evidence |
| [S26](../history/M9-T106-S26-me.md) | Me variance | 2a9a5b39 | retain evidence |
| [S27](../history/M9-T106-S27-qualification.md) | qualification measurements | 05ced949 | retain evidence |
| [S28](../history/M9-T106-S28-win95-navigation.md) | Win95 navigation | 6c21b2c3 | guest recheck |
| [S29](../history/M9-T106-S29-host-stalls.md) | host stalls | 6e149d1c | retain evidence |
| [S30](../history/M9-T106-S30-daily-qualification.md) | global scheduling | d697b936 | qualification recheck |
| [S31](../history/M9-T106-S31-unit-ownership.md) | unit ownership | 019bbd31 | retain evidence |
| [S32](../history/M9-T106-S32-delivery.md) | delivery entry | 53b0781e | qualification recheck |
| [S33](../history/M9-T106-S33-layer-selection.md) | layer scope | 48618762 | qualification recheck |
| [S34](../history/M9-T106-S34-verifier-efficiency.md) | verifier reuse | ac7526e3 | qualification recheck |
| [S35](../history/M9-T106-S35-restart-template-timing.md) | restart and templates | 5afc8de0 | qualification recheck |
| [S36](../history/M9-T106-S36-build-reuse.md) | build reuse | 6a9486b4 | qualification recheck |
| [S37](../history/M9-T106-S37-physical-word.md) | WORD reads | b78cdb37 | retain evidence |
| [S38](../history/M9-T106-S38-physical-store.md) | physical stores | fd53f2b9 | retain evidence |
| [S39](../history/M9-T106-S39-test-link-reuse.md) | test link reuse | 4344b877 | qualification recheck |
| [S40](../history/M9-T106-S40-cleanup-batching.md) | cleanup batching | ee9f5c6f | qualification recheck |
| [S41](../history/M9-T106-S41-qualification-budget.md) | delivery budget | 2dca5bd8 | qualification recheck |
| [S42](../history/M9-T106-S42-guest-and-delivery.md) | shared import and guest behavior | ed6c36a5 | Me queue |
| [S43](../history/M9-T106-S43-delivery-recheck.md) | delivery recheck | 11e69d17 | qualification recheck |
| [S44](../history/M9-T106-S44-unit-link-scope.md) | test links | 97f011ae | qualification recheck |
| [S45](../history/M9-T106-S45-startup-audio.md) | startup and paused audio | 312e4595 | guest recheck |
| [S46](../history/M9-T106-S46-native-host-study.md) | native-host study | 5b2b3f32 | research disposition |
| [S47](../history/M9-T106-S47-library.md) | viewport | c3edcab6 | retain evidence |
| [S48](../history/M9-T106-S48-library.md) | dirty spans | 49b749e8 | retain evidence |
| [S49](../history/M9-T106-S49-library.md) | PCM and Console | 14eb38db | retain evidence |
| [S50](../history/M9-T106-S50-library.md) | MIDI and fixtures | c2ebfb5d | retain evidence |
| [S51](../history/M9-T106-S51-library.md) | GDI ownership | 1045efce | retain evidence |
| [S52](../history/M9-T106-S52-library.md) | pixel groups | 08e58481 | retain evidence |
| [S53](../history/M9-T106-S53-library.md) | Console input | 322420a9 | retain evidence |
| [S54](../history/M9-T106-S54-library.md) | fixture reuse | 56550fe4 | CLS follow-up |
| [S55](../history/M9-T106-S55-library.md) | PCM completion and KVM admission | cc2129c6 | retain evidence |
| [S56](../history/M9-T106-S56-library.md) | Lib review | a493281b | retain evidence |
| [S57](../history/M9-T106-S57-types.md) | Types | bb993c0f | retain evidence |
| [S58](../history/M9-T106-S58-lib-base.md) | Base | f978e933 | retain evidence |
| [S59](../history/M9-T106-S59-ui-selection.md) | UI selection and fullscreen | 916287b8 | guest recheck |
| [S60](../history/M9-T106-S60-lib-console.md) | Console | c5a671e5 | retain evidence |
| [S61](../history/M9-T106-S61-lib-console-broker.md) | Console Broker | c3a5f8ae | retain evidence |
| [S62](../history/M9-T106-S62-lib-contracts.md) | Lib contracts and audio | ad4ff7f0 | guest recheck |
| [S63](../history/M9-T106-S63-storage-contracts.md) | Storage | 61ff3c96 | retain evidence |
| [S64](../history/M9-T106-S64-kvm-contracts.md) | KVM contracts | e6645bad | retain evidence |
| [S65](../history/M9-T106-S65-kvm-frontend.md) | KVM frontend and input | b1e72c7b | guest recheck |
| [S66](../history/M9-T106-S66-lib-quality.md) | Lib and close policy | 8e49b485 | retain evidence |
| [S67](../history/M9-T106-S67-kvm-quality.md) | KVM quality | f24801f8 | retain evidence |
| [S68](../history/M9-T106-S68-emulator-quality.md) | Emulator callbacks | 6035d409 | retain evidence |
| [S69](../history/M9-T106-S69-platform-boundaries.md) | platform boundaries | 347f13be | guest recheck |
| [S70](../history/M9-T106-S70-emulator-review.md) | Emulator routing | f83883e2 | guest recheck |
| [S71](../history/M9-T106-S71-xasm32-review.md) | assembler | ca7f0c61 | retain evidence |
| [S72](../history/M9-T106-S72-debug-product-review.md) | debug product | 3ad2a917 | retain evidence |
| [S73](../history/M9-T106-S73-pc-product-review.md) | PC policy | 3d0dc4ef | retain evidence |
| [S74](../history/M9-T106-S74-compat-review.md) | Compat | bb3834f0 | retain evidence |
| [S75](../history/M9-T106-S75-pc-policy.md) | PC hotkeys and commands | 838c026e | retain evidence |
| [S76](../history/M9-T106-S76-machine-review.md) | Machine | e7125c75 | guest recheck |
| [S77](../history/M9-T106-S77-product-review.md) | App product and naming | ef926776 | guest recheck |
| [S78](../history/M9-T106-S78-test-review.md) | test ownership and symbols | 0c50225a | qualification recheck |
| [S79](../history/M9-T106-S79-build-verification-review.md) | delivery and dependency review | 2b1cf608 | qualification recheck |

## S80 P2-P7 acceptance review

The owner subsequently approved the complete P1 list and final T106 acceptance. P2 through P7 form one delivery with one final qualification. The P1 snapshot above remains historical. All S1 through S79 rows retain their linked evidence. Apply these dispositions to the recheck rows. S46 is accepted as research only. The S55 record identifies 5b2b3f32 and confirms the proposal blob. No native x64 product, guest or ROM change. Shared packages return to frozen status.

### Corrections and counterexamples

- P2. Searched the App product command, driver, Machine set and mount paths, platform floppy attach and size contract, and corresponding HDD path. The initial replacement alone used an existence probe. Use the requested medium mode, release the probe and apply the same supported-size rule before assignment. Actual mount still checks the then-current medium. Live Direct replacement retains platform ownership. HDD has its own geometry. With 513 bytes the new assertion failed on the previous Machine and passed on the candidate. In separate real Monitor sessions the previous response was Floppy inserted. The candidate reported Cannot insert floppy. Both subsequently accepted 1,474,560 bytes. The permanent dual-media case covers empty Overlay, unavailable Direct, original 42h first boot and live 63h replacement.
- P3. Reviewed publication, plan, transfer, review, commit and push. The old path compared the file on disk but could omit the qualified blob. Bind the reviewed index and its commit-time recheck to the binary and tracked INI, respecting Git text conversion only on the INI. Of the current integration inventory only the restart case and both package variants consume the installed Win31 disk. Check its digest before and after these runs and before transfer. The isolated Git fixture rejects omitted, different and incomplete input, and accepts unchanged files. No automatic staging, fallback or unrelated media hash.
- P4. Checked literal, conditional and generated inputs across all five production roots. The previous rule let a helper compile Lib and a conditional Emulator source. Reject unverifiable expressions except checked project object composition and the two existing filtered device objects. Verify generated compile outputs separately. The 553-command Release database passed. The cross-package exception is limited to the unavailable Window implementation for the KVM component test. Wrong implementation and wrong destination fail. Keep the normal target and object positives.
- P5. The standalone negative suites now build and execute assembler, injected Hotkey chords and real Machine linkage in restricted source trees. The latter proves symbol resolution, while the injected case checks sequences. Separate x86 probes passed 3/3. Adding a forbidden sibling header made the exclusions fail as intended. Both private Hotkey names follow the component prefix. The public ABI is unchanged. CI rejects empty Lib runs and adds a GNU frontend alongside the existing Windows job. Local evidence covers GNU on Windows, not a hosted Actions run or Linux execution.
- P6. S54 first CLS. In a contended Win31 PIF transition the prompt preceded reliable input. Scans at port 60h arrived as 2E, AE and 26 at +0.029, +5.373 and +59.836 ms. BIOS consumption at +78.337 and +103.184 ms returned 266C then 2E63. The screen showed lcs and Bad command. This narrows the timing window without attributing every historical ls to the same mechanism. Wait for the exact first c echo in that initial graphical transition. No retry or added fixed delay. Retain both PIFs, all toggles, original prompt and idle assertions. Eight busy runs passed with echo between 148 and 223 ms. An isolated X instead of C failed before LS. Early return on failure could leave the worker referencing stack storage. All REQUIRE failures now use normal teardown. The post-change X control exited 1 with the expected missing echo rather than crashing.
- S12/S20. The owner identified shared desktop input during S20. The source of S12 characters remains unproven. Keep the isolated desktop recurrence trigger in the ledger. No suppression of unexpected input. S29 prerequisites were rechecked against src/emulator and test/emulator guides, the KVM FIFO ACK guide, test registration and the clean export below.

### Eight-area final delta

Use the P1 baseline, rename-aware Git numstat and the same lexical CC convention. All production and test paths in the final diff inherit the step index above and the S78 test ledger, supplemented by the S80 corrections.

| Area | Paths in cumulative diff | Added | Removed | C/H lines at exit | Lexical CC at exit | Peak |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| src | 390 | 13583 | 14167 | 175153 | 15813 | 263 |
| test | 308 | 23617 | 16993 | 42095 | 7882 | 71 |
| tools | 39 | 1894 | 502 | outside C census | n/a | n/a |

Public C/H ends at 32301 lines and 7047 CC. App excluding XP ends at 8677 and 1573. Mirror remains at the P1 totals. Non-mirror production therefore loses 1616 lines and 297 points. Retain the xasm32 token decision table (263), the expanded App debugger operation dispatch (35) and independent test cases, including linear address coverage (71). Avoid splitting tables to game the metric. S80 alone changes two production C files +17/-14 and four test C/CMake files +86/-16 before three one-line manifest replacements. Machine now owns the only preliminary media probe. No new device state or public dependency. Additional test decisions cover distinct modes, error observations, ownership and actual restricted linking. S80 adds no XP or template differences.

Performance and execution efficiency follow below. The P1 component, simplicity, dependency, correspondence and consistency decisions stand with the corrections above. Code ownership runs inward, supported by both configured targets and generated owner checks. The shared names and private helpers follow the existing product convention. No peer workspace or user configuration is a qualification dependency.

### Matched guest samples

Times in host milliseconds. Each cell gives the two raw samples and their median. The raw endpoints show the spread. Order within each OS was prior, candidate, candidate, prior. Use the S79 Release VM objects and an isolated replacement of the changed Machine translation unit with identical compile options. PC Hotkey is outside the driver probe. Both use fresh 48 MiB overlays on identical private startup copies, the same storage marker observer and production PCM and MIDI. Cold time includes machine creation to startup helper with the shell tray present. CopyFile transfers 4 MiB, followed by an independent complete byte check. Open waits for a visible folder with 128 list entries. Redraw covers twelve synchronous redraw requests. Total includes sleeps, verification and write-through markers. The frame count is accepted PCM, not a listening test.

| Guest | Candidate | Cold | Copy | Open | Redraw | Total | PCM per run |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 95 | pre | 11312, 14187 / 12749.5 | 562, 672 / 617 | 1125, 969 / 1047 | 516, 891 / 703.5 | 17687, 21281 / 19484 | 27520 |
| 95 | post | 12281, 12187 / 12234 | 688, 625 / 656.5 | 906, 1203 / 1054.5 | 625, 578 / 601.5 | 18781, 18875 / 18828 | 27520 |
| me | pre | 38468, 28516 / 33492 | 1297, 1218 / 1257.5 | 11094, 8156 / 9625 | 16812, 12016 / 14414 | 73296, 55469 / 64382.5 | 122464 |
| me | post | 30938, 28156 / 29547 | 1235, 1437 / 1336 | 8344, 8203 / 8273.5 | 11890, 13906 / 12898 | 58703, 57515 / 58109 | 122464 |

All eight completed with zero marker errors or timeouts. Both pause and resume requests succeeded. Copy and redraw vary in both directions. The 95 folder and Me copy medians are higher, but ranges overlap. Two trials per version on a shared host with other diagnostic activity cannot establish equivalence or a speedup. No repeatable functional regression or new guest hot loop identified. No timing optimization was adopted. The separate [unmodified Me control](M9-T106-S80-me-vkd-plateau.md) had no startup marker by design.

Read-only guarded snapshot loads took 2297 and 1625 ms for 95, 2672 and 2657 ms for Me, previous then candidate. Resume 95 during playback, wait 1700 ms, double-click Recycle Bin, then click Up following S28. Both captured frames showed the expected highest-level warning, with 23392 PCM frames each. Both Me restores showed the player, with zero PCM during the short observation, so Me startup audio evidence comes from the cold runs. No write to either user snapshot.

### Global verification

The shared export contained only the ten source and test directories. GNU Ninja passed 138/138 in 29.45 s of CTest time including the desktop frontend. Global run-2047-26240 passed 241/242. Archiving the Me brief while S80 was still active caused the history sequence check to expect S81. Restored the open brief until closure. Rechecked documentation and repeated the entire qualification.

run-2337-32576 passed 20 checks, 202 units and 20 integrations, including desktop, native audio, package variants, both CPU profiles and restart. No skips. CMake and CTest 4.4.1. Technical wall 47.581 s, configure 1.975, cached builds 2.207 and 2.074, publish 1.348, tests 36.519 s. The second build refreshed the timestamp object. Both destinations verified Dec 23 2026 23:39:12 and SHA-256 6f92ce078726aaa76f75d991c6bdd843ad69af5de784f0d62bb84365c8dd9914. Stale output rejected, both INIs unchanged. Installed Win31 fixture SHA-256 2de4b03a68b1e1ac23d482c3a3402726a853a8520b7acc370db694053dffa3a4. Publication and regression used the same binary. Git transfer and cleanup are separate from this wall time.

## Coordinator review

After delivery, verified origin/main at e9b6fc80f5e3b427d2614326048de9d2f5eb7d96 with parent 148d090a and reviewed tree a272355b38bfe5ec554b18a85da503844812e821. The 21 changed paths matched review, including the package, and the source, test, tool and CI trees matched the measured candidate. Both release hashes and both unchanged INIs were reread. No XP, template, snapshot or peer change in S80. Review took 2.199 s and commit with remote verification took 7.430 s, giving 57.210 s summed with the successful technical run, excluding manual review, diagnostics and cleanup. Seven owned work directories were removed and the cache-only check passed. Close S80 and T106. Preserve the separate S12 recurrence trigger.

## S80 admitted packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S79 and admitted S80 for review then P2-P7 implementation and final acceptance. S46 accepted as research, keep x86. |
| Objective | Assess cumulative readiness against the original requests, the final review plan and eight quality areas. |
| Non-goals | No x64 port, mirror change, original media or INI edits, peer changes or weaker checks. |
| Reference Baseline | T106 admission parent 540adadc through 2b1cf608. |
| Candidate Proposal | [Final review](#p1-decision) |
| Files And ABI Surface | App media validation, delivery checks, build and test controls, private PC names, CI and evidence. |
| Applicable Rules | Execution, documentation, architecture, coding and current product design. |
| Verification | Compare Git records, lexical counts, source contracts, existing build and release evidence. Run focused probes, matched guest comparisons, ten-directory verification, global large five and documentation checks. |
| Expected Markers | Distinguish observed gate behavior, static findings, historical tests and outstanding dynamic proof. |
| Asset Needs | Coordinator owns build/s80*, run-* and disposable copies only. 12 GiB, 45 minutes, 5 minutes without progress. |
| Reporting Requirements | Eight areas, cumulative paths, S1 through S79 evidence, remaining risks and recommended order. |
| Stop Conditions | Stop on unverified publication or guest regression. |
| Exit Criteria | Reconcile all steps, eight areas, release and independent review before closure. |
| Original Owner Request | 好，验收通过，收口S79，准入T106 S80，按照既定规划采用多agent并行进行全仓最终复审，严格落实八项质量规范，先给我完整的审计报告和整改建议，暂不实施。随后批准按规划从高到低全部解决，完成T106最终验收。同步 Hotkey 两个私有前缀，S46 研究验收保留 x86。 |
| Similar-Issue Sweep | Examine both media paths, all public roots, both standalone targets and delivery stages, including evidence transfers. |
