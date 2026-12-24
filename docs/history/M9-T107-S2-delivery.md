# M9 T107 S2 at 37b508ea

S2 P1. Base owns byte-preserving lexical paths. Reviewed config paths, roots, UNC, absolute paths, UTF-8 and in-place movement. Initial test omitted NUL and archive lacked the step number. Corrected both, checked 6-byte rejection and 7-byte success. run-12399-19968 from lib, kvm, emulator, x86-debug, ibmpc-product, app-utils, app-softpc. { checks: 20, unit: 206, integration: 0 } in 39.50 s technical wall time. Both releases verified abd5dc2c3a3ad61009eccfc7787c400bd6b518cd43253b1b9e4a721fa0973bc0 with INIs preserved.
