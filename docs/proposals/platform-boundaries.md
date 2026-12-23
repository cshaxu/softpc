# T106 S69 platform boundaries

Move the prior reviews to S70 presentation, S71 Machine, S72 Session,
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
