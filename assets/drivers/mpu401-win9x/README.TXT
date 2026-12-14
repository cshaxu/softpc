SoftPC MPU-401 Compatible (ISA, *PNPB006)
Windows 98 MIDI output driver for local Windows 9x use

Back up the guest disk. Mount MPU401.IMG as a read-only floppy in A:.
Start Windows. This is a data disk.

1. If MPU-401 Compatible is already present, update that device.
   Otherwise open Control Panel > Add New Hardware and choose manual
   selection, then Sound, video and game controllers.
2. Choose Have Disk, A:\MPU401.INF, Microsoft / MPU-401 Compatible.
   Use ports 0330-0331 and IRQ 7. IRQ 9 is reserved for the InPort mouse.
   If another device (such as LPT1) owns IRQ 7, resolve the conflict first.
3. Restart and check Device Manager. In Control Panel > Sounds and
   Multimedia > Audio (Me) or Multimedia > MIDI (98), select MPU-401
   Compatible for MIDI playback. Apply and play a .MID file.

This device is separate from Sound Blaster PCM audio (220h, IRQ 5, DMA 1).
The INF keeps the Windows 98 MIDI.INF MPU401 copy and registration
sections, limits resources to SoftPC and omits legacy driver removal.
The guest provides MMDEVLDR.VXD. Installation on Me is not boot-tested.
To undo, restore the previous MIDI selection and remove only the new
device, or restore the guest backup.

Original Windows 98 files, local unsigned INF. No redistribution rights implied.

SHA-256
15ee0e7171d42fa8a233e529f7459962b3d3d5edbc4dad2c909a2febf61e3c25  MSMPU401.DRV
3cc033a8d069ec1d9594fd2948761840548a4c1407c8184ea92c494f8ea94511  MSMPU401.VXD
