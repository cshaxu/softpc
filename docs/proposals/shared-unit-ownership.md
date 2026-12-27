# Shared unit ownership

At 6fdc0fdd review every registration in the five shared test trees.
Keep owner-specific units and non-interactive build checks. Transfer
the following native drivers to repository integration ownership.
Require a passing isolated import, all former assertions under their
resource locks in full qualification, and rejection of invalid owners
and execution classes. Freeze all production paths.

| Former driver | Coverage to retain |
| --- | --- |
| Lib native MIDI output | Native device open, capacity, close and unavailable result |
| Lib Broker display | Native console state, reader faults and cleanup |
| KVM Broker display | Cooked and raw bindings, text and input |
| KVM modal | Native window message loop |
| KVM retirement | In-flight window lifetime and teardown |
| KVM frontend | Real desktop and independent consumer link boundary |

## P1 verification and eight checks

1. Performance. No production path or runtime cost changed. Measure
   qualification separately from guest performance.
2. Complexity. Over test/lib, test/kvm and test/integration/app-softpc
   C/H files, 890 function bodies, lexical CC 3633 and peak 35 before
   and after. Count one per body and each if, for, while, case, logical
   AND, logical OR and conditional expression after removing comments,
   literals and directives. Transferred CC is 5 from Lib and 82 from KVM.
3. Ownership. Each former driver now has an integration/app-softpc case
   named after its new source. Lib owns the Console and Broker doubles.
   A private focus header shares only the host replacements. The four
   explicit focus sequences run in the Win32 Console unit. The display
   fixture still rejects any implicit focus operation. KVM Window retains
   its white-box retirement observations.
4. Size. Against 6fdc0fdd, git diff --shortstat with rename detection
   on C/H shows 11 changed files +154/-143. One additional private test
   header. No production files. CMake and JS +183/-120.
5. Dependencies. Reject integration paths in shared drivers and helpers,
   mixed owners, unauthorized fixture headers and native-only fixture
   sources. Apply the execution class check to expanded registrations
   and the delivery inventory. Retain the eight-archive minimal frontend
   link map as a build-only KVM Session unit.
6. Correspondence. Compared the six moved driver bodies after excluding
   include paths and normalizing the new private symbol prefix. All six
   match. The three test trees retain 3857 lib_test_assert call sites.
   Five desktop drivers and one native MIDI driver retain their original
   timeouts, interactive and device locks. Frontend still uses two slots.
   The other 247 existing CTest identities retain their labels.
7. Efficiency. Parallel ownership review. Unfiltered ten-directory Release
   import 143/143 in 28.13 s. The first scan exposed a missing legitimate
   same-directory Storage UTF-8 fixture permission. A repeated configure
   exposed stale KVM link probe inputs. Both corrected and verified on
   the reused tree. First full run passed 253/254. IBMPC corpus-negative
   exceeded 30 seconds during the isolated Hotkey build. No relaxation.
8. Symmetry. All five public suites use the same owner and class checks.
   Native helpers stay with their providers. Only importing drivers own
   real-host execution and resource scheduling. No peer repository used.

Full rerun from Lib with unchanged inputs and eight slots passed 254/254
(213 unit, 21 integration, 20 checks). IBMPC negative completed in 16.53 s.
The two cached builds took 2.241 and 2.268 s, publication 1.340 s,
tests 47.230 s, technical wall 59.526 s. Both CPU profiles, seven desktop
and three native audio cases passed. Native MIDI opened and released the
default output. The probe makes no listening claim. Both INIs unchanged.
Static checks cover known fixtures, ownership and metadata. New device
access through arbitrary code still requires the prescribed source review.
