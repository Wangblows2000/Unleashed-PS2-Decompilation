# Rules for later work (bug fixes)

The optimisation period is over (28 December 2026). This file holds what still applies beside `CLAUDE.md` of the repository and `ports/dreamcast/CLAUDE.md`.

- **Assets: build time only** (user, 2026-12-08). No texture, sound or model is converted at run time; the build makes the final in-memory form. A run-time miss
  (`<AREA> MISS <id>` in a dev build's log) is a gap in the build, never counted as done.
- **Fix the cause, for every stage**, not one level or one symptom. A native replacement must give what the translated original gives: extend its host test
  (`make th-*`) with the case that failed.
- **Tests**: `docs/TESTING.md` says which test belongs to which file, and what the gate runs.
- **Emulator**: `OUT=<dir> tools/run_flycast.sh <elf|gdi> <fields> [serial-stop-string]`, stock 16 MiB (`RAM32=1` / `--ram32` are hard errors), framebuffer emulation on (the
  script sets it). Output: `serial.txt`, `*.png`, `audio.wav`, `frames.csv`, `stderr.txt`. Its times are not the console's: name them as emulator figures.
- **Laptop** (7.7 GB, froze more than once): compile, test and tool runs through `tools/memguard.sh <MiB> <cmd>`, a game link with 1,500 MiB and only one at a time,
  at most 2 emulators, little disk traffic. Discs no longer needed: `tools/gdi_retire.sh DIR...` (donors of the next make_gdi).
- **Do not start a build in a tree whose `build/gdi` an emulator is reading.** `src/*.c`, `src/platform/*.c` and the wired modules all go into every game build.
