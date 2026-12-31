# Insignia SoftPC

A standalone PC emulator built from the recovered SoftPC source in Windows XP
SP1. It runs the original software CPU, BIOS and device logic with a small
compatibility host and shared runtime/UI components. It does not require an
NTVDM host process or hardware virtualization.

SoftPC ships as a **32-bit x86 Windows application**. It has been used
with MS-DOS, Windows 3.1 and Windows 95. There is one machine configuration;
users select memory, media and presentation rather than a machine model.

## In use

These existing captures show MS-DOS and Windows 3.1 running in SoftPC:

![SoftPC booted to MS-DOS](assets/readme/dos-boot.png)

![Windows 3.1 loading in SoftPC](assets/readme/windows31-loading.png)

![Windows 3.1 Program Manager in SoftPC](assets/readme/windows31-desktop.png)

## Run

Clone the repository, then launch the checked-in package on Windows:

```bat
git clone https://github.com/cshaxu/softpc.git
cd softpc
assets\binary\nxvm32.exe
```

The host loads softpc32.dll as selected by the adjacent `nxvm.ini` and accepts no command-line arguments. Relative media
paths in the INI are resolved from its directory.

At the monitor prompt, enter `start`. See the [package INI](assets/binary/nxvm.ini)
for the current startup disk, access mode and memory size.
Console is the default. Set `initial_full_screen=1` in `nxvm.ini` to start the
first running guest in a fullscreen window. The Monitor stays available for
`start` or `load` and `resume`. Press **Ctrl+Alt+I** in the guest view to switch
between Console and Window. The choice lasts until SoftPC exits, including
across guest resets and snapshot loads. Graphics always use a window.
In Console mode, text returns to the Console when graphics end.
Press **Ctrl+Alt+F** in the guest window to toggle borderless fullscreen on
its monitor. The window uses Adaptive while fullscreen and restores the
previous window placement and scaling policy on return. The Console consumes
this shortcut without switching modes. Switching to Console and back
with Ctrl+Alt+I preserves the fullscreen choice. Entering fullscreen captures the mouse when
input is active. Fullscreen retains capture on focus loss. Use Ctrl+Alt+M to release it.

### Monitor and input

Enter `help` for the command list. Common operations are:

| Command | Effect |
| --- | --- |
| `start` | Cold-start the machine. |
| `pause` / `resume` | Pause or continue guest execution. |
| `reset` | Reset the machine, leaving it paused. |
| `stop` | Stop the machine. |
| `save <file>` | Save a running or paused machine and leave it paused. |
| `load <file>` | Load a snapshot before starting or after stopping; then use `resume`. |
| `floppy insert <readonly\|direct\|overlay> <image>` | Insert drive A media before start, while stopped or while paused. |
| `floppy eject` | Eject drive A media before start, while stopped or while paused. |
| `debug` | Enter the x86 debugger; machine access requires paused state. |
| `exit` | Exit SoftPC. |

While interacting with the guest, `Ctrl+Alt+M` releases the captured mouse
and `Ctrl+Alt+P` pauses or resumes the machine. `Ctrl+Alt+D` and `Ctrl+Alt+T` send Ctrl+Alt+Del
and Alt+Tab respectively. Use Alt+Enter directly in the guest. These are guest
view hotkeys, not cooked monitor commands. See [Product UI](docs/design/UI.md)
for state rules, debugger commands and window sizing behavior.

[Loading a snapshot](docs/design/UI.md#snapshot-hardware) restores the saved
hardware and disk access modes. A saved `direct` attachment can write to its
base image even when the INI selects `overlay`.

### Media and devices

`nxvm.ini` selects memory, floppy/hard-disk images, independent attachment
modes, [Sound Blaster resources](docs/design/UI.md#sound-blaster-resources),
Console control and optional serial/printer output files. The floppy drive exists
even when no image is inserted. Boot order is A: then C:.

| Media mode | Guest writes |
| --- | --- |
| `readonly` | Rejected as write-protected. |
| `direct` | Written to the source image. |
| `overlay` | Kept in memory without modifying the source image; discarded when that medium is destroyed. |

The original device paths include PIC, PIT, DMA, floppy/fixed disk, keyboard,
Microsoft InPort mouse and CGA/EGA/VGA/Video7 presentation. Window rendering uses
the guest bitmap fonts and supports text underline, split cursors and graphics;
Console text uses a character mapping and cannot reproduce every scanline-level
effect. Both are presentation backends, not replacement video controllers.

Audio includes the PC speaker and Sound Blaster PCM playback through Lib Audio,
plus MPU-401 MIDI playback through the host MIDI output. WAV playback working
does not imply that the guest MIDI Mapper is configured. FM synthesis and the
Sound Blaster DSP MIDI route are not supported playback routes. For Windows 3.1,
see [MIDI configuration](docs/design/UI.md#windows-31-midi-playback), including
its mouse IRQ conflict and MIDI Mapper setup.

The original serial and printer controllers can write to files configured with
`serial_output` and `printer_output`; unset paths retain virtual endpoints.

## Build

Double-click [tools/Build.cmd](tools/Build.cmd) for a cached x86 product
build. Use `tools\build.cmd --no-pause` for automation. It refreshes the
embedded timestamp and publishes nxvm32.exe and softpc32.dll together without tests.
Use the test or all argument to publish App tests only or both local packages.

Put Kitware CMake and CTest 4.4.1, Ninja, ccache with command-line
`KEY=VALUE` support, `i686-w64-mingw32-gcc`, matching resource compiler
and binutils on PATH. Tests and delivery also need Node.js and Git.

```bat
tools\build.cmd all --no-pause
tools\test.cmd L0 --from emulator
tools\test.cmd L1 L2
tools\test.cmd small
tools\test.cmd
tools\delivery.cmd small
tools\delivery.cmd
```

To reuse unchanged inner layers, append `--from OWNER`, for example
`tools\test.cmd small --from dll-softpc`. Select the innermost changed
[owner](tools/layers.txt). Its consumers and repository checks stay included.
Use `tools\Build.cmd --from dll-softpc --no-pause` for the product alone.

Tests reuse or refresh the local assets/test package and run in private
build directories. They never install a product. L0 selects shared units,
L1 application units and L2 application integrations. Checks always run. Selected L0 runs in the Ninja tree alongside checks and the subsequent App queue.
Delivery offers small (小全套) and full (大全套, default).
Only delivery updates both product destinations. Close both installed copies before
delivery. See [qualification](docs/design/CODING.md#qualification) for
native prerequisites, scope, recovery and the separate Git review.
[CMakePresets.json](CMakePresets.json) is the exact command/configuration source.

The build tree is `build/.ninja/gcc-x86-release/`. The compiler cache is
`build/.ccache/` with a 5 GB
limit. Other build-directory content is disposable task output. See
[build hygiene](docs/rules/EXECUTION.md#changed-path-accounting-and-build-hygiene)
for cleanup ownership and the existing cleanup tool.

## Test

Follow the [qualification instructions](docs/design/CODING.md#qualification)
for the cached Ninja build, background tests and serial desktop and audio
tests. Full verification requires an interactive Windows session and working
audio and MIDI devices.

## Source and documentation

| Directory | Responsibility |
| --- | --- |
| `src/dll-softpc/softpc.new/` | Preserved XP SP1 source subset and embedded firmware, with reviewed local differences. |
| `src/dll-softpc/compat/` | Host callbacks, media/audio/video adaptation and original ABI support. |
| `src/dll-softpc/machine/` | SoftPC driver, frame/input conversion, debugger and snapshot integration. |
| `src/dll-softpc/product/` | Configuration, composition and product commands. |
| `src/lib/` | Platform services, neutral input values, logical Console, Broker, INI records, storage and audio. |
| `src/kvm/` | Reusable display, input and frontend session. |
| `src/emulator/` | Shared executor, optional snapshot files, session and product/UI composition. |
| `src/x86-debug/` | Shared x86 DEBUG and assembly/disassembly. |
| `src/ibmpc-product/` | Shared PC commands, hotkeys and entry. |
| `test/` | Matching component unit tests and explicit integration suites. |
| `tools/` | Build entry and source, package and governance checks. |
| `assets/` | Published packages, guest media and README screenshots. |

Start at the [documentation guide](docs/README.md). The
[architecture](docs/design/ARCHITECTURE.md), [source layout](docs/design/CODING.md)
and [current task state](docs/states/CURRENT.md) own the detailed design and
status. Read [CONTRIBUTING.md](CONTRIBUTING.md) before changing the project.
