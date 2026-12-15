Video Seven VRAM / VRAM II / 1024i - Windows Me
================================================

Local unsigned package for the single emulated Video Seven adapter at
HKEY_LOCAL_MACHINE\Enum\Root\*PNP0901\0000. Use only on Windows Me with
this exact existing device. Check the key with REGEDIT before installing.
Do not use for a second adapter, another instance or physical hardware.
Save a copy of your guest disk first. Copy this entire folder to C:\V7ME
inside the guest. Use the Windows Me guest for all installation steps.

A. Video Seven is listed but shows Code 23 or stays in 16 colors
----------------------------------------------------------------
Confirm the key above has HardwareID *PNP0901 and Driver Display\0000
(or the assigned Display instance), and the Video Seven driver is present.
If you installed an earlier package, replace the files in C:\V7ME with
this version. Use Start > Run in Windows Me and enter this single line:

rundll32.exe setupapi.dll,InstallHinfSection DefaultInstall 128 C:\V7ME\MSDISP.INF

Alternatively, right-click C:\V7ME\MSDISP.INF and choose Install.
Use the short directory name for Win16 Setup. Do not run the older INF
from WINDOWS\INF. The repair preserves an existing copy there.

Restart Windows Me. Allow several minutes for hardware detection.
The repair supplies missing detection values and a missing INF, and
configures the display services described below. It keeps your selected
mode and does not reinstall the driver binaries.

B. The existing *PNP0901 device has no Video Seven driver
--------------------------------------------------------
Open Device Manager, select the existing device (it may be listed under
Other devices) and choose Properties > Driver > Update Driver. Choose
manual selection, Display adapters if needed, then Have Disk. Browse to
C:\V7ME\MSDISP.INF and choose Video Seven VRAM/VRAM II/1024i.
Keep newer system files. Restart. Do not add a duplicate adapter.
The Video7 section includes both repairs from A.

After restart
-------------
Check device status before selecting 640 x 480, 256 colors. If Code 23
persists, check for an unrelated pre-existing WINDOWS\INF\MSDISP.INF
or conflicting detection values. The package preserves these. If the
display becomes unusable, restore the saved guest or select Standard
Display Adapter (VGA) in Safe Mode.

Package details
---------------
MSDISP.INF is a local Video Seven-only definition for the InfName expected
by Windows Me detection. It leaves MILLDISP.INF alone.
Both installation methods set these entries in WINDOWS\SYSTEM.INI:

[boot]
display.drv=pnpdrvr.drv

[386Enh]
display=*vdd,*vflatd

These settings let Windows use the selected PnP display mode at startup.
They replace any previous values for these two keys. They do not force
256 colors. Keep the Windows Me versions of shared display files.

The detection section supplies DetFunc, DetFlags, BootConfig and VerifyKey
from the matching Win98 emulated adapter. It does not set FailReason,
CHIPID or INFO. Windows derives device status during startup.
The four binaries match the original Windows 98 files in v7vga-win9x.
Use only with appropriately licensed media. No redistribution rights implied.

3eed144e38ac50f1f0679c5d30bc7d756e00020e7fa1d68fb144c5ba2f471a0f  FRAMEBUF.DRV
e7a50a9e0ba38f685e3e250e55422e9354d838d15f10c58057eece72f1c5c7ff  VIDEO7.VXD
f30547e98555da72b038c5a0894dfa0780645d74df92f103413316ad74fd1315  SUPERVGA.DRV
b35edd04eba36e569f6cebbb03af2fc5ed259b183af5cbf139ee266ba30deb0f  FRAMEBUF.DLL
