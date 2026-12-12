# C-VID templates

Edit only src/mvdm-templates/new/cvidc. Both trees use the same renderer.
A frame argument counts IUH slots, an enter argument counts bytes,
and clear takes bytes followed by the number of IUH slots to initialize.
Only normal entries bind storage. Continuations stay in the rule body.

The root [target](../CvidSources.cmake) owns the 34 outputs in each
build tree's generated/cvidc directory. Both CPU profiles consume these
same bytes. The renderer emits the LF Git bodies. The
[checkout step](../MaterializeCvid.cmake) uses new/cvidc/crlf.txt to
materialize the 22 recorded CRLF files. The other 12 retain LF. No rule
patches, external sources, alternate compiler inputs or metadata copies.

Run the full cached x86 build and then the independent checks from the root.

    cmake --preset ninja-ccache-gcc-x86-release
    cmake --build --preset ninja-ccache-tests-x86
    ctest --preset ninja-ccache-test-x86 -R "cvid|xp_mirror|standalone_source_boundary"

The checks pin the original tree and renderer to NTVDM64 ee92789c2,
verify the [XP blobs and SoftPC bytes](../../docs/etc/evidence/softpc/m9-t101-s5-units.tsv)
and test regeneration in isolation. Keep migration evidence immutable.
Future approved code changes need separate current hashes.

## Comparison

    node tools/Audit-MirrorDiff.mjs --templates
    node tools/Audit-MirrorDiff.mjs --peer-root ../ntvdm64

Use the union of all files including additions and removals. Compare
original to new for XP and peer new to local new for cross-project review.
The peer command first requires identical original trees and render.cmake.
It is optional and never used for construction or acceptance. Count Git
zero-context hunks and added and deleted lines with no rename detection
or filtering of whitespace, line endings, comments, directives or metadata.
U3 is supplementary. Count generated C zero times. Retain physical counts
as historical evidence. For the entire mirror, add the template totals to
the enabled non-template totals from the reviewed directory ledger.

    git diff --no-index --no-renames -U0 src/mvdm-templates/original src/mvdm-templates/new

A diff exit of 1 means differences. Keep all adaptations in new. The
renderer must remain project-independent.
