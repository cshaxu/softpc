# Library follow-up review

Owner-authorized branch-local work following [S50](../history/M9-T106-S50-library.md).
No public layout or policy change. Keep the native Fixed behavior,
source identity and latest pending adaptive viewport. Keep T106 open.
Run Windows test.cmd full from lib per step with the same Ninja and ccache
trees. No package publication, main checkout changes or push.

| Step | Focus | Proof |
| --- | --- | --- |
| S51 | Native state ownership and message handlers | Modal, capture, sizing, reentrancy, GDI failure and retirement |
| S52 | Graphics and text rendering | Exact baseline after drops, padding, palette, font, cursor and measured cost |
| S53 | Broker and normalized input | Cancel, UTF-16 fragments, raw input, mouse and keyboard order |
| S54 | Test seams and final seven-point review | Keep registered coverage, compare sources, complexity and costs |

Each run owns build/current/qualify.log and its run directory with exit and report.
Retain concise results here. Compare with S50, never infer product speed from a fixture.


## S51 local verification

Compared Win32 window source and fixtures with S50. All 32 component case labels retained, counts in four changed fixtures unchanged (30, 39, 119, 362 assertion or case lines). One native dispatch, same order for frame consumption, clip refresh, Fixed sizing and default raw input. Surface lifecycle takes only surface state. Geometry, normalized input and latest viewport have separate storage. Paint transaction and reentrant mailbox drain remain on the same thread. No ABI changes.

Windows test.cmd full from lib through App at c2ebfb5d plus this change. {"checks":20,"unit":193,"integration":19}. Seconds {"configure":2.05,"build":8.28,"tests":27.4}. Built executable SHA-256 5b61a2182acba41428d7fc5cd60d936e1b6b5003bd16c0935da37cd79c5d7089. Tracked source and test additions/deletions including manifests {"src":[236,207],"test":[141,141]}. Local only per owner. No release or push.
