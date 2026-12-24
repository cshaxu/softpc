# Windows Me VMM and VKD plateau

Owner requested a later T106 subtask. Preserve the S42 distinction
between normal registry enumeration and a single incomplete boot.

On the SPC486 Release fixture with 48 MiB, a fresh overlay and the
unmodified Me base, disk progress held at 31,825 sectors read and
496 written from 26.359 s through the 900 M calibration-unit cap at
48.500 s. Of 404 samples, 301 were in C000Bxxx, 61 in C0009xxx,
14 in C0097E57–C0097E83 and zero in C028xxxx. For this boot VKD
descriptor C00978F8 pointed to service table C0097894, slot 0C at
C0097E57. Its queue check can return zero. No frame was captured.
Three subsequent sequence probes passed 36k reads with no slot 0C
entries. Neither lost keyboard input nor a Me defect is established.

Recheck the runtime mappings. On sustained unchanged disk counters
with this execution profile, capture the published guest frame, VKD
callers and queue positions, interrupt delivery and guest time progress
before any input. Compare with a successful cold boot. Distinguish
an input prompt, timed wait, exception and device fault. Do not infer
the cause of the earlier slow but completed shell trial from this
incomplete one. Keep all guest writes in disposable overlays and all
raw probes under the admitted task's build directory.

## S80 disposition

The original disk with a new overlay passed 31825 reads between 16.047 s (29227) and 21.422 s (32899). At 26.828 s it had reached 37171 reads and 1156 writes. The no-input frame at the observation limit showed the Me desktop, with 41579 reads and 1620 writes. This control deliberately had no marker program. Its marker wait expired as expected and cannot count as a marker pass. The separate S80 instrumented boots also progressed. The trigger for sampling a stuck VKD call did not recur. Close the requested investigation as unreproduced. Retain this procedure for a fresh recurrence without inferring a historical cause or changing the timer or keyboard.
