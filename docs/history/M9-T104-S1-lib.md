# M9 T104 S1 Lib closure

The owner accepted S1 through P21 at e89aa6c5. The coordinator reviewed
the changed paths against the [plan](M9-T104-shared-component-simplification-proposal.md)
and [ordered evidence](../etc/evidence/softpc/m9-t104-s1.md).
All 201 paths are accounted for. PCM owns endpoint cleanup, the broker
owns bound output locking and KVM owns shared input transitions.
The include and link checks remain independent. No component moved or
acquired an outer dependency.

Reproduce counts with `git diff --numstat 39dd22cd e89aa6c5 -- src/lib test/lib`.
Excluding manifests, 15 production C/header files changed +227/-273,
eight test C files +230/-163 and three build/check files +23/-28.
Total CCN fell from 4952 to 4817. The 21 full cached x86 deliveries
ended with 185 units, 15 integrations, 17 checks and matching publications.
The evidence records the P7 and P13 input anomalies and successful reruns.
Native Linux qualification was outside this Windows delivery.
