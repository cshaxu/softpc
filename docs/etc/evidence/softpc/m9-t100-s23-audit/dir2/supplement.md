# S23 supplemental reachability and native ABI review

This supplement follows the 314 OPEN entries in the b6960bfb register for sevid000.c through sevid011.c. It does not alter the frozen first pass. The production question and the generated callback ABI question have separate answers.

## Production reference closure

The source sweep covers all 31 sevid translation units, their call sites and uses under src. Of 982 generated S entries, 129 are in the scalar vector closure, including 69 of the 383 entries in this partition. No additional CPU or host route into the other 314 was established. A vector edge identifies source reachability and does not claim execution during a guest run.

- All 1,424 direct S-to-S calls were resolved by exact symbol, including calls from later files. File-local L continuations stay in their originating S range. All 594 indirect calls use known GDP fields. Offset 1356 has 55 calls, 1360 has 47, 1364 has 298, 1332 has 102, 1336 has 86 and 1416 has 6. The scalar closure reaches only 51 byte-marker calls at 1356 and 43 word-marker calls at 1360. All possible targets in the corresponding marker tables were included. The 1364 string-marker calls are outside that closure. Byte-read callbacks at 1416 originate from ev_glue.c lines 510, 521, 531 and 541. There is no product setter call installing an S entry in the two string-read fields 1332 and 1336.
- Outside sevid files, a production search for S_2xxx or S_3xxx symbols, j_S references, the active pointer tables, evidfunc.h, dispatch table names and ev_glue function names yields the declarations in evidfunc.h and the four C files evidfunc.c, ev_glue.c, ega_read.c and ega_writ.c. No symbol synthesis or dynamic lookup of these entries was found. The only other references to the marker names in regional display updates use update_alg, whose handlers come from gfx_updt.c lines 3632, 3650 and 3671. This object is separate from the GDP marker table.
- ega_read.c lines 200-204 and 702 install Glue_reads. ega_writ.c lines 100-108 and 218 register Glue_writes through gmi_define_mem. cga.c lines 1180-1194 use the same tables. ccpusas4.c lines 564 and 622-649 read bytes and words and split a DWORD into words. Lines 840-841, 898-899 and 916-917 write bytes and words and split a DWORD into words. The read and write pointer definitions in cpu_vid.h and gmi.h expose no DWORD scalar callback in the installed CPU handlers.
- The extra forward string read is stored but no product access to read_pointers.str_read was found. The backward string reader is not installed in that structure. ccpusas4.c lines 1258-1263 save byte and word fill and forward-move handlers, but no CPU call through their pointer arrays was found. c_sas_loads, c_sas_stores and the three forward move routines at lines 959-1053 use scalar operations. Backward routines at 1055-1075 call c_sas_not_used. Byte, word and DWORD fills at 1084-1140 call c_sas_store, c_sas_storew or c_sas_storedw. These paths cannot establish use of the generated bulk callbacks.
- BIOS direct writes at ev_glue.c lines 709-726 target chain2_evid[4] byte and word, already included in the scalar closure. Video restoration in compat/devices/archive.c lines 220-230 calls restore_video_memory, restore_video_controller and rebuild_video_presentation. vga_prts.c line 3106 onward replays register writes and reinstates latches. None of these routines imports an S pointer or dispatches a separate DWORD or bulk vector.
- ega_writ.c lines 508 and 535 control dither. vga_prts.c lines 1836, 1973, 2012, 2018, 2171 and 2198 provide mode, state and rotation. At ev_glue.c lines 558-658, the 32-value modelookup array cannot select rows 4 or 5. Other modes begin at rows 12, 13 and 17 according to evid_c.h lines 54-56. The bound concerns mode-0 unchained and chain-4 tables only. It does not exclude the BIOS chain2_evid[4] path.

## Supplemental table

The file column is relative to base/cvidc. Root fields list all non-scalar families found on reverse traversal. The shortest registration chain starts at an evidfunc.c field and source line. NNN:line means a call in sevidNNN.c. A third number on an indirect edge is the original GDP offset. Remaining direct callers and outgoing indirect fields are included so a short chain does not conceal another source.

| Disposition | Entries | Evidence |
| --- | ---: | --- |
| NO-CPU | 202 | Named table entries with no CPU use of the corresponding field or marker. |
| INDEX | 18 | Named entries reachable exclusively through the excluded mode-0 table indices. |
| INDIRECT | 89 | No direct table slot. Only chains from unconsumed fields or excluded indices reach these entries. Six have only excluded-index roots. |
| NO-TABLE | 5 | S2233 through S2237 have no path from any table. The generated internal port calls do not provide an external entry. The S4 P98 native ABI decision covers these five. |

There are 24 entries in total with MODE0-INDEX as their sole root type. A further seven have a mix of excluded-index and unconsumed-field roots. These findings close the search for a source route in this baseline. No new runtime dependency is asserted.

## Withdrawal impact

All 314 original bodies first execute an IUH store of 82 at r1+0. The table identifies the exact original line for each body. machine/machine.c lines 151-153 call setup_global_data_ptr and setup_vga_globals. ev_glue.c lines 764-797 bind a native state created by softpc_gdp_create. j_c_lang.h lines 16-23 define jccc_gdp as r1. In compat/cvidc/gdp_state.c lines 12 and 19-22, byte zero is the 0x47504453 magic. A store of 82 there replaces the magic on either architecture. Lines 114-116 reject that state on the next slot lookup. This is an incompatibility of the invoked callback with the actual carrier. It is not a claim that these unused bodies execute. The separate 291 unlabeled assignments before a first case or after a return cannot perform that write.

The table also records the XP allocation and free expressions by line. In 287 entries the x64 native byte end of at least one local access exceeds XP's allocation. For instance XP S2089 allocates 12 bytes at line 859, yet slot 2 begins at byte 16 at line 878. The witness describes the access if that instruction is taken. No such witness was found for the other 27 entries. Their first GDP store still targets the wrong field.

Static comparison against tools/checks/cvid_local_storage.mjs lines 11-28, registered by CMakeLists.txt lines 711-722, found 314 heap binds and 314 frees if only these 314 entries are restored. Of 382 frame owners in the 12 files, 68 automatic binds remain. The gate explicitly rejects heap binds and frees. The 291 dead-line plus 10 clear-removal candidate instead has 297 plain binds and 85 clears, keeping all 382 frame owners. No gate or test was changed. The production carrier and local layout are the reason to preserve callable native access. Gate behavior is reported separately.

## Compiler evidence

MinGW GCC 16.1.0 for x86_64-w64-mingw32 and i686-w64-mingw32 ran independently with -fsyntax-only, -std=gnu90, -O3, -DNDEBUG and the CCPU include directories and definitions from CMakeLists.txt lines 134-146 and 260-291. SPC386 alone and SPC386 plus SPC486 were checked, following lines 544-552. CVIDC_RULE_WORD=1 is set on x64 only. No Ninja build tree, objects, link or guest state was used.

Each of four profiles accepted all 12 translation units in each of four variants with zero diagnostics. The 192 checks cover b6960bfb, a scratch reconstruction of only the 314 XP bodies, complete XP files, and the isolated 291 dead-line plus 10 no-clear candidate. Four further checks accepted that candidate with the S2105 bit-16 width restored to 9. Compilation alone does not reject the XP bodies. The runtime layout and heap gate conclusions above are independent of syntax.

The last two S2105 fields remain distinguishable. With CHAIN4 read mode 1, compare=care=1, ega_read.c lines 653-657 make the XOR and OR masks zero. Plane bytes 53 78 9D C2 at offsets 0x100 through 0x103 return C29D7853 using 24/8, matching the two CPU word reads. XP 23/9 produces 611D7853. The previous width at bit 16 may independently return to 9 because the only extra bit it touches is bit 24, overwritten by the fourth byte before the result is consumed. The direct callback oracle in vga_frame_smoke.c lines 1621-1648 is separate from the CPU path.
