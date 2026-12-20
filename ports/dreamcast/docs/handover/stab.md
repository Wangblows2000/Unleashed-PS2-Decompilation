# Stability workstream handover (ws-stab, 2026-12-20 late)

## Done and merged into tex-b57 (see docs/COMPATIBILITY.md rows)
- 08a9305c mwabi vtable words under multiple inheritance (DR FAULT func_000D3110).
- fae782d5 boost::any holder clone = void-defined, returns v0 (FAULT func_000FBE70+0x2a, tea 1; tutorial + stage 0x0C).
- 257d847e / b3d24e1b void-return audit, force_bin +203 (tools/audit/void_ret.py, re-run on each link).
- 134033b4 DECOMP_FLAGS -fno-lifetime-dse -fno-delete-null-pointer-checks (DR FAULT func_000D57A0+0x18, tea 0x14);
  main added -fwrapv -fno-aggressive-loop-optimizations (7641bc2f).

## On ws-stab, NOT merged (built on the Deck as stab2 = f270185d; bed5c84b = + merge of tex-b57 20a03e90)
GCC-vs-MW semantics class (COMPATIBILITY row "MW semantics GCC treats as undefined, beyond the flags"):
- 6ddf55d2 gamelink dsym_abs (extern D_ data symbols -> absolute-address accesses; overlapping carved objects),
  -fwrapv-pointer.
- e81a2868 mwret plugin: variable shift counts & 31 / & 63; bool reads from memory normalised in truth uses, raw
  otherwise; `mwret-uninit:` report (<obj>.uninit). DECOMP_FLAGS -fno-store-merging. mips2c poll_loads (volatile
  polling reads; 10 linked SDK functions). tools/audit/mwsem.py poll|uninit.
- f270185d plugin: bool-declared calls used as truth values test the whole r0.
- test_rules sections 23-24: 0 failures (bed5c84b too).
- Every decomp unit re-keys; ~10 translated units and every overlay function re-translate (mips2c changed).

## Next steps
1. stab2 (ws-stab Deck tree): when rc 0 compare build/game/report.txt with b199p's (objects 24563, compile_fail 155,
   missing 47: a dsym_abs compile regression shows up as more compile_fail -> bin2asm fallback), then on the Deck:
   `python3 tools/audit/mwsem.py uninit build/game` (definite reads -> src/game/force_bin.txt rows `ADDR uninit: ...`),
   `python3 tools/audit/mwsem.py poll build/game` (0 not covered), `python3 tools/audit/void_ret.py build/unleashed.elf
   build/game/objs.list` (no MISSING). Then DR (dr_xl.pad, past BENCH u 5100) + st0C + the 0x3A->0x46 chain on stab2.
2. b199p confirmations (int-b198 Deck tree): b199dr (dr_xl.pad) and b199s0C were queued by main; 0x3A->0x46 chain
   (sweep audit M2, CEventCollision delete -> free_block) run on the laptop: scratch s3a/3a46.pad
   (`tests/stage/sweep_pad.py 0x3A,0x46 --play-fields 3600` in ws-sweep) on ws-sweep build-sweep/b199p/gdi.
   M2 is very likely the lifetime-DSE class (Havok pool block, 0x20 mod 0x40 in TEMP, freed to the game heap).
3. Not covered: bool PARAMETERS (MW tests the whole argument register, GCC `tst #255`); void_ret.py does not cover
   src/overlays (translated anyway).
