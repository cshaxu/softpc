SoftPC Sound Blaster 2.0 (DSP 2.01, ISA, *PNPB001)
Windows 98 legacy audio drivers for local Windows 9x use

Back up the guest disk. Mount SB20W9X.IMG as a read-only floppy in A:.
This is a data disk. Start Windows before installing.

1. If Device Manager already lists the Sound Blaster (*PNPB001), update
   that device. Avoid creating a second instance.
2. If absent, use Control Panel > Add New Hardware. Choose manual selection
   and Sound, video and game controllers. Choose Have Disk and A:\SB20.INF.
3. Select Creative / Sound Blaster or compatible. Skip SB16, AWE32 and Pro.
   If a resource conflict appears, resolve it before proceeding.
4. Restart Windows. Check Device Manager and play a short PCM WAV file
   using Sound Recorder. Try 8-bit mono at 11025 Hz.

SoftPC resources
  I/O 0220-022F and 0388-0389, IRQ 5, DMA 1. No high DMA channel.

The INF uses the Windows 98 WAVE.INF PNPB001 device registrations and
copy list, with one SoftPC resource configuration and local disk paths.
It omits obsolete driver deletions and SYSTEM.INI cleanup. The guest
supplies MMDEVLDR.VXD. Keep newer shared system files if prompted.
The original MSOPL registration is included. FM synthesis and SB MIDI
are not playback tests for SoftPC. MPU-401 is a separate device.

Windows Me installation from this floppy has not been boot-tested.
If startup fails, use Safe Mode to remove this device or restore the backup.
Original Windows 98 files, local unsigned INF. No redistribution rights implied.

SHA-256
eea5930ef11a75edfed9e86d19a71146248b9bda651bcd2eb9dd771d1d866865  MSSBLST.VXD
349f75e7b381110529c0a6dcf1a095180609664649613c07ab790940df6979fc  MSSBLST.DRV
d12a7491f705f2d3d9f6d833d0cb18968fcb5b2ac9df185b65551fed6590fafe  MSOPL.DRV
