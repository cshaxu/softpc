# T106 S69 platform boundaries

The owner accepted P1-P4 (bac681fc) and P5-P10 (bfa5ff06) and closed S69. T106 remains open.

The planned sequence was S70 presentation within Emulator Session, S71 Machine, S72 Session,
S73 x86-ibmpc, S74 x86-debug and S75 App SoftPC. Retain Queue order.

Review every production, test and build path under the public ten directories
at 6035d409 for host implementation. Classify native operations for Lib,
policy for portable owners and build checks for their own verification scope.
P1 Console, P2 Window, P3 fixtures and standalone boundary checks, P4 final
verification. Require owner tests, positive and negative gate probes, unchanged
behavior and coverage, independent export and global delivery before review.

## P1–P4 delivery review

P1 placed native mode changes, focus, reader and output in Lib Console.
Broker owns the binding transaction, input reset, rollback and reader lease.
Presentation calls lib_console_request_focus at the same transitions.
KVM Console uses Base tasks. A failed terminal wake permits only a zero-time
exit check. An unconfirmed worker stays owned and the lifetime failure terminates
the process. A handle close failure after confirmed exit reports I/O failure.

P2 added Lib Window beside Console, Audio and Storage. The provider operates
native handles, geometry, message dispatch, pointer capture and surfaces.
KVM supplies event callbacks and retains sizing policy, rendering, freezing,
capture decisions and mailbox ACK. Session owns display selection and fullscreen
preference. A host sizing failure remains distinct from a default-handled edge.
The callback table and context must remain live through join.

P3 split native test probes from portable drivers. Native input, focus, retirement,
guard pages and UTF-8 path oracles now live in Lib tests. Reviewed all ten
manifests and compared CTest names against 6035d409. Fourteen renamed cases
retain their drivers or assertions. The existing process-directory probe now has
two additional separately reported platform cases. Desktop, native audio,
shutdown subprocesses, replay, cancellation, keyboard and capture tests remain.
Existing Linux stub probes run on Windows. No Linux build or new Linux service.

P4 verified an export containing only the ten directories with a minimal CMake
entry. 138/138 passed in 34.84 s, including four desktop cases and native audio.
The first global run (run-21247-21350) passed 244/245. The inward dependency
gate caught KVM target names in Lib's fixture grants. Lib now describes source
paths and KVM grants them to named consumers. The original gate passed again.

### Eight quality areas

- Performance. No new poll, queued frame copy or machine callback. Native
  Window now dispatches through a borrowed table. The unchanged frame, modal,
  input and retirement workloads ran in both exports. No guest speed claim.
- Complexity. Lexical C/H estimate counts one per named function plus if,
  for, while, case, conditional operators and short-circuit operators after
  stripping comments and literals. Public production 7128 to 7145, peak 263
  in unchanged gettoken. KVM 1271 to 945, peak 26 to 21. Lib 1198 to 1541,
  peak 17 to 27 with native window dispatch. Test total 4317 to 4426, peak 61.
- File ownership. Public C/H production 173 to 174 files. Test 114 to 136
  files, mainly separate host providers and their neutral contracts.
- Simplicity. Production 34560 to 34628 lines. Tests 20203 to 20790.
  The additional operations split native callbacks and injected host probes.
  KVM has no second native worker or OS message decoder.
- Dependencies. No cross-repository dependency. Portable source and test
  verifiers reject native directories, macros, API vocabulary, binding headers,
  platform selectors and direct host libraries. Dedicated diagnostic fixtures
  carry negative samples. Consumer checks restrict Console backend access.
- Source/test correspondence. Native providers and test doubles share owner
  directories. KVM tests drive actual policies through neutral fixtures.
- Efficiency. Split pre-research and execution among Console, Window, test
  and integration owners. Isolated builds exposed duplicate provider symbols,
  a pointer-width warning and a directory-scoped CMake capability. Fixed all
  three before the final inventory comparison. Reused cached build trees.
- Consistency. Shared checks cover all four portable layers and their tests.
  Linux and Windows declarations remain under provider ownership. No guest
  code, INI, media or peer repository was changed.

Full run-22076-31701 also passed 245/245. Seven removed test paths were then
staged, changing the input inventory. Requalified the exact final index.
run-22533-29150 passed 245/245 including 20 gates, 205 unit and 20 integration tests.
Configure 1.943 s, cached builds 2.949 and 2.455 s, publication 1.725 s, tests 37.649 s.
Both releases SHA-256 6c4761996faf91a25039ad91e9abd350758c761993b812415eba08c22f73b27f. Both INIs preserved.

## P5–P10 follow-up

Audit activation and class identity, return motion expectations to KVM, compare Window and task ownership alternatives in isolation, enforce native linkage and verify the ten directories and full product. Only these changes thaw shared packages.

### Ownership, alternatives and coverage

P5. On a private desktop SW_SHOW activated and focused the new window.
SW_SHOWNA left it visible without activation, including with startup show
flags. KVM prepare now specifies activation from the frozen state. Native
show and fullscreen positioning avoid implicit activation. The running
creation and thaw paths request focus explicitly. GetGUIThreadInfo after
ACK found activation and focus for running normal and fullscreen creation,
neither for frozen creation, and both on fullscreen thaw. Keep LibKvmWindow
as NXVM and NTVDM64 desktop automation locate it by class name. The native
tracking maximum only relaxes the OS limit. Sizing stays in KVM.

P6. The capture driver now tests real WM_INPUT through motion delivery and
flush to the sink. KVM asserts clipping, re-anchoring, signed residuals,
scaling and 100 consecutive movements. Lib injects and observes native data.
Removed the normalizer callback and shared sample state. Retained four
failure subprocesses and added a no-activate assertion on style changes.
Existing frontend, Session and presentation drivers cover CAI transitions,
text, status page, Monitor and thaw. No second normalization callback was
found in adjacent desktop or Console probes.

P7. Retain the fourteen required callbacks. Prepare installs notifications
before exposure. Running checks liveness across nested dispatch. Failure
reports asynchronously and retire terminates a prepared lifetime. The other
callbacks carry signals, key, button, wheel, motion, paint, initial geometry,
zoom, sizing and end-of-move. Combining allocation with pixel acquisition
before resize left file size and complexity unchanged in the isolated
reordering but broke the 1-pixel replacement surface assertion during
reentrant resize. No timing credit for a failing candidate. Keep allocation
and invalidation with the surface and reacquire after resize. KVM selects
rendering and reuse. Two inline inversion rectangles cover split cursor
spans without borrowed storage. The 512-pixel mask stride covers 64 eight-dot
runs and agrees with native allocation. Variable sizing would require a
capacity protocol with no demonstrated benefit.

P8. Machine, PCM and speaker keep worker pointers on destroy failure.
The NXVM Machine and PCM and NTVDM64 PCM consumers likewise require this
ownership convention. Returning reap unchanged changed join failure from
5 to 6. Propagating only close failure reported failure after freeing the
object (isolated probe 81). Retain production behavior. Explicit reap
distinguishes a retained task from consumed close failure. A failed wake
never justifies indefinite waiting. Linux still requires prior join for
nonblocking reap. Win32 failure injections passed six isolated runs.

P9. A real helper configuration previously accepted variable bcrypt and
-Wl,-luser32. One provider list now checks native dependencies in production
and standalone export. Registration checks direct and exported libraries
and options, including helper traversal in Lib and KVM. Probes cover variables,
conditional BCRYPT.lib, link options, unauthorized owners and a legal link
map. The standalone driver reads TARGET_FILE from its inner build.
System dependencies still propagate via the provider. This checks declared
dependencies and known platform names, not arbitrary linker script contents.

### P10 quality review

Performance in microseconds, same x86 Release desktop driver, QPC, one
warmup per version then seven rounds alternating the two endpoints.
Each cell gives minimum / median / maximum. Input averages 100 synchronous
middle clicks. Drawing averages 200 320x200 publications with ACK, excluding
physical scanout. Destroy follows a close message. This is host workload
timing and does not measure guest speed.

| Operation | 6035d409 | bac681fc | P10 |
| --- | --- | --- | --- |
| Window creation | 40408/47934/48975 | 40209/42788/47832 | 43030/47215/53899 |
| Fullscreen with ACK | 4334/6082/7350 | 4353/5231/7622 | 4447/5242/5721 |
| Input | 307/389/544 | 250/347/518 | 330/434/510 |
| Drawing | 203/216/257 | 205/226/260 | 181/224/248 |
| Session destruction | 14648/17278/32516 | 13063/25804/31424 | 13167/25310/31095 |
| Task destroy | 90/98/118 | 94/99/114 | unchanged from bac681fc |

Task samples used 50 warmups and 500 ready threads per round. Explicit
cancel and reap measured 96/103/112. A further ten paired desktop rounds
before the delivery build reversed the input difference (364 versus 338)
but creation stayed higher (41.02 versus 48.36 ms). Exclude the final two
pairs overlapping delivery startup. Accept a possible one-time creation
cost for frozen focus isolation. No repeatable input slowdown established.

Same lexical method as P4. Production C/H 174 files, 34628 to 34636 lines,
1574 functions, CC 7145 to 7146, peak 263 unchanged. Lib +1 activation branch,
peak 27 in native dispatch. KVM unchanged CC 945 peak 21. Tests 136 files,
20790 to 20765 lines, 1067 to 1063 functions, CC 4426 to 4424 peak 61.
Native operations and doubles remain paired under Lib. Window policy and
expectations reside in KVM. No new component dependency or retained state.
Portable gates and mirrored manifests cover all ten directories. Independent
export 138/138 in 51.03 s including four desktop and one native audio case.
Parallel owner probes ran separately from serialized desktop comparisons.

Post-fix sweep with rg on lib_window_focus, SW_SHOW, lib_test_motion_fn,
static normalize and target_link_libraries/target_link_options across
public source and tests found only creation activation and thaw, no remaining
motion adapter, and system edges limited to Base (user32, bcrypt), Window
(user32, gdi32), Console (user32), PCM (ole32) and MIDI (winmm) on Windows,
apart from intentional diagnostic samples.

Initial full run-26772-21414 passed 244/245. The source boundary rejected
the verifier filename containing native. Renamed it to verify_system_links
without relaxing the gate. The standalone CMake script also needs the build
tree compilation database. Rerunning the registered check passed 1/1.
A fresh ten-directory export passed 138/138 in 20.70 s after the rename.

S69 P5-P10 full run-27441-29381 passed 245/245 (20 gates, 205 unit, 20 integration).
Configure 1.875 s, cached builds 2.461 and 2.333 s, publication 1.653 s, tests 38.254 s.
Both releases SHA-256 9edb2ddf7bc1047440bfe7d987e9867a49f62bd0fe7f419da54b5799b113645e. Both INIs preserved.
