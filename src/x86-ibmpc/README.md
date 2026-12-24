# X86 IBM PC Product

Standalone CMake projects are `shared-x86-ibmpc` (source) and `shared-test-x86-ibmpc` (tests).

Entry assembles two peer policies. Command owns Monitor extensions and debugger
routing. Hotkey owns PC chords, help and guest key sequences. Link
`x86-ibmpc-product` for the composed product. Independent consumers can link
`x86-ibmpc-product-hotkey` and include `x86-ibmpc/product/hotkey_interface.h`
without linking Entry, Command or x86-debug.

Emulator Product remains the sole neutral
composition/session lifetime owner. App supplies a composed machine and optional
command/snapshot callbacks. No machine information or speed policy is defined here.

Monitor routing passes whole lines to Emulator Product and forwards its borrowed
argument lists to App callbacks without reparsing. DEBUG routing retains its
independent grammar. Extension/snapshot callback consumers must migrate from raw
strings to the counted list; no compatibility callback is retained.
