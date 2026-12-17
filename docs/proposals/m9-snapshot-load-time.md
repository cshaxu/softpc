# Snapshot load timing

Measure the actual ME snapshot with 95 as a size control, separating
archive decoding, attachment validation and reset through paused state.
Use temporary instrumentation only in build. Separate observation from
any proposed implementation and preserve archive and disk identity.
