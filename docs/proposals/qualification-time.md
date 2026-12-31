# Qualification time

T107 S46 P1. The owner requested a full technical run under 30 seconds and deletion or consolidation of redundant cases. S46 remains open.

## Full delivery

Windows x86, same workspace, warm Ninja and ccache, tools/delivery.cmd full through final recheck before Git. The S45 P28 historical result was 53.682 s.

| Sample | Total seconds | Evidence |
| --- | ---: | --- |
| 67da0f8a baseline | 55.460 | run-13265-3279, 261 passed |
| Single local queue | 54.191 | Single-slot backfill delayed guest |
| Paired background jobs | 48.876 | Guest admitted earlier |
| Combined desktop and restart cases | 38.854 | 260 passed |
| Concurrent image builds | 35.298 | 260 passed |
| Reduced probes | 33.695 | 259 passed |
| VGA test rebuild | 39.104 | 259 passed, first build 5.788 s |
| Final warm | 33.087 | run-16547-24755, 259 passed |

Final configure 2.113 s, builds 2.049 and 2.042 s, publish 0.885 s. Tests 23.555 s including concurrent L0 142 in 5.219 s and local 117 in 23.503 s (75 L1, 20 L2, 22 checks). The desktop lock serializes retirement 5.33 s and package 11.36 s. The frozen retirement fixture checks destruction beyond the old five-second deadline. Keep that proof pending authorization for a deterministic join test. The target was missed by 3.087 s. Individual timings include contention.

Both assets/binary and O:/assets/softpc-win95 verified with their own INIs unchanged. Media unchanged. SHA-256 for nxvm32.exe a7d212bede96612e637e3c066910e3fd41c7418900ca5b64abac0641b3b53908 and softpc32.dll 7592a17c002422ef7eee0060820be3a2f5cf6b9f5229e6bcd00adffe2b337d74.

## Eight-area review

1. Performance. Same-host full wall time fell 40.3%. Restart 29.40 to 18.06 s. Two package runs of 11.37 and 7.75 s became one 11.36 s run. No product workload change. These are individual samples.
2. Complexity. Production unchanged. Named C and JS function estimate in changed tests and tools, one per function plus if, loop, case, catch, logical and conditional decisions after stripping comments and strings. 127 to 126 functions, 920 to 914 total, peak 38 in EGA alignment unchanged. Prompt roundtrip 27 to 28 uses explicit direction selection for two transitions.
3. Ownership. The package test owns both geometries in one process. First raw takeover at 30 by 12 exercises ver and cls, then pause, stop and fresh 80 by 25 boot with banner, debugger and window checks. No separate compact process launch.
4. Simplicity. Production zero lines changed. C tests +42/-74. Remove the separate native MIDI open probe. SB native delivery still opens, sends and cancels SysEx. Lib tests cover capacity with doubles. No separate hardware empty capacity assertion.
5. Dependencies. MinGW DLL imports via services.a. Only packaging requires both images. The package target joins them and checks both timestamps. The first configuration caught the new target in the ownership gate, corrected with its exact name. Shared and XP trees unchanged.
6. Correspondence. Keep paused DOS and running Windows restarts, both PIF directions, first echo, cursor, CLS, EXIT, desktop and idle bound. One paused restart replaces three, two switches per PIF replace six. Lower stress exposure to rare accumulated failures. Both CPU profiles retain all BIOS byte values and full, left and right damage checks using one mode setup. No isolated VGA speed claim.
7. Efficiency. Two CTest invocations replace three. Checks can overlap even if a subsequent result fails. Both branches must finish and all checks must pass. Keep exact starts, JUnit, locks, timeouts and L1 admission before L2. Remove one package copy set and five where processes. Representative Git prefix and drift controls replace repeated repositories, retain all layer selections and actual release checks. No new cache or physical I/O estimate.
8. Symmetry. Both release destinations use the same pair, both CPU tests share geometry coverage. Shared tests keep four slots. Local tests and gates share eight, with paired low-priority work on integration runs to avoid starving the two-slot guest. Registration, ownership, ordering, negative controls and documentation gates passed.
