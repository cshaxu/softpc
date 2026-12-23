# T106 S65 P68 text publication study

Research only at SoftPC 04b3ab52. No change to text code, peer code or test
contracts. Select C for a compatibility prototype, retain A in the product.
A general rendering speedup is unproven. Gate rollout on actual workloads,
particularly 80x25 and 120x40, and independent failure and lifecycle tests.

## Consumers and ownership

- SoftPC app-softpc/machine/driver.c builds the Window view first, copies
  the active cells to Console, then copies the same character map twice.
  An unchanged guest already exits via presentation_take_text_dirty.
  The DIB owner reports one dirty indication, without a reason.
- NXVM x86-nxvm/machine/frame.c has fixed stride, independent cell and
  glyph heights and two character banks. Preserve row padding semantics.
  RunOS pipe output reads glyph indices. Mode 3 TEXT_PIXELS returns the
  graphics path before text construction despite the comment in
  app-runos/machine/console.c. MyNES has 80x25 ASCII and graphics.
  Raiden II uses graphics. Checked at 264f20f467 and rechecked applicable
  paths at 53620d9114. No contract requiring identical status and guest text.
- NTVDM64 fac6b42dce ntvwm-exe/native_text.c packs through CP437
  before rendering. Move that conversion boundary upstream in the peer
  before expecting Unicode fidelity. ntcon-exe/surface.inc handles
  viewport projection and native output. Native protocols remain peer-owned.
- Scanning C/H/INC excluding preserved mirrors for text cell/frame/map,
  prepare, fill and publisher initialization symbols gave 18/28 production/test
  files in SoftPC, 27/55 in NXVM and 5/15 in the older NT tree. Including
  exchange, output and logical Console surfaces widens review to 37/42,
  46/72 and 14/22. These are review sets, not required edits.

## Proposed contract

One producer acquires a writer, fills one immutable text description and
publishes one sequence per generation. The shared header owns geometry,
stride, capacity, 16 RGB entries, font height, underline row, two clipped
cursor spans, mode and phase. The optional font owns two 256 by 32 byte
bitmap banks and their character projection. Keep the same glyph pitch and
bank selection, including when equal Unicode values have different pixels.
Window reads guest bits directly. Only Console needs the mapping. The same
index may mean different characters after a font/map change. A map change
must invalidate Console projection even if the cell words are unchanged.
A custom bitmap has priority over host text for Window. A distinct Console
status page during graphics uses its own resource and lifetime.

A uses two independent four-slot exchanges and two five-byte arrays.
B uses one eight-byte cell (scalar, glyph, attributes). B alone can associate
arbitrary independent text with the same glyph at different sites.
C uses four bytes, measured first as two 16-bit fields (banked index,
attributes) with the existing two BMP maps. Also measured a tagged VGA
encoding to accommodate direct text in the same stream. Candidate layout:

| Bits | Meaning |
|---|---|
| 0–20 | Scalar excluding surrogates, or 0x110000–0x1101FF for font entries 0–511 |
| 21–24, 25–28 | Foreground and background palette indices |
| 29 | Underline |
| 30–31 | Single, wide lead, continuation, reserved |

Use named accessors with explicit shifts. Do not expose C bitfields.
Validate a reference against the optional font, a wide lead against its
next cell, and reject a trailing orphan or split row. Canonical continuation
has zero symbol. Resolve reverse video at the producer by exchanging colors.
Preserve display phase separately from stored symbols. No DBCS or Windows
flags in KVM Types. If a real consumer requires independent arbitrary pairs
or more style bits, reevaluate B. Do not add an exception table by default.

The sixth descriptor is necessary when two different displayed and two
different processing frames coexist with latest and writer. Use one
latest pointer and one processing/displayed pair per consumer under the
existing exchange synchronization discipline. A six-slot bound assumes
latest-wins and no third long-lived reader. Pending is a need-to-consume
indication per leaf, never an extra historical pin. Reserve, release the
lock, fill and validate, then publish atomically. Never allocate or paint
under that lock in production. Notify after publication. On failure retain
the previous successful display and retry only the newest eligible frame.
Invalidate cancels pending work, an old completion must not revive it.
Detach releases that consumer after worker retirement. Rebind requests
latest. Keep ACK and STOP in their own mailboxes. Snapshots/debug readers
must copy within a bounded observation or use an independently budgeted
lease. Do not share guest pixel ownership with an unrelated status page.

D adds a payload pool so metadata can change without rebuilding cells.
This assumes a trustworthy revision split that SoftPC lacks. D-prime
rebuilds normally and compares displayed resources. A failed write may
have modified the mapped scratch buffer. Invalidate it on failure.
Metadata, cursor, resize redraw, generation and failed-output recovery
must still reach the appropriate owner even when pixels can be reused.

## Measurements

Windows IA32 GCC -O3, isolated after qualification. A compiled the real
Publisher, Frame Exchange and Window renderer with a synthetic guest fill.
B/C/D used a shared six-slot prototype, real mutex and equivalent raster
and logical Console loops. Prebuilt bank data and attributes exclude guest
device extraction. Sequential consumers. Each of four sizes and six scenes
ran eight rotating trials per scheme, ten frames per trial, first three
excluded from elapsed-time means. Medians of the eight means follow.
Thread cycles include source mutation and warmup. Each experiment checked
eight frames per scene against A with hashes of both mapped cells and
pixels (576 candidate comparisons). No cursor overlay or native display
in this kernel. Shared timings omit production ACK, teardown, generation
and error plumbing. All slash-separated columns use A / B / C / D unless
otherwise noted.

Full update, median microseconds per frame and median thousand thread cycles.

| Size | Publish | Complete CPU pipeline | Kcycles |
|---|---|---|---|
| 80x25 | 9.09 / 7.75 / 4.64 / 6.06 | 539.9 / 613.6 / 558.8 / 571.6 | 1151 / 1284 / 1195 / 1259 |
| 80x50 | 17.63 / 14.44 / 8.96 / 8.92 | 1176.4 / 1231.9 / 1165.4 / 1124.3 | 2402 / 2530 / 2416 / 2400 |
| 120x40 | 20.04 / 15.84 / 10.44 / 10.34 | 1281.0 / 1370.3 / 1344.9 / 1336.6 | 2766 / 2911 / 2816 / 2838 |
| 160x96 | 66.03 / 50.45 / 31.88 / 30.06 | 4164.2 / 4492.1 / 4318.7 / 4265.2 | 8644 / 9115 / 9096 / 8950 |

Software microseconds per frame.

| Size | Reissue | Font | Cursor | Alternate | Palette |
|---|---|---|---|---|---|
| 80x25 | 327.2 / 303.3 / 314.3 / 0.4 | 306.6 / 303.8 / 307.4 / 306.8 | 306.5 / 323.0 / 310.0 / 0.4 | 190.9 / 174.4 / 179.6 / 178.3 | 498.9 / 480.3 / 431.4 / 446.6 |
| 80x50 | 600.5 / 592.0 / 615.7 / 0.4 | 627.6 / 590.2 / 611.7 / 608.6 | 599.5 / 658.5 / 611.0 / 0.4 | 345.2 / 341.4 / 355.9 / 345.0 | 836.3 / 929.4 / 866.6 / 900.1 |
| 120x40 | 724.4 / 704.4 / 733.1 / 0.4 | 839.8 / 719.4 / 745.9 / 833.3 | 746.5 / 709.2 / 736.4 / 0.4 | 410.2 / 452.9 / 424.4 / 438.5 | 1161.0 / 1087.0 / 1140.0 / 1074.3 |
| 160x96 | 2328.5 / 2367.1 / 2397.7 / 0.4 | 2511.3 / 2514.6 / 2551.7 / 2506.8 | 2520.7 / 2405.1 / 2395.6 / 0.4 | 1434.8 / 1470.5 / 1425.4 / 1420.8 | 3579.6 / 3575.3 / 3673.7 / 3743.7 |

Separate comparison runs, microseconds per frame. Each group uses its own A control.

| Size | D-prime update A / D-prime | Cursor A / D-prime | Tagged update A / C | Tagged publish A / C |
|---|---|---|---|---|
| 80x25 | 609.30 / 586.92 | 296.51 / 14.96 | 548.41 / 578.70 | 8.16 / 6.27 |
| 80x50 | 1114.72 / 1152.45 | 612.42 / 23.16 | 1142.61 / 1213.78 | 16.29 / 11.86 |
| 120x40 | 1517.55 / 1409.25 | 721.37 / 27.33 | 1714.29 / 1532.13 | 26.75 / 15.94 |
| 160x96 | 4587.11 / 4732.59 | 2622.01 / 71.53 | 4260.42 / 4289.82 | 63.11 / 39.66 |

Reissue forces an unchanged publication. Real SoftPC idle already skips it.
Font toggles bitmap bits, cursor changes the column, palette toggles a color
and alternate switches consumption each frame without creating windows.
D knows the scene in advance and skips work. Its reissue/cursor figures
only bound possible savings and exclude cursor drawing. D-prime and tagged
use fresh paired A controls. Tagged benchmarks select VGA references only.
Continuous C publication improves by about 48–52 percent in this run,
while end-to-end software costs range from a small gain to about 5 percent
slower. Neither publisher time nor an ideal cursor result warrants enabling
the change.

## Resource model

Let N be allocated stride times rows. Measured heap includes software
32-bit 8x16 raster (512N), mapped Console cells (4N), exchange descriptors,
and payloads. The common native CHAR_INFO scratch normally adds another
4N, sized to old and new coverage during clearing. Excludes native surfaces,
allocator overhead, OS synchronization objects, stack, source arrays and A's
36-byte publisher. Stable sizes had no additional allocation after warmup.
A held three active payloads per view in this trace, B/C/D two shared
payloads on full updates. The allocation count is for the prototype,
including initialization and cleanup. It is not a production leak metric.

Measured requested heap bytes including one software pixel buffer and Console mapping.

| Size | Update peak | Forced unchanged peak | Update alloc/free pairs |
|---|---|---|---|
| 80x25 | 1145260 / 1097584 / 1083632 / 1083632 | 1145260 / 1097584 / 1083632 / 1058224 | 18 / 5 / 5 / 5 |
| 80x50 | 2237260 / 2161584 / 2131632 / 2131632 | 2237260 / 2161584 / 2131632 / 2098224 | 18 / 5 / 5 / 5 |
| 120x40 | 2674060 / 2587184 / 2550832 / 2550832 | 2674060 / 2587184 / 2550832 / 2514224 | 18 / 5 / 5 / 5 |
| 160x96 | 8439820 / 8205104 / 8084272 / 8084272 | 8439820 / 8205104 / 8084272 / 8005424 | 18 / 5 / 5 / 5 |

For maximum same-size residency, add 516N to the following bounds in
bytes. A is 664 + 4 × (17532 + 10N), B is 816 + 6 × (16384 + 8N), C and
D are 816 + 6 × (17408 + 4N). Without descriptors and metadata A and C
cross at N=2176. At 80x25 C may cost 2816 bytes more in payload, even
though observed ordinary residency falls. Variable-sized slots and retained
old graphics require separate caps. Supplementary-plane font maps would
add 1024 bytes per slot if both BMP banks become 32-bit. Direct text does
not need a bitmap bank.

Full update copies beyond initial cell construction, excluding metadata:
A 16384 + 1024 + 5N bytes, B 16384, C 17408, D 17408 or zero on reuse.
A builds cells, copies them and validates two views. B/C build and validate
one grid. A and C validate a 512-entry map. Console still projects one
visible grid and Window visits the scanlines. D-prime also compares payloads
before deciding to skip work. No per-cell allocation or reference counting.

A separate two-thread stress prototype held two different displayed frames
and two processing frames. With a fifth latest frame the next acquisition
required slot six. In three 50000-publication trials a blocked consumer
retained its second frame while the fast side reached 50000 and checked
both old and new 2000-word contents. After release the slow side skipped
directly to 50000. Fast side checked 32444, 34052, 33303 frames. Producer
plus fast completion 125.294, 122.874 and 119.622 ms. This checks pins
and forward progress, not production shutdown or ACK races.

## Host projection

Independent hidden console, synthetic key injected into that process's
input buffer, native read, mutate cells, publish, project both views, write
an inactive Console buffer and blit to an offscreen DIB, ending at GdiFlush.
Six rotating trials, nine measured frames per trial after three warmups,
54 samples per cell of the table. This is API completion latency, excluding
the emulator queue, guest execution, compositor, actual panel and human
input. No physical input-to-photon result is claimed.

Simulated input to hidden native output completion, milliseconds.

| Size | Median | p95 |
|---|---|---|
| 80x25 | 1.399 / 1.352 / 1.328 / 1.318 | 1.994 / 1.875 / 2.005 / 1.742 |
| 80x50 | 2.500 / 2.411 / 2.450 / 2.456 | 3.810 / 3.575 / 3.294 / 3.718 |
| 120x40 | 3.001 / 2.910 / 2.974 / 2.934 | 3.785 / 4.205 / 4.203 / 3.698 |
| 160x96 | 9.792 / 9.837 / 9.718 / 9.657 | 12.998 / 11.346 / 11.374 / 10.857 |

A packing probe round-tripped 1112064 scalar values and 512 glyph references
and checked a 1000-distinct-CJK-symbol row of pairs, supplementary scalar,
broken pairs, surrogate and reserved inputs. A separate native Console
write/read returned all ten UTF-16 units including box drawing, CJK,
a surrogate pair and combining mark. This is storage evidence only.
Consolas reported absent glyphs for the selected CJK samples, yet clipped
ExtTextOutW produced nonempty, distinct masks for Chinese, Japanese,
Korean and a surrogate pair in an offscreen DIB. This cannot prove
semantic correctness or fallback coverage on every machine.

Use the bitmap renderer unchanged for glyph runs. For direct text, keep
placement, width, colors, clipping, damage and blink policy in Window root.
Batch same-style runs, draw into the same unscaled surface via a platform
primitive and scale once. Verify fallback with reference glyphs before
selecting GDI or DirectWrite. In Lib Console retain native encoding in the
provider. Current lib_console_cell is four bytes with a BMP-only scalar.
Changing it to a 32-bit scalar plus flags may cost another 4N, depending
on representation. Validate tail ownership before projecting UTF-16.
An unrepresentable single-cell supplementary symbol must never overwrite
its neighbor. Specify visible replacement on limited hosts, reject invalid
producer records. Combining sequences, emoji clusters, bidi and complex
shaping are not expressible as arbitrary strings per scalar cell. Defer a
sequence resource until there is a confirmed consumer. No layout engine
or production Unicode path was added.

## Scope and decision

SoftPC's sampled exchange, publisher, allocation, validation, producer and
projection functions cover roughly 522 lines and lexical CC 178. Within
that sample the separate Console header contributes 52 lines and CC 27.
Projection and validation cannot both be removed. In the prototype the
writer selector was 7 lines CC 7, take/finish each 3 lines CC 1, wide and
compact fills 11 lines CC 8/7. D pool selection alone added 11 lines CC 10.
A production exchange also requires lifecycle handling absent from these
numbers. The following net planning ranges include preserving direct leaf
users and separate graphics status, excluding the Unicode host renderer
and peer protocol migration. These are estimates, not repository changes.

| Design | Production files | Net production lines / CC | Test files | Net test lines / CC |
|---|---:|---|---:|---|
| A | 0 | 0 / 0 | 0 | 0 / 0 |
| B | 16–22 | −20 to +75 / −10 to +22 | 18–27 | +100 to +220 / +25 to +65 |
| C | 16–22 | −10 to +85 / 0 to +25 | 18–27 | +110 to +245 / +30 to +70 |
| D over C | +3–6 | +65 to +145 / +18 to +45 | +3–6 | +80 to +180 / +20 to +50 |

For a separately authorized rollout, start with C and the shared writer,
retain the existing renderer for bitmap runs and remove duplicate fill,
validation and map ownership together. Next qualify generation, both
stalled reader orders, detach, retry, damage and ACK. Then design host
Unicode support and peer adapters independently. Require full-frame pixel
comparisons, viewport, rollback, dual native output, real workloads,
bounded allocation and independent import before any cutover. No production
approval is inferred. Preserve A until those conditions hold.
