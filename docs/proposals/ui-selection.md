# Process-wide Console and Window selection

Prioritize this change before the planned Lib Console review. Limit changes to SoftPC. Review NXVM consumers for compatibility. Keep NXVM and NTVDM64 read-only.

- Emulator UI owns the only preference and initializes it to KVM Console at process startup. App, Product and Session must neither seed nor mirror it. Session supplies guest state and frame facts. UI derives active presenters independently of the stored preference. Ctrl+Alt+I changes that preference between Console and Window. Keep it in the host UI across guest start, stop, reset, pause, resume and snapshot loads. Do not store it in guest state.
- Remove fixed UI selection from the INI and Monitor. Keep console_control=1 and its existing routing semantics. A graphical frame may require a window without changing the preference.
- Retire Ctrl+Alt+F as a synthetic guest Alt+Enter shortcut. Preserve direct guest Alt+Enter. Check help, configuration parsing, product hotkey registration and input delivery.
- Verify both directions, including key repeats and releases. With Window selected, stop and start the guest, reset it and load a snapshot. Check that a text frame still uses Window. Repeat with Console selected across a graphics-to-text transition. Exit and relaunch SoftPC to verify the Console default.

## Acceptance

Trace the current Product to Session display option and remove the redundant selection path. Keep all guest lifecycle transitions independent of the UI choice. Preserve one control path for keyboard selection and avoid a second state in the hotkey handler.

Review all seven [execution areas](../rules/EXECUTION.md) with evidence. Compare matched switching and redraw timings, complexity totals and peaks, file and component ownership, production and test line deltas, dependency direction, behavior-to-test mapping and delivery efficiency. Include repeated toggles, failure handling and a fresh process alongside the guest lifecycle cases. Check NXVM call sites read-only and identify any adoption changes.

## P1 delivery

The product registers Ctrl+Alt+I for release. KVM Base matches the physical
chord, holds its disposition until I is released and emits a single identifier
through the active KVM component. Session consumes the queued event on the
control thread and calls UI before dispatching other actions to the product.
UI initializes its own selection on creation. Session borrows that field and
reconciles UI plans against completed actions. Returning to the cooked reader
rearms the prompt even for text. Existing valid display keys are inert.
Invalid values are still rejected. Both user INIs retain console_control=1.

### Seven-area review

1. Performance. Three fresh overlay package processes with the final candidate
   measured Console to Window in 44, 40, 36 ms and back in 26, 29, 30 ms.
   The observations include fixture polling and DOS prompt detection. There
   was no live switch in the baseline. Matched three-run CTest medians for
   frame copy, damage/mouse and Session frame were 0.02/1.28/0.02 s before
   and 0.03/1.06/0.03 s after. These are process times, not frame latency.
   Package time grew from a 3.00 s median for one static route to 10.97 s
   in full qualification with both routes, save, reset and load exercised.
2. Complexity. Changed C/H before and after, one per function plus if, for,
   while, case, logical operators and ternaries excluding comments and strings.
   Production total 609 to 609, peak 26 unchanged. Matcher transition 23 to
   21 after separating release. Tests 702 to 743, peak 41 to 44 including
   positive and negative command checks. Desktop switching and reload are
   separate checks in the existing package fixture.
3. Ownership. The presentation plan and its test move from Session to UI.
   A redundant private declaration file disappears. KVM has no knowledge of
   the UI action identifier or guest lifecycle.
4. Size. Changed production C/H 20 to 19 files, 2398 to 2375 lines. Tests
   14 to 14 files, 3771 to 3897 lines. No XP or template edits.
5. Layering. Product supplies the chord and help. Session has no saved
   preference or display option. No Machine, BIOS or snapshot fields added.
   NXVM read-only review at adc03da77 found no CAI collision. Adoption needs
   synchronized rebuild, removal of display arguments in IBM PC factories and
   app composition, review of MyNES text routing and MyRaidenII window-only
   configuration, and replacement of RunOS CAF. Independent registries should
   use the same UI identifier and release policy. Positional hotkey initializers
   need the new trailing flag under missing-field warnings. No external builds.
6. Coverage. Hotkey policy checks default repeats, release after modifier
   changes and re-press. Command tests check normal Alt+Enter and CAF key
   delivery and help. Plan and state tests cover both console_control values
   and graphics returning to text. Each package starts in Console despite
   legacy display=window. The full route exercises both input sources, DOS
   input, pause, save, reset, stop, load, resume, debugger and cold restart.
   Snapshot scratch stays in the build package. Shutdown failure tests remain.
7. Execution. Three parallel investigations covered input, product consumers
   and desktop tests. Targeted tests passed 20/20. Full delivery from Lib
   passed three times. Staging deletions changed the file inventory. The
   final staged run-17574-29417 recorded configure 1.402 s, cached build
   1.735 s, timestamp rebuild 1.709 s, dual publish 1.103 s and tests 26.983 s
   (32.932 s excluding Git). Checks 20, unit 193,
   integration 19 including desktop and native audio. Both releases have SHA-256
   28113ca3e9a6c230a018bfb5be8d72285f187deeaa676a04dd5bafb59c2971a6.
