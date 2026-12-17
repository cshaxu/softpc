# M9 T106 S10 quality evidence

The production x86 config object accepted memory_mb=-4294967280
as 16 MiB. The isolated current fixture failed with that object, then
passed with signed parsing and a range check before conversion. The new
fixture covers 1, 4095, 4096 and the wrapping negative in addition to
zero and syntax checks. A search for strto(l|ul|ll|ull), atoi and sscanf
outside the mirror in src/app-softpc found only this numeric conversion.

dib_surface.c rejects empty geometry and allocates four bytes per cell.
machine.c publishes only matching visible geometry. The only driver
consumer still waits for availability and dirty state. The fixture
asserts a nonempty four-byte surface and stride equal to columns.
No public shape, fallback, allocation or state was added.
The register dispatcher retains distinct typed segment setters and CR0
PG/PE validation. A uniform pointer table would require wrappers or
duplicate maps.

Git numstat gives two production files +4/-8 and two tests +9/-1.
Using compile_commands with -O0 -fno-lto and GCC CFG successors,
1 plus excess outgoing edges per block gives vm_driver_copy_text
21 to 15 and app_apply_setting 24 to 24. Function counts stayed at
37 and 20 in those translation units.

Two cached x86 builds refreshed the compiler timestamp. The previous
package failed the new timestamp check. Matching CTest names across
background and serial native sessions covered 218 cases
(185 unit, 15 integration, 18 checks).
Both publications matched the package and the new timestamp.

SHA-256 `46eb3804b700bcdae0a2a0a0d20aa8afe8062e67d385e003f753cfb9506065cf`
