# T105 completion audit

The owner approved [production mirror convergence](M9-T105-production-mirror-proposal.md)
and autonomous completion. Td S28 changed the rule before implementation.
Registration alone no longer justifies changes for direct-only cases.

| Step | Reviewed P1 | Receiver and result |
| --- | --- | --- |
| [S1](M9-T105-S1-dispatch.md) | b2a1bc90 | Mapped 692 slots, 129 scalar roots and eight nested rules. |
| [S2](M9-T105-S2-scalar.md) | 85482e6e | Six marker calls, two invocation-local bindings and six restored exits. Preserve two measured hot jumps. |
| [S3](M9-T105-S3-bulk.md) | fb407d8e | Restored 186 original intervals. SAS owns scalar dispatch and bulk test entry. |
| [S4](M9-T105-S4-text.md) | 5645507f | Last row and column now repaint at the active pitch. |
| [S5](M9-T105-S5-physical.md) | 1fb51c6c | Reviewed 71 physical files. Restore unused word and alternative sound channel logic while keeping real byte direction and wrap. |
| [S6](M9-T105-S6-recount.md) | 73415699 | Rechecked every baseline identity and peer delta. Final large qualification and both EXEs. |

Reviewed the actual changes against 5482705d. Only seven new-side
templates, nt_cga.c and at_dma.c changed in production. No Compat,
generator, original, configuration, user media or snapshot changes.
Unit and check updates follow the selected entry points. Source +853/-228,
tests and tools +105/-413. The [final recount](../etc/evidence/softpc/m9-t105-final.md)
reconciles all 479 paths, 818 to 622 effective intervals and 4952 to
3901 changed lines. No unclassified sites or TODO or queue transfers.

Each step passed a full repeated cached x86 build, stale rejection,
185 units, 17 checks, 15 integrations and both publications. S1 and S2
include unchanged serial retries recorded in their histories. The S6
publication identity is the final release. The peer was read only.
The restored bulk rules, reverse word DMA and nondefault sound count
sampling retain known XP limitations. Revalidate before connecting a
new caller. The current product does not select those cases.
