Video Seven VRAM/VRAM II/1024i for SoftPC
Windows 98 driver, local unsigned INF for *PNP0901

Back up the guest disk. Mount V7VGAW9X.IMG as a read-only data floppy.
In Device Manager, update the existing Video Seven or VGA adapter.
On Windows Me the detected *PNP0901 may appear under Other devices
as Unknown Device. Confirm its identity before updating it. Do not
add a second display adapter with the Add New Hardware wizard.

Choose Have Disk and A:\V7VGA.INF. Select Video Seven VRAM/VRAM II/1024i.
Keep newer shared files. Restart and try 640 x 480, 256 colors.

Windows Me: this disk alone may leave Code 23 if Setup could not find
MSDISP.INF. One SoftPC guest worked after a separate repair restored
MSDISP.INF and the missing DetFunc, DetFlags, BootConfig and VerifyKey.
This floppy does not perform that repair. If needed, restore your backup
or select Standard Display Adapter (VGA) in Safe Mode.

Original Windows 98 files (SHA-256). No redistribution rights implied.
3eed144e38ac50f1f0679c5d30bc7d756e00020e7fa1d68fb144c5ba2f471a0f  FRAMEBUF.DRV
e7a50a9e0ba38f685e3e250e55422e9354d838d15f10c58057eece72f1c5c7ff  VIDEO7.VXD
f30547e98555da72b038c5a0894dfa0780645d74df92f103413316ad74fd1315  SUPERVGA.DRV
b35edd04eba36e569f6cebbb03af2fc5ed259b183af5cbf139ee266ba30deb0f  FRAMEBUF.DLL
