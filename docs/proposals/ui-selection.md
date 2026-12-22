# Process-wide Console and Window selection

Prioritize this change before the planned Lib Console review. Limit changes to SoftPC. Review NXVM consumers for compatibility. Keep NXVM and NTVDM64 read-only.

- Emulator UI owns the only preference and initializes it to KVM Console at process startup. App, Product and Session must neither seed nor mirror it. Session supplies guest state and frame facts. UI derives active presenters independently of the stored preference. Ctrl+Alt+I changes that preference between Console and Window. Keep it in the host UI across guest start, stop, reset, pause, resume and snapshot loads. Do not store it in guest state.
- Remove fixed UI selection from the INI and Monitor. Keep console_control=1 and its existing routing semantics. A graphical frame may require a window without changing the preference.
- Retire Ctrl+Alt+F as a synthetic guest Alt+Enter shortcut. Preserve direct guest Alt+Enter. Check help, configuration parsing, product hotkey registration and input delivery.
- Verify both directions, including key repeats and releases. With Window selected, stop and start the guest, reset it and load a snapshot. Check that a text frame still uses Window. Repeat with Console selected across a graphics-to-text transition. Exit and relaunch SoftPC to verify the Console default.

## Acceptance

Trace the current Product to Session display option and remove the redundant selection path. Keep all guest lifecycle transitions independent of the UI choice. Preserve one control path for keyboard selection and avoid a second state in the hotkey handler.

Review all seven [execution areas](../rules/EXECUTION.md) with evidence. Compare matched switching and redraw timings, complexity totals and peaks, file and component ownership, production and test line deltas, dependency direction, behavior-to-test mapping and delivery efficiency. Include repeated toggles, failure handling and a fresh process alongside the guest lifecycle cases. Check NXVM call sites read-only and identify any adoption changes.
