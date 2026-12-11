# M9 T100 S18 Demand-Bound Snapshot Observation

Owner accepts and closes S18 on 2026-12-10. Delivery
7d02b783bd3306befff669bcee09657d9c3e5fed is pushed and its actual source/test diff
reviewed. Production +9/-2, tests +14/-0; no shared corpus, mirror or snapshot
format change. Both EXEs are published with tested hashes. All 406 distinct
cases pass after one x64 package-input retry, recorded in the existing TODO.
See [design, measurements and qualification](../etc/evidence/softpc/m9-t100-s18-runtime-opportunities.md).

Owned jobs and scratch are removed; the independent Win98 investigation is
preserved. Git worktree was clean at delivery. No whole-program startup speedup
is claimed. T100 remains open; owner separately admits S19 to diagnose a guest
hang after desktop startup with the latest executable.
