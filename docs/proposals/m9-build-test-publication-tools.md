# M9 T100 S12 Build, test and publication tools

The owner admitted this subtask under T100 and authorized closure after
qualification. SoftPC started at `d396cf17`. The comparison was Win16style
`4b879c08`, T41 S1–S2. SoftPC owns its entry points and uses a local verified
cache or an explicitly supplied offline copy of headless-run.

The inventory was the Git-tracked `tools/` tree (20 paths before S12), other
tracked CMD, JavaScript, Python and PowerShell files, the Windows workflow,
root CMake targets and test registration, and tracked C/C++ entry points.
Disposition was based on an active caller, an independent manual use, a
native test requirement, or confirmed retirement.

| Previous entry | Current entry and consumer | Reason and verification |
| --- | --- | --- |
| `Build.cmd` and root package presets | `Build.cmd` builds both candidate directories. Existing presets build individual candidates. | Fixed commands stay in CMD/CMake. Publication receives the precise build outputs. |
| Direct linker writes to `assets/binary` | `Publish.cmake`, called once by `Build.cmd`. | Staged SHA-256, no-replace moves, destination SHA-256 and rollback. Temporary targets covered success, pre-existing transaction file, locked second EXE, and recovery when an independent writer owned the destination. |
| CTest directly invokes the package test | `Run-PackageTest.cmake` wraps the two native cases with verified headless-run. | The C fixture owns new Console creation, PID attachment, key injection and viewport reads. CMake supplies the isolated overlay configuration. |
| No dedicated supervisor installer | `Headless-Run.cmake`, explicit install and runtime digest verification. | The public v2.0.0 x64 release matches SHA-256 `e3758a557a20fcfce2d7555f624ba76c4e233eaac059212235c875ce23d5d0d8`. Wrong offline bytes were rejected. Arguments included empty, Unicode, spaces, quotes and trailing backslash. Working directory, stdin, stdout, stderr and exit 77 passed. Timeout, direct exit and supervisor termination each removed the observed child and grandchild. |
| Snapshot cross-process and native fault orchestration | Existing CMake drivers and CTest. | Existing timeouts and direct assertion processes suffice. Shared C fixtures continue to test native APIs and ABI. |
| `build_cache.cmake`, firmware, timestamp, ownership, documentation, mirror, manifest, type, presentation and dependency checks | Existing configure includes and CTest gates, including negative fixtures. | Deterministic matrix and file checks already use CMake. |
| `.github/workflows/lib.yml` | Existing standalone Lib CMD job. | No duplicate product-release entry. Local shared tests are covered by the root matrix. Hosted Actions were not run for this verification. |
| `Audit-MirrorDiff.mjs` | Maintainer mirror audit CLI. | JavaScript handles structured files, diff parsing and Git subprocess results. |
| `Clean-Build.mjs`, `build_cleanup_selftest.mjs` | Maintenance CLI and root CTest. | JavaScript owns filesystem identity and removal policy. The tests exercise that implementation directly. |
| `create_win31_guest_media.mjs` | Manual standalone guest fixture generation. | FAT16 parsing and binary writes require byte-oriented access. The generator was not replaced or rerun. |

There was no confirmed obsolete entry left after the previous script migration.
No independent self-built native utility or generator was in the tracked tool
inventory. Existing product and native test C sources stayed in place.

Publication is serialized among SoftPC publishers. Its journal belongs to the
specified destination and records preflight and candidate SHA-256 values.
Recovery testing reconstructed an interrupted journal between the two
replacements, exercised recovery with a competing file present, and confirmed
that both versions were retained until the conflict was moved aside. This was a
process interruption model rather than a power-loss durability test.

The x86 and x64 build trees are independent. The qualification did not replace
the official package. Its baseline SHA-256 values were:

- softpc32.exe `02e4acd2dd087677e5882365274da81ff70c6673c50c8302f11e2198318bee99`
- softpc64.exe `aede50ba293f6e2ba5acfc519a5f9ddeb02f5a4eb609c4a3e314dec6d487ffda`
- softpc.ini `403b1e1b8b728fb83f2bbf18ff08cbf5696f20a87f580d75caad482905ffd8aa`

Cached Release builds passed for both widths. Each passed 188 background and
8 native cases, 392 total, with no skips in the final full runs. Earlier
background attempts encountered a stale cached Node path and then contention
between two x86 controllers over test fixtures. Rediscovering Node and using a
single controller per build tree cleared those failures.

The CMD entry was exercised using a temporary copy with its repository
relative location and publication destination redirected to S12 scratch.
The unchanged-source builds produced fresh embedded timestamps in both
candidates, and the stale published x86 executable was rejected by the
timestamp verifier when deliberately compared with the fresh object.
The deployed scratch files matched both candidate digests and all four native
package cases passed again on those candidates.

- Scratch x86 `9c613d2ea21882eef810e169d7888d49bc1fb21c18f56d91fb30b8ba09afe319`
- Scratch x64 `ff5852aec0e338c05df3658d4dc926e0a86d501e2e2c16b07368391fa8e752c5`
