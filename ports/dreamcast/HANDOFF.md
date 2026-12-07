# Handoff (2026-12-07, session 4)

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
Kernel: full EE syscall table (dc_ps2kernel.c dispatcher + dc_ps2k_{intc,thread,sys}.c). PS2 hardware: dc_ps2hw.c (DMA chains, VIF1, timers, GS CSR); GIF -> dc_gs_pvr.c (GS->PowerVR2 backend, untested on screen).
Heaps: docs/MEMORY_HEAPS.md. The original heap table (12 heaps x 12 configs, 0x753F90) needs 0.3-10.7 MiB of fixed heaps;
dc_heapcfg.c (`ld --wrap=func_000D61D0`) scales the selected config to the real block and logs `DC heapcfg`/`DC heap` lines.
Block: 3 MiB + tail pages at boot (ELF .text 7.1 MB, 14,618 units). RAM is THE blocker for stages.
Session 4 (2026-12-07) fixed, in boot order: `__ptmf_scall` hidden $t9 (dc_ptmf.c), MW 12-byte pmf layout (mwabi pmf pass),
mips2c branch-likely delay-slot miscompile (678 sites), ADXF open-done/numread mapped native, sdr VoiceTrans status, MW virtual
delete / explicit dtor slot calls (incl. templates), GCC-only new/delete forms (dc_cxxrt.c), decomp `.c` units compiled as C,
vtable words of members linked under GCC names, MI secondary vtables, per-address closure scans, and the DC AFS texture
replacement (original `.svr` restored: the original parser read `.DT` as SVR and overran the heap). See docs/COMPATIBILITY.md.
Thread-6 corruption from session 3 was the ptmf $t9 bug (fixed).

**Now:** the game main loop runs (per-frame `func_00501150` in the trace) and boot proceeds through texture-list setup.
**RAM:** the original boot config needs STATIC 4.3 MiB + TEMP_SMALL 2 MiB + loaded files; the stock 16 MiB DC leaves a 4.6 MiB
game block. Dev boots use flycast's 32 MiB RAM mod (`RAM32=1 tools/run_flycast.sh ...`, KOS detects it; psmem/heapcfg size
from `_arch_mem_top`, original heap sizes when they fit). The shipped target stays stock 16 MiB: next RAM step is demand-paged
game code (SH-4 MMU, code pages loaded from disc on ITLB miss, see "Code size" below) instead of a 6 MiB resident .text.
Diagnostics: `make DIAG=1 gdi` adds dc_diag_cd.c wrappers (DiskReady, loader dumps, heap free validator) and the STATIC
descriptor watch in dc_heapcfg.c.

## Code size (main RAM)
- tools/argmask.py: whole-binary argument-register liveness; mips2c passes/declares only the live prefix (-19% on a 120-unit sample).
  Virtual/indirect calls use per-vtable-slot / address-taken unions, which are saturated (some varargs-like seeds) -> those calls stay 8+8.
  Next: per-class (hierarchy) slot unions, or decomp prototypes for slot functions, to narrow virtual calls (sample: 4-int calls = -37%).
- Next cheap wins: dc_trace store per function as u32 address instead of string (~270 KB); s32 register narrowing (scratch mips2c_next.py, ~3%).
- VU1 generated code (~2 MB?) and overlays (5.8 MB SH-4) cannot be resident: load overlay code from disc into a fixed RAM window
  (link each overlay at its own address range, build-time) instead of linking it into the ELF.

## Next actions
1. Boot in 32 MiB dev mode (`RAM32=1`), fix the next `GAME: MISSING` / computed-call / fault until the first GS frame reaches
   dc_gs_pvr; check `build/run/last.png`.
2. Demand-paged game code for stock 16 MiB (MMU ITLB/UTLB miss handler, read-only code pages from a disc image, LRU frames).
3. Audio: ADXT (original) on native ADXF needs CRI-internal ADXF entry points (0x6A2E88, 0x6A14C0, 0x6A2778, 0x6A30C0,
   0x6A34F8, 0x6A0048/0x6A0010, 0x6A1824); then SE path (sdr VoiceTrans -> AICA). Verify audible output (audio.wav).
4. Overlays (ENM_DAY/ENM_NIGH/bosses) via tools/overlays.py once stages load.
5. VU1 microcode wiring (docs/VU1.md).
