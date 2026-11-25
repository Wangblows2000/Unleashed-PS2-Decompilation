# Compiler forensics

Target: `SLUS_218.46` (sha256 `7caf9b16…bf3d`), plus 11 `MWo3` overlays. Confidence labels: CONFIRMED,
STRONG HYPOTHESIS, TENTATIVE, UNKNOWN.

## Current conclusion

| Population | Evidence | Candidate | Confidence |
|---|---|---|---|
| Linker / final image | `.comment` = `MW MIPS C Compiler (2.4.1.01)` + `PlayStation2`; 11 overlays in Metrowerks `MWo3` format matching the ELF's empty overlay segments | Metrowerks CodeWarrior for PS2 toolchain | **CONFIRMED** (Metrowerks); build UNKNOWN |
| Game code (~14k prologues) | `sd $ra` then `sq $s*` saves at 16-byte slots; register moves via `daddu rd,rs,$zero` (157,141×) | Metrowerks `mwccps2` **3.0.x family** (3.0b22 … 3.0.1b210) | **STRONG HYPOTHESIS** (shape identical to every 3.0.x build tested; no function matched yet) |
| Sony SDK libs (~2k prologues) | `sd $s*` … `sd $ra` (ee-gcc order/stride); `Append: GCC2096 SCE3100` ×10 | SCE ee-gcc 2.96, SDK 3.1.0 | STRONG HYPOTHESIS |
| Middleware | `(c)CRI` (ADX/Sofdec), Havok (`hkVersionRegistry`), Squirrel VM (`SqCtor`, `__SqTypes`) | unknown | UNKNOWN |

**Excluded (CONFIRMED by experiment X1):** `mwcps2-2.3.3-000906` and `mwcps2-2.4-001213` — they save `$ra` with
`sq` and move registers with `paddub`; the game does neither (`paddub rd,rs,$zero` occurs 5× vs 157,141 `daddu`).
`mwcps2-2.3-991202` would not run under wibo 1.0.1 (not evaluated).

The `2.4.1.01` label is a constant string across CodeWarrior PS2 builds (decomp-compat-kit notes, TENTATIVE;
consistent with our finding that a 3.0.x compiler produced the code while the label says 2.4.1.01).

## Evidence log

### E1 — `.comment` (CONFIRMED)
Section 17 `.comment`: `MW MIPS C Compiler (2.4.1.01)\0PlayStation2\0`. ELF flags `0x20924000`
(MIPS III, MACH 5900, EABI64). `.reginfo` gp = `0x877f70`. Source: `config/executables.json`.

### E2 — MWo3 overlays (CONFIRMED)
All 11 `PS2ROOT/BIN/*.BIN` start with `MWo3`; header id 1..11 equals the order of the 11 zero-filesz PT_LOAD
segments; `0x40 + text + data == file size` and `file size + bss == segment memsz` for all 11.
Command: `python3 tools/scripts/inspect_exe.py`.

### E3 — Prologue census (measured 2026-11-25)
For each `addiu $sp,$sp,-N` in segment 0, the next 11 words were scanned for `$sp`-based stores.
Per-store counts: `sq $s*` 34,007; `sd $ra` 21,174; `sd $s*` 6,350.
Top shapes: `sd_ra sq_s` 5,491; `sd_ra sq_s×3` 4,503; `sd_ra sq_s×2` 3,915; `sd_ra` 3,185;
`sd_s sd_ra` 626; `sd_s×4` 541; `sd_s×2 sd_ra` 457.
(An earlier quick census grouped by the first store only and wrongly reported `sd`/16 as dominant; superseded.)

### E4 — Entry point (CONFIRMED shape; SDK tell, not compiler)
`0xD0008`: 29× `padduw rd,$zero,$zero`, `mthi/mthi1/mtlo/mtlo1/mtsah`, `mtc1 $zero,$fN` — SDK crt0 register clear.

### E5 — Hardware divide
`div/divu` 2,109; `div.s` 1,257. Not yet compared.

## Experiments

### X1 — Prologue probe across every MW PS2 build (2026-11-25)
- Objective: which MW builds produce the game's prologue/move shape.
- Input: `/tmp/probe/probe.c` (also as `.cpp`):
  ```c
  extern int g(int);
  int probe(int a, int b, int c, int d) {
      int x = g(a); int y = g(b + x); int z = g(c + y);
      return g(d + z) + x + y + z;
  }
  ```
- Tools: wibo 1.0.1 (decompals), 22 `mwcps2-*` archives from decompme/compilers (`values.yaml` list).
- Command per build: `MWCIncludes=. wibo mwccps2.exe -O2,p|-O4,p -c probe.c -o o.o`; disassembled with rabbitizer.
- Results (first six instructions after `addiu`):
  - 2.3.3, 2.4: `sq ra, sq s3..s0, paddub` (both opt levels)
  - every 3.0b22/3.0/3.0.1/3.0.3 build: `-O2,p` → `sd ra, sq s3..s0, daddu`;
    `-O4,p` → `sd ra, sq, sq, daddu, sq, …` (3.0.1b74+ schedule the 4th save before a move differently)
  - C++ mode and `-O0` do not change the save opcodes.
- Conclusion: game code is 3.0.x-family output. Confidence: STRONG HYPOTHESIS.
- Next: match real game functions to pick the build and flags.

### X2 — First real-function match, `func_006FF170` (2026-11-25)
Relocation-free 32-byte leaf. Byte-identical under every MW build (2.3.3, 2.4, all 3.0.x) at `-O3,p`,
`-O4,p`, `-O4,s`; `-O2`/`-O2,p` leave the branch delay slot unfilled (9 words). Establishes optimisation
level ≥ 3 for at least this translation unit; does not discriminate builds. See `INITIAL_ANALYSIS.md` §4.

## Candidates

| Candidate | For | Against | Status |
|---|---|---|---|
| `mwccps2` 3.0.x (3.0b22-011126 … 3.0.1b210-060308) | prologue + `daddu` shape match | none yet | test on real functions |
| `mwccps2` 2.3.3 / 2.4 | `.comment` label | `sq $ra` + `paddub` | **excluded** |
| SN ProDG | common in 2008 | no SN strings; MW `.comment`/MWo3 | unlikely for game code |
| SCE ee-gcc 2.96 | SDK tags | — | SDK libs only |

## Next investigations
1. Pick ~5 small leaf game functions (Ghidra inventory) and compile candidate C with 3.0.x builds at
   `-O2,p`/`-O3,p`/`-O4,p`, `-sdatathreshold 0|8`; compare bytes.
2. Use the `-O4,p` scheduling split (3.0.1b74+ vs earlier) as a cheap discriminator once a function with ≥4 saves
   is understood.
3. Identify middleware boundaries (CRI, Havok, Squirrel) — they may be prebuilt with other compilers.
