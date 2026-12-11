# Desktop Startup Hang Investigation

Owner admits T100 S19 after accepting S18. Reproduce the supplied START-to-desktop
hang before identifying its cause. Baseline is 7d02b783; the supplied EXE matches
the released x64 SHA-256. The actual current configuration selects the installed
Win98 medium and Console display. A directory name is not guest OS evidence.

Finite investigation ledger:
1. Verify executable/configuration/process and medium ownership.
2. Reproduce with disposable overlay; record guest progress, native thread state,
   input responsiveness and display separately. No Computer Use.
3. Compare S18 against its prior released executable on identical starting media
   if a hang reproduces; do not presume a regression or dismiss a real stall.
4. Identify a concrete failing path and propose the smallest justified repair.

Preserve original media/configuration/snapshots and the independent Win98
investigation. No guest patches, PIT redesign or unapproved mirror diff growth.
Native probes may read process memory and inject monitor commands. All owned
processes must exit before scratch cleanup; do not leave disk owners behind.
