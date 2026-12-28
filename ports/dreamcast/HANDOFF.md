# Handoff (28 December 2026)

State: release `52676467f` (game) and `a83a79dfd` (diagnostic), 28 Dec, tested in the emulator only; 40 ms is NOT reached in every stage and boss. Verdict 28 December, 14:05: all 27 stages and bosses ran in the emulator without a crash, about 20 seconds each. Not run: whole stages to the goal apart from the first tutorial section, the towns, and a real console.

## Release
| | |
|---|---|
| Commit | game `52676467f88206d976612bb36a975345363c1f66` (`hw-c29`), diagnostic `a83a79dfdd1bb0e16c2a8e0fc79e7081110288ce` (`hw-c29-bench`); asset pack `pk29d`, sha1 `4a61bf775b13917861eedc871d78d5ce50460f74` |
| Game disc | `SonicUnleashedDC-1228-52676467f` (real movies), track03 sha1 61e26951dd1f23ff001ea7bb1ac3ab744d5ed89d |
| Diagnostic disc | `SonicUnleashedDC-1228-bench-a83a79dfd`, track03 sha1 1640d7e4d3193b5dc4fb742895052fdae5772e57 |

## Speed on the console (ms per game update, frame skip off)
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

Title: drawing cut from about 32 to 11 ms by count; menu probably 60 fps, Options and the sky crossfade about 45, the light burst before the logo about 30 for 1-3 s. Model on estimated console times, never measured on a console; 17.9 fps was measured on 22 December. Picture slightly sharper, 1 px to the right. If the title hangs on a console, `863070b27` is the fallback.
Music gap at a battle's start and in the Dragon Road night jingle (1.1 s and 0.4 s) repaired: gone in the emulator.

## Changed in this release (batches A `hw-c28` and B `hw-c29`, since `863070b27`)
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
- A half-second stop at the first enemies of 0x48 (Shamar night) and 0.3 to 0.6 s at the first crate broken; both repairs are written for the next build.
- To ask at the next console look: do Moray, Keeper and the small night enemies shine or are they flat-coloured; is the Apotos crash still there.
- Over 40 ms: Adabat night, late Dragon Road day, the nine bosses; Dragon Road night and late Adabat day can be just over. Over 33 ms: nearly all of the rows above.

## Hard rules
Stock 16 MiB only. No new build switches. Conversion at build time. Stability before speed.
Laptop: heavy jobs through `tools/memguard.sh`, at most 2 emulators; big runs on the Steam Deck (`tools/deck/deck.sh`).
