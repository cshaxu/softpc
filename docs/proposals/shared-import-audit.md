# Shared import audit

## P1 scope and decision rule

Compare SoftPC b23aecea with NXVM master 145890d0de2b1a3bbbfe78c020d0cc7563cbac57.
Cover the union of tracked paths in each pair of source and test roots below.
Keep identical trees. For each difference, require a valid manifest, trace
the affected callers and imports, and recommend verbatim sync or identify a
blocker. Finish when every path has a disposition. P1 authorized audit only.

## Inventory

Counts exclude the one manifest per root. Git tree identities include it.

| Package | Source payloads | Test payloads | Source disposition | Test disposition |
| --- | ---: | ---: | --- | --- |
| lib | 122 | 87 | Identical | Identical |
| kvm | 55 | 34 | Identical | Identical |
| emulator | 33 | 25 | Identical | Identical |
| exe-nxvm | 11 | 4 | Sync two files | Identical |
| x86-debug | 18 | 10 | Identical | Identical |
| ibmpc-product | 18 | 11 | Identical | Identical |

Compared git ls-tree results and raw SHA-256 for each tracked working file
in place. Each side had 428 matching manifest entries and 12 manifests.
No missing or extra tracked payloads. Of 440 paths, 438 matched across
repositories. Upstream advanced from c7389aa152 to 145890d0de during review.
The twelve roots did not change and the latter matched remote master.

## Disposition

NXVM 46313769f41624487ec7a8090f51c4e4eaa38633 changes only
src/exe-nxvm/product.c and its MANIFEST.sha256 (+1/-2 total).
The tree changes from ccb73a45afb3ec27bfa12c0625deaa81ebff3522 to
a09cab03e33ee86893e7b9d0d813a3c959b65db5. The workspace query drops a
process-wide DPI setter. It still subtracts the window frame, checks the
dimensions and returns the same packed format in the existing DPI context.
No new branch, state, dependency or ABI change.

Search for workspace, SetProcessDpiAwarenessContext and the old hashes in
source, tests and build wiring found no SoftPC call or external pin requiring
adaptation. src/app-softpc/product/main.c uses the host run callback.
NXVM src/app-runos/product/main.c calls workspace before launch and board
display prefers a subsequent viewport. Its test adjustments and repository
pin belong to NXVM. No other package or launcher update is required.

NXVM RunOS M2 T45 S4 records a 144 DPI scaling check and a DOS reset timing
miss (1418.651 ms against 1000 ms) followed by a passing resume. No evidence
links that miss to this callback. This audit did not run a SoftPC candidate.

## P2 delivery

Owner approved the two-file sync and full delivery. The staged source tree
matches NXVM 145890d0de in all twelve roots, including the expected host
tree a09cab03e33ee86893e7b9d0d813a3c959b65db5. Compared the complete
on-disk file sets and bytes in place. All 440 files matched and every
manifest described its entire payload with correct SHA-256.

Run 28980-4122 used full --from exe-nxvm on 414b3a61, four slots and
isolated desktops. Reused Lib, KVM, Emulator, Debug and IBMPC providers.
The 105 selected cases passed. The other 123 public cases and ten unchanged
conditional checks were outside this run. Both releases verified the fresh
host and DLL with their embedded timestamps and preserved each INI.

| Phase | Slot seconds | Wall seconds |
| --- | ---: | ---: |
| Build including configuration | 16.547 | 9.916 |
| Foundation | 8.559 | 8.559 |
| L0 host, 5 | 0.567 | 0.528 |
| L1, 73 | 31.130 | 11.143 |
| Repository checks, 7 | 20.757 | 11.051 |
| L2, 20 | 43.278 | 18.222 |

### Eight checks

1. Performance. SoftPC does not call workspace. No guest speed claim.
   This changed-input run took 51.027 s before Git. Configuration took
   5.053 s and compilation and linking 4.863 s. CTest inventory accounted
   for 8.265 s of setup. An isolated repeat of the same JSON enumeration
   took 0.215 s for 238 names. The delay did not reproduce and its cause
   remains unknown. The overlapping queue took 26.551 s, including a
   6.65 s source gate and 18.22 s boot test. This is not a warm baseline.
2. Complexity. One unconditional setter removed. No control flow or
   persistent state added. Workspace branch count unchanged.
3. Boundaries. The host queries the current workspace without choosing
   process policy. No App, backend, public header or mirror edits.
4. Simplicity. One source line removed, one manifest hash replaced.
   No compatibility switch or fallback.
5. Dependencies. Unchanged build targets and service ABI. NXVM remains
   comparison material only.
6. Correspondence. Host configuration, presentation, both manifests
   and service checks passed. Product tests exercised both CPU profiles,
   real desktop and native audio. RunOS scaling was not retested here.
7. Execution. Ten build steps, three objects including two timestamp
   entries, four links, one test replacement. Publication took 1.587 s.
   No inner suite rerun.
8. Consistency. The upstream file and manifest are byte-identical.
   Neither naming nor test registration diverged.
