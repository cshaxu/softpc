# M9 T106 S20 contract review

Baseline 0a8ebf3a. The owner reopened the shared packages for this work
only. One coordinator checked and merged parallel Lib, Emulator and x86
reviews with the SoftPC and integration review. Later performance work
remains in the [queue](../../../states/QUEUE.md).

## Inventory

Tracked paths from git ls-tree under src and test, including manifests,
build lists and registration. The second count covers C, headers, .in
and .tpl files. Other files establish ownership and build coverage.
Screening and caller review are distinct. This is a review of repeated
checks and lifetime contracts, not a proof of reachability for every
branch of an operating system.

| Owner | src paths / code | test paths / code |
| --- | ---: | ---: |
| App Compat | 50 / 50 | 15 / 15 |
| App Machine | 15 / 15 | 16 / 16 |
| App Product | 9 / 8 | 2 / 2 |
| App shared value and test fixtures | 1 / 1 | 6 / 6 |
| XP mirror | 442 / 437 | 15 / 15 |
| Emulator | 28 / 19 | 23 / 19 |
| Lib | 130 / 113 | 87 / 80 |
| Templates, both trees | 74 / 74 | 0 |
| x86-debug | 15 / 10 | 9 / 6 |
| x86-ibmpc | 13 / 8 | 7 / 4 |
| Integration | 0 | 13 / 11 |
| Test root | 0 | 8 / 0 |
| Total | 777 / 735 | 201 / 174 |

Audit-MirrorDiff selected the pinned XP SP1 a2f6d7c93 blobs and 37
template pairs. 479 paths, 82 different, 636 U0, 450 U3, +2480/-2481.
The six excluded whole deletions leave 630 sites and +2480/-1514.
Of the U0 groups, 135 contain added if, memset or selected early return
tokens (LIB_, FALSE, NULL or 0). Keep address translation and page
crossing, guest mode and pitch clipping, DMA command position, event
identity and device checkpoint limits. Caller validation of the snapshot
container cannot establish a valid device index, an allocated event table,
a current IRQ or a drawable guest geometry. Keep LocalStorage selection
in the templates. No change to either mirror representation.

## Seven questions and production owners

1. **Required arguments.** The App publishes callbacks only for a bound
   VM. Driver creation installs a machine. Emulator creation requires
   copy_frame and input delivery. Publication passes writer slots and
   addresses of local results. Input passes a local event. CCPU passes
   an entry by address. The storage private file calls take a live file
   and byte_count receives caller storage. Keep public null rejection,
   nullable eject paths and optional sinks.
2. **State.** The removable-media request producer checks the driver's
   optional capability before queueing. The consumer uses this immutable
   binding. Session run binds UI and Machine before draining the queue.
   Keep outstanding request, generation, lock, wake failure, active and
   actual reset checks. PCM flush resolves inactive status under the
   stream lock and preserves earlier faults. Only snapshot_begin owns
   the idle check. Bind the writer after success. Keep readiness reset
   because a parked executor can accept another save.
3. **Initialization and disposal.** Broker installs all binding fields
   before publication. A failed Machine creation cleans its own partial
   allocations. Staged image ownership ends before restore_pending is
   cleared or on driver destruction. Failed reads still dispose the
   temporary image. Capture exit is an infallible private reset. It
   cannot restart the host clock.
4. **Repeated validation.** KVM Console borrows a validated immutable
   frame. The validated stride covers the visible extent and a cell's
   five bytes cover the two plus three mapped bytes. Keep validation
   on the producing side and after actual conversions. Window and
   Console delegate exchange argument checks to the mailbox. Monitor
   validates row sets before appending and bounds the formatter count.
   Both attached media path arrays have archive capacity. Validate paths
   on attachment and archive input, copy once at capture.
5. **Error ownership.** The debugger records the first access status.
   command_report_access resets run state and emits the final message.
   Do not format intermediate messages which would be discarded. Stop on
   a short read. Keep failure handling for output growth, file positioning,
   replacement and close, queued requests and timer changes.
6. **Unused layers.** Tokenize the debugger's bounded private command
   buffer once. Preserve distinct continuation storage. Read the same
   paused EIP once for initial defaults. Drop private register forwarding.
   xasm32_assemble_paragraph validates the assembler inputs. IBM PC entry
   supplies the configuration and monitor callback arguments. Preserve
   optional extensions, address wrapping and user syntax handling.
7. **Test contracts.** Move null output coverage to the public storage
   read operation. Remove direct private null queue and capture calls.
   Keep queue allocation failure, teardown races, clock failure, nested
   checkpoint refusal, cross-process restore and the full device tests.
   Exercise empty driver publication, PCM input validation and a single
   short debug response with prompt recovery.

## Final candidate self-review

The initial pass ran all 223 cases before self-review removed two
unused presentation_state functions and machine_result_name. Neither
source nor fixtures had consumers. Driver and VGA tests provide the
presentation output storage. The static DIB owns its pixel array and
only returns success with an info block and initialized positive
dimensions. Retain header and format checks, dirty readiness and the
text geometry match. Monitor clears the result and supplies parsed
words and arguments. The IBM PC binding installs the machine. The App
extension no longer clears that same result or rechecks these inputs.
The debugger dispatches only a nonempty, successfully parsed command.
A malformed quote and whitespace-only input exercise both skipped paths.

Cyclomatic estimates use the same lexical counter on both revisions.
Strip comments and double-quoted strings, count one per recognized
function plus if, for, while, case, logical AND, logical OR and ternary
markers. Include unchanged functions in changed C/H files. This is a
source estimate rather than compiler control-flow analysis.

| Owner | Files | Git + / - | Functions | Complexity |
| --- | ---: | ---: | ---: | ---: |
| Lib | 10 | 17 / 39 | 120 → 120 | 705 → 676 |
| Emulator | 8 | 40 / 101 | 160 → 160 | 975 → 896 |
| x86-debug | 2 | 65 / 177 | 473 → 471 | 2878 → 2830 |
| x86-ibmpc | 2 | 1 / 5 | 14 → 14 | 73 → 65 |
| SoftPC | 9 | 28 / 95 | 97 → 94 | 521 → 443 |
| Production | 31 | 151 / 417 | 864 → 859 | 5152 → 4910 |
| Tests | 9 | 25 / 19 | 96 → 96 | 553 → 554 |

The production peak stays 263 in gettoken. x86_debug_submit_line
rises from 26 to 27 because the access error takes precedence over
syntax output. The debugger command file drops from 767 to 722.
The test peak stays 47. The linear fixture adds blank-command and
failure assertions. No file split, merge or new dependency. One
unconsumed Compat declaration removed from the platform interface.
Private snapshot_finish becomes void. No exported shared signature,
media format, guest instruction, snapshot encoding or INI changes.

Storage page count is ceil(byte_count / 4096), so even at maximum
lib_size the table of four- or eight-byte pointers fits. Allocation
failure remains observable. Public input, missing devices, optional
callbacks and transient ownership are separate from these invariants.
Base and Types preserve platform status and external argument checks.
The shared manifests cover production and test edits together.

### Measurement

Isolate the linear fixture with x86 Release flags. Alternate baseline
and final command.c in ABBA order three times against the same fake
paused machine. For each sample submit 300000 pairs of a three-byte
XE write and an unterminated quote. Check three writes, middle byte,
syntax error and zero writes for malformed input. Measure the loop
with the host performance counter. Samples in milliseconds during the
first qualification, with overlapping ranges.

| Revision | Samples | Median |
| --- | --- | ---: |
| 0a8ebf3a | 641.199, 711.956, 634.665, 668.239, 579.781, 668.668 | 654.719 |
| Final | 630.622, 674.736, 602.416, 639.063, 619.209, 623.343 | 626.983 |

This measures parsing and mocked dispatch only. No guest-wide speedup
claimed. The debugger context loses a 256-byte copy. No new algorithm
or guest optimization was admitted.

### Execution

Four concurrent review owners used one shared build directory and one
publisher. The first qualification passed 215 background tests in
326.53 s and eight serial tests in 18.59 s. Doing the second caller
sweep before building would have saved one qualification. Repeat the
full qualification after the final cleanup to avoid relying on earlier
binaries.

### Final qualification

Two full cached x86 Release builds refreshed the composition object.
The previous publication failed the freshness check as expected.
215/215 background cases passed in 314.84 s. The first desktop and
audio pass had one failure in compact_console at stage 16. The visible
line was `opause` where the fixture wrote `pause`. The source of the
extra character remains unknown. No code, assertions or timeouts
changed. Three consecutive standalone repeats passed in 3.81, 3.36
and 3.34 s. The complete serial group then passed 8/8 in 14.65 s.
Matched the CTest inventory by name, 188 unit, 19 checks and 16
integration tests. Both SPC386 and SPC486 VGA fixtures passed.
No native Linux run.

The package and both softpc32.exe destinations matched the embedded
Dec 17 2026 10:16:59 timestamp and SHA-256
`a5c0494b31b49cc3aea676c64312bb181ba736918ed02a18cb56796bc28ef6b4`.
The Win95 transaction needed committed-journal cleanup after replacement.
Publish recovery completed without closing any guest. Rechecked all
three hashes after recovery.
