# Documentation Rules

Apply the shared [documentation-governance skill](https://github.com/cshaxu/skills/blob/main/documentation-governance/SKILL.md).
This document adds the SoftPC-specific topology and authority boundaries.

`docs/README.md` is the sole entry point. Its direct directories are exactly
`rules/`, `design/`, `states/`, `proposals/`, `history/`, and `etc/`. `rules/`
contains exactly this document plus `EXECUTION.md`, `ARCHITECTURE.md`, and
`CODING.md`; `design/` contains exactly `GOAL.md`, `ARCHITECTURE.md`,
`CODING.md`, `UI.md`, and `ROADMAP.md`.

| Location | Owns | Does not own |
| --- | --- | --- |
| `rules/` | Enforceable constraints. | Concrete product design or task state. |
| `design/` | Current goal, component/source/UI design, milestones. | Rule copies or active task contracts. |
| `states/CURRENT.md` | One active packet, current baseline, recent closure summaries. | Long task narratives or queue detail. |
| `states/QUEUE.md` | Ordered unnumbered candidate links. | Active work or version allocation. |
| `states/TODO.md` | Deferred debt and admission trigger. | Hidden queue work or completed facts. |
| `proposals/` | Unnumbered candidates and the active packet brief. | Current authority after admission. |
| `history/` | Completed step and task records, governance records and retained proposals. | Current rules, design, or status. |
| `etc/` | Indexed evidence/supporting detail. | Competing rules, design, queue, or state. |

One subject has one current authority; link rather than copy. Root `README.md`,
`AGENTS.md` and `CONTRIBUTING.md` direct readers to the authorities.
The root README may give a concise quick start and package instructions.
Link to current UI, qualification and execution requirements for details.
Keep mutable user settings in the INI. `etc/README.md` indexes
every supporting subtree with owner, purpose, and promotion/retirement rule.
Historical terminology remains historical. Do not place local media paths,
guest data, generated traces, or build outputs in tracked documentation.

`CURRENT.md` is deliberately compact and machine-readable: it has one current
work statement, one technical baseline, bounded recent closure/governance
summaries, and at most one active packet in the fixed execution-rule table
shape. Durable task narratives belong in `history/`; unapproved work belongs
in a Queue-linked proposal or a prioritized TODO entry.

## Proposal and link checks

List a candidate once under `## Ordered candidates` in QUEUE with an
ordered Markdown link to its proposal. At admission remove the entry
and link the brief in the active packet's Candidate Proposal field.
When replacing the packet, archive the outgoing brief under its admitted
identifier and repair inbound links. A reference from history does not
reserve a candidate. Keep up to eight bullet entries under Recent
Governance in CURRENT.

Run the [execution checks](EXECUTION.md#identifier-and-build-version-policy)
and `node tools/checks/documentation_links.mjs` after staging new paths.
The link check covers local inline links, images, reference definitions
and ATX heading fragments in tracked Markdown. Check other formatting
and external targets separately when affected.
