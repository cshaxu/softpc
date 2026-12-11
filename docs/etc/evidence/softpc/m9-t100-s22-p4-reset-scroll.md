# T100 S22 P4: reset return and downward text scroll

Owner approved both repairs as one small delivery. Starting SoftPC commit:
`bc96d84f032c94be8130b8a6ea888f2c00cf890c`. XP remains pinned to
`a2f6d7c93aa4f11efc51147566d5961c59a8ef89`. No sibling repository is changed.

## Findings and repair

- `base/bios/reset.c`: both saved-return IP assignments applied the legacy
  `HOST_BOP_IP_FUDGE` (-2) to CPU_40. CCPU advances IP before BIOS dispatch;
  the compensation belongs only to the older CPU contract. Extend the
  existing CPU_30 exclusion to CPU_40 at both assignments. CPU_40 remains
  enabled; this does not change the selected SPC486 implementation.
- `base/video/video.c`: `sensible_text_scroll_down` skipped its host-scroll
  assignment when source was below the display base, then read an
  uninitialized `screen_updated`. Initialize it to FALSE so the existing
  SAS move/fill fallback executes. No new fallback or rendering path.

These are three approved XP-relative semantic differences, +3/-3 source
lines, net zero. Existing line mappings and CRLF are unchanged. The current
mirror manifest records both new normalized identities; no public-component
API, snapshot layout, guest binary or user configuration changes.

## Same-fixture verification

Both existing fixtures were first compiled and run against unchanged old
production code with the normal release flags, then against the three-line
repair. On both x86 and x64 the old fixtures failed their new CS:IP and
text-memory assertions; both corrected fixtures passed. No artificial
uninitialized-memory compiler flag or replacement BIOS was used.

- `device_contract_rom`: actual keyboard/CMOS I/O followed by the original
  `reset()` body. BLOCK_MOVE, JMP_DWORD_NOICA and JMP_DWORD_ICA must preserve
  CS:IP=2000:1234, the appropriate SS:SP, and clear the CMOS shutdown byte.
  The old run stops at the first BLOCK_MOVE IP assertion; it is not claimed
  as three independently observed negative failures. Existing BOP coverage
  separately exercises CCPU BIOS dispatch.
- `vga_frame_smoke`: actual mode-3 BIOS setup and `vd_scroll_down`, 3x4 cells
  with distinct characters/attributes, one-line scroll and full clear, with
  display start zero and 0x800. Check every resulting cell via SAS. This
  covers normal host-scroll selection and the below-display-base fallback.

The fixtures add 58 lines in two existing files; no new test target, framework
or production test interface. This is controlled native-path reproduction,
not manual DOS/Win3.1/Win95 desktop acceptance.

## Similar-issue sweep and review

`rg -n HOST_BOP_IP_FUDGE src` identifies exactly these two compensation uses
and the original constant definition. Keep the constant for the older CPU
contract. Review of all `screen_updated` assignments/uses in `video.c` finds
the upward text path already initialized and graphics paths assigning before
reading; no additional repair is needed. Existing source boundaries, original
algorithm, error handling and resource ownership are unchanged.

Actual diff review checks the two guards, one initializer, fixture state and
assertions, normalized manifest hashes and unchanged newline conventions.

## Delivery verification

Both cached GCC release builds completed. For each architecture the focused
two-case CTest run passed, followed by all 79 selected App/gate tests:
`ctest --test-dir build/.ninja/gcc-<arch>-release -R "^(app-softpc/|checks/)"
-LE "desktop|native_audio" -j 8 --output-on-failure --no-tests=error`.
The 79 include those two focused tests; do not count them as 81 unique tests.
All 64 App tests and 15 gates passed on each host width, including existing
SPC386/SPC486 CPU coverage. The new reset/scroll cases run in the default
SPC486 machine fixture. No manual guest acceptance, full shared-library suite,
desktop/package or native-audio integration rerun is claimed.

The transactional publisher deployed both files to `assets/binary`, preserving
the INI. Fresh-object/compiler-timestamp validation passed for both EXEs:

| EXE | Compiler timestamp | SHA-256 |
| --- | --- | --- |
| softpc32.exe | Dec 11 2026 11:58:39 | 7eaeb85638ff81f8bbe4ba9577268110c50143a2c5d231e54e5cdf5c1f74f412 |
| softpc64.exe | Dec 11 2026 11:58:59 | 9a891b0cee212fceb5ffc35bb0885125d3f90340e65b4b867aad7163674c1c74 |

Only this delivery's `build/t100-s22-p4` scratch is disposable. The main S22
comparison inputs remain owned by its open packet. This P awaits owner
acceptance; S22 and T100 remain open.
