# Rules for workstream agents (Dreamcast port)

Read once: `/home/wobbles/Desktop/unleashedps2/repo/CLAUDE.md` (root rules), `ports/dreamcast/CLAUDE.md` (architecture),
`docs/HW_MAP.md` (hardware ledger), this file, and your own area's docs. Invoke the skills `caveman:caveman` and
`forward-implementation-first:forward-implementation-first` at start (root CLAUDE.md requirement).

## Objective
Native Dreamcast hardware does the work (PVR2, AICA, DMA, Maple/VMU, GD-ROM); the SH-4 runs game logic. Performance is a
primary objective: profile before optimising, record baseline and result, and never claim acceleration because code exists
or a build passes. End-to-end operation with measured numbers is the deliverable.

## Ownership (strict)
- Edit only the files your brief assigns. Read anything.
- The lead agent is the single integration owner of `Makefile`, `tools/gamelink.py`, `tools/mips2c.py`, `tools/mwabi.py`,
  `tools/gccplugin/*`, `src/game/*` (except `src/game/asm_c/` when assigned), `src/platform/dc_mips_rt.c`,
  `src/platform/dc_psmem.c`, `HANDOFF.md`, `PROGRESS.md`, `docs/COMPATIBILITY.md`, `docs/HW_MAP.md`,
  `docs/WORKSTREAMS.md`, `docs/PERF.md`, `.gitignore`. Changes needed there: write them as a patch file in your own area
  (`<your dir>/integration.patch`) plus the reason. The lead applies it.
- `src/*.c` and `src/platform/*.c` are compiled into every game build. If you own one, it must compile at every save.
  Develop larger changes in your own module directory, then swap them in complete. Check with `kos-cc -c` into your build dir.
- New modules: `src/<area>/` (not globbed by the main Makefile until the lead wires it), tests in `tests/<area>/`,
  build output in `build-<area>/` (git-ignored).

## Build and run
- `. ./env.sh` for the toolchain. Never run `make` in the port root and never write to `build/` (the lead's game build;
  an emulator may be reading `build/gdi`). Use your own Makefile in `tests/<area>/` with output in `build-<area>/`.
- Game image for experiments: `build-snap/gdi/disc.gdi` (+ `build-snap/unleashed.elf`), refreshed by the lead after
  verified builds. Copy it to your build dir if you need a stable copy during long runs.
- Emulator: `OUT=build-<area>/run tools/run_flycast.sh <elf|gdi> <fields> [serial-stop-string]` (RAM32=1 for the 32 MiB
  dev mode the game currently needs). The script always passes `--opt reicast_emulate_framebuffer=enabled`; never run
  flycast without it. Output: `serial.txt`, `*.png` (look at them), `audio.wav`, `frames.csv`, `stderr.txt`.
  Emulator timings are not real-hardware timings. Label them as emulator numbers, and list what needs physical-DC checks.
- At most 2 parallel compile jobs and one emulator instance at a time per agent. No cloud resources.
- Memory (7.6 GB laptop; 2026-12-07 swap-thrash freeze): run every compile/test/tool command through
  `tools/memguard.sh <MiB> <cmd...>` (e.g. `tools/memguard.sh 1200 make -C tests/<area>`). It caps the job and shares the
  dcport.slice cap (5.6 GB) with all port jobs, so a runaway gets OOM-killed instead of freezing the machine.
  `tools/run_flycast.sh` already does this and allows 2 emulators machine-wide (it waits for a free slot).

## Git
No state-changing git commands (no commit/add/checkout/stash/reset/branch). The lead commits integrated work.

## Report (final message, concise)
What works end-to-end (files, how verified), measured numbers (baseline -> result, conditions), screenshots/audio/logs
checked, exact integration steps for the lead (patches, Makefile lines, call sites), open issues, and items that need
physical-hardware verification. Also append your measurements to `<your docs file>` so they survive.
