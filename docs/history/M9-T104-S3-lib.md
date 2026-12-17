# T104 S3 lib closure

The owner delegated execution through the end of T104. Reviewed the
[ordered changes](../etc/evidence/softpc/m9-t104-s3.md) against the
[plan](M9-T104-shared-component-simplification-proposal.md) through 80fb8418.
All 204 paths are accounted for. Reproduce line counts with
`git diff --numstat 2bede49b 80fb8418 -- src/lib test/lib`.

Reviewed the 201 original paths in three dependency groups plus three new files.
Production CCN 2505 to 2504, peak 76. Test CCN 2312 to 2303, peak 123.
C/H +261/-282, CMake net +40. The cycle gate has positive and negative controls.
All three deliveries passed 185 units, 15 integrations and 17 checks each.

Types and Atomic share Scalar. Base uses Types. Audio, Storage, Console and
KVM Base depend on Base and Types. Broker uses Console. KVM leaves use KVM
Base, with Console also using the terminal service. Console lifecycle calls
platform start/join, Win32 calls the portable worker, and the worker consumes
inner contracts. Medium and read-only File share platform file access because
Medium also owns writable and overlay policy. Only the test target supplies
the deterministic keyboard layout to the shared input object. Header and
direct inter-file call scans found no remaining cycles in the reviewed layers.
Windows x86 qualified. Native Linux execution was outside this release.
