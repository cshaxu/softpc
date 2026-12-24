# T107 S15 Shared linear operations and SoftPC bus adapter

Owner approved five ordered steps after [S12](../history/M9-T107-completion-audit.md). S13 synchronizes drive A help. S14 adopts record kinds and removes old INI syntax. S15 shares the five linear operations. S16 checks independent imports. S17 qualifies the final package. Each step uses small delivery and S17 adds full.

Frozen ledger against NXVM 28cb82cafb covers six paired roots, 431 files including 12 manifests. The 362 A files stay identical. Import the 69 B files by pair, retaining identical files and replacing or adding only differences. Close after exact byte comparison, 419 hash checks, consumer regression, independent build, full delivery and review. No peer needed at build or runtime.

## S15 review

Global small passed 210 units and 20 checks in 59.05 s including access, both guest CPU profiles and ownership gates. One driver dispatch handles all five linear operations. Removed transfer_linear and search_linear. The existing memory entry implements the callback and ordinary read/write. Preflight, A20 and device mapping remain local. Shared access tests include invalid spans before bus reads, partial failure and overlap. App machine C/H +18/-58.
Published identical EXEs C8ACF63AC6324BFCBA8BC1FE582830C2F34CE0CA225C897D89387C4399C025EF with unchanged INIs.
