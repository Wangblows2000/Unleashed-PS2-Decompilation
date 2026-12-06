# Handoff (2026-12-06, session 3)

Repo: `/home/wobbles/Desktop/unleashedps2/repo`, branch `dreamcast-port` (pushed). Game data: `~/Desktop/game` (complete, read-only).
Tools: KOS `/opt/toolchains` (`. env.sh`), flycast-headless `~/Downloads/saturncast-linux-x64/flycast/` (`tools/run_flycast.sh <gdi|elf> [fields]`),
vgmstream-cli `~/src/vgmstream/build/cli/`, pvrtex `~/src/pvrtex/pvrtex`, minimal ffmpeg `~/src/ffmpeg/inst/bin/ffmpeg` (no x86asm, swscale broken -> `assets/tools/yuv_scale.py`).

## State
- Full asset pipeline done (git-ignored output in `assets/converted/`): textures -> pvrtex VQ `.DT`, AFS rebuilt English-only + DCZ1 deflate (247 MB), ADX 48k->32k (395 MB), movies 320x176 MPEG-1 + 22 kHz ADX (224 MB). Disc tree `assets/converted/disc` = 827 MiB (limit 1 GB GDI).
- GDI: `python3 tools/make_gdi.py build/unleashed.elf assets/converted/disc build/gdi` boots in flycast. Showcase (`src/showcase.c`, test code only): reads AFS 3479 via ADXF+inflate, uploads 39 VQ textures, renders them, streams `ADX\SYS\MENU.ADX` (audio.wav confirms real output).
- Original game code: first function linked and verified on device (GetFileIdByPath via MMU data window: adventure 1842, test_tes_npc 2862, bogus -1). Architecture in CLAUDE.md "Retained-code architecture".
- Game main `func_004FF610` is an asm fallback; static closure from main: 95 C, 20 asm, 89 not in src (most dispatch goes through vtables in data, so the real closure is much larger).

## Rebuild data (from `assets/`)
```
python3 -I tools/afs_extract.py ~/Desktop/game/PS2ROOT/ONEPS2.AFS extracted/oneps2
python3 -I tools/build_manifest.py ~/Desktop/game .
python3 -I tools/convert_textures.py . --jobs 2
python3 -I tools/build_dc_afs.py . converted/disc/ONEPS2.AFS
python3 -I tools/convert_audio.py ~/Desktop/game .
python3 -I tools/convert_movies.py ~/Desktop/game .
```

## Boot status (original code on device)
`make -j6 gdi` links GAME_ROOTS (original main 0x004FF610, sinit table 0x849AF0-0x84A0F0) via tools/gamelink.py: ~8,100 units (decomp C++ via mwabi, asm fallbacks via mips2c, sourceless via bin2asm), 6 parallel workers, GDI validated by tools/validate_gdi.py.
On device: sinit completes, IOP boot replaced (dc_ps2iop.c), malloc heap (4 MiB arena above the window), SEGA NN library banner, engine init.
PS2 hardware: mips2c tracks constant hardware addresses -> dc_hw_r*/w* (src/platform/dc_ps2hw.c: DMA source chains, VIF1 MPG/DIRECT/UNPACK, GIF PACKED/REGLIST/IMAGE, timers, GS CSR, D_STAT). `HW:` serial lines report kicks.
Last fixed stop (2026-12-06): vcall in func_000D0230 on object 0x873A04 jumped to raw MIPS 0x4FA6E0: vtable 0x85D5C0 (stored by sourceless sinit 0x83E0E0) was not in mw_vtables.csv. gamelink now scans every linked function's ORIGINAL MIPS constants (lui/addiu, gp-rel) for vtable-shaped data and links the slots (mips_vtables()).
Debug: `tools/run_flycast.sh build/gdi/disc.gdi 600; grep -E "FAULT|STACK|MISSING|HW:" build/run/serial.txt`; symbolise STACK words with `sh-elf-nm -n build/unleashed.elf`.

## Next actions
0. Read `build/mwabi_survey.txt` (rewriter corpus result: tools/mwabi_survey.py 2) and fix rewrite/compile failure classes.
0b. gamelink: index family files (`/* SLUS_218.46 0xADDR */` markers; per-instance `-DFAMILY_INSTANCE=k` only when the file uses `#if FAMILY_INSTANCE`), run mwabi.py before compiling files with `virtual`, generate MW destructor wrappers (contract in docs/COMPATIBILITY.md).
0c. MIPS->C function translator for asm fallbacks (needed for main 0x004FF610 and the FS worker); gp value from SLUS .reginfo.
1. C++ ABI: MWCC puts vptr at the first-virtual declaration point, vtable header 2 words (slot N at +8+4N). Build a libclang source rewriter (explicit vptr member + slot calls) or emit C from the decomp; prototype on the FS layer classes.
2. Link original FS layer on SH-4: `PS2Skeleton_vfunc08` 0x004FF4D0 callbacks, request queue `func_000D4AE0/D4BE0/FD260/FD460/FD610`, worker `asm_v01_func_000D4810` (translate), `GetFileIdByPath`; alias `func_006A****` to ADXF_* (cri_adxf_dc.h).
3. Data symbolisation (D_ symbols, code pointers in data/vtables) from SLUS ELF.
4. Movie player (MPEG-1 decoder + ADX clock), AIX 2-layer playback, Maple input, VMU.
