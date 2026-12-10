# T100 S14 test/source alignment

Baseline: 1a1eabc4. Universe: 47 Git-tracked non-integration App C/H files,
plus root registration/boundary wiring and shared Lib retired-FM references.
Disposition is relocation to the actual source owner, split independent
assertions, or retain an explicitly shared App fixture. Every original
assertion remains with its owning test. Completion requires every original
path accounted for, no stale build references and dual-width verification.

Production source stays unchanged. Owner additionally requires all integration
files under test/integration; the four Lib and twelve App integration files
are added to the relocation inventory. Native resource locks, budgets and
execution labels remain unchanged. Standalone Lib unit builds no longer
implicitly build native integration; the relocated Lib integration has its
own standalone CMake entry and is included by the product root. Public
source/test ownership already passes its gates; only stale documentation and
retired FM matching are cleaned. App has 43 files below unit/ and four
package fixtures; its extra unit layer is removed. Mixed x87 and GDP assertions
are separated by owner; composed machine behavior remains under machine.

## File disposition ledger

| Previous path | Current path |
| --- | --- |
| `test/app-softpc/integration/audio_lifecycle_smoke.c` | `test/integration/app-softpc/audio_lifecycle_smoke.c` |
| `test/app-softpc/integration/command_provider_smoke.c` | `test/integration/app-softpc/command_provider_smoke.c` |
| `test/app-softpc/integration/machine_fixture.c` | `test/integration/app-softpc/machine_fixture.c` |
| `test/app-softpc/integration/machine_fixture.h` | `test/integration/app-softpc/machine_fixture.h` |
| `test/app-softpc/integration/package_smoke.c` | `test/integration/app-softpc/package_smoke.c` |
| `test/app-softpc/integration/presentation_shutdown_smoke.c` | `test/integration/app-softpc/presentation_shutdown_smoke.c` |
| `test/app-softpc/integration/runtime_input_continuation_smoke.c` | `test/integration/app-softpc/runtime_input_continuation_smoke.c` |
| `test/app-softpc/integration/runtime_restart_boot_smoke.c` | `test/integration/app-softpc/runtime_restart_boot_smoke.c` |
| `test/app-softpc/integration/runtime_smoke.c` | `test/integration/app-softpc/runtime_smoke.c` |
| `test/app-softpc/integration/sb_midi_native_smoke.c` | `test/integration/app-softpc/sb_midi_native_smoke.c` |
| `test/app-softpc/integration/snapshot_cross_process.cmake` | `test/integration/app-softpc/snapshot_cross_process.cmake` |
| `test/app-softpc/integration/snapshot_transaction_smoke.c` | `test/integration/app-softpc/snapshot_transaction_smoke.c` |
| `test/app-softpc/unit/compat/audio_failure_smoke.c` | `test/app-softpc/compat/audio_failure_smoke.c` |
| `test/app-softpc/unit/compat/audio_first_delivery_smoke.c` | `test/app-softpc/compat/audio_first_delivery_smoke.c` |
| `test/app-softpc/unit/compat/audio_first_tone_smoke.c` | `test/app-softpc/compat/audio_first_tone_smoke.c` |
| `test/app-softpc/unit/compat/gfi_image_failure_smoke.c` | `test/app-softpc/compat/gfi_image_failure_smoke.c` |
| `test/app-softpc/unit/compat/hdd_media_failure_smoke.c` | `test/app-softpc/compat/hdd_media_failure_smoke.c` |
| `test/app-softpc/unit/compat/keycode_smoke.c` | `test/app-softpc/softpc.new/host/src/keycode_smoke.c` |
| `test/app-softpc/unit/compat/media_fixture.h` | `test/app-softpc/compat/media_fixture.h` |
| `test/app-softpc/unit/compat/media_snapshot_smoke.c` | `test/app-softpc/compat/media_snapshot_smoke.c` |
| `test/app-softpc/unit/compat/mirror_types_smoke.c` | `test/app-softpc/compat/mirror_types_smoke.c` |
| `test/app-softpc/unit/compat/parallel_failure_smoke.c` | `test/app-softpc/compat/parallel_failure_smoke.c` |
| `test/app-softpc/unit/compat/platform_failure_smoke.c` | `test/app-softpc/compat/platform_failure_smoke.c` |
| `test/app-softpc/unit/compat/sb_midi_smoke.c` | `test/app-softpc/compat/sb_midi_smoke.c` |
| `test/app-softpc/unit/compat/sb_pcm_smoke.c` | `test/app-softpc/compat/sb_pcm_smoke.c` |
| `test/app-softpc/unit/compat/text_console_compat_smoke.c` | `test/app-softpc/compat/text_console_compat_smoke.c` |
| `test/app-softpc/unit/machine/bios_access_smoke.c` | `test/app-softpc/softpc.new/base/ccpu386/bios_access_smoke.c` |
| `test/app-softpc/unit/machine/bop_smoke.c` | `test/app-softpc/machine/bop_smoke.c` |
| `test/app-softpc/unit/machine/chain2_rule_smoke.c` | `test/app-softpc/softpc.new/base/cvidc/chain2_rule_smoke.c` |
| `test/app-softpc/unit/machine/checkpoint_smoke.c` | `test/app-softpc/machine/checkpoint_smoke.c` |
| `test/app-softpc/unit/machine/cpu_profile_smoke.c` | `test/app-softpc/softpc.new/base/ccpu386/cpu_profile_smoke.c` |
| `test/app-softpc/unit/machine/device_contract_smoke.c` | `test/app-softpc/machine/device_contract_smoke.c` |
| `test/app-softpc/unit/machine/dual_media_smoke.c` | `test/app-softpc/machine/dual_media_smoke.c` |
| `test/app-softpc/unit/machine/execution_fixture.h` | `test/app-softpc/fixture_execution.h` |
| `test/app-softpc/unit/machine/fdc_smoke.c` | `test/app-softpc/machine/fdc_smoke.c` |
| `test/app-softpc/unit/machine/irq_smoke.c` | `test/app-softpc/machine/irq_smoke.c` |
| `test/app-softpc/unit/machine/lifecycle_smoke.c` | `test/app-softpc/machine/lifecycle_smoke.c` |
| `test/app-softpc/unit/machine/machine_smoke.c` | `test/app-softpc/machine/machine_smoke.c` |
| `test/app-softpc/unit/machine/mouse_smoke.c` | `test/app-softpc/machine/mouse_smoke.c` |
| `test/app-softpc/unit/machine/partition_image_smoke.c` | `test/app-softpc/machine/partition_image_smoke.c` |
| `test/app-softpc/unit/machine/pit_smoke.c` | `test/app-softpc/machine/pit_smoke.c` |
| `test/app-softpc/unit/machine/printer_smoke.c` | `test/app-softpc/machine/printer_smoke.c` |
| `test/app-softpc/unit/machine/quick_time_smoke.c` | `test/app-softpc/compat/quick_time_smoke.c` |
| `test/app-softpc/unit/machine/serial_smoke.c` | `test/app-softpc/machine/serial_smoke.c` |
| `test/app-softpc/unit/machine/snapshot_boundary_smoke.c` | `test/app-softpc/machine/snapshot_boundary_smoke.c` |
| `test/app-softpc/unit/machine/sound_smoke.c` | `test/app-softpc/machine/sound_smoke.c` |
| `test/app-softpc/unit/machine/vga_frame_smoke.c` | `test/app-softpc/machine/vga_frame_smoke.c` |
| `test/app-softpc/unit/product/config_smoke.c` | `test/app-softpc/product/config_smoke.c` |
| `test/app-softpc/unit/product/extensions_smoke.c` | `test/app-softpc/product/extensions_smoke.c` |
| `test/app-softpc/unit/softpc.new/queue_archive_smoke.c` | `test/app-softpc/softpc.new/base/system/queue_archive_smoke.c` |
| `test/app-softpc/unit/softpc.new/sb_fm_smoke.c` | `test/app-softpc/softpc.new/host/src/sb_fm_smoke.c` |
| `test/app-softpc/unit/softpc.new/sb_midi_smoke.c` | `test/app-softpc/softpc.new/host/src/sb_midi_smoke.c` |
| `test/app-softpc/unit/softpc.new/sb_mixer_smoke.c` | `test/app-softpc/softpc.new/host/src/sb_mixer_smoke.c` |
| `test/app-softpc/unit/softpc.new/sound_state_smoke.c` | `test/app-softpc/softpc.new/host/src/sound_state_smoke.c` |
| `test/app-softpc/unit/softpc.new/x87_layout_smoke.c` | `test/app-softpc/softpc.new/host/inc/x87_layout_smoke.c` |
| `test/lib/integration/console_broker_display_smoke.c` | `test/integration/lib/console_broker_display_smoke.c` |
| `test/lib/integration/kvm_window_modal_smoke.c` | `test/integration/lib/kvm_window_modal_smoke.c` |
| `test/lib/integration/kvm_window_retirement_smoke.c` | `test/integration/lib/kvm_window_retirement_smoke.c` |
| `test/lib/integration/native_midi_output_smoke.c` | `test/integration/lib/native_midi_output_smoke.c` |

The four existing App package fixtures remain in place. execution_fixture.h
moves to the same package scope as fixture_execution.h because both CPU and
Machine tests use it. No production directory is invented for test helpers.

## Responsibility decisions and proof

- keycode follows the actual nt_keycd implementation under host/src; quick_time
  tests Compat platform timestamps and belongs under compat. CPU-profile and
  BIOS-access assertions follow the actual ccpu386 source rather than the
  machine factory used only for fixture setup.
- queue_archive follows base/system; FM/MIDI/mixer and sound state follow
  host/src. Original x87 layout follows host/inc; host rounding/exception
  operations are now a separate compat/ccpu test using the existing wrapper.
- CHAIN2 rule assertions follow base/cvidc and have their own executable. The
  previous machine VGA test retains its machine-frame/output assertions. GDP
  subfield assertions now test compat/cvidc directly against the original VGA
  aggregate fields, without initializing a machine or copying its mapping.
- The remaining machine tests exercise composed reset/lifecycle, media, input,
  snapshot, device wiring or produced frames through the concrete machine.
  Their inward CPU/device access is part of those scenarios, not a reason to
  move them all to a mirror directory or to integration. Existing integration
  execution contracts are preserved in this relocation, not reclassified.

The final App inventory is 49 C/H files in source-matching directories or the
five package fixtures. There are 59 tracked-file relocations: 31 byte-identical,
25 include-only edits, and three test-body changes for the responsibility splits
(CHAIN2, VGA caller and x87). Two additional files hold the extracted GDP and
host-environment assertions. All sixteen pre-existing integration files move
under test/integration; the new Lib CMake entry makes seventeen files there.

The new App check rejects the former unit layer and unknown source directories,
including headers; negative probes cover both rejections and a valid nested
mirror path. Shared boundary tests reject integration inside a unit corpus.
The registration helper now registers only units; real Lib integration owns
its unchanged desktop/audio locks and 30-second budgets in the root integration
entry. No tests are reclassified as passing merely by their move.

## Verification

The first build found a missing Types include in the newly separated GDP test.
That test include was fixed; no production code change was required. Subsequent
cached x86/x64 builds succeed. Both full background suites pass 195/195; three
new independently registered executables replace embedded assertion groups
without removing their coverage. The final directory/registration gate changes
were then reconfigured and all eight affected checks passed on both widths.
The standalone test/integration/lib CMake entry builds all four native cases
with C11, extensions off and warnings-as-errors.

Original mirror-header warnings in the queue fixture remain original-source
warnings, not new shared/owned-source warnings. No source file under src/ changes.
Native qualification and final publication identities are recorded below.

Both native suites passed 8/8, no skips (14.61 seconds x86, 14.84 x64).
Together with the full background runs this is 406/406, plus the final
8/8 affected gate reruns on each width. The active local desktop supplied
the native environment. Win3.1 fixed-media restart/COMMAND and package tests
ran; no new manual guest or Win95 qualification is claimed.

Both candidates carry Dec 10 2026 10:31:46 and were published through the
existing transaction. Published identities must equal the candidate hashes:

| Artifact | SHA-256 |
| --- | --- |
| softpc32.exe | 6a2a7789e82eae558386db54b6fc97844fb47723a05807f22db1427c78f67fd5 |
| softpc64.exe | b554a7bfd3514890dfd7f5c3e189b3c546897d1c76a4ad289b6efc4815cb7a07 |
| preserved softpc.ini | 403b1e1b8b728fb83f2bbf18ff08cbf5696f20a87f580d75caad482905ffd8aa |

## Import boundary

No src/ tree changes. Within the shared eight trees only test/lib changes:
its four native files move to test/integration/lib, registrations move with
them, and README/manifest are updated. The root registration and boundary
helpers also change. A downstream importer needs these root helpers and the
new integration/lib directory for native tests; importing only test/lib now
provides units. No NXVM or NTVDM64 synchronization is claimed.

## Actual accounting and executor review

Against e8b2291e with Git rename detection enabled (moves do not count as
whole-file deletion/addition):

| Surface | Added | Removed | Net |
| --- | ---: | ---: | ---: |
| Production source, including mirror | 0 | 0 | 0 |
| Test C/H | 155 | 109 | +46 |
| CMake registration and gates | 245 | 182 | +63 |

The test net increase is independent entry/setup for the three separated
assertion groups and their explicit includes. Build growth supplies the
standalone native suite, extracted-test registration and directory checks;
most changed CMake lines only replace owner paths. No production/test-only API,
additional product route, polling or runtime behavior switch was introduced.

Executor reviewed all 59 moves, the three edited old test bodies, two extracted
files, actual CMake source consumers, labels/resource locks and all changed
manifests. Every old test file has a receiver; no executable case was deleted.
The current registration count is 203 per width, up from 200 solely because
three formerly embedded assertion groups are now independently executable.
Source/fixture paths resolve, the old unit/integration locations survive only
in historical evidence and deliberate rejection cases. All src/ files and
user INI/media/snapshots are unchanged. Task scratch is removed after recording
these results; stable Ninja/ccache trees remain. Coordinator review follows
the pushed implementation, then S14 waits for owner acceptance.

## Coordinator review

Reviewed pushed implementation 1d2befa6 against the admitted scope and actual
Git diff. All integration files now reside under test/integration; their
registration, native resource locks and failure budgets travel with them.
Unit registration no longer accepts a nested integration exception. All 59
relocations have recorded receivers, and src/ has no changes. The extracted
assertions retain their source ownership and existing production paths.
No blocking quality issue was found. Dual-width verification and publication
are complete as recorded above. S14 awaits owner acceptance; T100 stays open.
