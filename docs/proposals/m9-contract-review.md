# Review defenses at their contract boundary

Freeze all 978 tracked paths under src and test at 0a8ebf3a. Review by
directory and owner, including integration fixtures. Separate original
XP and adapted template changes from project-owned sources. Classify
non-code as inventory only. Screen executable paths for seven classes.

1. Repeated null and argument checks.
2. Repeated state or lifetime checks.
3. Unnecessary initialization, clearing and release.
4. Revalidation or reconversion of the same data.
5. Discarded errors and redundant propagation.
6. Unused compatibility branches and helpers.
7. Production behavior supported only by artificial tests.

For each owner record removals with caller proof, retained obligations,
or unresolved risks. Complete when the directory counts reconcile, all
seven classes have dispositions and the final candidate passes the large
five. Do not remove checks for untrusted data or rely on a passing
test as sole evidence. Use the existing shared verification tools.
