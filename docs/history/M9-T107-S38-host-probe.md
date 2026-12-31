# Host migration

S38 accepted by the owner after 28711cc9. The table records the original route.

| Step | Scope and acceptance |
| --- | --- |
| S38 | Build a disposable x86 pair from pinned local inputs. Check loader failures, actual imports, firmware bytes, POST and guest progress. |
| S39 | Rename the application package to dll-softpc with source, tests, symbols and gates together. Require identical XP and template trees. |
| S40 | Import the host sources, ABI, service binding and host tests. Prove independent local build without peer paths. |
| S41 | Consume the host request, common controls and softpc section. Preserve monitor, snapshot hardware and media behavior. |
| S42 | Bind shared A services through nxvm32.exe. Verify PE width, query export, maps, DLL firmware and negative loader cases. |
| S43 | Adapt test packaging and isolated environments for the host and module. Preserve L0 and all L1/L2 obligations. |
| S44 | Publish both files together with rollback and verification at both destinations. Agree on configuration migration before changing any user file. |
| S45 | Run full delivery and Windows 3.1, 95 and Me regression. Review eight areas and frozen hashes before owner acceptance. |

## S38 P1 experiment

The question is whether the x86 product can run behind the existing NXVM ABI without changing the ten shared trees or firmware. No shipping targets, user files or release directories are changed. The probe is limited to the production pair and focused tests. Stop if original media require writes.

### Inputs and method

- Export SoftPC 968cb4f4 and copy the 17 files from NXVM e5105398d5 under src/exe-nxvm, test/exe-nxvm, the two src/nxvm_*_interface.h contracts and cmake/VmBackend.cmake into the disposable tree. Git tree identities match for all five shared src/test pairs. Both mirror and template directory comparisons against the isolated tree returned zero differences.
- Use the local Release x86 Ninja graph, GCC 16.1.0, CMake 4.4.1, eight jobs. Keep the existing app name during the trial. Build exe-nxvm and app-softpc-product only. Use the MODULE target with NXVM_BACKEND TRUE, empty prefix, softpc32 output, exe-nxvm-services, map output and repository_bind_services. Exclude legacy executable packaging, stamp verification and aggregate test tail from the experimental graph. A complete production pair does not qualify the old packaging or test targets.
- Launch synchronously via NXVM_BACKEND_DEFINE with identity Insignia SoftPC. Borrow host name, banner and timestamp and call show_machine on bind. Keep the driver and host identity together on the launch stack until product destruction. Use the image base of the DLL for all three resource operations. Do not add a DLL entry hook.
- Use adjacent nxvm.ini with [common] backend=softpc32.dll, console_control=1, initial_full_screen=0 and [softpc] memory_kib=16384, fixed_disk0 pointing to win31_en_installed.img and fixed_disk0_mode=overlay. Other machine sections are ignored. No display setting. Explicit console_control preserves the former enabled default. The proposed memory key retains whole MiB granularity. Snapshots select their own hardware.

### Link and loader evidence

The first build took 63.62 s including configuration. The original DLL link flag -static-libgcc alone produced a 2,519,416 byte DLL importing libwinpthread-1.dll. Isolated launch failed with Win32 126 and host exit 3. The map traces lifecycle.c thread-local storage through __emutls_get_address and libgcc_eh.a to pthread. Keep the thread-local state. Adding -static on this MODULE resolved the dependency. Reconfigure and incremental build took 3.87 s. Use the pinned Kitware paths for delivery. The trial used the WinLibs copy of CMake 4.4.1 on the compiler path.

| Image | Bytes | SHA-256 |
| --- | ---: | --- |
| nxvm32.exe | 347378 | f2c5e50a807bbc143bcc7cae78b20d9dc8c10d14f29cc3717e7e73f2788a63d2 |
| softpc32.dll | 2571484 | 997e1be854cf93eb29381bd6134fb0b032bc9ae229eda782c2bba3d0eeb82e2d |

Host config and both verify_services checks passed. ABI 0.5.620.7 uses 36 byte request and 40 byte descriptor on x86. The EXE exports 273 services and has no App or XP code in its map. The DLL exports only nxvm_backend_query and imports 70 host services (53 Lib, 2 KVM, 15 Emulator). No private A archives or external toolchain DLL needed. The host loader fixture passed 15 checks including 13 rejections and two successful calls with the extra opposite-width image. Wrong ABI, old layout, absent query, path and selection errors were rejected. Six probes against the real pair rejected display and duplicate DMA with code 2 and memory_mb, memory_kib=16385, sb_irq=9 and invalid disk mode with code 1.

The resource directory and independent Win32 data-file reads agreed. Only the DLL contains RCDATA 101 bios1.rom (28420 bytes), 102 bios4.rom (8191) and 103 v7vga.rom (18832). All three match the production ROMs byte for byte.

### Actual guest observations

New processes ran on isolated desktops through headless-run with a console probe derived from the package fixture. The host prompt showed one host build time and the selected machine. Cold start displayed the Insignia firmware copyright and Starting MS-DOS, reached the prompt and answered ver with MS-DOS 6.22. Running win displayed Windows 3.1 Program Manager and Main. This proves passage through POST without tracing each POST instruction.

Read-only input snapshots used overlay media. From load to paused and resume to Running were respectively 1469 and 47 ms for snapshot.95 and 3125 and 31 ms for snapshot.me in successful samples. Two 960 by 720 client captures showed the Chinese Win95 desktop and player (6ae31a81 to ba2f41ef) and Windows Me player TOWN (494b0521 to 764b5ea7). These are changing display checksums, not audio qualification. The Win3.1 desktop was stable (5939a6d0). All three reached pause, stop and exit code zero.

Twice on Win95 the synthetic P-only message with a modifier mask failed to observe Paused. A separate old EXE trial on Win3.1 also timed out using this shortcut. Win95 passed both cooked pause and explicit Ctrl, Alt, P make and reverse breaks at 25 ms intervals. Retain complete key events in future tests. This does not establish the cause of the shortened injection failure.

### Eight-area review

1. Performance. Same disk overlay, 16 MiB, isolated desktop, same probe with cooked pause, order ABBAAB. A is the published EXE matching the cached package (05848399561dad1c03bf716dd2974743ff786af29a9f721917870629966e798d). B is the corrected pair. All six exited zero. Milliseconds below are smoke measurements only. Ranges overlap and no throughput or equivalence claim follows.

| Interval | A samples | B samples | A/B median |
| --- | --- | --- | --- |
| Process to prompt | 734 688 719 | 812 766 687 | 719/766 |
| Start to DOS startup text | 969 906 891 | 985 906 860 | 906/906 |
| Start to DOS prompt | 3032 2984 2953 | 3063 3015 2922 | 2984/3015 |
| Start to ver response | 3328 3266 3266 | 3360 3343 3250 | 3266/3343 |
| Whole probe including waits | 9500 9344 9328 | 9625 9547 9312 | 9344/9547 |

2. Complexity. Four Product C files, physical definitions 17 to 15, lexical CC 68 to 59, peak 18 to 15. Count one per function plus if, for, while, case, logical AND/OR and conditional operators outside comments and strings. Query macro expansion adds one trivial function. Host parsing moved out of this count.
3. Ownership. Keep host config, loader and services together. SoftPC owns machine settings, driver and firmware. No change to XP or shared packages. Remove the residual empty config.h during migration.
4. Simplicity. Experimental Product six files +56/-83, Compat platform.c +5/-3. The temporary CMake cut +10/-73 omits shipping rules and is not a saving. Imported host bundle 17 files, 1141 lines including tests and build scripts. Tracked production and tests +0/-0.
5. Dependencies. Actual PE and map checks replace estimates from undefined archive symbols. Keep A on the host and B in the DLL. The local export bundle is a pinned import, never a live cross-repository dependency.
6. Test correspondence. Keep config, export, loader, embedded ROM and guest cases. Adapt config_smoke, presentation_shutdown_smoke and package_smoke. Require a clean directory without compiler runtime helpers. No exhaustive snapshot round trip, audio, fullscreen, rollback or full suite claim.
7. Execution. Parallel product, guest and ABI preparation. Only the DLL needed relinking. Keep S37 caching and scheduling. Extend test packaging to include host fixtures and DLLs without disturbing shared tests.
8. Consistency. Keep the peer ABI and service binding unchanged. The target-specific static link flag is required by observed TLS usage. Coordinate path rules and publication authority before renaming or deploying. Preserve both existing user INIs and avoid silently overwriting an existing nxvm.ini. Require matched EXE and DLL rollback and independent host timestamp verification.

## M9 T107 S38 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner admitted S38 only. P1 isolated qualification. |
| Objective | Verify the complete x86 host and backend migration candidate. |
| Non-goals | No production changes, release, shared edits or XP delta. |
| Reference Baseline | SoftPC 968cb4f4 and read-only NXVM e5105398d5. |
| Candidate Proposal | [Host migration](#s38-p1-experiment) |
| Files And ABI Surface | Task documents and disposable build/s38 only. Host imports and backend query. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md), [documentation](../rules/DOCUMENT.md). |
| Verification | PE and negative loader probes, ROM ownership, POST and guest runs. Documentation checks only on main. Full production regression reserved for implementation. |
| Expected Markers | Correct x86 ABI, resolved imports, DLL ROM bytes, guest output. |
| Asset Needs | Disposable media copies or overlays only. |
| Reporting Requirements | Record measurements, limitations, eight checks and recommendations in the brief. |
| Stop Conditions | Stop on risk to media, frozen sources or peer repository. Report failed experiments. |
| Exit Criteria | Review evidence and migration costs with owner before implementation. |
| Original Owner Request | 好，准入T107 S38，按照你的建议将S38至S45写入proposal。先采用多agent并行预研，隔离构建nxvm32.exe和softpc32.dll完整候选，验证ABI、链接、ROM、POST及真实客体运行。保持公共十组件冻结，XP镜像diff零增长，NXVM只读，严格落实八项质量规范，给我完整的实测报告和迁移建议，暂不修改生产代码。 |
| Similar-Issue Sweep | Inspect host exports, backend imports, resource lookup, configuration, release and test ownership. |
