# Compiler forensics

Target: `SLUS_218.46` (sha256 `7caf9b16…bf3d`), plus 11 `MWo3` overlays. Confidence labels: CONFIRMED,
STRONG HYPOTHESIS, TENTATIVE, UNKNOWN.

## Current conclusion (end of session 2)

| Population | Evidence | Candidate | Confidence |
|---|---|---|---|
| Linker / final image | `.comment` = `MW MIPS C Compiler (2.4.1.01)`; 11 MWo3 overlays matching the empty ELF segments | Metrowerks CodeWarrior for PS2 toolchain | **CONFIRMED** (Metrowerks); linker build UNKNOWN |
| Game code (C++) | prologue/move census (X1); 3,360 verified matches; destructor family and `func_002C3EF0` reproduce **only** with 3.0.1 b198/b205/b210 (X7, X9) | `mwccps2` **3.0.1 b198 / b205 / b210**, C++ front end | **STRONG HYPOTHESIS** (the three builds are indistinguishable so far, X8) |
| Game optimisation | speed `,p` fails on 3 units; `-O3` fails on 2 units; all 31 hand matches hold at `-O4,s` | `-O4,s` (≡ `-O4`) | STRONG HYPOTHESIS (multiple independent units) |
| Havok | MW prologue shape in `0x0053CEA0–0x00658827` | Metrowerks (build/flags UNKNOWN) | TENTATIVE |
| Sony SDK | ee-gcc prologues; `Append: GCC2096 SCE3100` ×10; SDK strings | SCE ee-gcc 2.96, SDK 3.1.0 | STRONG HYPOTHESIS |
| CRI middleware | ee-gcc prologues; banners built Nov 14 2007 | ee-gcc (version UNKNOWN) | STRONG HYPOTHESIS |
| Other ee-gcc code | `0x0069AB58` divides with a `break 7` zero check (gcc idiom) | ee-gcc | TENTATIVE |

**Excluded (CONFIRMED by experiment):** 2.3.3 and 2.4 (`sq $ra` + `paddub`, X1); every 3.0 / 3.0.1 build up to
b151 and 3.0.3 for the destructor family (X7) — 3.0.3 and some 3.0b builds still match `func_00206EC0`, which is
not a discriminator. Speed mode `,p` for `func_002C3EF0` (negative test in `tests/`).

Session 3 additions:
- **Inlining**: the boost::function family (X14) needs `-inline level>=5` or `-inline bottomup`; MW's default
  (`-inline on`, smart) leaves the boost chain out of line. Both options keep every earlier hand match. STRONG
  HYPOTHESIS that game TUs were built with deeper-than-default inlining; level vs bottomup not yet separated.
- **Build**: `func_000F7580` is a third independent code shape that only b198/b205/b210 reproduce.
- **Small data**: `-sdatathreshold` ≥ 8 is CONFIRMED for the `0x000F7580` unit (thresholds 0 and 4 move its
  8-byte static out of `$gp` range and fail; 8/16/32 match). Upper bound UNKNOWN (no >8-byte `$gp` object
  identified yet). MW local statics: guard byte `@GUARD@<fn>@<var>` placed 4 bytes before `@LOCAL@<fn>@<var>`,
  matching the original layout.

- **Optimisation level**: `-O4` CONFIRMED over `-O3` by two units (0x0027F610, 0x0027F690 fail at every `-O3`
  variant). Speed mode `,p` ruled out by three units (0x002C3EF0, 0x00105F70, 0x0014B080). Working setting:
  **`-O4,s`** (≡ `-O4`), supported by every one of the 31 hand matches.
- **Small data**: `-sdatathreshold` in **[8, 19]**: ≥ 8 from 0x000F7580 (8-byte static via $gp); < 20 from
  ENM_NIGH 0x008D48D0 (20-byte array via lui/addiu). MW default 8 fits; no $gp object > 8 bytes seen.
  0x00274C50 reaches two words at 0x0087F7B0/4 with HI/LO although inside $gp range (TENTATIVE: one >8-byte object).
- **Build**: across 31 hand matches and 3 template families, b198 / b205 / b210 always behave identically;
  no discriminating input found. Recorded as an unresolved but practically irrelevant uncertainty.
- **Tail calls**: MW never emitted a tail call in tests; game-range code ending in `j <function>` (e.g.
  0x002C5520 → CRI 0x006998B8) is probably not MW-compiled.

Open: exact `-sdatathreshold` within 8–19; inline level vs bottomup; whether all TUs share the same flags;
Havok's compiler; b198/b205/b210.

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
