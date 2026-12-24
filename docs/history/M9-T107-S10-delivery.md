# M9 T107 S10 at 7bd9a955

S10 P1. Retained S79 separation of config from PC and KVM headers. Only composition builds nested UI options and the borrowed Machine options. The startup object outlives run and owns all four paths. Removed the duplicate resolver. Verified absolute and empty paths, mixed separators, UTF-8, late overflow, UI defaults, full screen and creation failure. run-14747-14825 from app-softpc. { checks: 20, unit: 72, integration: 0 } in 20.93 s technical wall time. Both releases verified ba8b60b656d87aca36bb17eda317a96617451b0e0c3d8965f79730e06d654c33 with INIs preserved.
