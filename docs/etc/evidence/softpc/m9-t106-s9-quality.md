# M9 T106 S9 quality evidence

The root graph now registers the same three firmware inputs and XP
manifest used by the verifier, plus the CPU c-files read by CMake.
The old Ninja RERUN_CMAKE edge omitted all five. An isolated project
using the real modules reconfigured on each change. Corrupting each
ROM separately or the manifest stopped the incremental build. Editing
c-files retriggered configuration successfully. Preset schema 4 matches
the declared 3.23 floor. Both CI events watch test/*.cmake.

The executable set comes from root build ownership and the consumer is
the generated CTest inventory. A missing executable failed the new
check. It recognizes direct and existing package runner registrations.
This does not prove every optional CLI action is covered. No runtime
state, production function or ABI changed.

The cleanup selftest needed native link permissions. A timed-out
boundary fixture left kvm-window/probe.c and caused the next computed
include check to fail on that stale source. Removing only prior probe.c
files in its own test directory made that retry pass. The register
fixture uses separate case directories. The types fixture overwrites
its primary probe. The five-minute background runner limit interrupted
the final restart test. The totals below include its separate rerun,
the two fixture retries and the native session.

Two cached x86 builds refreshed the compiler timestamp. The previous
package failed the new timestamp check. Matching CTest names across
background and serial native sessions covered 218 cases
(185 unit, 15 integration, 18 checks).
Both publications matched the package and the new timestamp.

SHA-256 `f9e8eeb1a3fe2f2c7845837779e20724327d059e1ed3d4ba3d500b229834d141`
