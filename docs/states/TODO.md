# Long-Term Review Ledger

- [ ] TODO(Medium) SoftPC display maintainer. Admit a separate VGA rendering
  repair when reviewing non-default mode 13h pitch and wrapped updates.
  Reproduce the [S3 P2 frame differences](../history/M9-T102-S3-mirror-reductions-proposal.md#vga-redraw-comparison),
  verify expected pixel positions independently, and reconcile row stride
  and horizontal units without changing other EGA or VGA painters.

- [ ] TODO(Medium) SoftPC queue maintainer. On approval for the
  [wrapped event dispatch case](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-150-midi-transition),
  unlink the dispatched object while retaining insertion order for explicit
  cancellation. Verify both queue kinds through capture and restore.
