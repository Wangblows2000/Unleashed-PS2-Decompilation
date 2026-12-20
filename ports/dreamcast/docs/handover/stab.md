# Stability workstream handover (ws-stab, 2026-12-20 evening)

## Done and merged into tex-b57 (see docs/COMPATIBILITY.md rows)
- 08a9305c mwabi vtable words under multiple inheritance (DR FAULT func_000D3110).
- fae782d5 boost::any holder clone = void-defined, returns v0 (FAULT func_000FBE70+0x2a, tea 1; tutorial + stage 0x0C).
- 257d847e / b3d24e1b void-return audit, force_bin +203 (tools/audit/void_ret.py, re-run on each link).
- 134033b4 DECOMP_FLAGS -fno-lifetime-dse -fno-delete-null-pointer-checks (DR FAULT func_000D57A0+0x18, tea 0x14);
  main added -fwrapv -fno-aggressive-loop-optimizations (7641bc2f).

## Confirmation runs in flight / to do
- b197p (int-b196 Deck tree, = 6ab53307): stab3C PASS; stabDR FAULT (the lifetime-DSE one, fixed in 134033b4);
  stab0C was still QUEUED (int-b196 .deck-jobs/stab0C.*, out build-deck-run/stab0C). b196s0C fault = any-clone bug.
- b199p (int-b198 Deck tree, = 7641bc2f, all four flags + void-ret forces): when `deck.sh status` shows `b199p: rc 0`:
  `DECK_TREE=.../worktrees/int-b198 DECK_NOSYNC=1 tools/deck/deck.sh run stabDR2 -- python3 tools/input/run_script.py
  /home/wobbles/Desktop/unleashedps2/repo/.claude/worktrees/agent-a8f8dd9b71f4b41c3/ports/dreamcast/build-deck-run/dr_xl.pad
  build/gdi/disc.gdi --out build-deck-run/stabDR2 --wall 3600`; same with st0C.pad -> stab0C2. Pass = DR past BENCH u 5100, no FAULT.
  Then fetch its ELF + build/game/objs.list and run `tools/audit/void_ret.py ELF objs.list` (must print no MISSING).
- No waiter loops of mine are running (all stopped).

## This commit (NOT merged, NOT linked, NOT run): GCC-vs-MW semantics class
- tools/gamelink.py dsym_abs(): every `extern` D_ data symbol (address in [TEXT_END, 0x02000000)) becomes
  `(*(__typeof__(D_X) *)0xXu)` after its declaration. Reason: GCC assumes distinct declarations never overlap (no flag
  turns it off; probe: `D_B[0]=1; D_A[1]=2; return D_B[0]` folds to 1) and caches `const`-declared symbols across calls;
  D_ symbols are carved from larger original objects (static audit tools/audit/dsym_overlap.py: 16 units with a constant
  index landing exactly on another declared symbol, e.g. HeapStack_Push / Heap_Alloc D_00872C90[8] = D_00872C98; 62
  more with a variable index next to another symbol). 6,015 decomp files / 23,698 symbol rewrites; every decomp unit re-keys.
- DECOMP_FLAGS += -fwrapv-pointer (`p + n < p` was folded to `n < 0`).
- Tests: test_rules.py section 23 (dsym_abs) + section 3 pointer-wrap row: 0 failures.
- Validation: tools/audit/dsym_validate.py all (syntax-only, before vs after): the PREVIOUS revision of dsym_abs gave
  7,963 ok / 21 pre-fail / 0 regressions; the final revision (local-static rule needs `static`, +452 rewrites) passed a
  600-unit sample before that tweak only: re-run `python3 tools/audit/dsym_validate.py all` (30 min, 3 threads) first.
- Not checked: effect on gamelink bookkeeping that reads undefined `_D_` symbols (syms.ld `data` list only; closure does
  not follow D_ refs: gamelink.py `if not u.startswith('D_')`), code size, a real link. Build it alone before batching.

## Open in the class (nothing done yet)
- Uninitialised locals / missing returns (MW register leftovers): run `python3 tools/audit/decomp_warn.py` from
  ports/dreamcast (writes scratch warn.json; edit path S): -Wuninitialized = definite -> force_bin candidates.
- bool loaded from a byte that is not 0/1: GCC `!b` = xor 1, `(int)b` raw; no GCC flag; needs a runtime detector or
  a typed rewrite. tools/audit/ub_probe.cpp holds all probes (compile with FLAGS + DECOMP_FLAGS, read -fdump-tree-optimized).
- void_ret.py does not cover src/overlays. Header-declared D_ symbols (none found in include/) are not rewritten.
- ws-cut reported black Chip scene / pink stage with its stale Dec 14 assets: rendering owner.
