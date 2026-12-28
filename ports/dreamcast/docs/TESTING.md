# Testing: the per-build gate and on-demand tests

**Status (28 Dec 2026):** the port is considered finished at release 26a47a108; later releases are bug fixes. The speed goal was not met in every stage: figures (console estimates) and open points are in HANDOFF.md.

One gate per build, six emulator runs (DR, stage 0x3C, stage 0x12, VMU
save->reload, title BGM seam, stock Flycast title idle), all started at once (save->reload ordered; the slot queue
caps concurrent emulators; gate runs are FLYCAST_PRIO=0: first pick, and the last slot is theirs alone) on the host GPU where there is one (laptop i915, `run_script.py
gpu_env`; the Deck stays on llvmpipe); everything else runs only when its code changes (map below). Stock 16 MiB only; emulated-time metrics (fields), so laptop and Steam Deck results compare.

## Gate (`tools/gates.sh N`, every build; exit status = failed checks, output `build/run_bN/`)

| run | what | asserts |
|---|---|---|
| host | `tools/check_cache_maint.py` (cache maintenance around DMA, a fault only a console shows); `tools/check_assets.py` (converted AFS leaf coverage per class, SEBANK.BIN banks: a broken conversion stops the gate before any emulator run); compile check of every gate pad; `make -k test-host` (host bundle, Makefile) | asset sanity; host unit tests |
| dr | tests/stage/dragon_road_a1.pad (FULLMMU=1, blank VMU) -> `bench.py --elf --base` (+ `symbolize.py` -> dr_prof.txt on PROF=1 builds) + `analyze_game_audio.py --mark "title: entered"` | boot, `MMU check ok`, AUTO_LOAD SYS create (`VMU: close -> 0`), title BGM key-on, no fault / missing / AICA MISS line, stage load, 30 s run; `bench.py --base` verdict (frozen picture, regressions vs the newest earlier `dr_bench.json`); `analyze_game_audio.py --mark "title: entered"` verdict (TITLE stream key-on, rate within 0.5 %, every checkable second >= 30 dB SNR, no silent second in the gameplay run window) |
| n3c | `stage_pad.py 0x3C` (generated per run; stage entry + run) | a third stage loads and runs with frame skip Auto, no fault / heap / ANON failure; `render_live.py`: the picture changes, no flat PNG |
| s12 | `stage_pad.py 0x12 --load-only` (generated per run) | a second stage area loads, no fault / heap / ANON failure |
| save -> reload | `b19_save.pad` -> `b19_reload.pad` on one card (FULLMMU=1) | SYS + DATA:1 saved, found after a reboot, story resumed |
| bgm | `tests/aica/title_bgm.pad` (FULLMMU=1, no VMU) -> `analyze_game_audio.py --mark "title: entered" --to end` | no-card AUTO_LOAD dialog path, MMU check, TITLE.ADX key-on + 30 s SNR, every loop seam followed by 3 s >= 30 dB |
| stock | `tests/aica/title_idle.pad` (FLYCAST_FULLMMU=0 = stock Flycast 2.7) | boot via dc_mmucheck.c, title idle -> attract -> title |

- Flake rule: a failed emulator run is rerun once (first try kept as `RUN.try1/`); a pass on the rerun is logged in
  `FLAKY` and does not fail the gate; two fails do. A FLAKY entry is a lead to investigate, not noise: the former
  intermittent pre-main boot crash was a harness race (Flycast shm fallback file shared by emulators started from one
  CWD; every launcher now runs the emulator in its own out dir, ecc81e3c).
- Steam Deck: `tools/deck/deck.sh build TAG` then `tools/deck/deck.sh run gN -- tools/gates.sh N` (replaces the
  Deck-local .deck-jobs/gdeck.sh: same runs, one phase; the Deck tree's
  own build/gdi); `GDI=path/disc.gdi [ELF=...]` tests an existing image without a snapshot (on the Deck use
  `GDI=build/gdi/disc.gdi`, no 1 GB snapshot copy). User rule: delete superseded Deck runs / snapshots
  (`build/run_bN`, `build-snap/*`) once their results are fetched (`tools/deck/deck.sh fetch build/run_bN`).
- Before every console disc: `tools/input/traps.py ELF GDI PAD...` runs pads on a core that reports what the console traps and Flycast
  lets pass (unaligned 2, 4 and 8 byte accesses, a function that returns with FPSCR.PR / SZ / FR set). Wanted: `traps: 0 places`. Pads: the
  bench table, the stage chains of `tests/stage/sweep_chains.txt` (`sweep_pad.py`), hub, menus, saving. A run of another check counts if it is made with this
  core (then `--read OUT`).
- Inputs: the tree's converted assets, the repo's git-ignored orig/ links and ~/Desktop/game (a fresh worktree has
  none: Deck trees get them from `deck.sh` seeding). test-host never starts an asset stage. Serial check after the
  runs: FATAL / HEAP EXHAUSTED / not IOP memory anywhere, KOS "Out of memory" only after the boot pool sizing
  (dc_psmem.c backs off by design before the "psmem: ANON" line).
- Routine-change variant: `tests/stage/stage_pad.py 0x18 --run-fields 600 -o X.pad` (10 s run window, same asserts).

- A release (`make dist`) also gets `tests/stage/stability.py` (table below) and `tools/input/traps.py`. Console discs:
  `MOVIES=1 NOSTATS=1 gdi` (game) and `BENCH=1 NOSTATS=1 gdi` (diagnostic: every stage and boss in a row, ms per update on the screen; docs/STAGE_BENCH.md, docs/HW_DIAG.md).

## Host tests (`make test-host`; one alone: `make th-NAME`; the list is `TEST_HOST` and the `test-host:` lines of the Makefile)

| group | targets |
|---|---|
| translator, VU0, MMI, scheduler | test_vu0 test_mmi th-rules th-eesched |
| disc, archive, code pages, memory | test th-gdrom th-gdread th-lzp th-mem th-vram th-bits th-ps2mem |
| sound, movies, saves, pad | test_sebank th-rnafull th-cridtr th-critick th-movie th-vmu th-cardpage th-padlatch th-padclear th-fskiptap th-fskipauto |
| VU1 and packets | th-vu1rt th-vif1 th-quad th-quadrun th-gspacket th-stripput th-sh4kern |
| natives in place of game functions (`src/platform/dc_*.c`, `src/game/asm_c/`): each against the translated original | th-gamefast th-gamefast-gc th-libmfast th-sprintf th-drawsub th-motion th-particle th-orb th-trail th-rings th-chipdraw th-hidden th-nncull th-meshcull th-nnmat th-nntex th-modeldraw th-matanim th-matobj th-emitnew th-emitpos th-param th-msgmap th-msgfind th-csd-node th-csdfast th-csdscene th-csdtrack th-csdplace th-csddraw th-textline th-displist th-pips th-hudname; Havok: th-hk* th-mopp th-simplex th-gsktri th-ddmap th-hull th-sapout th-bvcast th-proxy th-setpose; and the rest of the list |
| policies and discs | th-gamecut th-proxyrest th-bench th-easybuild |

They need the linked assets, `orig/`, `~/Desktop/game` and, for th-hull, the masks of a link (`build/game/argmask_eff.txt`). th-movie, th-quad say SKIP where their input is missing.

### State of test-host, 28 December 2026, 15:50 (the run was not finished)

Of 99 targets **51 are green**, 7 red or cut off, 2 skipped, 39 had not run. Most ran before `26a47a108` was merged (it changes dc_vmem.c, dc_mips_rt.c, dc_hud.c); th-mem did not run again after it.

| target | state |
|---|---|
| th-gamefast, th-meshcull, th-drawsub | cut off by a 15-minute limit on a busy laptop: comparisons passed, not all wrong versions tried |
| th-gspacket | comparison passes; one wrong version ("textures: number of tags") no longer matched the code. Script repaired, not run again |
| th-nncull | the same: the wrong version "ring limit of another scale" did not compile. Script repaired, not run again |
| th-matobj | its first part passes; test_camset did not compile (`-Isrc/platform` missing). Script repaired, not run again |
| th-vram | stopped at l2file_host: an include path broken by build directories linked into RAM, not seen with ordinary ones; not run again |
| th-quad, th-hull | SKIP: need `build-vu1/obj` and the masks of a link |
| not run | th-eesched, th-bench, th-csdscene, th-csdfast, th-csdtrack, th-csdplace, th-csddraw, th-msgfind, th-msgmap, th-ps2mem, th-cridtr, th-critick, th-nnmat, th-nntex, th-hkachunk, th-hksolver, th-hkcontact, th-hkagents, th-hkdepth, th-hkbox, th-hkboxman, th-hkepa, th-hkmotion, th-hkmanifold, th-hkexport, th-hkasample, th-hkpose, th-mopp, th-sapout, th-lights, th-handle, th-simplex, th-gsktri, th-displist, th-gdread, th-textline, th-cardpage, th-quadrun, th-bits |

Not in test-host: `tests/pvr/ta_pack.sh` ends with "the TA's register saves no cut", as expected while `strm_reg` is off.

## On demand: changed path -> tests (host tests first, emulator after)

| path | tests |
|---|---|
| tools/mips2c.py | test-host (test_rules incl. cmp32 / sx32, test_vu0, test_mmi); tests/asm_c/run_m2cdiff.sh (behaviour-preserving changes); run_strtod_host.sh; run_sprintf_host.sh; run_libm_host.sh; test_di64.sh; tests/vmu/f0ds/run.sh; tests/vmu/stackarg/run.sh; run_softfp.sh; tests/audit/test_audit.py (retabi, fnaddr) |
| src/platform/dc_*.c and src/game/asm_c natives | the `th-` target whose Makefile comment names the file |
| src/game/asm_c natives, mips2c COP2 / FPU rules, VU0 micro translation | tests/ee_ref/run.sh natives, funcs, cop2, fpu, micro, vflive (random runs against an interpreter of the original words) |
| tools/argmask.py | test_rules; run_argsp.sh + run_argsp_native.sh; run_strtod_host.sh; run_sprintf_host.sh + run_libm_host.sh + test_di64.sh (DI64 / GCC_RT rows); run_hashmap_host.sh (wider argument evidence); tools/audit/wide_callers.py (decomp callers of wide rows); audit fwd |
| tools/gamelink.py, Makefile game stamp | test_rules, test_family_index; tests/gamelink/test_unit_cache.py; run_argsp_native.sh; test_audit.py (dshadow_link, xlfail, pmf, tailpad, datafn, fnaddr, xargs) |
| tools/gccplugin/mwret.cc | audit eediv, stackarg, recdiff, fpsem |
| tools/overlays.py | audit ovl, ovlfn |
| src/game/force_bin.txt, sdk_map.txt | audit sigshort, xargs, fwd |
| toolchain, compile flags, mips2c float PRELUDE | tests/asm_c/abi_prefix_check.py; audit fpsem |
| scheduler: dc_ps2k_thread.c, dc_ps2kernel.c, dc_ps2k*.c, dc_sifrpc* | eesched/run.py --quick (test-host); test_ps2k_thread.sh (A/B); eitest_old; gate |
| memory / paging: src/mem/**, dc_psmem.c | heaprel_host, zram_rt, peekwant_host (dc_vm_peek want sets) (test-host); `make -C tests/mem` vmtest / anon / coldtest(+fatal); test_coldpack.py (coldpack.py); `stage_pad.py 0x3C --load-only`; pagein_guard.py (hot.txt, cold_order.txt); tier 1 |
| exception hooks: dc_fault_hook (dc_mips_rt.c), dc_vm_defer (dc_vmem.c) | tests/mem hwtraptest.elf in the emulator: `make -C tests/mem $PWD/build-mem/hwtraptest.elf` (from ports/dreamcast), serial `HWTRAPTEST DONE 0`; the game itself never shows this class in Flycast. No hook may load from a paged address |
| dc_stackguard.c | test_stackguard.sh; tests/mem htoptest.elf |
| dc_ps2timer.c | test_ps2timer.c |
| dc_resolve_memo.h, mips_resolve | test_resolve_memo.sh |
| gen_wide_ind.py (wide_ind.c: mips_resolve_w, dc_ic_miss[_w]), hot_indirect.txt | test_resolve_w.sh; run_m2cdiff.sh on re-listed units |
| dc_dbgio.c | test_dbgio.sh; dbgio/run.sh (IRQ / abort paths) |
| DMA: src/dma/** | dmatest.elf; DR |
| src/pvr/gs_pvr_run.h, gs_pvr_set.h, upload functions of gs_pvr.c | tests/pvr/us_shift_eq.c, tests/pvr/upl_full.c (table full, rs_wake against one by one), tests/pvr/upl_view.c (what every draw gets, also with -DVIEW_MAX=32 / 64 and -DGS_PVR_RUN_CHECK=1; also with -DCALM=1: most packets known, views by note; with -DKEEP_MARK it must fail): build lines in the files; pvrtest_inl, _chain against the base; _tight (VRAM exhausted: about half of its pictures black in any version, so one picture proves nothing: count them over many frames, against the base); `make -f tests/vu1/sd.mk walkeq`; a build with `#define GS_PVR_RUN_CHECK 1` on line 1 of gs_pvr.c over vis_chip_tut (+ pause menu), stage 0x3C, Dragon Road: `GS-PVR SETCHK ... 0 differences`, `other form 0`, `known packets differ 0` (that also in every stats build) |
| dc_ps2hw.c | viftest_new.elf; vifbench (`make -C tests/dma vifbench PS2HW_OLD=<previous dc_ps2hw.c>`: hash + HW lines equal, ns/tag); bss_trim_check.py |
| dc_disc.c, cri_adxf_dc.c, dc_inflate.c | `make test`, gdrom host, test_sebank (all test-host); `make -f tests/gdrom/Makefile runbench` (GDB_P0 + verify) |
| anything that waits for or answers a disc read (dc_disc.c, dc_gdread.h, dc_vm / COLD.BIN, stream) | `tools/input/gdfault.py DISC.gdi` (core with tools/flycast/0013): a code page and a music read late, failed, half filled, endless; must go on, or end on the disc-error screen when the fault stays. The HLE BIOS has no DMA end interrupt: that path only on a console |
| assets/tools/build_dc_afs.py, AFS plugins | afs_rt.py; audit afsone; ram_delta.py; test_afs_plugin.py; check_btn_pvn.py |
| audio: aica_ast.c, adx2aica | test_ast_odd, test_ast, test_adxt (tests/aica); loop seam = gate bgm run; console models: tests/aica/hw_mon_lag.pad (slot monitor lags an MSLC change) and tests/aica/hw_disc_bgm.pad (GD-ROM seek/rate) -> no AST-GUARD, `analyze_game_audio.py --ast .../SYS/TITLE.ADX --mark "title: entered" --to end` tracks TITLE.ADX through the file select |
| cri_adxt_dc.c, title / attract flow, stock Flycast | test_adxt; `title_idle.pad` (idle timeout -> attract, BGM fade 0x3C, title again; FLYCAST_FULLMMU=0 + `--opt reicast_device_port1_slot1=None` = stock Flycast) |
| aica_sd.c, sebank.c, vag2aica | test_sndf_conv + analyze_se.py; test_sndf (MISS path); test_sebank |
| aica_movie.c / dc_rna.c | test_movie.elf / test_rna |
| movies: src/movie/**, dc_mwsfd.c | movie hostcheck (test-host); movietest.elf + check_png.py; movietest_sq.elf; shimtest.elf; movietest_av.pad; attract_movies.pad; final master: opening_full.pad on MOVIES=1 |
| src/pvr/** | pvrtest (console batch: right edge of cell (1,1) = destination alpha, two green discs in red, the upper one with GEQUAL and Z written; between them a second layer by its own alpha, half red over the green disc and its magenta corners), _pressure, _flush, _strm, _inl, _adc + _adc_c8, _disp, _gfx; host: tests/pvr/ta_pack.sh (speed: packbench.sh), tests/pvr/ta_sets.sh (VRAM map, TA buffer sets), tests/pvr/test_ta_pass.c (self), tests/pvr/inflight.sh (nothing in use is written or freed; also for src/dma/dc_dma.c, dc_movie.c); vstress.mk; sh4.mk meshview; tests/stress at PVR checkpoints |
| dc_vu1*.c, tools/vu1c.py, vu1dec.py, vu1flow.py | vu1_rt (test-host); `make test_vu1 ARGS="-s 1 -r 1"` (full suite at checkpoints); mesh, mesh_close, mesh_scene; sh4.mk all; unpack_eq; gen_cmp.py; vu1_hot.py (also after scheduler / DMA changes) |
| dc_sd*.c, dc_vu1.c sd_try, tests/vu1/sd_sh4.s | `tools/memguard.sh 3000 make -f tests/vu1/sd.mk -j2 sdtest sdtest_ta` (host, needs build-vu1/meshes/*.vmc incl. corpus_nc / corpus_em from sd.mk; _ta: direct TA path over tests/vu1/ta_stub.c); `make -f tests/vu1/sd.mk sdview` + flycast (asm vs C vs per-code, ns/v); th-vif1 |
| assets/tools/sno, dc_nnmesh.h, dc_vu1.c dc_nnmesh_run, dc_vu1n_sph_out | `python3 tests/vu1/nm1_check.py` (every model of the disc, ~1 min); `sh tests/vu1/nntest.sh` (host, needs build-vu1 as sdtest); sphere drops: `sdviewsph_*` ELFs of tests/vu1/sd.mk (flycast, native corpora from tests/vu1/vmc_nm1.py) |
| dc_sd*.c, dc_vu1*.c (any weak reference) | `sh tests/vu1/weakchk.sh` (env.sh): the kernel files compiled the game way (no DC_SD_TEST); a weak-undefined reference none of them, gs_pvr.c or pvr_ta.c defines fails (the game reads it at address 0: TLB miss with the MMU on; the MMU-off test ELFs cannot show it) |
| src/platform/dc_cutskip.c, story path (movie / talk scripts, src/movie end path) | tests/input/game/opening_skip.pad (Start at every scene: first-view movie skip, held Start does not arm the talk skip, hands-off fast-forward to the first stage); opening_chip.pad (nothing skipped: movie to its end, dialogue with A); tutorial.pad (first stage prompts; records how far the path gets). Each ~5-12 min wall, fresh VMU, `scene:` marks in input.log give the time per scene |
| a game disc that goes out (batch, final) | `tests/stage/stability.py DISC_DIR OUT` (Deck, four emulator places, `--short` for half the fields; needs the core of the gates): 18 acts with play, pause and a death (night: restart), nine bosses, each stage started from the one before; one table, then look at OUT/sheet*.png |
| dc_rpc_pad.c, tools/input/** | `make input-padtest`; input_engine.c: `--compile-only` on all pads + tests/input/title_state.pad |
| saves: dc_rpc_mc.c, src/vmu/** | vmu host (test-host); `make -f tests/vmu/Makefile run`; b19 pair (gate); full_vmu.pad; b19_bound.pad; `make input-regress`; sys_create.pad -> sys_reload.pad (SYS-only card) |
| vmuicon / vmutext | `make -f tests/vmu/Makefile icon` / check_vmutext.py |
| assets/tools/buttons | tests/buttons check + audit; check_btn_pvn.py |
| svr.py, pvrtex, t4_plan | test_swizzle, test_pvrtex_t4, test_t4_plan, check_btn_pvn, ram_delta |
| a stage blocker | `stage_pad.py ID --load-only` on >= 2 other areas (level-agnostic rule) |
| Deck flycast build | sh4.mk calib |

Flycast timings (sdview ns/v, frame ms) are deterministic for one ELF but move with code layout: with the MMU on,
flycast ends a block at every 4 KiB page (decoder.cpp max_pc), and a new block's first 3 memory ops cost 5 cycles
each.  The same objects linked 1-3 KiB further on moved sdviewta dr asm by +-15 ns/v and C by up to 80 (2026-12-21).
Compare ELFs built on one host from one build-vu1 (the Deck's and the laptop's program sets differ); judge small
kernel changes by `tests/vu1/fcost.py` on the hot path, not by one run's delta.
