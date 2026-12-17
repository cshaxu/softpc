SoftPC MPU-401 Compatible (ISA, *PNPB006)
Windows 98 MIDI output driver for local Windows 9x use

Back up the guest disk. No floppy image is supplied. Use a disk image
editor to create a 1.44 MB FAT12 floppy image. Copy these files from
this directory to the root of the image, keeping their names.

  MPU401.INF, MSMPU401.DRV and MSMPU401.VXD

Sound Blaster PCM defaults to 220h, IRQ 5, DMA 1. If configured for
IRQ 7, move it to IRQ 5 in SoftPC and the guest before installing this
MPU-401 driver. Use a cold start to apply changed INI settings.

Start Windows from the guest hard disk, then pause SoftPC. At the
monitor, replace the example path below with your image path.

  floppy insert readonly "mpu401.img"
  resume

1. If MPU-401 Compatible is already present, update that device.
   Otherwise open Control Panel > Add New Hardware and choose manual
   selection, then Sound, video and game controllers.
2. Choose Have Disk, A:\MPU401.INF, Microsoft / MPU-401 Compatible.
   Use ports 0330-0331 and IRQ 7. IRQ 9 is reserved for the InPort mouse.
   If another device (such as LPT1) owns IRQ 7, resolve the conflict first.
3. Restart and check Device Manager. In Control Panel > Sounds and
   Multimedia > Audio (Me) or Multimedia > MIDI (98), select MPU-401
   Compatible for MIDI playback. Apply and play a .MID file.

The INF keeps the Windows 98 MIDI.INF MPU401 copy and registration
sections, limits resources to SoftPC and omits legacy driver removal.
The guest provides MMDEVLDR.VXD. Installation on Me is not boot-tested.
To undo, restore the previous MIDI selection and remove only the new
device, or restore the guest backup.

Original Windows 98 files, local unsigned INF. No redistribution rights implied.

SHA-256
15ee0e7171d42fa8a233e529f7459962b3d3d5edbc4dad2c909a2febf61e3c25  MSMPU401.DRV
3cc033a8d069ec1d9594fd2948761840548a4c1407c8184ea92c494f8ea94511  MSMPU401.VXD
