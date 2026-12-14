# Long-Term Review Ledger

- [ ] TODO(Medium) On admission of a shared dependency check pass, reject computed includes in Emulator, x86-debug, x86-ibmpc and tests. Validate canonical test paths and cross-owner private C includes. Keep same-owner white-box tests.
- [ ] TODO(Medium) On that pass, separate intentional negative inputs from compiled fixture headers. Check the latter for outward imports and platform vocabulary. Check test links regardless of command case and include App targets in the forbidden outer layers.
- [ ] TODO(Low) On the next Types vocabulary review, align direct size_t checks in Emulator, x86-debug and x86-ibmpc with Lib. No direct use was found there in T104 S6 P2.
