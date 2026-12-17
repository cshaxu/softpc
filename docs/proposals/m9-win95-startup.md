# Investigate intermittent Windows 95 cold starts

Compare fresh overlay runs on the S23 release core against the
[earlier signature](../etc/evidence/softpc/m9-t106-s22-guest-profile.md).
Separate host timeouts, guest waits and disk activity. Locate the
first stalled transition and verify causality with private probes.
Report the smallest justified correction and outstanding limitations.
No production changes or release.

Extend the [cold-start findings](../etc/evidence/softpc/m9-t106-s24-win95.md)
to PIT0 time progression, visible count and IRQ delivery. Compare
frozen reads, reload, outstanding interrupts, acknowledgement, elapsed
phase and snapshot ownership before proposing a unified design.
Compare private candidates against the fixed XP baseline and report
the affected components, file sizes and remaining qualification work.
Leave implementation subject to approval.
