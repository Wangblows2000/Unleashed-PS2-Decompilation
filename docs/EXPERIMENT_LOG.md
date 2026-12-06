# Experiment log

## 2026-11-25 — X1: MW prologue probe across compiler builds
- Objective: find which Metrowerks PS2 builds emit the game's prologue/move shape.
- Hypothesis: game code comes from one MW family; 2.x and 3.x differ in callee-save/move idioms.
- Inputs: 4-call probe function (`docs/COMPILER_FORENSICS.md` X1), 22 `mwcps2-*` builds, wibo 1.0.1.
- Commands: `MWCIncludes=. wibo mwccps2.exe -O2,p|-O4,p -c probe.c -o o.o`; rabbitizer disassembly.
- Results: 2.3.3/2.4 → `sq $ra` + `paddub` moves; all 3.0.x → `sd $ra` + `sq $s*` + `daddu` moves.
  Game census: `sd $ra` 21,174 / `sq $s*` 34,007 / `daddu` moves 157,141 / `paddub` moves 5.
- Conclusion: game code is MW 3.0.x-family output. Confidence: STRONG HYPOTHESIS.
- Next: discriminate 3.0.x builds with real functions (scheduling at `-O4,p` differs from 3.0.1b74 on).

## 2026-11-25 — X2: first match, `func_006FF170`
- Objective: first end-to-end compile-and-compare.
- Hypothesis: a relocation-free leaf can be matched byte-for-byte by MW at some optimisation level.
- Inputs: `src/unsorted/func_006FF170.c`; original bytes `0x006FF170`+32 of `SLUS_218.46`.
- Tool versions: wibo 1.0.1; mwcps2 2.3.3-000906, 2.4-001213, and all 3.0.x listed in TOOLCHAIN.
- Commands: `python3 tools/scripts/match_function.py src/unsorted/func_006FF170.c 0x006FF170 32 --sweep`
  (equivalent loop run manually first).
- Results: MATCH 8/8 words for every build at `-O3,p`, `-O4,p`, `-O4,s`; `-O2`/`-O2,p` give 9 words
  (`sltu` before `jr`, `nop` delay slot).
- Conclusion: function MATCHED; project optimisation level ≥ 3 (STRONG HYPOTHESIS for the project, CONFIRMED
  for this function). Build not discriminated.
- Next: match framed functions with ≥ 4 saved registers and float code to pin the build.

## 2026-11-25 — X3: Ghidra auto-analysis of `SLUS_218.46`
- Objective: prove Ghidra + EER analyse the real executable.
- Inputs: `orig/SLUS_218.46`; Ghidra 12.2 (source build) + EER `4c787f8`; language `r5900:LE:32:default`.
- Command: see `GHIDRA_SETUP.md` (analyzeHeadless … -postScript ExportFunctions.java).
- Results: 369 s, 24,957 functions; warnings: `rom0` block conflict; one `VarnodeContext … vf7` error.
- Conclusion: analysis pipeline works. Confidence: CONFIRMED.
- Next: load MWo3 overlays; review function boundaries in VU0/inline-asm areas.

## 2026-11-25 — X4: Metrowerks relocation encoding
- Objective: learn how `mwccps2` 3.0.3 encodes calls, absolute addresses and small data in objects.
- Input: `/tmp/reloc/r.c` (extern call, extern int, extern array, global, static) at `-O4,p`,
  `-O4,p -sdatathreshold 0`, `-O4,p -sdatathreshold 8`; `readelf -r`.
- Results: REL only. `R_MIPS_26` (jal), `R_MIPS_HI16`/`LO16` (arrays of unknown size; everything at
  `-sdatathreshold 0`), `R_MIPS_GPREL16` (known-size objects ≤ threshold, default 8), `R_MIPS_32` in `.mwcats`.
  HI16/LO16 pairs interleave between symbols. Object fields hold the addend (0 for externs).
- Conclusion: CONFIRMED for 3.0.3; rules R1–R6 implemented in `tools/scripts/mwmatch.py`.

## 2026-11-25 — X5: relocation-aware matcher validation
- Objective: show the matcher separates true matches, wrong symbols and unverifiable symbols.
- Inputs: `func_002392E0` with `D_00850DA8` (correct), `D_00850DB0` (wrong), `some_vtable` (unnamed).
- Results: NORMALIZED (symbols verified) / MISMATCH ("wrong symbol address") / NORMALIZED (unverified).
  `func_006FF170` stays EXACT at `-O4,p`; `-O2,p` stays MISMATCH (size 36 vs 32).
- Tests: `python3 -m unittest discover -s tests` → 21 tests OK (16 rule tests, 5 regression tests).
- Conclusion: second verified match `0x002392E0` (NORMALIZED, symbols verified). Confidence: CONFIRMED.

## 2026-11-25 — X6: Overlays loaded into Ghidra
- Objective: bring all 11 MWo3 overlays into the analysis workflow.
- Method: `tools/ghidra/LoadMWo3Overlays.java` on the analysed program: one Ghidra overlay block per file
  (`ovlNN_<NAME>`) at its header load address, header mapped (as the ELF segment memsz implies), bss appended;
  function seeds = first text word, `addiu $sp,-N` after `jr $ra`/padding, data pointers to such boundaries;
  then `analyzeChanges`.
- Command: `analyzeHeadless ghidra_projects SonicUnleashedPS2 -process SLUS_218.46 -noanalysis -scriptPath tools/ghidra
  -postScript LoadMWo3Overlays.java orig/PS2ROOT/BIN -postScript ExportFunctions.java analysis/exports/functions_with_overlays.tsv`
  (1 min 54 s).
- Results: 6,433 overlay functions (ENM_DAY 1,675, ENM_NIGH 2,263, MORAY 446, LANCER 354, GAIA_2ND 343,
  DRAGOON 322, BEETLE 287, PHOENIX 259, KEEPER 220, GAIA_1ST 168, RAYBIRD 96). Main executable gained 86
  functions reached only from overlays; one old main function (0x000D9720, 340 bytes) was correctly split into a
  24-byte tail-jump wrapper and 0x000D9740.
- Conclusion: CONFIRMED loading; boundaries TENTATIVE (auto-analysis).

## 2026-11-25 — X7: C++ virtual-destructor family; compiler build narrowed
- Objective: match a large masked-duplicate family (864 × 96 bytes, seed 0x000F6C90).
- Observation: code = MW deleting destructor: `if (this) { vptr@+0x10 = derived vtbl; vptr = base vtbl
  0x0084A720; if ((short)flags > 0) operator delete(this) /*0x000D6BF0*/; } return this;`.
- Tests: (a) C reconstruction: no build/flag gives a match (beql/delay-slot differences). (b) Same body as C++
  (`extern "C"`): NORMALIZED only with mwcps2-3.0.1b198-051011, 3.0.1b205-051227, 3.0.1b210-060308 at
  -O3,p/-O4,p/-O4,s; MISMATCH for the other 19 builds (incl. all 3.0.0–3.0.1b151). (c) A real class pair
  (`Base` with 0x10 bytes of members + inline virtual dtor; `Derived : Base` with out-of-line dtor) compiled by
  b210 gives byte-identical code (relocations aside); symbols `__vt__7Derived`, `__vt__4Base`, `__dl__FPv`.
- Family run: `python3 tools/scripts/match_family.py src/templates/dtor_vptr10_base1.cpp 0x000F6C90
  --compiler mwcps2-3.0.1b210-060308 --out src/families/dtor_vptr10_base1.cpp --record` → 864/864
  NORMALIZED with symbols verified (470 main, 394 overlays). Each derived vtable holds the destructor's own
  address at slot 2 (864/864), independent confirmation of the class interpretation.
- Finding: vtables of overlay classes are in the main executable's data (e.g. 0x0086C1C0 → BEETLE 0x00990480).
- Conclusion: game C++ code compiled by mwccps2 3.0.1 build ≥ b198 (Oct 2005), at -O3 or higher. STRONG
  HYPOTHESIS (one code shape; b198/b205/b210 and -O3/-O4 not yet separated).

## 2026-11-25 — X8: Differential probes across the three candidate builds
- Objective: find code where mwcps2 3.0.1b198, b205 and b210, and `-O3,p`/`-O4,p`/`-O4,s`, differ.
- Input: 15 synthetic functions (loops, switch, float math/calls/compares, mixed int/float args, unrolling,
  strlen loop, 64-bit multiply, constant division, unsigned division, C++ virtual call) — `/tmp/diff/probe.cpp`.
- Results: b198 = b205 = b210 for every function at every flag. `-O3,p` = `-O4,p` everywhere. `,s` differs from
  `,p` in 6 functions (loops not unrolled; constant division by hardware `div` instead of magic multiply).
- Conclusion: the three builds are indistinguishable so far (TENTATIVE: they may be identical code generators);
  speed vs space is the relevant open choice.

## 2026-11-25 — X9: Space mode, from func_002C3EF0
- Census: in main-ELF code, constant quotients by hardware `div` 58×, `lui`+`mult` magic constants 13×.
  `0x0069AB58` divides by 0x600 with a `break 7` zero-check — an ee-gcc idiom (library code).
- `func_002C3EF0` (MW-shaped, divides by 30 with `div`) reconstructed in C++: NORMALIZED (symbols verified) with
  b198/b205/b210 at `-O3`, `-O4`, `-O3,s`, `-O4,s`; MISMATCH at `-O3,p`/`-O4,p` (6/42 words) and with every
  other build. `func_00206EC0` (float args, by-value class return, inline temporary destructor) also matched.
- All earlier matches (2 singles + 4 families, 2,619 functions) re-verified and re-recorded at `-O4,s`.
- Conclusion: project default `mwcps2-3.0.1b210-060308 -O4,s`. Speed mode ruled out for at least one TU;
  STRONG HYPOTHESIS for the game code as a whole.

## 2026-11-25 — X10: Pointer-to-member delegate family
- Seed `0x000F7190` (453 members, 76 bytes) calls `0x0053A030`, whose body (load delta, vtable offset, function
  from `$t9`; branch on vtable offset sign; `jr $t9`) is MW's pointer-to-member call routine.
- C++ reconstruction (static_cast with −0x20 adjustment, stored PMF at +4, flag at +0x10) compiles to a
  `jal __ptmf_scall` at exactly those positions → `__ptmf_scall = 0x0053A030` added to `config/symbols.txt`.
- `match_family.py src/templates/ptmf_invoke_base20.cpp 0x000F7190 --record` → 453/453 (NORMALIZED, verified).

## 2026-11-25 — X11: Code classification
- `fingerprint.py` (prologue shape, `break 7`) + `ExportStringRefs.java` (18,660 string references) +
  `classify.py` (rules C1–C11). Result: GAME 24,506 (8,002 STRONG), HAVOK 2,636, CRI 3,095, SDK 803,
  STATIC_INIT 323, UNKNOWN 113. Ranges in `docs/EXECUTABLE_LAYOUT.md`.
- Correction during the experiment: one isolated Havok name inside game code (`0x001F0E10`) first stretched the
  Havok range over most game code; the Havok block is now bounded by the last game-file reference below it.

## 2026-11-25 — X12: Generated destructor shapes
- `scan_dtors.py` (strict word-by-word parser, branch targets checked) found 233 unmatched shape-A destructors
  in three (vptr offset, depth) shapes; generated templates matched 211 + 18 + 4 = 233/233.
- Hand templates for two further shapes: trivial non-virtual destructor (39/39), non-virtual destructor with an
  inline intermediate and out-of-line base (12/12).
- About 1,600 destructor-like functions (short flags + operator delete) remain in 30+ shapes → next task.

## 2026-11-25 — X13: Fresh-workspace setup test
- Objective: prove the setup scripts work without the session's hand-built state.
- Method: `git clone` into `/tmp/fresh`; `tools/scripts/fetch_mw_compilers.sh`; `tools/scripts/setup_ghidra.sh`;
  headless import of `SLUS_218.46` (`r5900:LE:32:default`, full analysis) + `DecompileFunctions.java 0x006ff170`.
- Results: fetch exit 0; setup exit 0 (865 Gradle tasks, SBOM failure handled, `r5900.sla` compiled);
  smoke test exit 0; `func_006FF170.c` body identical to the committed session-1 output.
- Conclusion: toolchain reproducible from the repository (CONFIRMED in this sandbox type).

## 2026-11-25 — X14: The 546-member family at 0x000F7580 (boost::function from a function pointer)
- Phase 1 (characterisation): 546 members, all 144 bytes (main 218; ENM_NIGH 163, ENM_DAY 97, BEETLE 17,
  LANCER 14, GAIA_2ND 13, DRAGOON 12, MORAY 7, GAIA_1ST 5). Across members only 12 word positions vary, all
  relocated fields: gp-relative guard/static (48 distinct statics, all in the main ELF small-data area even for
  overlay members), helper pair `lui/addiu` (9 distinct = one invoker/manager pair per module) and the stored
  function pointer (518 distinct). One structural variant. 1–3 callers each; category GAME.
- Identification: helper `0x000F74F0` is boost's `functor_manager<F>::manage` for function pointers (op 3 → typeid
  `0x007A85C8`; 0 clone; 1 destroy; 2 check type via `strcmp` `0x00681890`); `0x000F74E0` is the invoker
  (`lw v0,0(a1); jr v0`). Callers do `p = operator new(0x18)` (`0x000D6BD0`), call the member with a stack
  temporary, then `0x000F3E00(p, name, &temp)` — factory registration. The stored pointers (e.g. `0x000F7610`) are
  `Create<T>` functions (`operator new(0xD0)` + construction).
- Source construct (STRONG HYPOTHESIS): `boost::function<Base*()> GetFactory<T>() { return &Create<T>; }`, boost
  1.34-style function0 inlined: `vtable = 0`; guarded local static `stored_vtable{manager, invoker}`;
  `assign_to(f, functor, function_ptr_tag())` → `clear()` (manager op 1) + store; `vtable = &stored_vtable`.
- Phase 2: reconstruction steps (all `mwcps2-3.0.1b210-060308`): straight C-like body → 22/36 (frame 0x20 vs 0x30);
  boost-shaped inline methods at `-O4,s` → not inlined (0/36); `-inline level=8` → 22/36; function-local static
  → same code (MW symbols `@GUARD@…@stored_vtable` 4 bytes before `@LOCAL@…@stored_vtable`, as in the original);
  const-ref / aggregate / copy-ctor / named-return variants → worse; **empty `function_ptr_tag` objects passed by
  value** (boost's tag dispatch) → NORMALIZED (symbols verified), frame 0x30 explained.
- Flags: needs `-inline level>=5` (levels 3–4 fail) or `-inline bottomup`; both keep the 4 earlier hand matches.
  Build sweep at `-O4,s -inline level=8`: only b198/b205/b210 match (third independent discriminating shape).
- Phase 3: template `src/templates/boost_function0_from_fnptr.cpp` (placeholders: guard, static vtable, invoker,
  manager, stored function), `--separate`; 546/546 verified individually, 0 rejected. Hand-written representative
  `src/unsorted/CFreeCamera_MakeSharedPtr_MakeFunction0_000F7580.cpp` recorded separately.
- Confidence: construct STRONG HYPOTHESIS; matches CONFIRMED. Kind: library-template (boost) used by game code.

## 2026-11-25 — X15: Overlay gameplay functions; -sdatathreshold bounds; R7
- Hand matches in enemy/boss overlays (all first or second attempt, `mwcps2-3.0.1b210-060308 -O4,s`):
  `ENM_DAY 0x008DDBC0` (float fused msub + clamp, EXACT), `ENM_NIGH 0x008D59C0` (search loop, EXACT),
  `BEETLE 0x009873F0` (pointer-array loop, EXACT), `ENM_DAY 0x00915CE0` (loop + nested condition, EXACT),
  `ENM_NIGH 0x008D48D0` (loop over global array, NORMALIZED verified). `ENM_DAY 0x008DDBC0` reproduces with
  exactly 3 builds (b198/b205/b210). Failed (time-boxed): `ENM_DAY 0x008EFA00` 17/20 — boolean result built as
  0/1 + `andi 0xFF` not reproduced by `!(a<b)`, `>=`, ternary, flag variable or u8 return.
- `-sdatathreshold`: `func_008D48D0` addresses its 20-byte array with lui/addiu; thresholds 8/16/19 match, 20/32
  fail. With X14 (≥ 8): threshold in [8, 19] (MW default 8 fits). CONFIRMED for these units.
- Matcher rule R7: compiler-local data (`@nn` jump tables, `.rodata` constants) verified by content against
  original memory; jump-table entries must equal the original case addresses. 4 synthetic tests. MW emits jump
  tables as local `@nn` objects whose R_MIPS_32 entries are relative to the function symbol.
- Defect found: Ghidra does not follow these jump tables in overlays; such functions appear with 2 ranges and
  truncated size (e.g. `LANCER 0x00989E50`, ~1 KB).

## 2026-11-25 — X16: Main-executable gameplay hand matches (worker, verified locally)
- 14 functions matched with `mwcps2-3.0.1b210-060308 -O4,s` (sources `src/gameplay/`): 0x00101590, 0x00105F70,
  0x00448F40 (EXACT); 0x0014B080, 0x00167510, 0x001D9B50, 0x00224210, 0x00274EA0, 0x0027F610, 0x0027F690,
  0x002F7B60, 0x004D1660, 0x00274C50 (switch), 0x00451ED0 (switch) (NORMALIZED, symbols verified; the two switch
  tables verified by rule R7 at 0x007CA8D0 / 0x007FB8D0). Features: nested loops, nested conditionals, float
  div/mul/madd, mixed int/float args, 5th int arg in $t0, varargs, struct return via hidden pointer, temporaries
  with inline virtual destructors, virtual calls, placement new, u32<->f32 conversions, $gp globals.
- Re-verified by the main session: full test suite (re-runs every evidence file) OK; switch tables via R7.
- Sweep: b198 = b205 = b210 on all 14; no match on 3.0.3 or 2.x; `-O2,p` never; `,p` fails on 0x00105F70 and
  0x0014B080; **0x0027F610 and 0x0027F690 fail at every `-O3` variant and match at `-O4`** (reconfirmed:
  `-O3,s` MISMATCH, `-O4,s` NORMALIZED).
- Not matched (time-boxed): 0x002C5520 (ends in a tail call `j 0x006998B8` into CRI code; MW never emits tail
  calls in tests → probably not MW code, category suspect), 0x0016AB30 42/48 (gp store scheduling),
  0x0039B390 34/47 (spline, mula ordering), 0x00694170 24/40 (s0/s1 swap), 0x0036ADB0 (local array initialiser).

## 2026-11-25 — X17: Jump-table function boundaries repaired
- `tools/ghidra/FixMWJumpTables.java` (sltiu bound + lui/addiu table + `jr` non-ra): 251 tables resolved,
  COMPUTED_JUMP references added, bodies recomputed. 25 functions changed size (e.g. LANCER 0x00989E50 72 →
  1,040 bytes; 0x000D8640 520 → 1,828), 20 of them went from 2 ranges to 1. 6 tables are in code that belongs
  to no Ghidra function (e.g. jr at 0x001C5B8C, 0x001C8FD4, 0x002C2AF4) — missing functions, next to fix.
- Inventory rebuilt from the new export; match counts unchanged; tests OK.

## 2026-11-25 — X18: Overlay gameplay batch (worker 2, verified locally) + R_MIPS_LITERAL
- 24 overlay functions matched (8 EXACT, 16 NORMALIZED verified) at `-O4,s`: DRAGOON 0x009959A0, 0x009876E0,
  0x00994690, 0x009968C0; ENM_DAY 0x008D1A40, 0x008D5970, 0x008D1410, 0x0092CFF0 (switch, R7), 0x009306C0,
  0x00931C00, 0x008EC040, 0x0092C0E0, 0x00928100; ENM_NIGH 0x008D47B0, 0x008D2040, 0x008D4A50, 0x00909710;
  BEETLE 0x00986FE0, 0x00986F50, 0x00995550; GAIA_1ST 0x00985170; LANCER 0x009885E0; MORAY 0x009A1740;
  PHOENIX 0x00986D10. Full suite re-verified every evidence file.
- Tool gap fixed: MW loads float literals via `$gp` with `R_MIPS_LITERAL` (type 8) against `.lit4` `@nn`; now
  resolved like GPREL16 and verified by content (R7). ENM_NIGH 0x008DB920 (11-case switch + 0.2f literal at
  0x00870468 in main-ELF small data) → NORMALIZED verified; unit test added.
- Not matched: ENM_NIGH 0x008DFF80 (c.eq.s operand order, duplicated dead store), 0x0090CB90 ($f0/$f1 swap).
- sdatathreshold caveat: the 8-byte overlay table D_00972CC0 is reached with lui/addiu; it matches with an
  unsized extern declaration (or threshold 4), so the [8,19] bound holds only if declarations carry sizes
  (TENTATIVE refinement: original externs may be unsized).

## 2026-11-25 — X19: `-Cpp_exceptions off` and deep inlining (shared_ptr creation family)
- `boost::shared_ptr<Base>(new T)` at 0x000F7610 (220 bytes) matches only with `-inline level=8 -Cpp_exceptions off`;
  with exceptions on, MW does not take the constructor's return value (`daddu s0,v0` missing) and the frame differs.
- All 49 hand matches recorded at the time also match with `-O4,s -inline level=8 -Cpp_exceptions off`; this is
  now the default in `config/compiler.json` (STRONG HYPOTHESIS for game code).
- MW mangles `operator new(size_t)` as `__nw__FUi` (0x000D6BD0, symbols.txt).
- Family `boost_shared_ptr_new`: 134/134 verified (new `--scan` member discovery + integer placeholder @N0@ = sizeof(T)).

## 2026-11-25 — X20: Static initialisers
- 0x00539F80 body = MW runtime `__register_global_object(obj, dtor, node)` (links the 12-byte node onto the chain
  head at 0x008A4610). STRONG HYPOTHESIS; added to symbols.txt.
- Static initialisers are reproduced from global definitions (`CO_<ctor>_<dtor> D_X = CO_...(args);`); MW emits
  `__sinit_<file>`. New tool support: `// SYMBOL: *` (only function in the object), `CO_` class convention,
  R7 for compiler-local `.bss` objects (the destructor-chain node `@N` is verified against the zero-filled part of
  the original segment). Empty tag arguments need a user-written empty ctor, otherwise MW zero-stores them.
- Family `sinit_global_ctor2ref`: 62/62. Worker w5: 15 families + 84 single initialisers.
- Finding: 222 initialisers (those registering objects through Havok-span code 0x00553B30 / 0x0053EF90) match only
  with `mwcps2-3.0b52-030722`, not b210 (e.g. 0x0083E5D0: b210 MISMATCH). They are Havok TU initialisers built
  with an older compiler → STRONG HYPOTHESIS: Havok was compiled with MW 3.0 b52. Classifier rule C5b moves
  initialisers that call Havok-span code to HAVOK (excluded scope).

## 2026-11-25 — X21: Parallel family batch (25 % milestone)
- Six workers (destructors w1, boost/MSL/leaf w2, masked families w3, main gameplay w4, initialisers w5,
  overlays w6) produced 352 families + singles. Every evidence file was re-verified independently afterwards
  (families: 9,325/9,325 instances recompiled and compared; singles: 218/218 with their recorded compiler).
- Unique verified matches by source: w1 821, w2 2,022, w3 957, w4 949, w5 151, w6 279, earlier/lead families
  4,097, singles 218 (59 functions claimed by two evidence files are counted once).
- MW does emit tail calls (`j func`) — 85 MSL deallocate instances, 201 forwarders. This withdraws the X16 argument
  against 0x002C5520 being MW code.
- Generic leaf families (empty functions, `return this`, getters/setters, forwarders: ~1,500 matches) also cover
  byte-identical functions in CRI/SDK (ee-gcc) and Havok ranges. Such matches say nothing about the compiler or
  owner; they are kind `unknown`. Classifier rule C7 no longer lets family membership move Havok-span code to GAME.
- Overlays carry their own copies of the sp_counted_base / exception / bad_alloc vtables and of
  `sp_enable_shared_from_this`, so shared_ptr templates need `_ovl` variants.

## 2026-11-25 — X22: 50 % push (session 5, stopped at 47.69 % when usage ran out)
- Seven workers: w7 destructors, w8 shared_ptr users, w9 ENM_NIGH, w10 ENM_DAY, w11 boss overlays, w12 main
  0x000D0000-0x0027FFFF, w13 main 0x00280000+. In-scope matched 9,077 → 11,737 (+2,660). Unique in-scope
  matches by family prefix: w7 244, w8 130, w9 335, w10 614, w11 86, w12 352, w13 724; plus ~175 new overlay
  singles (src/overlays/) and w8 singles (src/library/). All evidence re-verified at the end: 11,782/11,782
  family instances, 453/453 singles. One empty family evidence and 3 unrecorded templates removed.
- Tools: `--scan` skips functions already claimed by any evidence (parallel workers); R7 accepts data
  relocations to symbols with verifiable addresses (pointer-to-member tables in .rodata); member functions named
  `func_XXXXXXXX` verify by name. Symbols: `__destroy_arr` 0x005396D0, `__destroy_new_array` 0x00539630,
  `__dla__FPv` 0x000D6C10 (bodies match MW runtime; STRONG HYPOTHESIS).
- Codegen notes from workers (STRONG HYPOTHESIS): a load scheduled before `sd $ra` means a by-value class
  parameter; a 4-byte iterator with a user copy ctor is passed by pointer; `fabsf` → `abs.s`; 12-byte union copy
  → lwc1/swc1; temporary bad_alloc stores its vtable then exception's at destruction; `(u8)` compare with u32
  return gives `andi 0xFF`; switch nested in if/else drops the trailing `b`.
- Family recording caveat: re-recording an existing family name with `--scan` overwrites its evidence with only
  the new members (claimed ones are skipped) — always record follow-ups under a new name.
- Open (see HANDOFF §17): MSL red-black-tree recursive erase groups (0x000FC2A0 family, 692/676/840/660/928-byte
  groups, ~60 functions) — the original inlines the recursion exactly 2 levels, `-inline level=8` gives 8,
  level=2 gives 628 vs 676 bytes; controlling setting unknown. Pointer-to-member table group 0x008DC620
  (59 × 148) now verifiable but not yet matched.

## 2026-11-28 — X23: Session 6 (100 % push, stopped at 58.36 % when usage ran out)
- Eight workers w14-w21 (destructors, ptmf tables, MSL trees/strings, ENM_NIGH, boss overlays, main low/high,
  shared_ptr users). In-scope 11,737 → 14,363 (58.36 %, bytes 23.87 %); unmatched in-scope 10,247.
  All session evidence re-verified before commit (1,849 family instances, 1,353 singles); 3 evidence files whose
  sources had vanished (w15 `ad_0047A6D0`, `ad_004A3C30`, w21 `owner_ov_flag_vcall_fire`) were dropped.
- Tool: `match_family` takes up to 20 address and 20 integer placeholders.
- Findings (STRONG HYPOTHESIS, each backed by matches):
  - Some code is MW **-O0** output: 0x0033F5A0-0x00343700 and 0x0043C690+ match with `-O0 -inline level=8
    -Cpp_exceptions off` (frames spill a0/a1; inline member/base dtors get null checks).
  - MSL tree recursive erase: no setting reproduces the 2-level recursion inlining; writing the two levels out with
    inline helpers `erase1`/`erase2` matches every value type (reconstruction device, noted in templates).
  - A word-wide 1-bit bitfield store (`lw/and/or/sw`) needs the bitfield inside a class template; plain struct
    bitfields narrow to `lbu/sb`.
  - Qualified `e->T::~T()` gives non-virtual inline destruction; arrays of classes with inline dtors make MW call
    `__destroy_arr` (declare separate members to inline them); inline accessors block load reuse.
  - gp float literals must be bit-exact (182.0444336f = 0x43360B60).
  - `@N@` cannot express N+constant offsets (shared_ptr px/pn at N, N+4): use separate placeholders or fixed layouts.
- Open: 0xDCE20 MSL string replace (198/232 words; n1 stack slot 4 bytes off; ~13 copies + 3 tree copies blocked);
  beqz+nop vs beql delay-slot pattern (0x000D2C20, 0x00158BD0, 0x00378480; not a compiler-build issue: b87-b210 fail);
  multi-range inventory rows (264 in scope; ~20 are thunk+padding splits: KEEPER 0x00988D80, 0x00989CD0,
  0x0098AAC0, 0x0098AF10, 0x00987230, main 0x000EA000, 0x000F1C20 ...).

## 2026-11-28 — X24: Session 7 (100 % push, stopped for usage)
- Workers w14-w22 (8 resumed/respawned + w22 ENM_DAY). In-scope 14,363 → see HANDOFF §11 (62 %+ at the 17:01
  increment `92b40d1`). Every commit re-verified all session evidence (families recompiled per instance, singles
  re-run); 4 singles whose sources changed after recording were held out (w21 0x00164AF0, 0x00237A00, 0x002FDC40;
  w17 ENM_NIGH 0x008DD990) — re-record if their sources still match.
- Symbol: `__ptmf_test` 0x0053A0B0 (body ORs the 3 PMF words; STRONG HYPOTHESIS).
- **MSL string replace 0xDCE20 cracked** (w16): replace takes a trailing iterator-category tag by value (callers
  pass an uninitialised byte in $t1; tag type needs a user-written empty ctor) → n1 lands at sp+0xD8. Family
  `w16_msl_str_replace_range_tag` 12/12, plus append/assign/replace wrappers, pair copies, tree copies.
- MW virtual-base layout (w16, 0x2CFA30): vbase pointer is the first word of the subobject with the virtual base;
  derived vptr after its bases; virtual base 8-aligned with a displacement word at its end.
- **beqz+nop vs beql blocker: no per-function source lever in b210** (w16). Tried every lower-case identifier in
  mwccps2.exe (1,707) as `#pragma X on/off`; only `no_branch_likely`, `schedule off`, `opt_repositioncode`,
  `interrupt` change that branch and each breaks the function. Same class: GAIA_1ST 0x984880, ENM_DAY 0x009314D0
  (bnel loop store placement), 0x003BF9E0, 0x003F4EF0. Treat as BLOCKED unless a different compiler build appears.
- -O0 region (w20): about 0x00436000-0x0043D6xx is -O0 (plus 0x0033F5A0-0x00343700); from 0x0043EE90 code is -O4.
- Destructors (w14): generator-based approach (single top-to-bottom pass) exhausted at ~228 remaining; next lever
  is following both branch paths (static-manager / handle-holder dtors, ~40). Diminishing returns at high cost.
- Worker economics this session: sonnet workers ~70k tokens/pass for 30-100 matches; default-model workers
  580-690k tokens/pass for 8-25 matches (hard groups). Put bulk singles on sonnet.
- Other worker idioms (boss overlays w18): named locals allocate top-down in declaration order, statement temps
  below; a 0x30 frame gap is usually a 0x40-byte matrix temp; ascending `case 0..N` jump tables give descending
  beq tests; `d >= r` float return gives bc1f, `!(d<r)` adds xori; gp float constants must be bit-exact
  (read the word; 0x870550 = 182.04444885f); --scan placeholders must not appear in array-size arithmetic.

## 2026-11-28 — X25: Haiku trial (5 functions)
- Batch: random sample of unmatched, unclaimed main-ELF GAME singles 32-72 bytes (non-destructor, outside -O0):
  0x0025AD10, 0x00536A10, 0x00183ED0, 0x00286E50, 0x003D82C0. Compact prompt (only the MW idioms section + 2
  examples), 5 attempts per function.
- Result: 4/5 matched and independently re-verified (0x0025AD10, 0x00183ED0, 0x00286E50 NORMALIZED with symbols
  verified; 0x003D82C0 EXACT), 1-2 attempts each. 0x00536A10 skipped: needs a gp-relative global and the prompt
  did not give gp (0x00877F70) — prompt defect, not a model limit.
- Cost: 14 tool calls, 77 s wall clock, 90.9k subagent tokens (reported context size, includes ~2 skill loads and
  prompt; not directly comparable with the cumulative-looking figures of long sonnet passes in X24, which report
  64-77k for 200+ tool calls). Per verified match: ~23k tokens, ~19 s.
- Takeaway: Haiku handles small singles reliably with a compact prompt. Next: batches of ~20-30 addresses per
  Haiku worker (amortises skill/prompt overhead), include gp = 0x00877F70 and the D_ naming rule, escalate the
  skipped/failed list to sonnet.

## 2026-11-28 — X26: Session 8, Haiku-first then sonnet-first bulk singles (75 % push)
- Setup: compact shared prompt `/home/claude/vtool/h/tmpl.txt` (not in git; idiom list grows as workers report),
  explicit address lists sorted by address from untried unmatched main-executable singles (pools: 32-96 bytes,
  97-160 bytes, 161-260 bytes), one source prefix per worker, every match independently re-run before commit.
- Measured (reported subagent tokens per batch; see X25 caveat):
  - Haiku, 25-30 small functions per batch: 5-21 matches (median ~11), 140-330k tokens, 4-19 min.
    Overall 246/555 of the 32-96-byte pool on first pass (44 %); ~15-25k tokens per verified match.
  - Sonnet on Haiku failures (35 per batch): 10-26 matches, ~185-280k tokens (~8-18k per match).
  - Sonnet first pass, 40 functions of 97-160 bytes: 17-37 matches (typically 25-34), ~200-260k tokens,
    ~7-10k tokens per verified match. 30 functions of 161-260 bytes: 18-22 matches, ~240-330k tokens.
  - Conclusion: for this codebase sonnet first-pass yields more verified matches per token than Haiku
    (Haiku skips most functions that need an MW idiom). Haiku stopped after h18.
- Fixes found while scaling:
  - Haiku wrote 6-digit callee names (`func_0ED300`, copied from show_asm); 8 digits are required. Six h13 matches
    recovered by renaming.
  - `/home/claude/vtool/verify_single.py` did not pass `--symbol`; it held 10 valid member/ctor matches
    (e.g. 0x001B4F10, 0x000D27D0). Fixed; 3 older held singles still fail (sources changed).
  - -O0 code continues past 0x00343700 (0x00343A60.., 0x003459F0, 0x003479A0) and appears in 0x0043CDxx and
    0x0034AF80-0x0034C4xx: functions that spill $a0-$a3 right after the prologue need
    `-O0 -inline level=8 -Cpp_exceptions off`.
  - `__ptmf_scall4` = 0x0053A070 (struct-returning PMF call; this in $a1): compiler emits it, body matches
    (STRONG HYPOTHESIS), added to config/symbols.txt; unblocks ~7 functions at 0x0030FFC0/0x0031B1B0...
- Idioms confirmed (each backed by a recorded match): vptr after the data members of the first class declaring
  virtuals (m_func_000E17D0); by-value temporary with inline virtual dtor stores its vtable last (m_func_0024F670);
  local built by out-of-line base ctor + vptr store + explicit dtor(…,0) (m_func_003F5640); C_0084A2C0 is a
  3-float vector with vptr at +0xC; derived ctor via `CC_<base ctor>` + `--symbol __ct__10C_<vt>…`
  (s5_func_000D27D0); rotated loops via `goto test`; 16-byte lq/sq copies need an aligned(16) char[16] struct;
  `bool` constants emit daddiu; `*(volatile T*)` for hoisted double reads; function-local statics as plain
  guard/pointer externs + `func_00539F80`.
- Not functions (boundary fragments reading unset registers): 0x001F3100, 0x001F3180, 0x0048DA40, 0x000E4BEC,
  0x00113EA0.

## 2026-11-29 — X27: Session 9, bulk singles to 77 % (Sonnet, then Opus)
- Result: in-scope matched 16,809 -> 19,024 (68.30 % -> 77.30 %), +2,215 verified singles. 75 % (18,459) was
  passed at commit be781457. Every new single was compiled and compared (match_function.py) before commit.
- Workers s42-s160 used Sonnet; from s161 on, at the user's instruction, the default model (Opus 5.5, effort
  high). Two usage-limit stops (04:40 and 11:59 UTC); stopped workers were resumed with SendMessage or their
  unmatched addresses re-queued.
- Measured yield per worker list (verified matches / targets):
  - Sonnet, 97-160 bytes from 0x003BF000 (fresh): 16-35 of 40 (typically 25-31).
  - Sonnet, 161-260 bytes: 8-27 of 30; poor in STL-heavy 0x0011-0x0016xxxx (10-12) and 0x002A-0x002Bxxxx (8),
    good from 0x0036xxxx up (19-27).
  - Sonnet, 261-400 bytes: 0-3 of 25 at 0x0010-0x0015xxxx, 0x0022-0x0027xxxx, 0x0034-0x0036xxxx (-O0 STL),
    0x0043xxxx (-O0) and 0x0050C-0x0052Axxxx (keyframe search, VU0); 10-21 of 25 elsewhere above 0x00370000.
  - Sonnet, 401-600 bytes: 0 of 20 at 0x0017-0x0019xxxx; 5-17 of 20 from 0x003A0000.
  - Sonnet, 32-96-byte Haiku failures: 15-24 of 40.
  - Opus (high), 32-96-byte Haiku failures: 28-36 of 40 (s161, s163, s165-s169); 401-600 bytes: 17-18 of 20
    (s162, s164). Reported tokens per worker ~160-340k for both models.
- Missing evidence: 18 sources that compared NORMALIZED had no evidence file. Cause: workers piped
  `match_function.py --record` into `head`, which killed the recorder before it wrote the JSON. All were
  re-run and recorded; the worker prompt now forbids piping --record.
- Commit-time verification re-ran every single of the session (>4,000 compiles, >10 min). It now checks only
  untracked or modified evidence (`verify_single.py`, `verify_fam.py`); committed evidence was verified at commit.
- Runtime symbol `__ptmf_null` = 0x008A4618 (STRONG HYPOTHESIS): b210 loads the null pointer-to-member from it
  for `pm = 0`; func_004ECEC0 loads the same three words there. `__ptmf_scall4` callers (func_0053A070, `$t9` =
  PMF address) are written `(o->*f)(...)` (6 matched, s100).
- Two VU0 leaf functions, 0x005184C0 and 0x00520C60, are matched as MW `asm` functions (whole-function inline
  assembly; 0x00520C60 needs `#pragma schedule off`). They count as byte-verified matches.
- Idioms confirmed by recorded matches (sources named in worker reports): `if ((p = alloc(n)) != 0)` gives
  beqz+move delay slot where `p = alloc(n); if (p)` gives beql; `x > K` (not `x >= K+1`) gives `slt $at`;
  local array initialisers are copied from .data and verified against the original bytes; function-local
  singleton getters as inline `if(!P){if(!G){ctor; func_00539F80(obj,dtor,node); G=1;} P=obj;}`; switch case
  order follows the jump-table block order; PMF constants {0,-1,func} are `&S::func_<ADDR>` member pointers.
- Open: beqz+nop vs beql store placement (X24); bc1t+nop+b in keyframe binary search (0x0051B680 family); gp
  byte lbu hoisted above `sd $ra` (0x003A3DE0, 0x00453DA0, 0x00455D10).

## 2026-11-29 — X28: Session 10, Opus singles on overlays and main (77.30 % -> 81.91 % at c32cd9fe, continuing)
- Setup in a fresh sandbox: game files staged from the user's PC into `orig/`; compilers via
  `fetch_mw_compilers.sh`; Ghidra 12.2 + EER rebuilt with `setup_ghidra.sh`. Maven Central returned HTTP 429,
  so `tools/build/gradle-mirror-init.gradle` now removes Maven Central and uses only the Google mirror (a
  dynamic version range queried every repository and failed the build). Project re-imported per HANDOFF §18;
  the new export has 106 functions more than `inventory.tsv` (not merged, denominator kept at 24,611).
- Ghidra decompiler output for every unmatched in-scope single (main + 11 overlays) was written with
  `DecompileFunctions.java` to `/home/claude/vtool/decomp/<module>/` and offered to workers as a hint.
- `tools/session/retarget.py` + `find_twins.py`: rewrite a matched single's source for a masked twin (same
  code, other addresses) by mapping each relocation's resolved address; 47 twins matched, all re-verified.
- `tools/session/mks2.py` makes worker prompts for main or overlay lists (`--module`), `build_fresh.py` builds
  per-module pools excluding addresses already assigned this session, `refresh_inventory.py` refreshes the
  inventory from evidence without a Ghidra export.
- Measured yield (Opus 5.5, effort high, verified/targets): overlays 21-34 of 25-38 per list (ENM_DAY,
  ENM_NIGH, KEEPER, MORAY, PHOENIX, DRAGOON ~85-100 %; LANCER, GAIA_2ND, RAYBIRD 59-77 %); main 32-260 bytes
  17-29 of 30-45; main smallest-first fresh lists 13-31 of 40. ~250-500k reported tokens per list.
- Policy added to the worker prompt: whole-function `asm` only for code C cannot produce (VU0/COP2, ldl/ldr,
  lq/sq, sqrt, sp/fp context restore). Two asm sources for ordinary code (0x00536370, 0x00536A40) were deleted
  before commit.
- Recurring blockers reported by workers: beqz+nop vs beql store placement (X24); FPU operand register swaps
  in `a / (float)b`; parameter-block factory store scheduling (func_00265B20 callers); "non-tail call with a
  plain 0x10 frame" (0x00539ED0, 0x0053C240, 0x002C69A0); functions using `$at` directly (0x0053C100 group,
  likely not MW C); bitset<128> + shared_ptr spawn helpers in BEETLE (0x00984360 group).

## 2026-11-29 — X29: Session 11, assembly fallback at scale (94.32 % -> 97.35 %)
- asm_batch.py on 162 tried-and-failed singles: 154 matched, 8 asmgen mismatches.
- Multi-range rows (264): 17 were tail-call wrappers/thunks whose second Ghidra range is the jump target's code;
  matched in C at the true size (MW does emit `j` tail calls). 6 more rows held 2-3 functions (stub + leaf);
  matched separately (6 extra evidence files outside the inventory). The rest were single functions split by
  Ghidra around jump tables or out-of-line blocks; matched at the full contiguous span.
- Workers (Opus high) on never-tried singles 716-22,348 B: C yield fell with size (<=1500 B: ~40-50 % C).
  Library-style code in 0x0051xxxx-0x0053xxxx (nop-padded branch targets, unfilled delay slots, unrolled
  loops) is not produced by the default flags; most went to asm.
- asmgen fix: the R5900 COP1 sqrt word is now emitted as `sqrt.s` (rabbitizer printed `c1 0x...`).
- Fallback headers were corrected where workers had made no C attempt (54 sources say so).
- commit_inc.sh stages deleted sources (asm replaced by C); one push failed silently, so every commit is now
  checked against `git ls-remote`.

## 2026-12-05 — X30: Session 12, completion (97.35 % -> 100.00 %)
- Result: all 24,611 in-scope functions matched by byte comparison (commit 3fe55d28); 19 extra functions outside
  the inventory also matched (tools/session/extra_functions_s11.txt). 1,957 sources carry the ASM FALLBACK
  header; 278 of those say "no C attempt" (ldl/ldr/MMI code, functions over 1500 B by user policy, and the last
  52 functions by user request).
- Worker lists of 12 functions (<=1500 B, Opus high, up to 4 C attempts) matched about 40 % in C, the rest by asm.
- Boundary finding: 0x000E4BD0 is a 48-byte rotated loop (C, EXACT); row 0x000E4BEC is a fragment, matched as asm
  with raw `.word` branches because asmgen refuses out-of-range branch targets.
- Policy at end of session: at most 3 C attempts per function before asmgen.

## 2026-12-06 — X31: Phase 2, scripted evidence-based naming
- tools/naming/propose.py -> analysis/naming/names.csv (94 rows: 71 STRONG HYPOTHESIS, 23 TENTATIVE, 0 CONFIRMED).
  Evidence: config/symbols.txt, `Func:` prefix strings (SDK convention), `(Func)` suffix strings (CRI convention),
  `Class::Method` strings (TENTATIVE only), `j X; nop` thunks. No SDK signature database. (Correction from X32:
  the first RTTI scan looked for mangled strings and missed MW RTTI; it is present.)
- Conflicts kept TENTATIVE: basic_string (16 copies across main and overlays), LoadObject (2), TtWatchDog (2),
  qualified-name strings (4).
- tools/naming/apply.py applied 5 names (getVarInfo, getInstanceVarInfo, setVar, getVar, sceGsSyncPath); every
  source that references them was recompiled and re-recorded (17 evidence files, all still EXACT/NORMALIZED with
  symbols verified). 52 STRONG HYPOTHESIS names are library functions outside the in-scope inventory (no source):
  they stay in names.csv only. 3 skipped (family templates), 1 collision.

## 2026-12-06 — X32: Phase 3, model-assisted naming (first pass)
- tools/naming/centrality.py ranks main-ELF functions by jal in/out degree (analysis/naming/centrality.tsv).
- 6 Opus workers reviewed 150 functions (top 100 by centrality + 50 with subsystem strings), about 100k tokens each:
  47 STRONG HYPOTHESIS, 59 TENTATIVE, 44 skipped (analysis/naming/model_names.csv, merged into names.csv as S6;
  model rows never override script rows and are never CONFIRMED). names.csv now 200 rows (118 STRONG, 82 TENTATIVE).
- Finding: MW RTTI is present. vtable word 0 -> type_info, type_info word 0 -> class name. tools/naming/rtti.py
  resolves 1,835 of the 3,289 `C_<vtable>` classes used in src/ (analysis/naming/rtti_classes.tsv), e.g.
  0x0084A2C0 CVector, 0x0084A4F0 TMainTask. The scripting VM is Squirrel 2.1.2 with SqPlus ("Squirrel 2.1.2 stable"
  at 0x007AAF40); templates w12_lua_* / w15_lpcd_* call it Lua, which is wrong.
- apply.py applied 13 names (e.g. TObject_Construct, Vec3_Normalize, sq_call, DisplayerListArray_Create), 400+
  evidence files re-recorded, no verification failures. 33 STRONG names are blocked because family templates
  (src/templates, generated src/families) emit address-based names; supporting them needs a name map in
  match_family.py rendering. 3 blocked by identifier collisions (sq_getuserdata, sq_throwerror, CreateFunction).

## 2026-12-06 — X33: Phase 3 maximised — systemic naming
Result: 7,985 of 25,119 matched functions (main + overlays) carry evidence-backed names (coverage.md: plain names
or members of RTTI-named classes), up from 3,963 at the start of this pass; 1,818 + 1,152 classes and 344 CD_/CC_
classes renamed. 24,611/24,611 still matched; every renamed source/family re-recorded (no stale evidence).
- Blocker fixed: match_family.py maps applied function names, RTTI classes and CD_/CC_ classes when rendering;
  tools/naming/famverify.py re-verifies a generated family in place (instance symbols mapped from symbol_addr).
- RTTI: overlay type_info/name read from the overlay image (rtti.py: 3,217 of 3,289 vtables). Rules R1 (unique
  vtable entry), R1b (inherited, RTTI base list), R1c (common ancestor), R2 dtor, R3 ctor; overlays module-scoped
  (rtti_overlays.py / apply_overlays.py, names suffixed with the module).
- Squirrel correction: 104 template/family files renamed (lua -> sq, lpcd -> sqplus); lua_State -> SQVM.
- Template patterns: 4 worker rounds reviewed 336 templates (260 patterns) -> 1,187+ instance names; iterate
  template_names/propose/apply to a fixpoint because new names unlock more patterns.
- Model review rounds n4/n6: 480 functions, about 190 names applied (about 12k tokens per applied name).
- Wrappers (S5b) and this-adjusting thunks (S5) of named functions.
- Pre-existing issue fixed: 39 evidence files had stale source hashes after session-11 header edits; re-recorded.
- Remaining: unnamed functions mostly lack strings, RTTI links and named callees; 767 TENTATIVE rows; 19 overlay
  names revert on verification (left unnamed). Workers reported one doubtful applied-name candidate
  (0x003910F0 sits in a Leave slot; it was never applied).

## 2026-12-06 — X34: Phase 4, targeted asm-to-C conversion (first 400)
- Candidates: 1,634 single-evidence ASM FALLBACK sources outside 0x00510000-0x0053FFFF with no COP2/VU0, ldl/ldr,
  sync/ei, COP0 or MMI instructions; sorted by size, then unfilled delay slots, then non-standard prologue; first 400
  (20-332 bytes) in 16 lists of 25 (/home/claude/vtool/p4/), Opus workers, at most 2 new C attempts each.
- Result: 40 converted (10 %), all EXACT/NORMALIZED with symbols verified, recorded, asm sources deleted;
  ASM FALLBACK sources 1,957 -> 1,917. 24,611/24,611 still matched; no stale evidence.
- Cost: about 3.6M worker tokens, about 90k per conversion. These functions already failed up to 4 C attempts in
  sessions 10-12, so 2 more attempts rarely suffice. Most failures were one fix away: argument load order, s-register
  choice, stack-slot order, beqz+nop vs beql (known compiler block). Workers listed near misses per address.
- New idiom: a gp-relative global loaded before the prologue = `extern "C" const T D_x __attribute__((section(".sdata")));`.

## 2026-12-06 — X35: Phase 3 continued (naming), Phase 4b paused
- Phase 4b (asm-to-C, 25 attempts per function, chunks of 50): chunks 1-4 converted 101 functions (ASM FALLBACK
  1,917 -> 1,816) at about 50k tokens per conversion; chunk 5 was interrupted by the usage limit and then paused on
  user instruction (cursor 250 of 1,917 in /home/claude/vtool/p5/queue.txt). Tools: tools/session/cdiff.py,
  perm.py, order_search.py, csweep.py (other mwcps2 builds remove some "compiler blocks": b198, 3.0b38, b103, b151).
  Drafts of failures are in near_miss/.
- Naming blockers fixed: match_family.py now maps module-scoped overlay names when rendering (overlay names survive
  regeneration); classes.py names overlay copies of RTTI classes (one vtable per module) as <Class>_<MODULE>
  (228 classes).
- Model review with Sonnet (cheaper than Opus): rounds n7 (1,680 functions) and n8 (320, re-ranked by current
  names). Yield per wave of 320 functions (about 0.8-1.0M tokens): 151, 98, 111, 108, 88, then 52 applied names.
  Stopped at that point as low yield; remaining candidates have no strings and at most one named callee.
- Coverage (tools/naming/coverage.py): 8,799 of 25,120 matched functions carry evidence-backed names (was 7,985).

## X36. Naming audit and source file renames (session 13)
- Targeted audit of unapplied proposals (no new model review):
  - 9 GAIA_2ND classes had been reverted together because `t56_func_009897D0.cpp` built class names by token
    pasting (`C_##V`); the macro now takes the full class name. Applied and re-verified.
  - CVector overlay copies (ENM_DAY, ENM_NIGH, MORAY) failed because mangled references `RC10C_<V>` in other
    symbols.txt lines were not rewritten; classes.py now rewrites them. Applied.
  - 7 Squirrel classes (SQVM, SQString, SQRefCounted, SQWeakRef, SQArray, SQClosure, SQFunctionProto) were
    skipped as identifier collisions; no file uses both the existing identifier and `C_<V>`, so they are applied.
  - 5 MW runtime routines named in config/symbols.txt now carry the name in their defining source
    (__destroy_new_array, __destroy_arr, __ptmf_scall, __ptmf_scall4, __ptmf_test). Other files still call them
    by func_<ADDR>; both names map to the same address.
  - 3 main names had been reverted because pointer-to-member tables emit `NAME__<class>F...`. mwmatch now
    verifies that form for tools/naming names, as it already did for `func_<ADDR>__...`. Applied.
  - apply_overlays.py now skips a name proposed for several addresses in one module (116 rows, sub-object
    vtables). 15 overlay names that had been reverted with them are applied.
  - coverage.py counts global operator and C names that contain `__` (6) as named.
  - Result: 8,841 named (+42). Cross-module and family-pattern checks found nothing new. Phase 3 is exhausted.
- tools/naming/rename_files.py renamed 2,120 single-function sources to `<Name>_<ADDR>.<ext>`.
  - Every evidence entry of each renamed file was recompiled and compared: 0 failures.
  - It rewrote 2,129 references (evidence inputs.source, docs, tools, the p5 queue).
  - Families, address-named functions and `__sinit_*` files keep their names.
- Matching: 24,611/24,611 in-scope.

## X37. Phase 4b chunks 6-9 (asm-to-C, session 13)
- Queue /home/claude/vtool/p5 (1,917 ASM FALLBACK sources by size), positions 250-449, 8 workers per chunk of 50,
  up to 25 compile attempts per target.
- Converted per chunk: 32, 20, 36, 36 (124 total); ASM FALLBACK sources 1,816 -> 1,692. Each conversion is
  recorded EXACT/NORMALIZED with symbols verified; the old asm source was removed. Matching stays 24,611/24,611.
- Builds other than b210 were needed for some targets: b198, b145, b119 and 3.0b38, mostly with -O4,p for library
  code at 0x0051xxxx-0x0053xxxx.
- 0x000E2350: the row spans two functions; recorded at its true size 16, with 0x000E2360 (312 B) recorded
  separately and added to tools/session/extra_functions_s11.txt.
- Idioms added to the worker prompt:
  - placement `new (buf) char[N]()` for null-checked zero loops;
  - goto loops to keep loop-invariant setup inside the loop;
  - `#pragma inline_depth(N)` for recursive inlines;
  - MW data-member pointers stored as offset+1;
  - extra float parameters for unexplained `mov.s $f14`.
- Recurring failures (drafts in near_miss/):
  - beqz+nop vs bnel/beql;
  - s-register choice at -O0;
  - float load/store order;
  - sqrt.s and rsqrt scheduling barriers;
  - unreachable filler instructions;
  - DRAGOON 0x00997DD0: NORMALIZED, but the soft-float helper calls (fptodp/dpmul/dptofp) have no verified symbols, so it is not recorded.
- Named converted sources were renamed by rename_files.py after each chunk (16 files).

## X38. Pre-triage and near-miss pass for Phase 4b (before chunk 10)
- `tools/session/triage.py` tags each ASM FALLBACK target from its asm body. Check on the 273 asm sources
  converted to C in the last 40 conversion commits: 272 got no SKIP tag; 1 (0x0034C480, all branches nop-padded)
  would have been skipped, so that pattern is a hint (NOPBR), not a skip. On the 1,917-row queue: 18 SKIP
  (13 sqrt barrier with reloaded constants, 3 no-return fragments, 2 t9-input), 226 already converted.
- FLOAT is on about 60 % of targets and carries little information; LIB, NM and NOPBR are the useful hints.
- Near-miss headers are not consistent: some workers wrote equal/total, some differing/total. The prompt now
  says equal words. `nm2.py` reads the header as equal/total; 14 drafts qualify at <=4 differing.
- Chunk 5 (queue 200-249): all 50 still asm (handoff said 41); queued in retry.txt.
- Untested: 15-compile cap instead of 25. Measure on chunk 10 against chunks 6-9 (124/200 converted).
