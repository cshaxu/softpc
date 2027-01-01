# Shared Windows test launcher

P1 audit launch sites and history. P2 import both upstream trees unchanged. P3 bind the host tool and queue. P4 migrate native drivers. P5 retire old wiring and enforce ownership. P6 exercise failure cleanup. P7 observe the default desktop and real products independently. P8 qualify and review.

## P1 and P2 baseline

Owner requested S55 through closure after 9ec3d893. Upstream HEAD was the accepted NXVM T623 S78 b5d458ceb64cc1688e49cc37fff633ffc33b75ff. The launcher tree 8b3f91677d558e75c2344f547c5f611624920fb0 has seven files and the host tree ccb73a45afb3ec27bfa12c0625deaa81ebff3522 has twelve. Checked both Git trees, every working file against upstream blob SHA-256, and exact manifest membership (6 and 11 payloads). No runtime reference to another repository. Only main.c and its manifest changed in the host. The extra HWND requirement prevents a line-mode console without a window waiting for Enter. No change to success or the visible private console failure policy.

The historical Terminal error 0x800700e8 named the matching relative executable. Neither this nor the earlier pre-S54 error 6 proves which client activated Terminal. S54 had already replaced CREATE_NEW_CONSOLE and the five-second attach race with parent allocation and inheritance. It still hid a console after allocation.

## P3 through P5 architecture

Before, Node started CTest directly, tools/desktop.c launched desktop drivers and a local private_console object checked console identity. The package ran its own console and child lifecycle inside the supervisor. Now Node launches CTest through the independent Windows launcher. The repository keeps test selection, four slots, timeouts and locks. Desktop registrations invoke that same host tool. Loader, snapshot and sound archive script children use it explicitly. The package path is CMake, pinned headless-run (90 s), launcher job, package driver, then real hosts via the shared native API with NULL command lines. The outer job owns forced cleanup. Driver FreeConsole releases a successful attachment. No desktop switching or fallback.

The host-only build edge invokes upstream bootstrap on demand. The stable executable is a hard link in the build tree, excluded from test relocation and product release. Neither product-only builds nor independent public tests need a new target compiler. Removed the old desktop program, console C/header, object target, authorizations and obsolete generated executables and objects. Kept the queue's original command, working directory and media setup. Ownership checks reject duplicate native launch mechanisms and incorrect routing. The source-generation check recognizes only the host tool output and bootstrap command. C-VID remains the only generated C family.

## P6 and P7 evidence

- Independent top-level launcher builds and hosted CTest consumers passed using GCC 16.1, MSVC 19.43 and clang-cl 22.1.8. Each checked real buffer readback and the first visible GUI window. The product uses i686 MinGW. Two native Broker tests failed the no-window control at display.c line 135 on buffer resize (exit 3221226505) and passed with private geometry. The controls triggered four WerFault starts, all exited. Frontend passed windowless. MSVC started its own vctip and mspdbsrv helpers, left alone as shared compiler services. Two briefly sampled conhosts were gone on follow-up.
- No-window package resize failed at stage 22 error 87. Metadata alone returned 80 by 10 instead of 30 by 10. Explicit viewport correction gave exact 30 by 10 and 30 by 12, but real compact takeover exited 1 at stage 5. Normal-size GUI passed in 10.42 s. An intermediate local variable redefinition was fixed. The split passed in 14.30 and 14.36 s. The private geometry child verifies compact takeover, ver/cls, pause and stop, restoration to 80 by 25 and same-process reboot with stale prompt rejection. A separate windowless console child checks Debug, first visible KVM window, switching, fullscreen, save/load, restart, close and resume. Both submit Monitor exit and require exit code zero. No GUI startup inherits SW_HIDE.
- Host errors passed 21/21. Missing or locked INI, invalid setting and invalid backend returned 2, missing DLL returned 3, missing entry and incompatible ABI returned 4. Native windowless 184–396 ms, open stdin pipe 107–121 ms, redirection 100–118 ms. Checked diagnostics in both redirected modes and status and deadline in all three. No visible private error prompt was provoked on the user's desktop. That interactive branch was reviewed statically.
- Independent counting job and pipe probe passed 35/35, including normal and fast exits, code 77, missing executable, abort 3, raw arguments and streams, broken pipe, orphan, cooperative cancel 130, headless timeout 124 and forced launcher and supervisor death 81. Initial broken-pipe expectation 109 was incorrect, observed ERROR_NO_DATA 232. After correction all counts and pipes drained in 0–31 ms. Twenty sequential runs and four concurrent launches left controller handles 61 to 61 and private desktops 0 to 0. No separate persistent slot leases exist in the CTest queue.

## P8 qualification

First forced run-16080-9176 failed 237/238 in 41.108 s. The source gate treated a host executable build as generated C. Fixed the exact classification and reran the gate and entire suite. This earlier observation also saw an OpenConsole and a Terminal launched by a service parent at 25.192 and 25.355 s. Terminal received foreground and exited at 26.123 s. Other activity included ntsrv and ntcon. No proven initiating client. Do not count that observation as clean.

Final run-16600-14236 passed 238/238 in 30.961 s with all selftests, including package 14.03 s and loader 0.96 s. Slot/elapsed seconds were build 5.690/4.106 (including configure), setup 0.560/0.560, L0 128 cases 15.522/5.204, L1 73 units 17.355/6.258 plus 17 checks 16.340/11.790 (combined 33.695/18.033), L2 20 cases 41.093/17.305. Queue 23.058 s, publication 0.994 s. Both destinations preserved their individual INIs and verified nxvm32.exe acec24a30df37831ec8ab785437eb08eddb408f44eedca3e66bbb2243f555bdb and softpc32.dll 5c6891127339ad1cf50ae101d33d557f6dfd645e8a3bd697b0f4df8b927abaee.

External Default create/show/foreground hooks and 671 process snapshots through five seconds after exit (largest gap 93 ms) saw four creates unrelated to test processes, two invisible system shows and no foreground change. Zero unassigned events. Observed 23 launcher and 12 host starts, no Terminal, OpenConsole or WerFault starts. No test processes, conhosts, console windows or pipes observed outstanding. Desktop inventory 0 to 23 distinct seen to 0. PID 13660 belonged to cc1 until 5.037 s and was reused by Chrome with a different parent at 17.306 s. No user process was touched. Sampling cannot exclude every sub-93 ms process or establish historical causality.

## Eight checks

1. Performance. Kept four slots, real device locks and full forced scope. The extra guest boot is the cost of preserving both incompatible Console contracts. No hot speedup claimed.
2. Complexity. Same P1 C/H branch screen as S54, changed files only. Host 26 to 27 peak 15. Tests 302 to 301 peak 20. Tool C/H 18 to 61 peak 17 to 16 including new job, attachment and independent consumer coverage.
3. Boundaries. Host tool outside public packages. Geometry owned by native scenarios. Product has no tool edge.
4. Simplicity. Git diff --numstat from 9ec3d893. Two src files +2/-2, ten test files +104/-114, eighteen tools +335/-108 including seven upstream files +282, root CMake +23/-15. Local net excluding imported launcher is -57. Three locally maintained implementation files retired.
5. Dependencies. No XP or other AB changes. Local build and imported bootstrap require no external tree.
6. Correspondence. Retained 128/73/20 cases and 17 gates. Product errors, first window, physical geometry and graceful exits exercised separately.
7. Execution. Host reuse through Ninja, no per-case compilation. Evidence includes failed controls and failed full attempt.
8. Consistency. One console and job owner across both repositories. No special product switches or parallel legacy implementation.


## Warm repeat on 89e6e5bc

Run 18308-32325 passed 226/226 in 25.228 s. Standard hot selection, four slots,
isolated desktop. Slot / wall seconds for build 3.179 / 1.796, foundation
0.401 / 0.401, L0 128 cases 7.588 / 4.581, L1 73 cases 15.439 / 5.658,
five repository checks 5.273 / 3.693 and L2 20 cases 41.518 / 17.425.
Both destinations verified, INI unchanged.

Independent default-desktop WinEvent observation recorded WindowsTerminal.exe
PID 9304 in foreground at +17.492 s, visible SHOW at +17.517 and +17.550,
Explorer foreground at +17.672. This does not establish uninterrupted
visibility or an error dialog. OpenConsole and Terminal had service parent
2116. The geometry process was alive, the windowless probe had not started
and other tests overlapped. No initiating client identified. No clean-focus
claim. Process and desktop sampling through five seconds after exit found
no surviving test process or probe desktop (23 distinct probe desktops).
