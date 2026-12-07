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
`make -j6 gdi` links GAME_ROOTS via tools/gamelink.py (~13,450 units; 6 workers); dev GDIs omit PS2_MOV (`MOVIES=1` for final). GDI validated by tools/validate_gdi.py.
On device: sinit, IOP boot (replaced), heap, SEGA NN banner, sound/pad/mc/cdvd library init through native SIF RPC servers (src/platform/dc_sifrpc.c + dc_rpc_*.c), then game objects.
Kernel: full EE syscall table (dc_ps2kernel.c dispatcher + dc_ps2k_{intc,thread,sys}.c). PS2 hardware: dc_ps2hw.c (DMA chains, VIF1/GIF parse, timers, GS CSR); DMAC completion raises AddDmacHandler handlers.
Heap (measured): game requests one 25.1 MB sbrk block, retries 64 KiB smaller, settles at 2,368 KiB (dc_ps2libc.c logs). Main blocker for stages.
Last stop (2026-12-06): null virtual call in CPadControl_vfunc02 (0x20ED40): arr[i]->vptr(+0x114) slot 10 == 0. Likely a derived ctor without its vptr store (mwabi NEEDS_VTABLE). mwabi dispatchers now report `GAME: null virtual slot N (method) obj vptr [rtti]`; mips_resolve(0) reports `null computed call`.
Fixed this session: vtables referenced only by sourceless code (gamelink mips_vtables pre-pass; slots = any code-range word), EE stack args (mips2c dc_mips_argsp), fault output via dbgio_printf (IRQ-safe).
Debug: `tools/run_flycast.sh build/gdi/disc.gdi 1500; grep -vE "^(WD|STACK|iop:)" build/run/serial.txt | grep -v "sbrk(+.*FAILED"`; symbolise with `sh-elf-nm -n build/unleashed.elf`.

## Next actions
1. Fix the null-slot stop (read the new diagnostic: rtti -> class; find its ctor and the missing vptr store).
2. Continue boot to the first DMA kick; read `HW:` stats (VIF1 MPG/MSCAL -> VU1 microcode needs build-time translation).
3. Memory plan (game wants 25 MB heap, has 2.4 MB): measure per-pool use once a stage loads; options: textures/geometry to VRAM instead of main RAM, AICA RAM for sound banks, smaller code (32-bit register model in mips2c: u64 GPRs double SH-4 code), stream stage data.
4. Enemy/boss overlays `cdrom0:\PS2ROOT\BIN\{ENM_DAY,ENM_NIGH,BEETLE,...}.BIN` are PS2 MIPS code loaded via fileio: translate at build time (bin2asm/mips2c at their load address) and map loads to linked code.
5. Sound: decode SFSV per-frame batch + SNDF voice fnos -> AICA (dc_rpc_sound.c TEMP-STUBs).
6. GS -> PVR renderer from dc_ps2hw GIF stream.
