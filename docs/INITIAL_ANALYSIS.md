# Initial analysis — first Ghidra decompilation (session 1, 2026-11-25)

**Acceptance test: PASSED.** A genuine Sonic Unleashed PS2 function was loaded, analysed and decompiled in
Ghidra with the Emotion Engine processor module. Separately, the same function was then **matched** by
recompiling C with a Metrowerks compiler (see §4). These are two different results: a Ghidra decompilation is
not a matching decompilation.

## 1. Input
| Field | Value |
|---|---|
| File | `SLUS_218.46` (from `Sonic Unleashed (USA) (En,Ja,Fr,De,Es,It).iso`, extracted with 7-Zip) |
| Size / SHA-256 | 8,008,040 bytes / `7caf9b160e18e0f0b838f4a54ec82764239ea1e709f5a01d93a194c2dcc4bf3d` |
| Format | ELF32 LE, MIPS, e_flags `0x20924000` (MIPS III, R5900, EABI64), stripped |
| Entry | `0x000D0008` |
| Code/data | one PT_LOAD at `0x000D0000`, filesz `0x7A2C00`, memsz `0x7FEA00` |
| Overlays | 11 empty PT_LOADs (2 at `0x008CEA00`, 9 at `0x00983B00`) backed by `PS2ROOT/BIN/*.BIN` (MWo3) |

## 2. Ghidra configuration (verified)
Ghidra 12.2 + EER, language `r5900:LE:32:default`, compiler spec `default`, gp `0x877F70`. Full auto-analysis
took 369 s on 2 cores and found **24,957 functions** (159 thunks, 1,541 with non-contiguous bodies; median
size 112 bytes; largest 22,348 bytes). All in block `SECTION4` (the main PT_LOAD). Details: `GHIDRA_SETUP.md`.

## 3. Decompiled functions
Outputs (decompiler C + byte listing) are in `analysis/functions/func_<ADDR>.{c,s}`.

### 3.1 `func_006FF170` — primary acceptance function
- Address `0x006FF170`, size 32 bytes (8 instructions), body `0x006FF170–0x006FF18F`, single range.
- Boundaries verified: preceding function ends `jr $ra` / delay slot at `0x006FF168/0x006FF16C`; this one ends
  `jr $ra` at `0x006FF188` with delay slot `sltu` at `0x006FF18C`; Ghidra's next function starts at `0x006FF190`.
- 10 callers, 0 callees (leaf).
- Ghidra output:
  ```c
  bool FUN_006ff170(int param_1,int param_2)
  {
    return (*(uint *)(param_2 * 0x28 + param_1 + 0x24) & 4) != 0;
  }
  ```
- Meaning: index an array of 0x28-byte records, test bit 2 of the 32-bit field at +0x24. Names unknown.

### 3.2 `func_002392E0` (24 bytes, 5 callers)
Stores constant `0x00850DA8` at `*this`, the second argument at `this+4`, returns `this` — the shape of a C++
constructor installing a vtable pointer (TENTATIVE: vtable status of `0x850DA8` not yet checked).

### 3.3 `func_00206EC0` (124 bytes, 3 callers, 1 callee)
A framed function: `sd $ra` + `sq $s0–$s2` + `swc1 $f20/$f21` prologue. Ghidra's output shows two known
problems: (1) parameter order is wrong because EABI assigns float args (`$f12`, `$f13`) independently of
integer args; Ghidra numbers them first; (2) a stack store of `0x0084A2C0` to `sp+0x5C` after the call (likely
a temporary object's vtable reset) is dropped as a dead store. Fixing signatures by hand resolves (1).

## 4. Initial compile-and-compare (bonus)
`src/unsorted/func_006FF170.c`:
```c
typedef struct Unk28 { char pad[0x24]; unsigned int unk24; } Unk28;
int func_006FF170(Unk28* arr, int idx) { return (arr[idx].unk24 & 4) != 0; }
```
Command: `python3 tools/scripts/match_function.py src/unsorted/func_006FF170.c 0x006FF170 32 --compiler mwcps2-3.0.3-020716 --flags=-O4,p`
→ `MATCH words 8/8`. Negative control `--flags=-O2,p` → `DIFF words 6/8 (size 36 vs 32)` (unfilled delay slot).
Every MW build tested (2.3.3, 2.4, all 3.0.x) matches at `-O3,p`, `-O4,p`, `-O4,s`, so this leaf does not
identify the compiler build. It does establish optimisation level ≥ 3 (instruction scheduling on).

## 5. Reproduce
```sh
python3 tools/scripts/inspect_exe.py                     # manifest + hashes
tools/scripts/setup_ghidra.sh                            # Ghidra 12.2 + EER (or official releases)
# import/analyse/export, then decompile: see GHIDRA_SETUP.md "Headless commands"
tools/scripts/fetch_mw_compilers.sh                      # wibo + mwcps2 builds
python3 tools/scripts/match_function.py src/unsorted/func_006FF170.c 0x006FF170 32 --flags=-O4,p
```

## 6. Later notes (session 2)
- `0x006FF170` lies in the small Metrowerks block `0x006FD7E8–0x006FF1E3` after the CRI libraries, whose owner
  is UNKNOWN (`docs/EXECUTABLE_LAYOUT.md`). It is still a verified match (EXACT, re-recorded with
  `mwcps2-3.0.1b210-060308 -O4,s`), and it remains a regression test.
- `0x002392E0` and `0x00206EC0` were matched in session 2; `0x00206EC0` needed the EABI register analysis
  (Ghidra's parameter order and its dropped temporary-destructor store were both wrong).
