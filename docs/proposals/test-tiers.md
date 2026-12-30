# Test publication and scheduling

P1 inventory at 9af34019 covers every registered CTest name. P2 separates
build entry points. P3 publishes test artifacts. P4 isolates work directories.
P5 identifies script verification. P6 selects levels. P7 measures scheduling
and P8 measures verifier cost before adopting optimizations. P9 checks the
entry points and P10 compares small, medium and full qualification.

The invariant is 213 registered units (140 shared, 73 application),
21 application integrations and 20 mandatory checks. Classify the 43
shared script drivers as 39 package checks and four lifetime tests.
Keep original CTest identities and registration labels. Require JUnit
names and successful status for every selected case. Audit each direct
program and script program argument against the source inventory.

## P2 production publication

The product-only Ninja target delegates to Publish.cmake with a transaction
under the active run and no Node dependency. The src build refreshed the
stamp and verified assets/binary/softpc32.exe (c8deb1b1). The test build
used the same toolchain without installing the product. Package smoke tests
use their working directory so a fresh candidate and overlay INI can be
placed together. No production source changed.
