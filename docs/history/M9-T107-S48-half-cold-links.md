# Half-cold link study

T107 S48 P1, baseline 7f8beb09. Research only. Count primary image edges
in a fresh full Ninja build, retaining ccache. Reconcile the earlier 160
estimate with the actual graph. Compare target classes, CPU contracts,
incremental LTO and scheduler costs under an isolated binary root. Preserve
product optimization, target and process isolation, test cases, resource
locks, gates and both CPU profiles. Do not copy sources or ship candidates.

## P1 investigation

The graph contains 156 EXEs and five DLLs. Count the primary image
instead of retaining the last output per Ninja command. The nxvm32.exe
edge also emits an import archive. The 161 images comprise 104 shared
test executables (44 Lib, 25 KVM, 19 Emulator, seven Debug, seven IBMPC,
two host), 51 local test executables, four loader fixtures and two products.

GCC 16.1.0 generates 25 incremental LTO images. The seed LTRANS objects
had only five distinct digests. There were 17 ordinary SPC486 and five
ordinary SPC386 consumers, two different wrapped CPU profile tests and
the separate product DLL. The latter three keep private caches. Never
share a writable MinGW LTO directory between concurrent linkers.

Use the release Ninja ccache preset at build/.ninja/s48 with the normal
full target list. Reset the binary tree between samples. The initial
warm-up (85 misses) is excluded. Change only generated experimental
edges. Split the 17 ordinary 486 links round-robin into three groups of
6/6/5 and the five 386 links into one group. Assign each group a separate
incremental directory and depth-one Ninja link pool. No private object
injection, source copies, test consolidation or change to optimization.
Only one build invocation may own this binary tree.

## Alternatives

Earlier exploratory samples before the four-job instruction, build only
in seconds, do not predict four-job performance.

- Eight jobs, new LTO directories 35.965 and 42.065. Retaining each
  target's warm LTO directory gave 22.861 but requires surviving caches.
- Two serialized groups gave 34.704 and 33.946. The 17-link queue
  outlasted other work. Four groups gave 26.360 and 33.074.
- Twelve jobs 33.280 ungrouped, 23.636 grouped. Out of scope.
- Fat objects and disabling test LTO gave 27.433 at eight jobs but
  changed 24 executable code sections. Reject this coverage trade.
- More test dispatchers broaden relink scope and complicate fixture
  isolation. Seven of 16 apparent public groups had symbol collisions.
  Even the conservative 29-to-eight estimate concerns light links only.
  Keep the current test and process boundaries.

## Four-job decision samples

Same binary path, fresh Ninja and LTO state each time. Each completed
789 edges with 581 hits and three misses among 584 ccache requests.
Times are seconds. Slot sums use actual Ninja edge intervals and do
not measure CPU time or physical I/O.

| Run | Configure | Build wall | Object slots | 136 light slots | 25 LTO slots | Total slots |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Baseline 1 | 4.669 | 62.111 | 84.84 | 31.99 | 118.55 | 246.94 |
| Grouped 1 | 4.673 | 42.001 | 80.73 | 32.27 | 42.84 | 166.53 |
| Baseline 2 | 4.954 | 69.087 | 84.27 | 38.14 | 141.51 | 274.75 |
| Grouped 2 | 5.918 | 55.531 | 106.73 | 41.19 | 58.71 | 220.12 |

Mean build wall fell from 65.599 to 48.766 (25.7%). Two paired
observations do not establish a stable bound. The 25 LTO links still
ran, but their final cached LTRANS objects fell from 25 to seven,
4,084,595 to 1,143,127 bytes. No pool had overlapping link intervals.
All 161 PE .text sections matched baseline 1 in all four runs. This
does not assert identical files or certify different future inputs.

The last grouped build matched all 263 registered names and commands
after normalizing build roots. Apply the normal docs-only selection
(exclude nine unrelated tool self-tests). Run L0 and local sequentially,
each at four slots on a separate noninteractive Windows desktop, using
the existing queue, package fixture and CTest. L0 150/150 in 10.68 s,
37.78 slot seconds. Local 103/104 in 28.02 s including 11/11 gates,
73/73 L1 and 19/20 L2. Five of six desktop cases and both native audio
cases passed. The initial inventory attempt before build completion
was rejected before test execution.

The package smoke test timed out at Stage 16, error 1460, with
Machine resumed. last visible after save/reset/stop/load/resume.
Alternating isolated desktop retries on baseline 1, grouped 2,
baseline 2 and grouped 2 all failed at that same point (11.05, 10.44,
10.64 and 10.52 s). This also affects the unchanged link plan. No
root cause assigned, no desktop switch, retry waiver or relaxed test.

## Recommendation and quality review

Investigate Stage 16 on the isolated desktop before acceptance. Then
consider only the existing root GNU Ninja LTO section. Use bounded
single-writer pools, deterministic per-profile membership and private
fallback for other targets. Validate warm and incremental invalidation,
including changes to the four LTO objects and profile-specific wrapping.
Keep job count at four. No cache manager or extra runtime state.
Existing presets still list eight jobs. This study overrides them only
in disposable runs.

Performance evidence above. Production and test lines, complexity,
module boundaries, dependency direction, ABI and test ownership remain
unchanged. No repeated implementation or new dispatch framework. One
symmetric grouping rule per CPU with exceptions for distinct contracts.
The study preserves all cases but does not pass full acceptance. No
production, build, test or release change. Pending owner review.

## Approved follow-up

P2 isolate Stage 16. P3 enforce four jobs and private desktops. P4 group test links. P5 verify invalidation and timings. P6 qualify and deliver.

## Implementation evidence

P2 observed a matching Running title followed by error 1460 in WM_NULL
at 1,047 ms, before the next pause was sent. The same live probe returned
success at 2,047 ms after load, 2,000 ms after restart and 2,032 ms after
recreation. The readiness probe now consumes only the remainder of the
existing ten-second window deadline. No command replay or extra sleep.
Two consecutive private desktop package runs passed in 17.14 and 16.98 s.

P3 gives every desktop case a private Win32 desktop, keeping native
interaction, job cleanup, CTest locks and the package supervisor.
The foundation, shared and local queues no longer contend across trees.
P4 uses per-target job pools in the existing CMake graph. P5 measured
5.672 s configure and 54.022 s half-cold build, 2.184 s warm. Changing
only the isolated SPC486 c_main object compile flags (-fno-inline)
rebuilt 20 images including both product timestamps in 17.849 s. Each
486 cache acquired a second LTRANS object, both 386 caches stayed at one.

P6 preserves production behavior and all shared directories. The only
new process helper owns OS isolation and child lifetime. The driver
keeps its single deadline and the scheduler removes concurrent suite
state. No ABI or mirror changes. Coverage includes both profiles and
the existing failure, lifecycle, real desktop and native audio checks.

The first full run passed 261/263. Under private desktop churn, the modal
test hit its existing 15 s watchdog and package switching stopped after
the first CAF. Wait-chain sampling of a separate window probe showed a
thread join at teardown. The modal trace included MsCtfMonitor, MSCTF
and COM activation. A noninteractive station broke real capture and was
rejected. A hidden EDIT without focus reproduced exit 99. Giving that
control initial focus in the launcher kept activation off the short-lived
guest thread (modal passed in 0.33 s). The launcher pumps messages for
the child's lifetime without switching desktops. All six native desktop
tests passed twice in 25.74 s, with all original watchdogs and assertions.

## Full candidate

Four jobs, no background exclusions. 263/263 passed in 37.829 s
through technical recheck. Actual wall spans and summed worker seconds
are distinct. Serial setup counts as one slot.

| Phase | Passed | Slot s | Wall s |
| --- | ---: | ---: | ---: |
| Configure and cached build | 8 Ninja steps | 4.750 | 3.414 |
| Inventory, setup and repository gates | 20 | 17.523 | 5.366 |
| L0 | 150 | 19.552 | 5.196 |
| L1 | 73 | 27.307 | 10.017 |
| L2 | 20 | 38.760 | 17.108 |

Ninja intervals count each multi-output command once (2.906 slot s,
1.570 s wall excluding configure). JUnit supplies case times. L1/L2
spans use the first start and last result per tier, overlapping 6.419 s.
The local invocation took 20.820 s including CTest overhead. Inventory
alone took 0.300 s. Other wall time includes discovery, input checks,
test packaging, dual publication and final checks. Both timestamped
images and unchanged INIs verified. All six desktop cases and both
native audio cases passed. Earlier rejected timing instrumentation
stopped before compilation and was replaced with a passive observer. An earlier 57.377 s technical pass lacked
handoff counts. Review rejected that report. Restoring the counts and
rerunning full qualification produced the results above. Two isolated
unchanged builds refreshed both stamp objects and both embedded times
from 13:07:37 to 13:07:39.
