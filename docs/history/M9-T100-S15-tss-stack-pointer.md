# M9 T100 S15 TSS Stack Pointer

Closed 2026-12-10 under explicit owner authorization: "好，批准，请你验证这个
问题，如果确实无误，请你准入修复并收口本S。" T100 remains open. The timing
proposal was declined and remains research only.

Executor delivery a79c6ccffda27646a63dc5a8d48444fd205a8d55 is pushed. The
coordinator reviewed the actual commit, production and test changes, mirror
manifest, owner-decision correction, bounded proof and publication evidence.
No additional code-quality defect was found within the changed surface.

The two real TSS consumers now load the whole ESP. Subsequent original stack
operations still use SS.B; IRET/RETF retain their distinct return-frame rules.
No new helper, state, callback, alternate execution route or public ABI exists.
Production is +3/-5 (net -2); tests +63/-3 (net +60). XP-relative difference
grows by one point and six changed lines; it is not described as diff reduction.

Actual CALL/INT matrices run both SPC386/SPC486 on x86/x64: eight stale-ESP
failures per profile before repair, zero afterwards. Cached dual builds and
publication completed. All 406 unique test cases have passing results, without
skips, after the documented manifest correction and isolated x86 package rerun.
That intermittent package observation remains unresolved in TODO; no claim of
first-attempt full success or newly exercised manual guest sessions is made.

INI, snapshots, guest media and public eight trees are unchanged. Task scratch
was removed after promotion; the stable Ninja/ccache roots remain. Cleanup and
documentation checks pass. The closure P changes only status/history records.

See [bounded proof and delivery evidence](../etc/evidence/softpc/m9-t100-s15-call-gate.md)
and [withdrawn timing research](../etc/evidence/softpc/m9-t100-s15-quick-event-timing.md).
