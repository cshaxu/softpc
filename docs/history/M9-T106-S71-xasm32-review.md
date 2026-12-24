# Xasm32 architecture review

## Frozen review ledger

At f83883e2 inspect every source and header under src/x86-debug/xasm32, the matching test directory, the two package build and verification contracts, and the public symbols and actual callers in SoftPC, NXVM and NTVDM64. Separate static mappings from branching and runtime costs. Classify each unit as retain, change candidate or measurement required, with a reason, responsible layer and validation plan. Complete when all units and eight quality dimensions have a disposition. P1 was research only. Peers remain read-only.

## Remaining plan after this review

| Step | Boundary | Decision and completion evidence |
| --- | --- | --- |
| S71 | x86-debug/xasm32 | Separate opcode data cost from control flow. Compare assembler/disassembler coverage, boundary and encoding oracles before simplification. |
| S72 | x86-debug/product | Trace registers, memory, paused access and command ownership. Check actual Machine handlers and failed operations. |
| S73 | x86-ibmpc/product | Verify PC mapping, input and monitor policy above Emulator and x86-debug. Check all PC callers and distinct non-PC policies. |
| S74 | App SoftPC Compat | Audit host adaptations by producer and consumer. Remove redundant conversion and validation only with ABI evidence. |
| S75 | App SoftPC Machine | Review executor, device composition, input, debugger and snapshot lifecycle. Include the restart CLS trace from TODO and preserve its prompt oracle. |
| S76 | App SoftPC Product | Verify INI ownership, assembly, startup, failure teardown and shared policy reuse. |
| S77 | Repository tests | Map behavior to owning tests, fixtures, isolation, coverage density and link scope. Require equivalent positive and negative coverage. |
| S78 | Build and governance | Audit invalidation, cache, link fanout, executable gates and delivery cost using matched workloads. Rule edits require separate Td authority. |
| S79 | T106 acceptance | Map cumulative diff and all admitted steps to original requests, regress real guests, review eight areas, complete global full delivery and seek owner closure. |

For each admitted change review corresponding source, tests, build and
manifests. Follow layered qualification and preserve product behavior.
No new mirror sweep, Linux implementation, x64 or WHP work in this plan.

## P1 findings and consumer evidence

This review covers the fixed seven C/H files, three tests, package registration,
manifest and dependency checks. The three reviewers split encoding, decoding
and consumers. The coordinator verified the current release archive directly.
No implementation, guest, peer checkout, release or permanent test changed.

SoftPC f83883e2 and NXVM 428237c136 have identical Git trees for src/x86-debug
(ae17e1ef) and test/x86-debug (e5118a35). NXVM advanced from a6608994bd
during review. Its former guard fixture difference no longer applies.
The two command.c consumers at 815 and 1751 assemble A and XA. Lines 1217
and 1649 decode U and XU. Real-mode reads handle segment wrap. Linear reads
also check available bytes. The returned instruction length advances the
listing (1505 and 2084). Machine access, mode selection, address arithmetic
and diagnostics stay in Product. The engine target links Types only.
The parent CMake project also configures Emulator for Product.
NXVM cmake/nxvm/NxvmProduct.cmake and src/app-nxvm/firmware/build.c 55–68
also use paragraph assembly for a 16-bit firmware build with remaining ROM
capacity. Preserve non-terminated input, nonempty output policy at the caller,
label NOP and relative offsets. NTVDM64 f213404e18 has no corresponding
public consumer by source and build search. No common ABI change is needed.

### Correctness before compression

Three existing Release tests returned zero. Separate small probes linked
the same cached i686 Release library via its public header. No guest or
firmware image was built. Inputs below use a 15-byte readable window unless
noted. These observations are independent of Product UI execution.

1. dasm32.c 2644–2674 reads an eight-byte immediate for a four-byte offset
   plus two-byte selector. The assembler emits 9A 78 56 34 12 BC 9A for
   call 9abc:12345678 in default 32-bit mode. Append 90 90. Decode reports
   9 instead of 7 while EA reports 7. Default 16-bit CALL reports 5,
   overridden 16-bit mode reports 10 instead of 8 and overridden 32-bit
   mode reports 6. Eight 2E prefixes plus the seven bytes are rejected
   at the 15-byte boundary while JMP accepts 15. Share the operand reader
   with JMP at 4100, preserving opcode-specific policy. Test next NOP,
   exact and excessive length, both defaults and 66.
2. dasm32.c 389, 560–569 and 6229–6273 can return the prefix count after
   a handler consumed no opcode. F1 alone fails. 66 F1 and 0F FF report
   success, one byte and an error marker. 0F 09/30/32/A2/AA report success,
   one byte and empty text in both modes. Reject unimplemented map entries
   at dispatch, preserving public output on failure. Separately classify
   group-specific diagnostics after operand bytes were consumed. Do not
   reject by rendered text or add new instruction support by accident.
   Replaying the 24,576-input smoke matrix yielded 24,331 successes, 240
   empty successes and 9,472 successes shorter than the supplied prefix
   and opcode span. Counts overlap and repeat across modes and addressing
   fillers. They are not distinct bugs or a guest failure probability.
3. aasm32.c 9400–9418 converts length to a last index and treats index zero
   as empty. In both modes, nop followed or preceded by a line containing
   only ? or x emits one NOP and succeeds. A two-character xx line fails
   and preserves sentinels. Keep length exclusive through trimming, parse
   every nonempty noncomment line and commit only after all lines resolve.
   LF-separated NOPs succeed, CRLF failed the direct probe. Decide the CRLF
   contract separately after checking actual input normalization.
4. In a disposable CMake NONE project using the real shared registration
   function, an INTERFACE helper with SOURCES xasm32/xasm32_smoke.c accepted
   x86-debug-xasm32, x86-debug-product and emulator-machine. It rejected
   x86-ibmpc-product. The latter control proves the package check ran.
   Existing targets are clean. Add owner checking via shared_unit_links
   and check_edge as in Emulator, including aliases, helper sources and
   legal Types guard support. Keep the existing source and manifest checks.
   verify_corpus.cmake maps obsolete kvm targets to lib and recognizes
   emulator-kvm. Both edges remain forbidden. Retire stale vocabulary
   while preserving the rejection cases.

### Eight quality dimensions

1. Performance. Alternating forward and reverse order over six rounds,
   cached i686 Release library, GCC -O3 probe, CRT clock milliseconds.
   No candidate or end-to-end performance claim.

   | API workload | Calls per round | Samples |
   | --- | ---: | --- |
   | nop 16 | 200000 | 171 181 157 179 176 183 |
   | mov ax,1234 16 | 200000 | 193 203 185 180 194 200 |
   | movzx eax,al 32 | 200000 | 325 287 283 321 314 314 |
   | nop LF nop 16 | 50000 | 76 95 102 86 93 83 |
   | jmp short forward label 16 | 50000 | 138 152 152 144 154 157 |
   | 8B 44 24 04 32 | 200000 | 129 114 109 127 125 149 |

   Retain linear mnemonic lookup pending matched profiling. Different
   instructions do different work. These calls do not run per guest instruction.
2. Complexity. Same lexical measure as S70, one per function plus if, for,
   while, case, conditional, logical AND and OR after removing literals and
   comments. GCC -E using compile_commands flags, restricted to each C file,
   excluding literal while(0) and if(1) wrappers, gives an additional view
   of macro fanout. Neither count is optimized machine-code complexity.

   | Unit | Lines | Functions | Source CC | Peak | Expanded C CC | Disposition |
   | --- | ---: | ---: | ---: | ---: | ---: | --- |
   | aasm32.c | 9697 | 359 | 2108 | 263 | 6264 | Consolidate families, review parser |
   | dasm32.c | 6281 | 335 | 832 | 22 | 3655 | Fix consumption, share operands |
   | xasm32.c | 88 | 4 | 37 | 11 | 37 | Keep public transaction boundary |
   | xasm32.h | 68 | 3 | 16 | 6 | n/a | Remove empty markers, keep error flow |
   | aasm32.h, dasm32.h, xasm32_interface.h | 20+18+17 | 0 | 0 | 0 | n/a | Preserve public signatures, align internals |
   | xasm32_smoke.c | 114 | 2 | 44 | 32 | n/a | Keep dispatch, addressing and encoding |
   | xasm32_contract_smoke.c | 139 | 3 | 44 | 28 | n/a | Extend transaction and labels |
   | xasm32_bounds_smoke.c | 85 | 3 | 20 | 9 | n/a | Keep page guards, add exact boundaries |

   The 214 mnemonic rows and two 256-slot opcode maps add no decisions.
   Primary and extended maps contain 11 and 185 UndefinedOpcode entries.
   gettoken (748) has 254 case labels in 263 CC. parsearg_mem (1973)
   has 51 cases in 227 CC. MOV reaches 389 under macro expansion.
   The eight ALU selectors (6950–7525) total 168 CC and eight shift
   selectors (8072–8279) total 104. These are real repeated choices.
3. File boundaries. Keep one xasm32 owner. Separate parsing and operand
   matching from byte emission and paragraph resolution, and byte reading
   from formatting. Split translation units only along stable private
   contracts. Avoid exposing either parser context across packages.
4. Simplicity. Of 16,189 C/H lines, 1,213 assembler and 1,063 disassembler
   lines invoke empty CALL/BLOCK markers. Remove only after checking expansion
   and statement binding. Preserve CHECK_RETURN, BREAK and SET_ERROR semantics.
   Five unused 256-byte fields account for 1,280 declared bytes in the decoder.
   Measure compiled stack before claiming savings. Review write-only stmt_id,
   always-false flaglock and redundant ModRM peek at 5591 separately.
5. Dependencies. Keep Types as the sole production provider. Keep guest
   access outside. Carry const through dasm32 and its cursor. Use receiver,
   inputs then outputs in private signatures. No platform headers or new
   shared type registry. Leave address and debugger policy to S72.
6. Correspondence. Preserve all three tests, 24,576 dispatch vectors,
   6,376 addressing vectors and 14,848 guard map calls plus exact lengths.
   Hash equality catches drift but can preserve a prior error. Add independent
   byte, listing, next cursor and unchanged-output oracles first. Classify
   every changed vector before refreshing a digest. Test invalid mode,
   embedded NUL, short window, capacity and both label directions.
7. Execution efficiency. Reuse targets, existing CMake manifest, registration,
   negative tests and isolated probe work. Avoid a generator or new runtime
   dependency. Rebuild x86-debug outward for admitted changes. Validate both
   Product modes and keep NXVM verification independent.
8. Consistency. Share immutable names, register numbers, condition codes
   and family parameters only when equivalent. Keep assembler aliases,
   width choices, sign extension and preferred encodings separate from
   canonical decoder rendering. Keep platform guard support in test/lib.

### Redesign options and proposed sequence

A. Keep existing dispatch and fix defects locally. Lowest migration cost,
but leaves repeated selection logic, implicit error control and paragraph
rescans. Suitable only as the initial correctness tranche.

B. Recommended. Keep the three public functions, one owner and two
direction-specific dispatch maps. Introduce shared family facts only at
the point of proven duplication. Do not add a second engine or a generic
instruction object. Preserve transaction boundaries.

- Assembly reads a bounded span, tokenizes once, classifies operands and
  selects the preferred form. Emit through one bounded writer. First use
  the existing emit_byte parameter for shift group numbers and ALU families.
  Preserve SAL/SHL aliases, count one, CL, signed immediate limits, register
  direction, accumulator and moffs priority. For MOV start only with the
  register-immediate group. Keep difficult addressing forms explicit.
- Paragraph assembly uses the same line encoder. Eventually replace the
  full NUL copy and strlen pass with bounded spans. Record offsets during
  layout, then resolve labels with a single signed difference relative to
  instruction end and the byte after the label NOP. Preserve duplicate,
  unresolved and range failures. Benchmark long paragraphs before indexing.
- Decode uses a bounded const cursor, prefix state, the existing maps,
  operand readers and one text writer. First share the far pointer, then
  register and conditional families. Return success only after accepting
  a complete encoding. Do not teach the decoder about guest memory.
- Parser reform follows family consolidation. Separate character categories
  from state transitions. Preserve name/hex ambiguity, punctuation, negative
  values, 16/32-bit addressing and diagnostic outcomes. No giant data table
  to disguise a still-complex address resolver.

C. A generated bidirectional instruction database. Reject for this scope.
Parsing aliases, emission priority and diagnostic representations are not
inverses. A schema, generator and exception language would need independent
validation without a demonstrated benefit for actual consumers.

Proposed work only, subject to owner approval. P2 establish independent
oracles and fix far pointer length. P3 define unsupported dispatch behavior
and reconcile golden vectors. P4 fix one-character lines and lock down
firmware semantics. P5 remove inert scaffolding and align private contracts.
P6 parameterize shift, ALU and MOV families. P7 consolidate decoder families.
P8 isolate parser and paragraph simplification with matched timings.
P9 close the link-policy gap, review all eight dimensions and qualify.
Keep error fixes separate from equivalence-only edits. S72–S79 stay planned.

Sizing basis. Removing 2,276 empty invocations changes no source decisions
by itself. Folding eight shift and eight ALU selectors down to one each at
their current per-family CC would remove 91 and 147 source CC respectively
before new dispatch costs. Their 784 lines already include 32 empty markers.
Allowing for parameters and exceptional forms, an initial net reduction of
roughly 2,800–2,950 production lines and 180–235 source CC is plausible for
these cleanups together. This is a planning estimate, not measured output.
Do not count table removal, file movement or an unverified stack reduction
as a control-flow or runtime gain.

## P2 owner amendment

The owner superseded the proposed redesign and batching. Only in-place error fixes, removal of dead or redundant code and focused tests and checks are admitted. Keep file layout, names, public API, instruction families and parser organization. Scope is the findings above. No peer dependencies.

## P2 verification and eight-area review

- Performance. Rebuilt both revisions with identical i686 GCC -O3 -DNDEBUG flags. Six samples per side in alternating pairs (old/new, new/old, old/new). Same workloads and counts as P1. Results below are CPU probe milliseconds, not guest timings. The two simple assembly medians rose by 3–4% with overlapping ranges. No speedup claimed.
- Complexity. Same source count method as P1. Production 701 to 696 functions, CC 2993 to 2986, peak 263 unchanged. Tests 108 to 123 CC, peak 32 to 42 due to explicit checks. Dispatch tables stay intact.
- Boundaries. Existing files and instruction families retained. No public API, host or machine changes. Private disassembly input is const. No resizing of public buffers.
- Simplicity. Production C/H +24/-2353, 16189 to 13860 lines. Removed 2276 empty markers, five empty opcode handlers, unused fields and redundant operations. Marker-only GCC assembly was identical after excluding the source file directive. No claim about stack savings.
- Dependencies. Corrected KVM provider classification. Exercise the actual test registration with legal helper, forbidden direct Machine and transitive Product alias links. Only the existing machine test needs its explicit Base permission.
- Test correspondence. Three existing smoke programs expanded (+38/-3). Against the old implementation smoke failed at 21, contract at 17 and bounds rejected the old false success. The corrected versions pass. Exercise exact lengths, NOP after far CALL, unsupported dispatch, 15-byte limit and invalid single-character lines.
- Execution. Isolated pre/post comparisons precede qualification. Initial test boundary checks caught platform fixture literals and the missing shared verifier authorization. No tests skipped to accommodate them.
- Consistency. Both bitnesses and operand override covered. Unimplemented handlers use the existing undefined path. Output length is only inspected on success. No peer edits or compatibility layer.

| P1 workload order | Before | After | Median before / after |
| --- | --- | --- | --- |
| nop | 191 182 223 195 191 196 | 196 206 194 192 207 204 | 193 / 200 |
| mov | 219 220 240 226 217 229 | 223 235 219 228 238 233 | 223 / 230.5 |
| movzx | 370 373 391 375 380 389 | 367 390 374 377 393 378 | 377.5 / 377.5 |
| two lines | 115 107 118 111 110 114 | 114 117 118 106 117 113 | 112.5 / 115.5 |
| forward label | 180 184 153 150 142 153 | 183 205 141 139 151 148 | 153 / 149.5 |
| disassemble | 147 145 145 146 143 156 | 139 142 146 153 144 147 | 145.5 / 145 |

Of 24576 vectors, 14978 unchanged, 24 far CALL lengths corrected by two bytes without text changes, 9574 unsupported results (9334 undefined and 240 empty handler cases). This includes 102 further cases reached through nested prefixes or escapes compared with P1's direct count. No unclassified changes. Matrix digest 70f241be to 98a69630. Addressing digest unchanged. The released build archive matched the isolated candidate output. This matrix is not exhaustive ISA validation.

The owner approved the test/lib boundary checker and manifest only to recognize the shared verify_links.cmake entry. Full run-1758-32629 passed 245/245 from Lib, including desktop and native audio. Two cached builds and dual publication verified. Stage times sum to 49.230 s before Git delivery.
