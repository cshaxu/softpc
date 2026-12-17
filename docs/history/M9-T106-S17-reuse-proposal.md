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

## Coverage at admission

Use Git tree order from `git ls-tree -r --name-only ff68642e -- src test`.
One tracked path is one coverage unit. The 978 paths are the audit
population. Generated copies add no units.

| Directory | Source | Test |
| --- | ---: | ---: |
| app-softpc | 517 | 54 |
| emulator | 28 | 23 |
| lib | 130 | 87 |
| mvdm-templates | 74 | 0 |
| x86-debug | 15 | 9 |
| x86-ibmpc | 13 | 7 |
| Integration and test root | 0 | 21 |
| Total | 777 | 201 |

Assign each path once to a finding or evidence-backed group. For a
justified path identify its consumer and required work, or explain
its supporting role outside runtime. For an actionable path identify
the owner, measured cost, proposed change and regression receiver.
For an unresolved path name the missing evidence and next check.
Reconcile the three sets against the frozen tree without omissions
or duplicates before reporting completion. Record any scope changes.
