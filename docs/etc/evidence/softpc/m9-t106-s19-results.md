# M9 T106 S19 follow-up

Follow the [P1 findings](m9-t106-s19-audit.md) at 3208764a.
Disposable probes use the cached x86 Release compiler and linked objects.
Times are QPC stage measurements. Each production adoption follows a
successful isolated comparison. The final release covers all four decisions.

## P2 — Window text preflight

In the VGA fixture alternate the old and new Machine driver on identical
80×25 frames with height 16. Six blocks of 3000 complete text copies each.
Compare both cell buffers and check both frame contracts. Microseconds
per call, in run order within each variant.

- Old 19.6898,17.8048,19.3446,20.5203,16.1038,18.5612. Median 18.9529.
- New 14.7862,13.8644,16.3373,16.4978,12.2225,11.4683. Median 14.3253.

Driver rejects unsupported heights before decoding cells. Emulator retains
both complete checks. VGA passed with 256 attributes, height 0/17/24/32,
rejection at 33 without production, variable rows and independent outputs.
An initial disposable test used an untagged union pointer as a frame kind.
Use the public frame discriminator. Compile driver and fixture separately
to avoid XP macro substitutions. No changes to graphics or invalidation.

## P3 — identical VGA font banks

Gather a bank once per frame for equal selectors and copy the padded
output. Both buffers remain independently owned. No reuse across frames.
Reset-machine comparisons against the linked original and independent
expected bytes covered 8×8 selectors and heights 0–33 (2176 cases per
CPU), guard bytes, metadata and changed glyphs. The permanent test
poisons the secondary bank before collecting equal selectors.

Height 16, one warmup then eight alternating 5000-call batches. Median
µs per pair for identical selectors fell from 6.3909 to 3.4832 on SPC486
and 6.1469 to 3.4103 on SPC386. Different selectors were 6.3615 to
6.2925 and 6.3064 to 6.1306 respectively. Treat the latter as noise.
