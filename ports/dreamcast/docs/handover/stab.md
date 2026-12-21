# Stability workstream handover (ws-stab, 2026-12-20 night)

## Done and merged into tex-b57 (see docs/COMPATIBILITY.md rows)
- 08a9305c mwabi vtable words under multiple inheritance (DR FAULT func_000D3110).
- fae782d5 boost::any holder clone = void-defined, returns v0 (FAULT func_000FBE70+0x2a, tea 1; tutorial + stage 0x0C).
- 257d847e / b3d24e1b void-return audit, force_bin +203 (tools/audit/void_ret.py, re-run on each link).
- 134033b4 DECOMP_FLAGS -fno-lifetime-dse -fno-delete-null-pointer-checks (DR FAULT func_000D57A0+0x18, tea 0x14);
  main added -fwrapv -fno-aggressive-loop-optimizations (7641bc2f).
- ebcb9073 (merged as tex-b57 3fdd75fd; integration build b201p = tex-b57 2fe01abb, int-b196 Deck tree): GCC-vs-MW semantics class
  (COMPATIBILITY row "MW semantics GCC treats as undefined, beyond the flags"):
  - gamelink dsym_abs (extern D_ data symbols -> absolute-address accesses; overlapping carved objects), -fwrapv-pointer,
    -fno-store-merging.
  - mwret plugin: variable shift counts & 31 / & 63; bool reads from memory, bool-declared call results and unwritten
    bool parameters tested on the whole value (MW sltu/beqz), raw byte in integer uses; `mwret-uninit:` report
    (<obj>.uninit).
  - mips2c poll_loads (volatile polling reads; 10 linked SDK functions, 0 decomp). tools/audit/mwsem.py poll|uninit.
  - test_rules sections 23-24: 0 failures.

## Confirmations
- 0x3A->0x46 chain (sweep audit M2, ~CEventCollision delete -> free_block): the sweep agent confirmed it clean on
  b199p (lifetime-DSE fix, Havok memSizeAndFlags). Re-run only if a b201p+ sweep regresses (pad: scratch s3a/3a46.pad
  = `tests/stage/sweep_pad.py 0x3A,0x46 --play-fields 3600` in ws-sweep).
- b201p DR (dr_xl) + stages are run by the measurement agent; read its serials for `^FAULT` (symbolize with that
  build's unleashed.elf, `tests/stage/sweep_check.py RUN --elf`).

- Night-stage DR FAULT pc 4006ffdc (b195p/b196p ~u560) = func_000D3110+4: the mwabi MI vtable bug, fixed by
  08a9305c (gone on b197p). b197p's func_000D57A0+0x18 FAULT = lifetime-DSE class, fixed by 134033b4 (b199p+).
  Run confirmation on b201p: b201dr (int-b196 Deck tree, build-deck-run/b201dr/serial.txt), pending the Deck freeze.

## Uninitialised-read class: audited, empty (2026-12-21)
- b201p report.txt = b199p (objects 24563, compile_fail 155, missing 47): dsym_abs costs no compile.
- All 12,894 decomp units (ws-cut build sources, ws-stab plugin + GCC late warnings, MAINSTORAGE/dcport/tmp/stab_un):
  0 definite reads; maybe reads in 19 functions (switch/if without the default path, undefined on MW too); no force_bin.
- c657aae4: the object store keeps <obj>.uninit/.layout (a store hit used to drop them: b201p had 18 of ~12,700).
  The next builds' `mwsem.py uninit` is complete; entries stored before c657aae4 show as `.noside` (not covered).

## Next steps
1. When the Deck is open: b201dr serial `^FAULT` (symbolize with int-b196 build/unleashed.elf); `mwsem.py poll` and
   `tools/audit/void_ret.py build/unleashed.elf build/game/objs.list` on b201p (no MISSING).
2. bool parameters: 79 decomp parameters rewritten to whole-register tests, 0 written or address-taken (counted with a
   reporting build of the plugin over all decomp units), so the class has no gap. void_ret.py does not cover
   src/overlays (translated anyway).
