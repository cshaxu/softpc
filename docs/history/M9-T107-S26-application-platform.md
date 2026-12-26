# M9 T107 S26 Application platform ownership

Closed under the owner's instruction to carry governance through closure.
After main push the coordinator verified remote 10b2b60908e726a3cc1275b45688357e218e0bd4,
the reviewed tree and zero frozen-path differences against aee54ce3.
The authorized path review first required refreshing an unchanged ABI header
index entry after a discarded experiment. Its raw blob matched HEAD and it
was excluded from the delivery. Review took 2.59 s and commit/push took
9.30 s. All disposable outputs were removed. T107 remains open.

The baseline contains 75 private application C and header files. Classify
each direct native dependency as a retained Compat binding or an application
leak to remove. Inspect the Machine and Product build graph for excess
permissions. Completion requires an explained owner for each hit, regression
probes for forbidden edges, no shared or mirror changes and full delivery.

| Work | Evidence |
| --- | --- |
| P1 | Baseline include and Ninja dependency inventory |
| P2 | Keyboard translation and original scan cases |
| P3–P4 | DIB contract, graphics validation and frame cost |
| P5 | Debugger CPU access and errors |
| P6 | Direct libraries and product object consumers |
| P7 | Preserve the frozen Lib platform contracts |
| P8 | Source and build permission probes |
| P9 | Independent review and qualification |

## Convergence and review

The coordinator scanned private C and header imports with rg, then joined
compile_commands.json output paths with ninja -t deps. Across the baseline
320 src records, windows.h appeared in 214 XP and 17 Compat records,
16 Lib platform records and four Machine records. After the changes all
seven Machine and four Product C units have zero windows.h or softpc.new
dependencies. The resource script still embeds the original three ROMs.
Compat continues to implement the XP native ABI. The ten shared directories,
XP sources and generated templates are unchanged.

- Keyboard ingress retains known-key validation and press/release direction.
  Compat alone creates the native record and calls the original lookup.
  Both entry paths preserve their distinct scan masks. Machine smoke adds
  the extended 0x11d case. Existing Pause and Num Lock coverage remains.
- The neutral surface contract separates the indexed view from native
  painter mutations. The Machine graphics route already requires reset.
  Invalid headers are rejected before dirty consumption. The XP painter
  fixture observes the Compat surface directly, keeps the original six
  malformed header cases and adds a width mismatch. No second pixel pass,
  persistent palette or additional thread was introduced.
- Debug requests retain bounds, overflow and fixed scratch storage in
  Machine. Compat owns external translation, A20, SAS preflight and bus
  transfer. Command provider exercises noncontiguous pages, read-only ROM,
  no partial writes and unchanged page-table state. The per-file XP compile
  profile is gone.
- Removed direct user32 and gdi32 from Machine. The entry object consumes
  the PC product, only composition imports Machine and only extensions
  request floppy and snapshot services. The executable still owns final
  assembly. The native package test keeps its authorized OS dependency.
- The existing resolver follows portable consumers through Compat headers
  with distinct include contexts. Before DIB migration it rejected
  dib_surface_interface.h at windows.h. Negative probes cover direct and
  indirect SDK, XP, platform macros, forced includes and excess link rights.
  Native Compat and the XP white-box fixture retain their own contracts.

### Cost and coverage

Seven alternating isolated frame conversion rounds at 320x200, 640x480
and 1024x768 had respective wall medians in microseconds of 46.272 to
49.167, 237.324 to 235.852 and 610.400 to 581.468. The 13 paired pinned
CPU cycle median changes were -3.04%, -2.59% and +0.83%. Pixel outputs
matched byte for byte. These synthetic conversion samples establish no
consistent speedup and do not measure whole guest performance.

Git numstat against aee54ce3 counts ten private production paths +134/-155,
three test paths +81/-77 and CMake plus five check files +65/-36.
One added neutral header replaces two Machine wrappers. For changed C/H
files a lexical estimate counts each function plus if, loop, case, ternary
and short-circuit decisions, excluding comments and literals. Production
CC stays 379 with peak 16 across 94 to 95 functions. Tests move 578 to
579 with peak 38 due to the additional invalid header case. The shared
Linux and Windows providers and their test pairs stay frozen.

Parallel implementation used separate keyboard, graphics and memory owners.
The initial global delivery passed 245/247 in 98.93 s. The new brief had
not been indexed for link verification. A negative compile record also
exposed a forced-include check after the file existence filter. Staging
the brief and moving the flag check ahead of that filter resolved both
focused checks without changing product inputs or dropping cases.

Final global delivery passed 247/247 with both CPU profiles, desktop and
native audio. It included 207 units, 20 integrations and 20 checks.
The warm retry took 54.36 s before Git (build 2.36 s, timestamp rebuild
2.36 s, dual publication 1.48 s, CTest 41.33 s). Both installed executables
matched SHA-256 2c2efc9e9efb27a42f5268cbf47b7475799776291e98bd50edaf4febd7b691c4.
Both INIs were preserved. The first build took 45.98 s with core changes,
so the retry is not a measure of full invalidation cost.
