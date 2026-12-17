# Investigate intermittent Windows 95 cold starts

Compare fresh overlay runs on the S23 release core against the
[earlier signature](../etc/evidence/softpc/m9-t106-s22-guest-profile.md).
Separate host timeouts, guest waits and disk activity. Locate the
first stalled transition and verify causality with private probes.
Report the smallest justified correction and outstanding limitations.
No production changes or release.
