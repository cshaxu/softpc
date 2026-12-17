# Snapshot load timing

Measure the actual ME snapshot with 95 as a size control, separating
archive decoding, attachment validation and reset through paused state.
Use temporary instrumentation only in build. Separate observation from
any proposed implementation and preserve archive and disk identity.

## Implementation after measurement

Inspect SoftPC and NXVM app digest consumers before choosing an API.
Provide Base SHA-256 over byte chunks and let Storage digest a medium through Base. Keep NXVM read-only.
Coalesce reads across clean pages without crossing dirty pages or the
requested range. Transfer the verified medium itself when possible.
Respect exclusive direct attachments, changes of mode, repeated preparation,
partial failure, disposal and the existing archive format. Measure the
real overlay archives and verify the full suite on the final candidate.
The [next audit](../proposals/m9-resource-reuse.md) covers the wider component tree.
