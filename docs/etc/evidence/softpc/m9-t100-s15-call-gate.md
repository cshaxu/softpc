# T100 S15: CALL-gate stack pointer

CURRENT owns the owner-approved packet. Baseline d31357ae. NTVDM64
0f7f8f23c is a read-only research lead; no foreign fixture or patch is imported.
The prior quick-event proposal is withdrawn and has no production changes.

## Bounded verification ledger

| Boundary | Obligation | Status |
| --- | --- | --- |
| Original CALL dispatch | Execute a real far CALL through a privilege-changing gate | Actual 9A instruction, decoder, GDT gate checks and original CALLF; no stubbed CPU worker. |
| Pointer load | Both TSS widths, gate widths and target SS.B values; distinct old/new high ESP | x86/x64, SPC386/SPC486 negative: four CALL and four INT ESP failures per profile. All repaired profiles pass. |
| Stack construction | Parameter copy, saved SS/SP/CS/IP and gate-sized pushes at target-stack addresses | Two CALL parameters and six saved items checked; five INT items include flags. All frame assertions pass in the final negative fixture. |
| Similar paths | TSS interrupt load, IRET/RETF frame load and ordinary SP arithmetic remain distinct | Same flaw dynamically confirmed in c_intr.c; repaired with SET_ESP. Return-frame predicates and ordinary helpers preserved. |
| Delivery | Both host widths and CPU profiles, full tests, dual EXEs, manifest and review | Dual cached builds/publication and all 406 cases qualified, including the rechecks described below; executor self-review complete. Coordinator reviews the actual pushed P separately. |

Intel IA-32 manual Vol.2A CALL MORE-PRIVILEGE loads ESP from the new TSS
pointer, independently of the subsequent stack-address width. Reference:
https://www.scs.stanford.edu/nyu/04fa/lab/ia32/IA32-2A.pdf#page=111.
Existing R0015 correctly distinguished item width from stack addressing but
did not prove full TSS pointer loading; its prior helper-only test is not a
CALL-gate execution test. Re-evaluate that disposition against actual dispatch.

## Independent fixture and minimal implementation

Extend the existing cpu_profile_smoke, already wired to both CPU selections
on both host widths. A 16-bit caller executes far CALL or INT80 through real
descriptors, with paging disabled. The old ESP is 19000h; the 286 TSS supplies
8000h and the 386 TSS supplies 28000h. The target SS.B chooses the later push
addresses; it must not retain 10000h from the old stack. DEBUG traces one
instruction through the existing fixture; no new execution budget or API.

Each profile executes 2 operations x 2 TSS widths x 2 gate widths x 2 target
stack widths = 16 cases. CALL uses two parameters. Independent frame literals
check saved return IP, CS, parameters, old ESP and SS; INT checks return IP,
CS, flags, old ESP and SS. The high pointer and physical frame address are
checked separately, so correct low-memory frame bytes cannot conceal stale ESP.

An initial INT extension tried clearing IF after setting CPL3/IOPL0; the
register accessor correctly retained IF. That fixture's extra flag failures
are not production evidence. Set EFLAGS at CPL0 before entering CPL3, remove
the temporary diagnostic, then rerun the unchanged production code: exactly
eight ESP failures per profile on both host widths; all other assertions pass.
After the minimal repairs, the same x64 SPC386/SPC486 fixtures pass.

Similar-issue search: rg for get_stack_selector_from_TSS, SET_SP(new_sp),
SET_ESP(new_sp) and set_current_SP in base/ccpu386. Only CALL and interrupt
privilege transitions consume that TSS helper. c_intr used set_current_SP,
which deliberately writes only SP for SS.B=0. Replace its invocation, not the
helper. IRET/RETF obtain pointers from return frames and keep their operand-size
conditions. Ordinary SP/BP arithmetic retains SS.B handling. No guest-version
condition, alternate path, state, callback or public interface is introduced.

## Exact changed-path accounting

Against d31357ae, Git numstat reports production +3/-5 (net -2) across call.c
and c_intr.c. The CALL change includes one #line204 restoring the original
next-line mapping. Tests: +63/-3 (net +60), in the existing CPU fixture and a
two-line correction to the checkpoint helper's misleading comment. No CMake
or shared-component source/test change.

Compare normalized-LF blobs to pinned XP a2f6d7c93aa4f11efc51147566d5961c59a8ef89,
using git diff --no-index --numstat. Unchanged #error exclusions are identical
before/after and do not contribute to the increment:

| File | Selected retained-content diff before | After | Added+deleted increment |
| --- | --- | --- | --- |
| call.c | +1/-1, one point | +2/-4, same point | +4 |
| c_intr.c | +2/-0, one existing point | +3/-1, two points | +2 |

Thus mirror difference grows by one point and six changed lines, despite two
fewer production lines. Raw comparison (including unchanged exclusions) is
call.c +13/-31 -> +14/-34 and c_intr.c +24/-42 -> +25/-43, independently
confirming +2 added/+4 deleted difference lines. Both local manifest hashes
are refreshed; historical frozen ledgers are not rewritten as new audits.

No specific DOS/Win3.1/Win95 failure is attributed to this repair. The controlled
fixture establishes the CPU contract; product integration qualification remains
a separate obligation. Non-present/limit/page-fault matrices, V86 interruption
and exhaustive task-switch behavior are not newly covered by this fixture.

## Delivery and failure disposition

Both cached Release builds completed without warning/error diagnostics. Each
architecture ran all 195 background cases and eight desktop/native-audio cases.
The first background runs each failed only checks/xp_mirror: the manifest had
raw CRLF hashes instead of its required LF-normalized hashes. Correcting only
the two manifest entries makes that gate pass on both architectures.

x64 native tests passed 8/8 first attempt. x86 passed 7/8; package_smoke failed
in its Window restart route (stage16, error0, child still running 0x103), with
the desktop Active. The unchanged published EXE passes the isolated recheck
in 2.84 seconds. This is not diagnosed as an RDP disconnect or a CALL regression;
the unresolved intermittent observation is transferred to the existing package
investigation TODO. Final unique-case coverage is 406/406 with no skipped tests,
not a claim that the first full run was wholly green or the intermittent issue
has been repaired. No additional manual DOS/Win3.1/Win95 session was performed.

Publication used the existing transaction and verified candidate/destination
SHA-256 equality. Embedded timestamps are Dec 10 2026 11:25:09 (x86) and
Dec 10 2026 11:25:06 (x64):

| Artifact | SHA-256 |
| --- | --- |
| softpc32.exe | 92b219768c6518ef6cb1881bafb8e663a6c94d667d05db24a129eecd2cf2b6c4 |
| softpc64.exe | 105af0cd443f78e62aec0dec83d089f47d94f115936686e220dee3f6bb54885e |

INI hash remains 403b1e1b8b728fb83f2bbf18ff08cbf5696f20a87f580d75caad482905ffd8aa.
Snapshots, guest media and all eight shared source/test trees are unchanged.
Executor diff review confirms two original TSS load sites, original CRLF and
verified #line mapping, no new runtime helper, state, ABI or alternative path.
The existing test fixture owns the real opcode matrix; no test-only production
entry or guest modification was introduced. Raw scratch is disposable after
this evidence is promoted; stable Ninja/ccache trees remain reusable.
