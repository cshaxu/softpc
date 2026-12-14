# T103 S1 structure review

[File ledger](m9-t103-s1-files.tsv). Entry, review and current columns give function count / total CCN / peak CCN at admission, just before primary review and after all edits so far. Companion edits count toward their actual commit. CCN includes independent function entries.

## P1 files 1 to 10

Speaker worker starts after mutex and stream creation. Only worker reads, consumes and completes requests. Reset and tone writes can precede startup. A zero tone is handled by flush before synthesis. Accepted prefixes advance phase by accepted frames times frequency modulo 48000 (at most 512 times 20000 plus the starting phase). A short successful prefix and a full queue both need writable notification. The fake audio fixture exercises a 60-frame prefix, cancellation, flush and join failures.

Archive callers pass an embedded archive or an actual test object. Page count is positive for nonzero memory because NOWRAP_PROTECTION is 0x10020 and the size check precedes addition. Device capture itself handles allocation failure. The complete image alone marks a decoded archive valid. Cross-file changes to ccpu/lifecycle.h and machine/snapshot_image.c share the legal pairs (0,0), (1,0) and (1,1). A uint32_t image length cannot exceed UINT32_MAX. Checkpoint tests exercise invalid entries, reentry and round trips. No wire change.

Owner approved all driver media for distribution. Compared the FAT12 root and each file chain on all three 1440 KiB images with all 15 extracted files. All matched. Git blob bytes checked without filters, including INF and README line endings. No driver is a build input.

Batch including companion paths: total CCN 296 to 249. Source and test +42/-86. Cumulative CCN 5946 to 5899.
- `src/app-softpc/compat/audio.c` 19/83/19 to 19/67/16.
- `src/app-softpc/compat/ccpu/archive.c` 17/99/9 to 17/83/9.
- `src/app-softpc/compat/ccpu/archive.h` 0/0/0 to 0/0/0.
- `src/app-softpc/compat/ccpu/lifecycle.c` 10/23/8 to 11/21/4.
- `src/app-softpc/compat/ccpu/lifecycle.h` 0/0/0 to 0/0/0.
- `src/app-softpc/machine/snapshot_image.c` 7/88/34 to 7/75/31.

184 unit passed.
15 integration passed.
17 checks passed.
Full cached x86 build and repeat, stale timestamp rejected. Both publications match SHA-256 `b27d8e13c688eb3f5c2aef9f07eb364a4341518f3d288824aa788c0d450b206c`.
