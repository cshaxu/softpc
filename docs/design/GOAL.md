# Product Goal

SoftPC is a standalone PC emulator. Each Windows host process manages one
virtual PC. The recovered SoftPC core emulates the x86 CPU and
devices. Guest software boots on that virtual hardware from a disk image.
The host provides the [monitor console](UI.md#monitor) for controlling the
virtual PC and a [debugger](UI.md#debugger) for inspecting its paused state.

SoftPC does not host NTVDM or expose its DOS, WOW, BaseSrv, VDD, CSR,
session, or product-service behavior.

Each process owns one machine and reads the adjacent `softpc.ini` at
launch. There are no command-line configuration options. The operator
can start the configured hardware or load the [hardware saved with a
snapshot](UI.md#snapshot-hardware) in that same process. Display and
host file endpoints remain local.

The product succeeds when a user can start, pause, save, load, reset, stop and swap the
configured floppy through the monitor; boot A:, C:, or both safely; use guest
keyboard and mouse input responsively through console, window, or RDP; and
run the selected original BIOS, VGA ROM, controllers, CPU, C-VID, and BOP
firmware boundary in a 32-bit x86 Windows process.

The product does not succeed by replacing a SoftPC controller, renderer,
BIOS/ROM, or BOP mechanism with a new machine implementation merely to make a
guest boot. New code is confined to portability adaptation, host contracts,
runtime orchestration, and presentation.
