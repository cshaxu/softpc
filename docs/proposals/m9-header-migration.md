# Migrate direct project includes by provider

Use the [baseline](../etc/evidence/softpc/m9-td-s30-headers.md) and
[rule](../rules/CODING.md#direct-project-includes). Recompute on admission.
The shared eight src/test packages are unfrozen only for this migration.
Stay in SoftPC. Preserve the XP corpus, templates, user media and settings.

1. Lib Types first, including file, atomic, platform and test declarations.
   Continue through base services, audio, console, KVM and fixtures in
   provider order. Move implementation probes into owner tests.
2. Emulator by provider, then x86-debug, then x86-ibmpc. Check every
   layer even when the suffix scan has no hits for that provider.
3. SoftPC value contracts and Compat, Machine, Product, test fixtures and
   integration consumers. Keep PCM white-box coverage in Lib and real
   delivery behavior in the App test.

Each provider delivery updates affected external includes, manifests,
build and checks atomically. Extend existing gates with positive and
negative fixtures and reject regressions in completed layers. Record
src/test sites, public/private changes, files, lines, complexity,
coupling and remaining dispositions. Reconcile all baseline and new edges.
Finish with zero unauthorized imports or temporary exceptions, full
delivery, seven-area review and remote verification.
