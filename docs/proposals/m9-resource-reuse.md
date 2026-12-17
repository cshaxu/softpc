# Audit repeated work across all components

Requested during T106 S16 for the next S. Cover all SoftPC components,
including the eight shared source and test packages, App, mirror and
templates. Audit access does not authorize editing frozen code.

Freeze the file inventory in directory order at admission. Record each
component, its production path, owner, consumer and measured disposition.
Follow a resource across component boundaries, from open or allocation
through validation, use, transfer and destruction. Look for repeated
reads, rehashing or decoding, unnecessary copies, reconstruction of
discarded state, redundant conversions and duplicate work between calls.
Include startup, snapshot save/load, disk, frames, audio and normal
execution. Check that the tests exercise the real consumer.

Use counts, sizes and elapsed times under comparable representative
workloads. Distinguish required revalidation of mutable inputs from
waste. Prefer transferring verified objects and coalescing work over
caches, flags or alternative execution paths. Rank opportunities by
measured cost, ownership complexity and regression risk. Mark every
inventory member as justified, actionable or explicitly unresolved.
Report evidence, proposed checks and implementation scope before changes.
