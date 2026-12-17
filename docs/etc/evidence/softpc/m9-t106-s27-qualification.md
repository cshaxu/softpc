# T106 S27 qualification efficiency

## P1 baseline and accounting

Start from 2a9a5b39. Count each root x86 test once by name and execution
class. Record configuration, all-target build, background, native and
publication separately. Use the [qualification recipe](../../../design/CODING.md#qualification).
Keep product flags, both guest CPU profiles, timeouts, desktop resources
and assertions intact. No timing observation licenses skipping a case.

For a cold compiler run copy tracked build inputs into an isolated
tree, use the plain Ninja Release and tests presets, eight jobs and no
compiler launcher. The first fixture omitted the XP manifest and the
ROM gate stopped it. A fresh copy with the pinned manifest configured
in 13.200 s and built in 289.372 s. This measures an empty object tree,
not a flushed OS file cache. Do not reset the persistent trees.

The first warm pass with WinLibs CMake 4.3.3 took 4.211 s to configure
and 12.378 s to rebuild. Background took 337.25 s with 212/216 passes.
Both x86 corpus negatives timed out at 30 s and the Lib test-boundary
and test Types boundary selftests at 60 s. Native tests did not start.
Parallel investigations overlapped this diagnostic pass. Even three
version queries took 0.584/0.489/0.470 s against 0.142/0.123/0.127 s
with Kitware 4.4.1. Process startup is material. These observations
cannot establish a product or verifier regression.

Use Kitware 4.4.1 for both reference and final comparisons, in the
job environment only. Keep compiler, launcher and preset fixed.
Changing CMake invalidates Ninja command lines even on cache hits.
Exclude this transition from steady-state incremental build savings.

The transition build took 6.485 + 153.784 s. The subsequent unchanged
configuration and 11-step rebuild took 3.554 + 11.986 s. The inventory
contains 189 unit, 16 integration and 19 checks. All 216 background
cases ran in 110.43 s. The four earlier timeouts passed, but the
Win3.1 full-screen EXIT roundtrip stopped at stage 8 with a text prompt
after 39.11 s. The unchanged isolated retry passed in 44.61 s, and
8/8 native tests passed in 16.79 s. The earlier 4.3.3 run also passed
this guest case. Cause unproven. Keep the original assertions and
compare stages individually, without counting a failed run as a win.

## P2 Types layout

The selftest repeatedly copied and scanned unrelated platform declarations
in each probe tree. Make the initial fixture contain just the test inputs.
Populate the original Types tree before testing the 16 alias-sensitive
cases. Run valid probes in local function scope and keep one child process
per expected fatal diagnostic. The independent real layout check still
runs over the full library. Both DAG directions still use the same real
include and link verifier.

Kitware CMake expanded script traces for trial, reference and final
candidate took 31.434, 50.088 and 32.364 s. The final script explicitly
sets the CMake policy range for in-process includes. Compared as multisets,
all 323 writes and 245 negative argument/command pairs agree, including
diagnostic expressions. All 81 valid checks remain and one more verifies
the restored fixture. Child invocations fell from 326 to 245. These
focused samples overlapped other host activity. Rely on process counts
and the final suite for confirmation.

## P3 Configuration and dependencies

The root build-ownership check expanded every source with filesystem
path conversion. Normalize slash spelling and resolve dot components
lexically with cmake_path. Retain file(RELATIVE_PATH) for Windows case
and volume behavior. Compared both mappings on 290 C paths and four
absolute, case and separator variants. No mismatches. Before/after/
after/before path-loop timings were 267.641/20.923/32.112/238.395 ms.
This measures only the loop. Other absolute root conversions in
manifests are one-time costs.

The unchanged build still touches build.stamp, rebuilds composition
outside ccache and relinks dependent programs. Splitting the shared
monitor target would not remove the launcher's LTO link. Keep the
current component and freshness boundaries. Unchanged C-VID inputs
need no regeneration. Retain glob tracking for removed templates.

## P4 Fixture setup and scheduling

Apply the same local success and isolated rejection rule to check_fixture.
The two XP mirror and two convergence successes no longer need child
processes. Compare both complete fixture scripts on Kitware, A/B/B/A
2.065/1.532/1.593/1.935 s. All nine failure probes still require the
expected message and nonzero status. The inward selftest only expects
failures. The x86 cases are treated together in P5.

Reviewed RUN_SERIAL, PROCESSORS, RESOURCE_LOCK and fixture directories.
Retain serialization for the Types and Emulator subprocess storms given
baseline timeouts. The restart boot fixture needs all eight slots for
bounded guest waits. Native audio and desktop jobs retain exclusive
device use. The remaining background cases have isolated directories.
No timeout, assertion or test resource reservation was relaxed.

## P5 Repository gates

Use one Node process for the x86 fixture sequence. Recreate the actual
checker maps per invocation, including search histories and source
contents. Keep the CLI for the full compilation database. Check the
same 46 ordered file/header pairs and ten further rejections, including
LF and CRLF, shadowing, absolute paths, forbidden implementation files
and raw calls. Keep the legal graph. The isolated candidate/reference/
candidate runs took 2.123/43.157/1.916 s. A bad machine import also
failed through the CLI.

For the component gate walk the existing layer order once, checking
only outward references and target prefixes. Keep both root checks
even on the outermost layer. Isolated candidate/reference/reference/
candidate timings were 1.474/2.363/1.899/1.745 s. Markdown links already
read each document once. Keep separate structure and existence checks.
C-VID builds exercise distinct regeneration and failure states.

Cross-checked all 25 layer pairs in both the source-path and test
target cases against the original gate. All 50 outcomes agreed.

## P6 final review

The first published candidate at 364480fe exposed a missed Lib test
manifest entry. The existing gate rejected the old digest. Verified
that the old hash matched the baseline and the new hash matched the
isolated candidate, refreshed only that row, reran the manifest gate
and repeated the full build, publication and test procedure.

### Seven areas

1. Performance. The measured operations are the qualification stages.
   No guest or renderer algorithms changed. Compare matched stages
   below. The isolated A/B results are stronger than end-to-end wall
   times under changing external load.
2. Complexity. Use a textual cyclomatic proxy across the seven
   logical build and test scripts. Count one entry per script and
   named function, plus conditional and loop decisions. Count CMake
   line-leading if, elseif, foreach, while and AND/OR tokens. For JS
   exclude whole-line comments and count if, case, for, while, catch,
   logical AND/OR, nullish coalescing and spaced ternaries. Arrow
   bodies count with the enclosing scope. Decision tokens fell from
   205 to 197. With entries the estimate fell from 223 to 216.
   The largest file by decisions remains the x86 checker (71 to 72
   for the CLI guard). The authorization function is unchanged.
3. Components and files. Keep one x86 policy owner with a callable
   entry and independent per-run state. Replace its CMake negative
   harness with a JS test. Leave standalone packages independent of
   the root Node checks. No changes under src.
4. Simplicity. Relative to 2a9a5b39, git diff --numstat for CMakeLists.txt,
   tools and test totals +241/-251, including one digest replacement.
   Root build and tools +216/-232, test +25/-19. No new product state.
5. Dependencies. Path ownership follows the same layers, target
   prefixes and compiler search contexts. The outermost root still
   must exist. Real registration and inward/outward checks cover both
   permitted and forbidden edges.
6. Correspondence. Types probes use the unchanged declaration checker,
   ownership fixtures use the real configure rule and the boundary
   matrix runs the same checker as the production database. Keep the
   real-tree layout and manifest tests with focused fixture checks
   on future edits.
7. Execution efficiency. Isolate exploratory jobs from qualification.
   The interrupted baseline chain did not run native cases until the
   independent retry. Keep a consistent CMake installation across
   iterations to avoid invalidating Ninja commands. No job or private
   source tree is a new build prerequisite.

### Final qualification

| Seconds | Reference | Corrected candidate |
| --- | ---: | ---: |
| Warm configure | 3.554 | 2.801 |
| Warm build, all targets | 11.986 | 10.380 |
| Types layout selftest | 37.10 | 20.85 |
| x86 boundary negatives | 16.41 | 1.59 |
| Inward component scan | 6.79 | 0.88 |
| Background wall | 110.43 (one failure) | 91.03 |
| Native wall | 16.79 | 15.97 |

The reference and final guest restart timings were 44.61 s (isolated
retry) and 44.91 s (full run). Serial work dominates. The final test
wall was 107.00 s. Do not add overlapping check timings or infer a
stable suite-wide percentage from the incomplete reference.

Reconfigured and built all targets via the cached presets after the
manifest correction. The unchanged-source rebuild again refreshed
composition and relinked dependents. Both prior EXEs failed the stale
timestamp control. Both installation targets and the candidate carry
the compiler stamp Dec 17 2026 14:53:52 and SHA-256
07841143F1238E5FF0940F6FB7274E83AAF34E9B235420941F0E4B9DE5F98378.
Publication including checks took 4.926 s. Neither INI changed.
The initial and final name-to-label maps match exactly. All 216
background and 8 native cases passed in the final run. That is
189 unit, 16 integration and 19 checks, with no skipped or repeated
names. Both SPC386 and SPC486 are covered.
