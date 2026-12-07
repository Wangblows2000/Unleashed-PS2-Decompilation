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
Kernel: full EE syscall table (dc_ps2kernel.c dispatcher + dc_ps2k_{intc,thread,sys}.c). PS2 hardware: dc_ps2hw.c (DMA chains, VIF1, timers, GS CSR); GIF -> dc_gs_pvr.c (GS->PowerVR2 backend, untested on screen).
Heaps: docs/MEMORY_HEAPS.md. The original heap table (12 heaps x 12 configs, 0x753F90) needs 0.3-10.7 MiB of fixed heaps;
dc_heapcfg.c (`ld --wrap=func_000D61D0`) scales the selected config to the real block and logs `DC heapcfg`/`DC heap` lines.
Block: 3 MiB + tail pages at boot (ELF .text 7.1 MB, 14,618 units). RAM is THE blocker for stages.
Last stop (2026-12-07 05:00): boot passes SNDF init, SJX, PS2RNA (IOP heap via ORIGINAL sceSifInitIopHeap + dc_rpc_iop.c),
DTX remote-SJ creates (TEMP-STUB handles), EE threads 2-5 start (CRI server threads, 64 KB canary-checked KOS stacks). After DTX fno 040a +
`sceSifSetDma ... NOT delivered`, StartThread 6 (func 0x68D0A8, created by 0x68D110) leads to NONDETERMINISTIC failure: main resumes with
garbage pc/pr (&thr[6], 0x300000/0x10000), executes .bss/.text garbage, or the whole system starves (no WD output). Suspects, in order:
(1) translated-code stack overflow on EE thread stacks (frames >> EE frames; check `ps2k: thread N stack ... headroom` lines printed by the
watchdog at 5 s / on fault - not yet seen because of the freeze; try 128 KB stacks from the PS2 heap), (2) remaining shared global state
between the intc dispatcher thread and the token thread (dc_mips_argsp now saved/restored; dc_vu0_* and ps2_saved_irq are still shared),
(3) newlib malloc exhaustion: the original heap-block grab (0x4FFE80 chain, decreasing malloc) leaves only 37 KiB of newlib heap.
Fixed this session: decomp layout bug (src/game/force_bin.txt), MW aggregate-return ABI (tools/gccplugin/mwret.cc plugin; needs GMP
headers, see Makefile), lui/addiu- and data-object-held function pointers linked (gamelink builds_in / data_addrs), psubb un-trapped,
EE cache ops (dc_ps2libc.c), mislabelled sdk_map SIF entries 0x660D78/0x660698 (originals run now). Fault dump prints REGS/SPRAW/THD.

## Code size (main RAM)
- tools/argmask.py: whole-binary argument-register liveness; mips2c passes/declares only the live prefix (-19% on a 120-unit sample).
  Virtual/indirect calls use per-vtable-slot / address-taken unions, which are saturated (some varargs-like seeds) -> those calls stay 8+8.
  Next: per-class (hierarchy) slot unions, or decomp prototypes for slot functions, to narrow virtual calls (sample: 4-int calls = -37%).
- Next cheap wins: dc_trace store per function as u32 address instead of string (~270 KB); s32 register narrowing (scratch mips2c_next.py, ~3%).
- VU1 generated code (~2 MB?) and overlays (5.8 MB SH-4) cannot be resident: load overlay code from disc into a fixed RAM window
  (link each overlay at its own address range, build-time) instead of linking it into the ELF.

## Next actions
0. Resolve the thread-6 corruption above (stack canary report; bigger stacks; per-thread dc_vu0 / saved-irq state).
1. DTX RPC 0x90000200 / PS2RNA: implement the IOP side natively (remote SJ = ring buffer in our RAM; PS2RNA voices -> AICA channels),
   so SJUNI_CreateRmt succeeds; identify fnos from the CRI EE library (0x69xxxx-0x6Bxxxx) call sites.
2. Continue boot to first frame through dc_gs_pvr (SVR loader hook: dc_gs_pvr_bind_dt, see dc_gs_pvr.h).
3. Wire VU1 (Makefile stage + dc_ps2hw VIF hooks, see docs/VU1.md) once RAM allows; wire overlays (tools/overlays.py report).
4. RAM: narrow virtual calls (argmask per-hierarchy unions), code overlays from disc.
