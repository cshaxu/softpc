# Ten-directory shared package split

## Ownership decision

The [last import](../history/M9-T107-S17-sync.md) grouped two mechanisms that have no common state or policy. Use five matching source and test roots. Class A comprises Lib, KVM and Emulator. Class B comprises x86-debug and ibmpc-product. Classification describes distribution, not additional dependency permissions.

- Lib INI owns mutable-buffer records, trimming and syntax only. Use lib/ini/ini_interface.h, lib_ini_* and LIB_INI_* with a separately selectable target depending on Types. File acquisition, schema, section policy and defaults stay outside.
- Emulator Snapshot owns the synchronous bridge between Machine state streams and Storage files. Use emulator/snapshot/snapshot_interface.h and emulator_snapshot_* with a separate target above Machine. Keep Machine free of this file dependency. Preserve lazy truncation, partial-file and close error behavior. No temporary file, format migration or implicit save/load command.
- SoftPC Product retains config.c schema, extensions.c eligibility and messages. Its driver owns serialized bytes. No dependency on KVM presentation, Session or Product in the bridge.

## Sequence and convergence ledger

1. Review ownership and synchronize the architecture rule with explicit governance authority. S17 remains the qualified product.
2. Move the INI implementation, public contract and tests together. Convert the application and its configuration tests, preserve literal punctuation and invalid record cases. Retain the standalone Types-only link proof.
3. Move the snapshot implementation, public contract and tests together. Preserve unsupported-machine behavior and error precedence. Prove a Machine consumer without Snapshot needs no snapshot file adapter.
4. Retire both utility roots and account for their 15 tracked files by migration or removal. Fold the manifest, boundary and negative-test responsibilities into the owning packages. Update the root graph, layer selection, CI, independent export and current documentation. Reject old package paths, reverse edges, private includes and unintended transitive links. Preserve independent Hotkey and Floppy.
5. Reconcile every prior test obligation by behavior, including consolidated package checks. Qualify an export of the ten directories alone, run global small and final large, audit all eight quality areas, verify publication and remote state. Completion requires no stale live reference, coverage loss or XP change.

The consumer inventory includes SoftPC config and extensions. At review the separate NXVM development checkout had in-flight changes. Its PC composition uses trim and next, MyNES uses both capabilities and MyRaidenII uses records. No corresponding NTVDM64 source use was found. Provide migration guidance only. Consumers update headers, names and targets together. No compatibility facade.

## P2 review

Lib INI owns syntax. The single SoftPC record consumer retains schema checks. Moved the exact assertions. Added type-only, forbidden Base and platform policy probes. The owner approved the architecture amendment here. The transitional sixth pair contains only the snapshot bridge until P3. Concurrent manifest refresh initially duplicated entries and failed three checks. Rebuilt once under coordinator ownership and repeated global small, 210 units and 20 checks passed in 30.93 s.
Published identical EXEs C56BE28B71009C53F132EB9E771A7732236C0FBE2756058471E5DD11678A56ED with unchanged INIs.

## P3 review

Moved both synchronous file operations and the failure injection test. Removed the nine remaining administrative files including the test README together with the last consumer. Updated ownership and selection in the same revision to avoid a broken intermediate export. First run found the leftover test README and a stale branch variable in the qualification fixture. Removed the README and tested every ordered layer selection against inner changes. Global small passed 206 units plus 20 checks in 29.75 s. The four retired checks cover manifest pairs, test boundaries and source corpus. Their new owners enforce these on both sides with additional negative cases.
Published identical EXEs CD8A829BACF95B2CEB0E2AEA6FB53EC9F218BBCBCC651D8AC1A924506A25130A with unchanged INIs.

## P4 review

Reconciled design, layer selection and test ownership with five package pairs. Restricted direct Types test imports for Snapshot to test and file contracts. Added two negative cases and removed a stale verifier exception. Former utility paths appear only in exclusion checks or negative fixtures. Global small 206 units and 20 checks passed in 29.28 s.
Published identical EXEs 94409B55F2B9DFF55A6FDF1F1B5748DFD842E2846B105F0B10B9062CE09916DB with unchanged INIs.

## P5 review

The code baseline is 0995b5a0. Class A is Lib, KVM and Emulator. Class B is x86-debug and ibmpc-product. Ten exported directories contain 423 files including ten manifests. The original 15 utility files became seven files under the new owners. No peer checkout is required.

- Performance. On i686 GCC 16.1 -O3, alternating ten pairs of 15000 copies and parses of both preloaded release INIs gave medians 3.453 to 3.292 microseconds per pair, ranges 2.750–4.096 and 2.885–3.875. All six records per document, cursor movement and mutated bytes matched. No startup or I/O speed claim. Snapshot stream operations are unchanged after normalizing the header and prefix.
- Complexity. Against 4bf1dfcb the six affected production C and header files retain 19 functions, lexical CC 89 and peak 18. Both tests retain six functions, CC 15 and peak 8.
- Boundaries. Lib INI owns records and borrows mutable text. Emulator Snapshot owns synchronous Machine file adaptation. The App retains keys, defaults and command policy.
- Simplicity. Affected production and test C and header counts remain 298 and 98 lines respectively. No aliases, duplicate implementations or format changes.
- Dependencies. Lib alone built and ran the INI test. Machine input queue passed without compiling Snapshot. Standalone Hotkey and Floppy built without Debug. Snapshot explicitly consumes Machine and Storage.
- Tests. The former manifest, test-manifest, test-boundaries and corpus checks follow the files into the Lib and Emulator manifests and source and test ownership gates. Both behavior tests remain, including file failures. A clean export passed 142/142 in 27.96 s including five integrations. Global full passed 206 units, 20 checks and 20 integrations including six desktop and three native audio tests.
- Efficiency. Full technical validation took 46.91 s including consecutive cached builds of 1.84 and 1.79 s, dual publication of 1.19 s and CTest of 37.18 s. The earlier failed checks were corrected before delivery.
- Symmetry. Matching source and test roots, owner prefixes and independent targets replace the sixth pair. Receivers switch to lib/ini/ini_interface.h with lib_ini_next, lib_ini_trim and LIB_INI_* on target ini, and emulator/snapshot/snapshot_interface.h with emulator_snapshot_save and emulator_snapshot_load on target emulator-snapshot. Update callers and build edges together. NXVM was read only.
Published identical EXEs D1E8750C5B8C46EEC03F5951E80B01F12A1A472765C0A28992BDB0912826F225 with unchanged INIs.
