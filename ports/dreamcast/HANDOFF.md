# Handoff (2026-12-14 evening, b164 = release)

## Release b164 (2026-12-14)
- Release = b164 (branch tex-b57 11bb09e7, merged to dreamcast-port and main). `make dist` GDI (real movies) + `make dist-cdi` CDI (dummy movies); both NOSTATS=1 PROF=0 (no stat reports, counters, profiler or debug instruments).
- Since b150: frame skip (b151, Auto default / Off / 2..16, options menu row b157/b159), draw distance x0.75 (b156), heaviest non-UI textures 1/8 per side (b158), Havok broadphase native 636AB0 (b155), SD i13 (b153), GIF parse speedup (b163), release stat strip (b154/b161), easy builder GUI (b152/b162).
- Measured: g151 (b151, frame skip Auto, dev PROF build) Dragon Road 82.05 ms per update (12.19 updates/s) vs 134.7 on b150 (gF). b156-b164 gains (draw distance, textures, i20, GIF) not yet measured in DR.
- Frame skip: dc_gfx_policy.c (dc_fskip_mode, dc_fskip_flip; skipped frames run the update, skip all DisplayerBase_vfunc01 draws and drop the frame's scenes). Menu: src/platform/dc_fskip_menu.c + assets/tools/vmutext/fskip_menu.py (Rumble row repurposed; value in the vibration save byte). The options-screen run (tests/input/game/fskip_option.pad) has NOT been run yet.
- Easy builder: ports/dreamcast/easybuild (GUI; release profile unless "Include developer debug tools" is ticked). Self-contained zips via easybuild/package.sh (see README-EASYBUILD.md).
- Next: measure b164 DR/night (dev PROF build), run fskip_option.pad, AFS inflate during DR (dc_inflate_fast_sh4 4.6 ms/picture late DR: streamed AFS entries are zlib; a faster codec or raw storage for streamed entries), L2 code-page copies (vram_copy 3.2 ms/picture; elastic pool B in the resident worktree conflicts with b154+).


## State at sprint end (2026-12-14)
- Tip b150 (00ba8481, branch tex-b57 in worktree agent-a8f8dd9b71f4b41c3); dreamcast-port carries the gated merges (b97, then the final).
- Dragon Road gate (Flycast, stock 16 MiB): g67 b67 5.43 upd/s -> g105 b105 6.46 (154.8 ms/update) -> laptop b132 6.86 (145.8) -> g147 b147 7.33 (136.5 ms/update, p95 233.6 ms). 33 ms not reached.
- Late-DR profile (laptop b132, fields 6200-8200, 226.7 ms/frame): platform render 165.8 ms/f, decomp 32.4, mips2c 9.6. Biggest remaining: VU1 kernels 6acba9e3/c7a466da/skinned, VIF1 run, TA convert.
- Direct render path (VIF -> native kernel -> compact TA records, no VU-memory copy, no GIF packet/parse) covers SD prelit/skinned/lit/no-clip/env and native batch_k (b113-b150). Flycast cost model: every branch ends a block, MMU-on block heads cost 5 cycles per memory op; branch/block discipline is the remaining kernel lever (tools: scratchpad fcyc.py, tests/vu1/sd.mk sdview).
- Fixed this sprint: newgame CSoundSq crash (b147: mwabi implicit-ctor vptr store, 518 instances / 14 classes; newgame_to_play PASS on b147); libgcc 64-bit helpers + libm double wrappers + u64 hash map + alarm chain argmask (b127-b133); VMU saves need 24 free blocks (was 96), a save is ~5 blocks (b124).
- Dropped (measured): nncull flag-0x10 cull (+3.9% DR), disc read-ahead (0 on emulator), sound-RAM zram tier (0.45 MiB free).
- Open: elastic code pool B (uncommitted, resident worktree), render-helper #8 pviews (bad views, fix untested), gamecode i20 636AB0 (half-suite), ANON working-set (HEAPLOG) study, stage 0x0D needs a Holoska-progress save for a valid sweep entry, stage sweep never completed all 49 scenes.
- Deck: WSL instance OOMed with 4+ emulators + builds on 7.8 GB (05:14-08:29); keep <= 1 build + 3 emulators.


Repo: `/home/wobbles/Desktop/unleashedps2/repo`, branch `dreamcast-port` (pushed). Game data: `~/Desktop/game` (complete, read-only).
Tools: KOS `/opt/toolchains` (`. env.sh`), flycast-headless `~/Downloads/saturncast-linux-x64/flycast/` (upstream Flycast 2.7-93 core).
Older session history: `git log` and PROGRESS.md. The 30 fps plan is in docs/ROADMAP_30FPS.md.

## Hard rules (user)
- **Stock 16 MiB only.** No 32 MiB runs ever: `--ram32` / `RAM32=1` / 32mb options are hard errors.
- **No build switches.** Proven optimisations become the default; superseded paths are deleted.
- **Stability before performance.** Crashes, load times, loading screens and transitions come before PVR/perf work.
  Then optimise around real DC hardware: SH-4, PVR2, AICA, GD-ROM, RAM, DMA, Maple/VMU.
- **Test caps.** Each pad wait step is capped at 2 emulated minutes (`SEG_MAX` in tools/input/run_script.py).
- **Resource caps.**
  - Emulators: 4.
  - Game links: 3 (`MEMGUARD_SLOTS`).
  - dcport.slice: 6 GiB, jobs at nice 10.

## Build / test
```
. ./env.sh && tools/memguard.sh 4200 env MEMGUARD_EXCL=gamelink make -j6 gdi    # -> build/gdi/disc.gdi
make cdi                                                                         # -> build/unleashed.cdi (CD-R; the 700 MB limit is low priority, GDI cap is 1 GiB)
tools/gates.sh N              # per-build gate: DR + bench, stage 0x12, VMU save->reload, title BGM (docs/TESTING.md)
```
Gate: `tools/gates.sh` (runs in CLAUDE.md, on-demand path -> tests map in docs/TESTING.md). Snapshots go to
`build-snap/unleashed_bN.elf` + `build-snap/bN_gdi/`; results to `build/run_bN/` (FAIL, FLAKY, verdicts).

## b45 gates (16 MiB, 2026-12-10 03:06 build, `build-snap/b45_gdi/disc.gdi` = `build/gdi/disc.gdi`)
| Gate | Result |
|---|---|
| stock Flycast 2.7 boot (FLYCAST_FULLMMU unset) | PASS, "MMU check ok" |
| title_idle / title_bgm (forced full MMU) | FAIL in the chain: "Fatal: SH4 exception when blocked" at field 0-125 (2 of 7 forced-MMU boots); not reproduced in 15 reruns (3 via run_script, 12 direct, 4 at a time). Intermittent, open (see Known issues) |
| Dragon Road pad | PASS (load 62 s emulated, CHN.AIX opens 3 ch and plays, countdown marks, 0 faults). **But the screen stays on NOW LOADING through the countdown and the 30 s run: 0 of 30 run PNGs change.** Gameplay is not displayed; the pad's PASS is not a gameplay gate |
| Loading screen during the DR load | 16 of 62 one-per-second PNGs change (partly animating) |
| stage 0x12 | PASS, 0 faults |
| VMU b19_save + b19_reload | PASS (game-data save + reload after restart) |

## b48 (2026-12-10 evening): latest. Master GDI with real movies: `build/gdi/disc.gdi` (make MOVIES=1 gdi)
What b48 adds over b45 (all level-agnostic, all at 16 MiB):
- **ANON paging** (docs/MEMORY_FIT.md §19.3):
  - clean file-backed pages are dropped and re-read;
  - the word-LZ codec is about 2x faster;
  - 2 KiB block store, and kept copies for unchanged pages;
  - the carve evicts a window of frames, with IRQs open between pages.
- **Disc and code paging:**
  - chunked DCZ2 AFS: re-read 203 to 83 ms;
  - raw COLD.BIN, inflate path deleted;
  - the VRAM L2 now takes all spare VRAM (18 head slots + up to 32 victims) and yields to textures and movies (gs_pvr.c vram_alloc, dc_movie.c).
- **Hang fix:** dc_ps2k_thread.c game_pc() named `__cold_start`/`__cold_game_end` without asm labels, so both weak refs were 0 and threads spinning in .cold code were never preempted. This was the stock-Flycast title hang, which depended on host time (reproduce with LD_PRELOAD fake time).
- **Results (emulator):**
  - DR load 62 to about 23 s;
  - DR run window 0.13 to 0.27 fps; the HUD appears, but the game is NOT yet playable;
  - stage-load sweep: 7/7 day stages (one per area: 00 06 0C 12 18 1E 24) load, 14-25 s emulated;
  - 50 of 90 stage ids have data; the other 40 are listed in build-sh4/S/sweep.tsv.
- **DR gameplay CPU profile** (b48-1, build-sh4/P/top.txt), non-idle share:
  - game code 38%, diffuse;
  - EE scheduler 25.5% (dc_ps2k_thread 13.9% self; likely a spin);
  - code paging 17%;
  - SIF/RNA memcpy 7.5%.
  - Estimated 0.5-0.85 fps even with paging at zero, so paging alone does not make it playable.
- **Rejected:**
  - saving globals in dc_ps2k_mutex_unlocked: broke b19_save;
  - read-ahead of page p+1: 41/184 pages used;
  - 24 more cold frames taken from ANON: worse.
- **Unfinished, stopped at the 99% usage cut:**
  - gameplay cold order: traces in src/mem/cold_phases/g1210/, not yet in cold_order.txt;
  - SH4ZAM integration: done 2026-12-13 (see item 3 under User-reported bugs / docs/SH4ZAM_ADOPTION.md);
  - unbiased translation review: produced no file. Re-run it.

## State: b45
- **Boot.** Real hardware boots (user-tested b43).
  - Stock Flycast 2.7 boots via `dc_mmucheck.c`: a TTB guard plus a dummy LDTLB turn on Flycast's MMU. "MMU check ok" on b44.
  - Emulators without SH-4 MMU emulation (Redream, old Flycast) show a message instead of crashing.
- **Code paging.** About 11 MB of translated game code is paged from COLD.BIN.
  - **Order.** The co-access order (`src/mem/cold_order.txt`, generated by tests/mem/coldtiers.py) was missing in b43: a stale cold.ld, 3.3x slower frames, 0.1 fps logo on HW. It is restored, and `build/cold.ld` now depends on the Makefile.
  - **VRAM L2.** `dc_cold.c` keeps 28 x 64 KiB slots of PVR VRAM: 18 head pages read once at init, plus 10 victim slots. A hit costs 0.29 ms and no disc access.
  - **Results.** Projected HW disc time for DR load cold pages: 274.5 s (b44) to 6.6 s. SELECT FILE page-ins: 1347 to 28. Title steady state: 0.
- **Memory (16 MiB).**
  - **DR at 16 MiB.** SE bypass (SEBANK.BIN to sound RAM), texture diet and the zram refusal fix together let DR load and run the countdown plus 30 s with no FATAL (z2 relink). Load to CHN.AIX takes 64 s emulated.
  - **zram cost.** zram still costs about 830 ms of CPU per second in gameplay. 55 cold, incompressible, clean file-read frames (TEMP) stay resident. Next fix: drop clean file-backed pages (docs/MEMORY_FIT.md §19.2).
- **Loading screen.** The freeze root cause was main blocking on per-page cold page-ins during stage init: 70% of blocked samples. The L2 plus the order removes those seeks. Verify that the PNGs animate in the b45 DR run.
- **VMU.**
  - Save failed with `close -> -3` (MC_FULL). Cause: commit buffers were malloc'd from a full KOS heap. They now come from the ANON pool (`dc_vm_anon_carve`); see docs/VMU.md.
  - Save+reload passed on a relink (x1).
- **Stage music.**
  - CHN.AIX (3 ch) failed to open in DR: "Out of memory ... diff 36864", then "AST: no AICA channel / sound RAM". Its about 3 x 37 KiB loop-transition buffers came from the KOS heap.
  - Fixed in `aica_ast.c` (ANON carve, as in sndf.c). Unverified until the b45 DR gate.
- **Graphics.**
  - The texture jitter (interlace half-line OFY) is fixed in gs_pvr.c.
  - The fixed gfx policy is the default: blob shadows, no postfx, particle cap 64, decor cull.
  - The texture diet is the default: half size; expensive textures at 1/8 of the texels.
- **Disc.** `[io]` accounting in dc_disc.c prints projected HW time with a GD-ROM seek model. Disc order: SEBANK.BIN, COLD.BIN, ONEPS2.AFS last.

## User-reported bugs (2026-12-10, real hardware / emulator, master_b48) - OPEN
1. **Freeze after the opening Werehog movie.** Sequence: new game, save created, opening Werehog movie, then the transition into the first story "talk" scene with Chip. The game locks up completely.
   - Not reproduced or diagnosed yet.
   - First step: a pad script for new game, save, movie, talk scene at 16 MiB, then read the serial tail and the watchdog thread dump.
   - Suspects (unverified): the movie-to-event mode change (dc_movie.c teardown and VRAM/L2 release), and loading of the talk-scene assets/overlay.
2. **Movie frames flicker upward.** Constant: now and then a movie frame shows with a large upward vertical offset for one frame, then re-centres.
   - The game draws the movie texture as a GS sprite (gs_pvr.c ~820: 320x176 of 512x256).
   - Suspect: a frame presented with a different display or field offset (interlaced field / DISPLAY DY), or a present between the YUV upload and the sprite draw.
   - Cheap fix to try: while a movie is active, pin the screen-target Y offset to the last centred value (gs_pvr.c, next to the OFY 1/16 jitter fix), or present only after the movie frame is converted.
   - Verify with PNG-every-field captures of a movie.
3. **SH4ZAM integrated (2026-12-13, docs/SH4ZAM_ADOPTION.md).** third_party/sh4zam (MIT, whole upstream tree, sync_sh4zam.sh + sh4zam.UPSTREAM) builds libsh4zam.a via kos-cmake (Makefile SHZ_LIB). src/platform/dc_memfast.c: exact link-wide memcpy/memset dispatch (GAME_WRAPS memcpy memset; SH4ZAM block routines only where byte-identical and faster, newlib otherwise; tests/mem/memfast_eq + memfast_pred). __wrap_sqrtf = inline FSQRT (shz_sqrtf). dc_inflate_huf is 8-aligned. The WIP patch and dc_memcpy_movca are deleted. Open: H1 (PREF on P0 on real hardware decides whether the P0 PREF guard can go), H2 (movca.l in vram_copy).

## Known issues (ranked)
0. **DR never shows gameplay at 16 MiB.** After CHN.AIX starts, the screen stays on NOW LOADING; the GS-PVR frame counter crawls. In the run window cold paging is quiet (0-0.9 page-ins/s, L2 hits flat) and disc I/O is only the music stream, so it is not paging or seeks. The likely cause is CPU starvation: zram (its stats aren't printed in release builds), the SNDFI copy and the scheduler. First step: a REPORT relink of b45 plus the blk4 profile (build-sh4/load/dc_prof_blk4.c) over the run window. Make the DR pad fail when run-window PNGs don't change.
0b. **Intermittent early-boot "SH4 exception when blocked"** (Flycast forced full MMU, 2 of 7 boots in the b45 chain, launched together; 0 of 15 reruns). On HW that would be a reset. Suspect `dc_mmucheck.c`: a TLB miss with SR.BL=1 while the temporary EXC_ITLB_MISS handler or the dummy LDTLB mapping is live, i.e. an IRQ during the probe. Run the probe with IRQs masked around the read and handler swap, then retest 20 boots.
1. **DR gameplay is CPU-bound.**
   - zram churn: about 83%.
   - SNDFI status-block copy: 12 KiB x 100/s, about 14%.
   - EE scheduler switch overhead: about 14%.
   - Gameplay fps on HW is unknown. See docs/ROADMAP_30FPS.md.
2. **Real-hardware risk: VRAM L2.** The L2 reads 64-bit VRAM with fmov.d. It works in Flycast but is unverified on a console.
3. **SE playback during gameplay.** Not verified; earlier runs never reached control. The 13/13 banks upload in full.
4. **ARAM is full.** The SPU2 mirror takes 1680 KiB of AICA RAM, which leaves no room for raw page eviction to ARAM.

## Next actions
See docs/ROADMAP_30FPS.md (ranked, with expected gains). Agent rules: docs/AGENT_RULES.md.

## Rebuild data (from `assets/`)
```
python3 -I tools/afs_extract.py ~/Desktop/game/PS2ROOT/ONEPS2.AFS extracted/oneps2
python3 -I tools/build_manifest.py ~/Desktop/game .
python3 -I tools/convert_textures.py . --jobs 2
python3 -I tools/build_dc_afs.py . converted/disc/ONEPS2.AFS
python3 -I tools/convert_audio.py ~/Desktop/game .
python3 -I tools/convert_movies.py ~/Desktop/game .
```
`make gdi` runs all of these as stamped stages.
