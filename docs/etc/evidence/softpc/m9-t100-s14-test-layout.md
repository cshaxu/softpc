# T100 S14 test/source alignment

Baseline: 1a1eabc4. Universe: 47 Git-tracked non-integration App C/H files,
plus root registration/boundary wiring and shared Lib retired-FM references.
Disposition is relocation to the actual source owner, split independent
assertions, or retain an explicitly shared App fixture. Every original
assertion remains with its owning test. Completion requires every original
path accounted for, no stale build references and dual-width verification.

Production source and all integration directory files stay unchanged. Public
source/test ownership already passes its gates; only stale documentation and
retired FM matching are cleaned. App has 43 files below unit/ and four
package fixtures; its extra unit layer is removed. Mixed x87 and GDP assertions
are separated by owner; composed machine behavior remains under machine.
