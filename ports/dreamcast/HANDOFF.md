# Handoff (28 December 2026)

State: release `26a47a108` (game), 28 Dec, delivered 15:35, tested in the emulator only. It is `52676467f` with the crash in the menu repaired and the counter line off. The user has halted optimisation and counts the game as done; 40 ms is NOT reached in every stage and boss. All 27 stages and bosses ran in the emulator without a crash, about 20 seconds each; title 10 minutes with film and all menus; title to stage and back, pause menu, save and continue. Not run: a real console, whole stages to the goal apart from the first tutorial section, the towns, the world map.

## Release
| | |
|---|---|
| Commit | game `26a47a108a20567eafa37387e778f1cc08d3522b` (`hw-c30a`), diagnostic `a83a79dfdd1bb0e16c2a8e0fc79e7081110288ce` (`hw-c29-bench`); asset pack `pk29d`, sha1 `4a61bf775b13917861eedc871d78d5ce50460f74` |
| Game disc | `SonicUnleashedDC-1228-26a47a108` (real movies), track03 sha1 e6125c9fe14691e2e806c17af459790a57fba675 |
| Do not use | `52676467f` crashed in the menu on the console; `863070b27` and the diagnostic disc `a83a79dfd` have the same fault |
| Diagnostic disc | `SonicUnleashedDC-1228-bench-a83a79dfd`, track03 sha1 1640d7e4d3193b5dc4fb742895052fdae5772e57 |

## The crash in the menu (console, 28 Dec) and its repair
The hook that answers accesses to PS2 hardware registers read the opcode of the faulting instruction inside the exception. On the SH-4 code goes on running from the
instruction TLB after the page's data entry was replaced, so this read could miss again: a double fault. Now the hook only notes the access and the thread answers it
(`dc_vm_defer`, `src/mem/dc_vmem.h`). Flycast never shows the fault in the game; `tests/mem/hwtraptest.c` forces it: red with the old hook, green with the new. No run on a console yet.
The counter line at the top of the picture is drawn on `BENCH=1` discs only; the crash report still shows its last figures.

## Speed on the console (ms per game update; every update is drawn)
| Stage or boss | console 27 Dec | expected now (estimate) |
|---|---|---|
| Adabat night (0x4E) | 89 | 52 to 53 |
| Dragon Road day, start (0x18) | 51 (stage average) | about 31 or more |
| Dragon Road day, late |  | 42 to 50 |
| Dragon Road night (0x42) | 50 | 39 to 45 |
| Adabat day, late (0x24) | 49 (stage average) | 38 to 45 |
| Eggmanland day (0x2A) | 54 | about 34 or more |
| Spagonia night (0x3C) |  | about 29 or more |
| Boss: Lancer, Raybird | not measured | 48 to 52 |
| Boss: Phoenix | not measured | 47 to 49 |
| Boss: Moray, Beetle | not measured | 41 to 46 |
| Boss: Dark Gaia 2, Keeper | not measured | 42 to 45 |
| Boss: Gaia 1, Dragoon | not measured | 41 to 45 |
| The other stages of the sweep | 33 to 44 | not shown by the emulator (30 pictures limit) |


"Expected" values are estimates from one emulator run of 20 to 30 s per row: work time x 1.34 (lower) to update time x 1.34 (upper). NOT measured on a Dreamcast. Each boss figure covers only the first 21 s of the fight; late phases were not measured. The notes of the disc `863070b27` used about 1.2 and were too low.

Target 33 ms; accepted up to 40 ms.
40 ms is NOT reached in Adabat night, late Dragon Road day and all nine bosses (estimates; the console has the last word). Console times come from the diagnostic disc (`docs/STAGE_BENCH.md`, `docs/HW_DIAG.md`).

Title: drawing cut from about 32 to 11 ms by count; menu probably 60 fps, Options and the sky crossfade about 45, the light burst before the logo about 30 for 1-3 s. Model on estimated console times, never measured on a console; 17.9 fps was measured on 22 December. Picture slightly sharper, 1 px to the right.
Music gap at a battle's start and in the Dragon Road night jingle (1.1 s and 0.4 s) repaired: gone in the emulator.

## Changed by batches A `hw-c28` and B `hw-c29` (`52676467f`, since `863070b27`)
Gains are not measured on a console. To take one patch out: `git revert -m 1 <merge>` (order and conflicts: the batch list kept outside the repository).

| Area | What | Merges |
|---|---|---|
| Course | one-run drawing of meshes that differ only in texture, meshes ordered by state, faster state headers, work near the camera | 562be38c1, c2fc89152, 77ee3b0bc, dca2f1919, 41c9f38d6 |
| Strips and packets | list-end handling, ball strips, material packets | 89aa5e2f7, 801cb0042, 84b82903a |
| Rings | ring rows; far small rings drawn simpler | 9a4707eea, dc3137507 |
| Skinned figures | two-layer skinning, light | 134bb8c79 (+38ebd82df), 167008739 |
| Bosses | Raybird, Dragoon, Gaia 1 layers baked at build time; Raybird lit set-up; shots | 6b3ca4dd5, ac60a5221, b2b2fcccc, 8490610e5 |
| Enemies, objects, platforms | resting and far objects run less often | eeca93df8, 7b1496d1d, 7858bc92f, ec5fbf01f, f03f861c5 |
| Loading | first-use pages, order of code and blocks | 628e8f9d5, 340e44207, 13a6618df, 0112f18f1, 1868783a8 |
| Hidden geometry | larger hidden table for 0x18 (the new 0x07 table is left out) | 004a06682 |
| Title | fewer and cheaper layers on the title screen (console path never run) | 7173e779d and later |

`strm_reg` is off (`71c46a46c`); it needs a console row before it comes back.
Diagnostic disc only (`hw-c29-bench`): `hw-tailq` (no CPU wait at list end), `hw-sqstrip` (triangles written past the cache); how to read their columns is in the disc's README.

## Branch
Dreamcast work is pushed only to `dreamcast-port`; `main` is the PS2 baseline.

## Build and test
`CLAUDE.md` (build), `docs/TESTING.md` (tests). Each console disc: `NOSTATS=1`.

## Open
- A short stop can still come when a battle starts (first-use reads ordered in this release, not measured on a console).
- Heavy slowdown late in a stage (0.5 to 7 pictures a second, console, 27 Dec): one cause repaired (code read again after a fall; emulator only); not shown on a console.
- The Apotos crash on the game disc (a99b0f7dd): cause not found, never reproduced; two faults that fit were repaired.
- 0x58: the big sphere is plain green.
- Short stops while the disc is read: 0.9 s at the first fight of 0x48 (Shamar night; once, in one test), about half a second at the first crate broken.
- A load may take up to a minute before the game calls it a hang.
- Open risks found in the review of the crash repair, none seen in a run:
  - `vblank_irq` (dc_ps2k_intc.c) writes the game's vsync flag and csr inside the interrupt; if they lay in a page that is not mapped, that would be a double fault too.
  - A thread ended while its page fault is being served keeps its entry of the 8 in `dc_vmem.c` (`NFAULT`); eight of them stop the game with "too many concurrent page faults".
  - The `FPUDETECT` handler (`src/fpu/dc_fpu_ee.c`, dev builds only, not in a release) reads the opcode in the exception, as the old hook did.
- For the next bug-fix build: `64e3ca623` (`hw-trapreview`): a wild jump into the register range is reported instead of run; more cases in hwtraptest.
- To ask at the next console look: do Moray, Keeper and the small night enemies shine or are they flat-coloured; is the Apotos crash still there.
- Over 40 ms: Adabat night, late Dragon Road day, the nine bosses; Dragon Road night and late Adabat day can be just over. Over 33 ms: nearly all of the rows above.

## Tried or written, not in the release
`hw-firstev2` (`3cd3c59a0`, order of the first-use code pages) was run against the stops above: better in 0x48 and on the way through 0x24, worse at the crates of 0x30 (39 -> 48) and in 0x12
(14 -> 38), so it was left out. `hw-lead30` (`b38e17e86`, opaque background layers in the opaque list) and `hw-title-sets` (`a60dcf879`, two large buffer sets for the title) were never
tested on their own and are left out; the title one needs a console run.

## Hard rules
Stock 16 MiB only. No new build switches. Conversion at build time. Stability before speed.
Laptop: heavy jobs through `tools/memguard.sh`, at most 2 emulators; big runs on the Steam Deck (`tools/deck/deck.sh`).
