# Shared import audit

## P1 scope and decision rule

Compare SoftPC b23aecea with NXVM master 145890d0de2b1a3bbbfe78c020d0cc7563cbac57.
Cover the union of tracked paths in each pair of source and test roots below.
Keep identical trees. For each difference, require a valid manifest, trace
the affected callers and imports, and recommend verbatim sync or identify a
blocker. Finish when every path has a disposition. No implementation authorized.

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
If approved, sync both files unchanged, compare all tree IDs again and run
the full SoftPC suite including isolated console and window scenarios.
