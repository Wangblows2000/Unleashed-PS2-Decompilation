# Executable and overlay layout — SLUS_218.46 (USA)

Confidence labels per row. Sources: `config/executables.json`, `analysis/reports/fingerprints.tsv`,
`analysis/exports/string_refs.tsv`, `analysis/reports/classification.md`.

## Program headers (CONFIRMED)
| Segment | VAddr | FileSz | MemSz | Backing |
|---|---|---|---|---|
| 0 | `0x000D0000` | `0x7A2C00` | `0x7FEA00` | main ELF (code, rodata, data; bss to `0x008CEA00`) |
| 1–2 | `0x008CEA00` | 0 | `0x7A300` / `0xB5100` | `ENM_DAY.BIN` (id 1), `ENM_NIGH.BIN` (id 2) |
| 3–11 | `0x00983B00` | 0 | `0x1C700` … `0x1BD80` | boss overlays ids 3–11 (PHOENIX, BEETLE, MORAY, RAYBIRD, LANCER, DRAGOON, GAIA_2ND, GAIA_1ST, KEEPER) |
| 12 | `0x009A6980` | 0 | 0 | end marker |
Section headers carry no names (stripped by the MW linker); only `.comment` and `.reginfo` are named.

## Inside segment 0 (main ELF)
| Range | Contents | Evidence | Confidence |
|---|---|---|---|
| `0x000D0000–0x000D0007` | 8 zero bytes | — | CONFIRMED |
| `0x000D0008` | entry: SDK 3.x crt0 register clear | `padduw` ×29 | CONFIRMED |
| `0x000D0008–~0x004F7000` | game / engine code, Metrowerks C++ | `gm_*.cpp`, `csd*.cpp` asserts; MW prologues; matched game-class destructors | STRONG HYPOTHESIS (range edges TENTATIVE) |
| `0x0053CEA0–0x00658827` | Havok (hkBase, hkp physics, hka animation, serialization), Metrowerks-compiled | `hk*` strings, Havok `.cpp/.cxx/.inl` asserts, MW prologues | STRONG HYPOTHESIS; lower edge between `0x004F68D0` and `0x0053CEA0` UNKNOWN |
| `0x00658828–0x0068E217` | Sony SDK libraries, ee-gcc | libc `vfprintf`, libkernel, libcdvd, libdma, libmc, libmpeg strings; `sd $s*…sd $ra` prologues; `GCC2096 SCE3100` | STRONG HYPOTHESIS |
| `0x0068E218–0x006969BF` | game code, MW (placed after the SDK by the linker) | `gm_GimSonicCollision2.cpp`, `gm_CPlayerSpeedState…`, UI strings | TENTATIVE |
| `0x006969C0–0x006FD7E7` | CRI middleware (ADX, Sofdec, PS2RNA, PL2ENC, ADXT, CRW), ee-gcc, builds dated Nov 14 2007 | version banners, `(c)CRI` | STRONG HYPOTHESIS |
| `0x006FD7E8–0x006FF1E3` | small MW code block (owner unknown; includes `func_006FF170`) | MW shape | UNKNOWN |
| `0x006FF1E4–~0x0077C1DF` | read-only data (strings, tables) | no functions | TENTATIVE |
| `0x0077C1E0–0x0077D2F7+` | small ee-gcc code area | gcc prologues | TENTATIVE (SDK) |
| `…–0x0083A0DF` | data incl. vtables (`0x0084xxxx`–`0x0086xxxx` seen) | vtable slot checks | STRONG HYPOTHESIS |
| `0x0083A0E0–…` | ~323 static-initialiser functions (call registration routines with `lui/addiu` pairs; one per TU with static constructors) | shape; position after data | STRONG HYPOTHESIS |
| gp | `0x00877F70` | `.reginfo` | CONFIRMED |

Function alignment: functions start on 16-byte boundaries with `nop` padding (e.g. `0x000D971C`). TENTATIVE
(observed, not yet counted).

## Overlays (MWo3)
Header (0x40 bytes, loaded at the load address): magic `MWo3`, overlay id, load address, text size, data size,
bss size, word6, word7, name[32]. File = header + text + data; memory = file + bss. Text starts at
`load + 0x40` (leading zero padding observed). CONFIRMED for all 11.

- Overlay code is Metrowerks-shaped (C++), e.g. 394 of the 864+731+457 matched destructors live in overlays.
- **Vtables of overlay classes are in the main ELF's data** (e.g. `0x0086C1C0` slot 2 → `0x00990480` in BEETLE).
  CONFIRMED for the matched destructors. Consequence: main-ELF data references addresses that are only valid
  while a specific overlay is resident; an identical-rebuild linker setup must reproduce this.
- word6/word7: an address range inside the overlay's data (RAYBIRD: one entry `0x0098D980`). Meaning UNKNOWN
  (the R5 manual calls word 5/6 static-init/bss; for MWo3 bss is word 5).
- Duplicate code across overlays/main: `analysis/reports/duplicates.tsv` (58 exact and 222 masked groups span
  more than one module).

## Ghidra mapping
Main ELF: default RAM space, addresses as above. Overlays: overlay blocks `ovlNN_<NAME>` (ovl01_ENM_DAY …
ovl11_KEEPER) with the same runtime addresses inside their own overlay space. Inventory key = (module, address).
