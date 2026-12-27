# Win3.1 echo investigation

## T107 S31 P1 finding

The first windowed DOS prompt is a visual milestone. The restart driver
treats it as permission to type while Win3.1 can still be handing the
keyboard back to the DOS box. The first C can be read at port 60h without
reaching the DOS BIOS scan handler. The driver then waits for a character
that was never delivered. S27 recorded the same stage and expected hash
but had no scan trace. Its precise internal sequence cannot be recovered.

## Reproduction

Baseline 351e0441, Windows x86 cached release, selector
`integration/app-softpc/runtime_restart_boot_smoke`. Separate working
directories under build/s31, process-local disk overlays, no host key
injection. Installed image win31_en_installed.img SHA-256 unchanged
2DE4B03A68B1E1AC23D482C3A3402726A853A8520B7ACC370DB694053DFFA3A4.

The driver in test/integration/app-softpc/runtime_restart_boot_smoke.c
uses Machine input directly. After restarts, WIN and DOSPRMPT.PIF, stage
2 switches text to graphics with Alt+Enter. Lines 203-232 require a newer
frame, title and row 13 prompt. Lines 296-309 send C down/up together,
wait 50 ms after the tap and look for the lowercase c at (95,180), 8x10,
hash a6394005 for up to 15 s. Only then can LS and Enter be submitted.
This excludes the older S80 C/L ordering failure in these samples.

Diagnostic copies used the original compile and link commands with
in-memory event collection, dumped after shutdown. Record Machine enqueue,
keyba.c controller output and port reads, keybd_io.c BIOS buffer write
and head advance, driver.c graphics cell and the test matcher. Detailed
runs also trace BIOS IRQ1 before and after INT 15h AH=4F. Millisecond
timestamps are host observations. Scheduling and probes affect timing.

| Batch | Workers / affinity mask | Full passes | First C timeouts | Other failures |
| --- | --- | --- | --- | --- |
| b unchanged | 3 / unrestricted | 6/6 | 0 | none |
| v unchanged | 8 / 0x5500 | 6/8 | 0 | POST, later stage 3 |
| t traced | 8 / unrestricted | 16/16 | 0 | none |
| p traced | 6 / 0x55 | 11/12 | 0 | later stage 3 |
| q traced | 9 / 0x1500 | 3/9 | 1 | POST and four desktop returns |
| h traced, hold | 6 / unrestricted | 5/6 | 1 | none |
| d detailed, alternating | 8 / 0x55 | 22/24 | 0 | stage 3 and desktop return |

Unrestricted b took 24.14-24.79 s and t took 24.36-25.05 s.
q7 reproduced the exact failure without a programmed wait. At the first
prompt (sequence 30), guest EIP 8001dfb4 read 2E and AE at +0 and +6 ms.
No BIOS word 2E63 was written or consumed. Sequence advanced to 48.
The cell matched 760f22a5 six times and c1b82605 661 times, never the
expected c. h2 failed identically at sequence 55. h1 under the same
hold read 2E at +32, stored 2E63 at +33, consumed it at +34 and matched
the echo at +216 ms. p6 separately saw BIOS flags 28h and word 2E00
instead of 2E63 during a later transition. Do not count that as stage 2.

## Focused controls

Request a 40 ms executor hold in the frame notification on the first
matching prompt-region sum after Alt+Enter. This lets the observer see
the frame before further guest progress. Actual scheduling can take
longer. Run eight workers, alternating immediate input and waiting for
a strictly newer frame still matching both title and prompt. All delayed
samples observed a qualifying newer frame. The f and g variants stop
after the first echo, so only the d batch above tests the whole sequence
with both schedules. These stress samples overlap in host load and are
not estimates of field failure rates.

| Batch | Immediate echo | Next frame echo | Median ms from first prompt to echo, successful samples |
| --- | --- | --- | --- |
| d no hold | 12/12 | 12/12 | 216 / 682.5 |
| f hold, mask 0x5555 | 11/12 | 12/12 | 233 / 627 |
| g hold, mask 0x55 | 8/12 | 12/12 | 276.5 / 748.5 |

Times below in ms from first prompt. After irreversible failure only,
send one independent C to check liveness. Final column measures time
from that probe to the matching produced frame. The probe cannot pass
the test. Failure screenshots after this probe are not pre-probe evidence.

| Case | First port reads 2E / AE | Subsequent BIOS Alt scans and times | Timeout / probe | Probe echo |
| --- | --- | --- | --- | --- |
| f20 | 45 / 47 | B8 64, 38 69, B8 74 | 15101 | 249 |
| g0 | 116 / 124 | B8 329, 38 344, B8 391 | 15139 | 216 |
| g2 | 94 / 96 | B8 241, 38 246, B8 251 | 15124 | 282 |
| g4 | 36 / 38 | 38 119, B8 124 | 15127 | 190 |
| g18 | 35 / 63 | B8 91, 38 99, B8 104 | 15091 | 281 |

All five initial pairs were read before the final BIOS Alt release.
None reached the BIOS 2E handler before INT 15h, none yielded 2E63,
and none produced the expected echo. All five probes entered the handler,
stored and consumed 2E63, and rendered c. In passing d7 a newer matching
frame arrived at +112, the last BIOS Alt release at +381 and BIOS C at
+385. Early input can be deferred successfully too. The guest's internal
discard decision was not instrumented. These observations isolate the
unsafe synchronization assumption without attributing a defect to a
particular guest module, emulator instruction or host input owner.

## Recommendation and eight checks

First qualify a test-only change in the existing mode wait. On the first
text-to-window transition require a second distinct matching frame under
the same mode deadline. Reset the observation on loss of the visual match.
Preserve the exact single tap, echo deadline, LS ordering and all later
rounds. No timeout fallback, replay, fixed sleep or production hook.
The extra frame reduced observed failures but d7 shows it cannot certify
keyboard readiness. Repeat full transitions under load and ordinary
scheduling before acceptance. If still flaky, seek a guest-visible input
acknowledgment before the measured command. Reject a missing C in a
negative control. Investigate POST and desktop timeouts separately.

Performance cost is reported above. Production complexity, state and
file layout unchanged. Keep synchronization local to the existing test,
avoid duplicated key paths, preserve Machine ownership and copied-frame
observations, keep real guest tests outside shared units, reuse the cached
build and parallel isolated samples, and use identical prompt and echo
semantics across schedules. No tracked code, shared components, images,
release binaries or acceptance criteria changed. No release qualification
was performed for this investigation.

## P2 repair and review

A count of two successive matching frames was insufficient. An isolated
candidate passed 4/4 unrestricted but failed stage 2 once in 12 full runs
with six workers sharing four logical CPUs (mask 0x55) and a requested
40 ms hold in the first prompt notification. In s3 consecutive frames
35 and 36 showed the prompt. The guest read 2E and AE 18 and 23 ms
after the test matched, without delivery of 2E63. No count-only fix shipped.

On this image the windowed command caret occupies rows 190-191 under
the echo rectangle. Two missing-input recordings showed recurring visible
and blank phases. The final driver follows successive observed frame
sequences, requires the title and prompt and observes this underline
visible then absent. A mismatched frame resets the observation. Only
the first text-to-window DOS transition uses this condition. The 640x480
caption predicate establishes pixel bounds before the sample at (96,190).
The blink is an observable guest progress marker, not an acknowledgment
from the guest keyboard driver. The single C and exact echo remain the
acceptance check. The original 10 s mode and 15 s echo deadlines stand.

1. Performance. No user code changed. Three concurrent uninstrumented
   workers, two batches, full seconds 25.22, 25.27, 25.39, 25.18, 25.14,
   25.32 compared with P1 b 24.14-24.79. Runs shared a host with other
   work. Budget about one additional second in this one integration test.
2. Complexity. Count one per function plus if, while, for, case, logical
   AND/OR and ternary, excluding comments and strings. 17 functions,
   total 118 to 121, peak 25 unchanged. Mode wait 9 to 12 for mismatch,
   opt-in and blink transition. One local observation bit, no new timer.
3. Ownership. Only the installed-image integration driver knows this
   caret geometry. No Machine, shared package, guest or XP edits.
4. Simplicity. Test +22/-8. Existing mode loop and caption matcher,
   no fallback, second injection, fixed delay or duplicate polling.
5. Dependencies. No new header, production probe or build dependency.
6. Correspondence. Searched test/integration for wait_for_mode, pif_ready,
   echo_c and DOSPRMPT.PIF. Only runtime_restart_boot_smoke owns this
   transition. The initial launch, post-CLS prompt and desktop waits
   still accept a single matching frame. An isolated omitted tap failed
   at windowed=0 stage=2 CLS with expected hash a6394005 after the original
   wait. Registration unchanged. The actual guest test guards behavior.
7. Efficiency. Cached objects and private executables. Initial diagnostic
   attempts with a colliding output directory and unfinished link were
   excluded. Separate output paths and completed links used for evidence.
8. Consistency. All callers share the mode wait. The first transition
   uses the same predicate for blink confirmation and C-before-L ordering.

Under the same hold and mask as s3 the final candidate passed 12/12.
Eight workers on the same mask passed 7/8. One failed POST before the
target transition. All 19 reached stressed transitions echoed correctly,
as did the six ordinary runs. The unrelated stress failures remain in
the review ledger. Installed media digest matched P1.

P2 full from app-softpc reused the five frozen inner packages. Two
cached builds, timestamp checks, both publications and INI checks passed.
SHA-256 f867281c6541437c08bc6734d5631abebf9901bbab531c0050079b06033d3996.
114/114 (73 units, 21 integrations, 20 checks), including desktop and
native audio. Restart passed in 25.27 s. CTest 31.41 s, technical wall
50.68 s before Git. No claim for excluded inner tests.

## Accepted packet


| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S30 and admitted S31 investigation, then approved the P2 repair. |
| Objective | Prevent the first C echo timeout after the Win3.1 DOS mode switch. |
| Non-goals | No production edits, guest changes or relaxed qualification. |
| Reference Baseline | 3af33003 and the P1 findings. |
| Candidate Proposal | Win3.1 echo investigation, retained above |
| Files And ABI Surface | Runtime restart integration driver, isolated probes and task records. Public ten directories frozen. |
| Applicable Rules | Task reading set, ownership, isolation, evidence and eight quality checks. |
| Verification | Isolated normal, contention and missing-C probes on overlays, then full delivery from app-softpc with global gates and dual publication. |
| Expected Markers | Confirm successive prompt frames with guest cursor activity before one C, original echo and later transitions. Missing C must fail. |
| Asset Needs | Coordinator owns build/s31, per-run output and exit logs, 4 GiB, 20 minutes per batch, 4 minutes idle. Preserve caches and media. |
| Reporting Requirements | Evidence, causal scope, alternatives, recommendation and limitations. |
| Stop Conditions | Unsafe writes, unexpected input changes, unbounded waits or budget exhaustion. |
| Exit Criteria | Focused proof, regression, review, push and clean scratch. Await owner acceptance. |
| Original Owner Request | 好，保持公共十组件冻结，准入T107 S31，采用多agent并行调查Win3.1重启后首字符回显偶发超时的问题，先隔离实测，找到确切原因，给我完整的调查报告和修复建议。 P2 批准修复 |
| Similar-Issue Sweep | Compare other prompt waits, input and rendering transitions. |
