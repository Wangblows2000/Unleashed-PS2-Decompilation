# Rules for workstream agents (Dreamcast port)

Read once: `/home/wobbles/Desktop/unleashedps2/repo/CLAUDE.md` (root rules), `ports/dreamcast/CLAUDE.md` (architecture),
`docs/HW_MAP.md` (hardware ledger), this file, and your own area's docs. Invoke the skills `caveman:caveman` and
`forward-implementation-first:forward-implementation-first` at start (root CLAUDE.md requirement).

## Objective
Native Dreamcast hardware does the work (PVR2, AICA, DMA, Maple/VMU, GD-ROM); the SH-4 runs game logic. Performance is a
primary objective: profile before optimising, record baseline and result, and never claim acceleration because code exists
or a build passes. End-to-end operation with measured numbers is the deliverable.

## Assets: build time only (user directive 2026-12-08)
No runtime texture/audio/model conversion. Every conversion runs in the build pipeline (incremental, deterministic) into
the final in-memory DC format; slimmer DC-native formats are allowed if the game's own calls and its parsing of original
layouts keep working. A runtime miss is a build-coverage bug (dev builds log `<AREA> MISS <id>`), never counted as done.

## Ownership (strict)
- Edit only the files your brief assigns. Read anything.
- The lead agent is the single integration owner of `Makefile`, `tools/gamelink.py`, `tools/mips2c.py`, `tools/mwabi.py`,
  `tools/gccplugin/*`, `src/game/*` (except `src/game/asm_c/` when assigned), `src/platform/dc_mips_rt.c`,
  `src/platform/dc_psmem.c`, `HANDOFF.md`, `PROGRESS.md`, `docs/COMPATIBILITY.md`, `docs/HW_MAP.md`,
  `.gitignore`. Changes needed there: write them as a patch file in your own area
  (`<your dir>/integration.patch`) plus the reason. The lead applies it.
- `src/*.c`, `src/platform/*.c` and every wired module (`src/pvr`, `src/mem`, `src/aica`, `src/movie`, `src/dma`, ...) are
  compiled into every game build: a lead build may start at any moment. Files there hold only complete, tested states.
  Develop changes in copies under your `build-<area>/` dir (or as a patch), then swap them in complete with the tests named. Check with `kos-cc -c` into your build dir.
- New modules: `src/<area>/` (not globbed by the main Makefile until the lead wires it), tests in `tests/<area>/`,
  build output in `build-<area>/` (git-ignored).

## Build and run
- `. ./env.sh` for the toolchain. Never run `make` in the port root and never write to `build/` (the lead's game build;
  an emulator may be reading `build/gdi`). Use your own Makefile in `tests/<area>/` with output in `build-<area>/`.
- Game image for experiments: the newest `build-snap/bN_gdi/disc.gdi` (+ `build-snap/unleashed_bN.elf`), made by
  `tools/gates.sh N` after verified builds. No new build switches: proven paths become defaults. Copy it to your build dir if you need a stable copy during long runs.
  Image directories you no longer need (variant images, old snapshots): `tools/gdi_retire.sh DIR...` (donor pool for the
  next make_gdi), never `rm -rf` or leaving them on disk.
- Emulator: `OUT=build-<area>/run tools/run_flycast.sh <elf|gdi> <fields> [serial-stop-string]` (stock 16 MiB only: RAM32=1 and
  `--ram32` are hard errors; FLYCAST_FULLMMU=1 is the default, =0 is stock Flycast). The script always passes `--opt reicast_emulate_framebuffer=enabled`; never run
  flycast without it. Output: `serial.txt`, `*.png` (look at them), `audio.wav`, `frames.csv`, `stderr.txt`.
  Emulator timings are not real-hardware timings. Label them as emulator numbers, and list what needs physical-DC checks.
- Machine caps: at most 4 emulators and 3 game links machine-wide (run_flycast.sh and memguard.sh queue for slots), nice 10.
  No cloud resources. Gates for a build: `tools/gates.sh N` (lead).
- Memory (7.7 GB laptop; swap-thrash freezes 2026-12-07 and 2026-12-08): run every compile/test/tool command through
  `tools/memguard.sh <MiB> <cmd...>` (e.g. `tools/memguard.sh 1200 make -C tests/<area>`). All port jobs share the
  dcport.slice cap (7 GiB). A whole-game link needs ~1.1 GB and is EXCLUSIVE machine-wide: memguard auto-detects it
  (objs.list, game_r.o, Makefile.game, game.mk, link_game, unleashed.elf) or set `MEMGUARD_EXCL=gamelink`; it waits for
  the lock. Use 1500 MiB for a game link. Do not start game links you do not need (one relink per change batch).
  `tools/run_flycast.sh` already uses memguard and allows 4 emulators machine-wide (it waits for a free slot).

## Git
No state-changing git commands (no commit/add/checkout/stash/reset/branch). The lead commits integrated work.

## Report (final message, concise)
What works end-to-end (files, how verified), measured numbers (baseline -> result, conditions), screenshots/audio/logs
checked, exact integration steps for the lead (patches, Makefile lines, call sites), open issues, and items that need
physical-hardware verification. Also append your measurements to `<your docs file>` so they survive.

## Code-first sprint mode (user directive 2026-12-13; overrides per-change A/B above while active)
Goal unchanged: original game at a stable 30 FPS with audio on stock 16 MiB, with headroom toward 60 (master prompt).
1. Code first. Write optimisations continuously; hand the lead a patch (`build-<stream>/integration*.patch`, reasons in
   its header) as soon as it builds and its existing host check passes. No per-change A/B builds, no micro-benchmarks,
   no exhaustive proofs.
2. Big batches. Every integration build carries all ready changes from all streams (aim for 5+ substantive changes).
   Prefer larger cuts (remove whole layers of cost) over small tweaks; risky changes are welcome.
3. Validation is the regression gate on the batch only: DR (PASS, 0 FAULT; bench.py + symbolize.py from the same run),
   stage 0x12, VMU save->reload, title_bgm. A regression is bisected by stream and the offending change dropped.
4. Unchanged hard rules: stock 16 MiB, no feature/perf switches (the new path is the default; old paths deleted),
   level-agnostic fixes, all conversion at build time, original game behaviour/gameplay/audio preserved.
