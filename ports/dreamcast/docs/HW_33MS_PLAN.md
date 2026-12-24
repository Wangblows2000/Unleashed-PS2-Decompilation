# 33 ms on a real Dreamcast: plan (2026-12-21)

**Goal:** every stage runs at 30 fps on a stock, real Dreamcast with clean audio. That means at most 33.3 ms per game update, with frame skip off.

**Where we are (2026-12-24):** stages play on the console. The photos of disc f8850b7ef read 41 to 111 ms an update, with about 8 to 20 ms of test checks in them (tables below). Console discs are now built with `NOSTATS=1`. The calibration factor of the cache model is **x 1.22** (traces of `NOSTATS=1` builds); older x 1.14 and x 1.19 figures are low. (The first console disc, cc29e8dd of 2026-12-21, ran the tutorial at about 1 fps and hung after GO!.)

## Ground truth is the console, not Flycast

Flycast misses five hardware costs:
- **GD-ROM latency.** With `reicast_hle_bios`, reads finish instantly. A real random read takes about 80-250 ms.
- **SH-4 caches.** Flycast charges nothing for misses in the 8 KB instruction cache or the 16 KB operand cache. Our translated code is 2.35x larger than the original and thrashes the instruction cache.
- **PVR render time.** The host GPU renders for free.
- **Interrupt timing.** Real interrupts are level re-asserted and arrive at hardware times.
- **G2 bus FIFO stalls.**

Flycast milliseconds are therefore good only for regression checks and for relative CPU-only changes. No long Flycast benchmarks.

## How we measure

1. **Perf line on every dev disc** (branch hw-diag). It shows:
   - milliseconds per update, average and worst;
   - updates per second;
   - milliseconds per second spent waiting on PVR render, disc, AICA/G2 and code page-ins.

   One photo gives the hardware breakdown for one scene.
2. **On-console bench disc** (hw-bench). The disc replays scripted input from tests/input pads, compiled in at build time. It sweeps act 1 of every stage: load, countdown, about 30 s forward or boost. It ends on a summary table:
   - per stage: average and worst ms, the wait breakdown, and the load time.
   - One user boot and one photo give the numbers for all stages.
3. **Honest Flycast** (hw-disc). Add a GD-ROM seek, rotation and transfer model to the ~/src/flycast fork and make it the default. Calibrate each wait class against console photos. Add a PVR render-time model only if the console shows render waits dominate.

## Budget per update on hardware (33.3 ms)

| Part | Budget |
|---|---|
| CPU game update (logic, Havok, animation, VU1 replacement) | ≤ 20 ms |
| Render submit (TA lists) | ≤ 6 ms. The PVR renders frame N while the CPU builds N+1, so the PVR has up to ~30 ms. |
| Disc in the stage loop | 0. The only exception is the ADX music stream, read ahead in large sequential chunks. |
| Audio on the SH-4 | ≤ 1 ms. AICA does the decoding. |

## Levers, ordered by expected hardware gain per cost

**L1. Take the disc out of the stage loop** (hw-disc).
- At stage entry, preload the stage's working set of cold code and data.
- Keep the page store in RAM, VRAM and AICA RAM (2 MB over G2), never on GD-ROM.
- Expected: about 1 fps becomes CPU-bound.

**L2. Hardware correctness bugs that cost time or hang the game.**
- SH-4 cache coherency (hw-cache):
  - write back the operand cache before any DMA reads RAM;
  - invalidate after GD-ROM or G2 writes to RAM;
  - invalidate the instruction cache after a code page-in or overlay load.
- Interrupt acknowledgement and re-assertion storms; lost wakeups (hw-hang).
- PVR object-pointer and vertex-buffer overflow, and invalid vertices (hw-pvr).

**L3. Cache-aware CPU work.** Flycast can't show these gains; the console measures them.
- **Instruction cache:**
  - lay out hot code contiguously in profile order (the hot/cold split exists);
  - use -Os on warm code;
  - rewrite the top translated functions natively (PERF_RESCUE rules).
- **Operand cache:**
  - `pref` in vertex, VU1 and copy loops;
  - store queues for bulk copies to VRAM and the TA;
  - align hot structures to 32 bytes;
  - consider OCRAM scratch for the VU1-replacement working set.
- **FPU:** `fipr`, `ftrv`, `fsrra` and `fsca` (SH4ZAM) in all transforms; single precision only.

**L4. PVR rendering on hardware** (sized from the render wait on the perf line).
- Cut translucent overdraw: presort, fewer layers, punch-through where alpha is binary.
- Generate mipmaps and VQ at build time, for texture-cache hits and bandwidth.
- Tune object-pointer-buffer sizes.
- Set a polygon and draw-distance budget per stage class. It must be a broad rule, not a per-level patch.
  Draw distance, parked 2026-12-24 (much visual loss for a small gain; hw-drawdist, docs/VU1.md "Draw distance"): course and scenery models within 200 units + 2 radii. Model, ms per update: Dragon Road -19, Windmill Isle -4 (200 + 1 radius: -23 / -10; 100 + 1: -24 / -13); Rooftop Run, Arid Sands and night 0x3C draw nothing past 250 units.

**L5. Audio on hardware.**
- Stream AICA-native ADPCM, with no SH-4 decode.
- Upload over G2 DMA in quiet windows.
- Keep the sound-effect banks resident in AICA RAM.
- Watch the G2 FIFO waits on the perf line.

**L6. Frame pipeline.**
- Overlap CPU work on frame N+1 with the PVR rendering frame N.
- Lock to 30 Hz at the vblank.
- A render-done wait above 0 means the PVR is the bottleneck, so go to L4.

## Console figures of 2026-12-24 (user's photos, bench disc f8850b7ef by its figures; frame skip off)

ms an update, average / p90 of the second in the photo. The 15a figures (2026-12-23) are the nearest moments of the same stage, not paired.

| day stage | 15a | f8850b7ef |
|---|---|---|
| Eggmanland, run | 161 | 99.7 / 123 |
| Adabat, run | 146 | 81.6 / 96, 77.1 / 94 |
| Dragon Road, run | 143 | 82.7 / 108, on the water about 95 / 125 |
| Arid Sands, run | 131 | 110.9 / 147 at GO (85 ms/s of code page-ins, 56 of GD-ROM), 75.9 / 84 at 8 s |
| Rooftop Run, run | ? | 91.6 / 111 |
| Cool Edge, run | 101 | 50.3 / 59, 43.7 / 58, 41.5 / 53 |
| Windmill Isle, run | 134 | 67.4 / 83, with Chip's text 78.6 / 94 |

- PVR waits are 2 to 21 ms a second in play (were 20 to 129): hw-wait holds on the chip.
- No night stage and no PASS2 row photographed yet.
- The title runs 32.9 updates/s and the opening caution screen up to 40 (user). No fault: the game's own wait (func_00500E10, rate at 0x87C32C) asks for 60 Hz on the title and file select, by reading on the caution screen too, and for 30 Hz in play. The user decided on 2026-12-24 that these screens keep the PS2's 60; no 30 Hz lock there.

### These photos were taken with the test checks on (hw-glue, 2026-12-24)

The c18n discs were built without NOSTATS=1 (stream check of one streamed scene in three, parameter check, counters).  Cost in the model: checks and the VU1 program hash per photo window from the runs below;
counters, timer reads and prints 6 +- 1.5 % of the update, from the pairs hi3 / hi3s and hi6 / hi6s at Dragon Road (all together there +10.1 +- 1.7 and +11.6 +- 1.2 ms raw).
**Factor: x 1.22 +- 0.03, not 1.19.**  Both sides had the checks, but the overlay's clock leaves out the parameter check (dc_perf_chk_us) and the model runs had it in (0.9 - 2.7 ms raw).

| photo | U on the photo | without the checks (estimate, +- 3 ms) |
|---|---|---|
| Eggmanland 2.2 s | 99.7 | 79 |
| Adabat 2.2 / 6.1 s | 81.6 / 77.1 | 67 / 64 |
| Arid Sands GO / 8.1 s | 110.9 / 75.9 | 96 / 62 * |
| Dragon Road 4.4 / 8.2 s | 82.7 / 95.1 | 67 / 77 |
| Rooftop Run 1.3 s | 91.6 | 79 |
| Cool Edge 5.1 / 10.9 / 15.0 s | 50.3 / 43.7 / 41.5 | 43 / 34 / 34 * |
| Windmill Isle 10.7 s / Chip's text | 67.4 / 78.6 | 54 / 64 * |

\* no window of its own: the mean share, 18 %.  The check is bursty: every third update pays all of it (raw busy at Eggmanland about 69, 80, 94 in turn), so p90 on the photos is too high by more than the mean.

### Cache model against these photos (hw-calib, 2026-12-24)

*Superseded factor: this fit compared photos with test checks against model runs that also had the parameter check. Use x 1.22 (section above). The raw figures and ratios stay.*

**Result: the model is evenly about 16 % too cheap: x 1.19 (was x 1.14), no cost group stands out, the ranking of table-c18.txt stays.**
Runs: game disc of the same commit (ws-xfer-c18ngame), frame skip poked off, stick forward and X / A as in the bench play, OVERHEAD 4, 200 MHz. Model = the updates that end at the
photo's race clock, as many as the overlay's updates/s. Console CPU = U - P - C (C is 0-3 ms an update except Arid Sands GO, 10.8); D is not taken out (it overlaps).

| photo | U | console CPU | model raw | ratio | issue / latency / I / D | vertices |
|---|---|---|---|---|---|---|
| Eggmanland 2.2 s | 99.7 | 98.7 | 80.5 | 1.23 | 29.4 / 16.4 / 17.5 / 16.7 | 23,600 |
| Adabat 2.2 s | 81.6 | 80.5 | 70.4 | 1.14 | 24.5 / 13.4 / 15.7 / 16.1 | 16,000 |
| Adabat 6.1 s | 77.1 | 75.6 | 64.9 | 1.17 | 22.7 / 12.4 / 14.4 / 14.8 | 14,900 |
| Arid Sands 0.6 s | 110.9 | 99.5 | 85.4 | 1.17 | 30.6 / 15.5 / 18.6 / 19.5 | 16,300 |
| Dragon Road 4.4 s | 82.7 | 81.9 | 64.8 | 1.26 | 22.9 / 12.6 / 14.6 / 14.1 | 16,500 |
| Rooftop Run 1.3 s | 91.6 | 88.5 | 75.0 | 1.18 | 25.9 / 13.3 / 18.4 / 16.7 | 13,600 |
| Cool Edge 5.1 s | 50.3 | 49.7 | 41.1 | 1.21 | 15.0 / 8.0 / 9.3 / 8.4 | 7,900 |
| *not in the fit, later than 7 s:* | | | | | | |
| Arid Sands 8.1 s | 75.9 | 75.0 | 57.7 | 1.30 | model has 4,600 vertices, another view | |
| Dragon Road 8.2 s | 95.1 | 93.5 | 67.1 | 1.39 | photo on the water, model on the bridge | |
| Cool Edge 10.9 / 15.0 s | 43.7 / 41.5 | 43.0 / 41.0 | 52.4 / 51.5 | 0.82 / 0.80 | 17-18,000 vertices | |
| Windmill Isle 10.7 s | 67.4 | 66.5 | 56.4 | 1.18 | 20.3 / 10.8 / 12.7 / 12.0 | 14,700 |

The user's path and the pad's drift apart, so the 7 s limit was set (after a first look at the ratios) and the late rows only show what an unmatched scene does (0.80 to 1.39). All 11 or 12 rows together carry no constant (rms 19 %).

**Fit, 7 photos, one constant each** (rms; range when one photo is left out): uniform 1.19 (3.5 %; 1.18-1.20) | latency x 2.0 (3.1 %) | 0.85 ms per 1000 vertices (3.2 %) | issue x 1.54 (3.3 %) | I x 1.85 (3.5 %) | I + D x 1.43 (3.7 %) | D x 1.86 (4.0 %) |
fixed +12 ms (4.9 %) | old x 1.14 (5.3 %, 4 % low on average). The shares of the groups hardly differ between stages (I 22-25 %, D 21-23 %, latency 18-20 %, issue 35-37 %), so the photos cannot tell the variants apart: use the uniform factor, a second constant is not carried.

**What the gap (8 to 17 ms) is not** (model counters, an update):
- Uncached, store queue, VRAM and sound accesses: 0.4-1.2 ms in all. They would have to be 10 to 40 times too cheap.
- DMA to the TA: 430-750 KB, at most about 2 ms of the memory bus if the CPU waited for all of it (estimate). Sound DMA: 3-4 KB. UTLB misses: about 500; 0.1-0.2 ms at 50 cycles each (estimate).
- Page-ins (C): 0 in Eggmanland and in Dragon Road 4.4 s, the two rows with the largest ratio.
- So it lies in what every instruction pays: line fills, FPU / register latency, issue. Same open point as on 12-22.

**Eggmanland's 99.7 against "75 to 86"** was mostly not the cost model: table-c18's EGB is another build and pad (raw 65 at the same clock, 68 on average); the matched run gives 80.5 raw, 96 with x 1.19. What remains is 3 %.

**Ranking of table-c18.txt:** all figures + 4 % (sums DR 68, EGB 79, CHNn 70, M60 53, TUT 50). With each variant above in place of the uniform factor the first seven groups keep their order (strips, GS state / TA lists, game other, draw prep, physics, VU1 kernels, DMA chain);
only the 8th and 9th (animation, KOS / interrupts) change places with I x 1.85. No group moves by more than 1 ms.

**Error:** one photo is one second, played by hand, not paired: single photos -6 to +4 % after the fit; the factor 1.19 +-0.03 (2 standard errors of 7 photos), +-0.05 with the scene match. Clock to update number is good to about 4 updates; shifting the window by up to a second moves the model by 0-3 ms, at Arid Sands GO by up to 8.
**To settle which group:** a console timing of its own (a loop of RAM line fills, one of cached FPU code, one of cached integer code, each against the model); more play photos will not do it.
For next photos: frame skip off in the model run too (a game disc boots with Auto: the first set of windows here showed 33 ms everywhere and was thrown away), and separate `mark=` entries of FLYCAST_CACHESIM with `;`, not `,` as the header of cachesim.cpp says.

## Waits for the PVR (hw-pwait, 2026-12-23; estimates, console photos of disc 15a)

About 8.4 ms an update in play (Dragon Road, Eggmanland day), on top of the CPU time. The bench table now splits them (TA, rend, flip, upl).

| what | cost | state |
|---|---|---|
| TA DMA of the spills, waited for only for order | 3 to 8 ms | the CPU goes on (docs/PVR.md); 0.7 to 1.8 ms of it come back as bus time |
| **copy of the finished picture to the display** (a second scene) | 4 ms of PVR time a picture, 11 at worst | open, next candidate: draw the last scene straight into the display buffer where nothing reads the capture |
| end of the render before | grows as the CPU part shrinks: the next first spill comes earlier (docs/PERF_LEDGER.md, hw-wait) | closed: the picture ends with its DMA chain, the PVR draws during the game's logic (docs/PVR.md) |
| vertical blank | affects the copy only | open |

**Fill, once the CPU is there** (`tools/prof/pvr_fill.c` x 1.25, ms of PVR time a picture): tutorial 16, Dragon Road 13 to 24, night 0x3C 15, **title 40, 0x4E battle 53 (with
cuts)**. The last two are over 33 ms on the PVR alone, whatever the CPU does.

## Process rules (time and tokens)

- **Builds and runs:** all on the Steam Deck (tools/deck/deck.sh). The laptop only does light work.
- **Per-build check:** boot to the tutorial (vis_chip_tut.pad) plus one short stage segment, on the Deck, for regressions only.
- **Console discs:** every finished patch is merged into one integration build. A build goes to the console only when it carries at least 5 large patches (user rule, 2026-12-21). The hang screen and perf line ship in every build, so one photo still points at the patch that broke something.
- **Agents:**
  - Sonnet for builds, measurements and mechanical work;
  - Opus at high effort only for the hard root causes (cache coherency, interrupts and hangs, paging architecture, PVR hardware behaviour);
  - every fix to interrupt, DMA or wait code is reviewed adversarially before it ships.
- **Fix rule:** no timeouts or watchdogs that change behaviour (429b3eca broke the console boot). Fixes go to the root cause, broadly, per bug class.

## Milestones (console numbers)

- **M1:** no hang from boot through the story start, the tutorial and the first stage. The UI is sharp.
- **M2:** the disc wait is 0 in stages, and every stage is at or under 100 ms per update.
- **M3:** every stage is at or under 50 ms per update.
- **M4:** every stage is at or under 33.3 ms per update, with clean audio.

### Console results

| Date | Disc | Result (user report) |
|---|---|---|
| 2026-12-21 | cc29e8dd | about 1 fps in the tutorial, hang after GO!, blue band, streaks |
| 2026-12-22 | morning disc (build 13, 623e9018; the user did not name the disc) | no crash, no visual bugs; tutorial 5.9 to 10.9 fps, Chip cutscene 19.9, title 17.9. Frame Skip was Off (user confirmed), so these are true drawn updates: tutorial 92 to 170 ms, Chip 50, title 56. Not stated: whether Dragon Road or a night stage was played. M1 reached as far as the tutorial. |
| 2026-12-22 13:40 | bench disc b3ae3c91 (older than hw-fill, hw-shards2, hw-upload2), 20 photos | "audio is perfect". Image repeats sideways for about a second (Arid Sands, Rooftop Run); draw-order faults. Figures below. |

Bench disc, read off the photos (U avg / worst ms per update; P, D, C = ms per second; H = us per update for the line itself):

| Stage, moment | U | /s | P | D | C |
|---|---|---|---|---|---|
| Windmill Isle, countdown / GO! / 1.5 s | 94/96, 179/182, 187/239 | 10.9, 4.9, 4.9 | 16, 33, 36 | 12, 12, 35 | 0, 0, 57 |
| Tutorial, Chip prompt opening | 188/188 | 0.9 | 12 | 118 | 529 |
| Dragon Road, title card / countdown / GO! / 2.4 s | 102/115, 218/227, 259/276, 237/250 | 9.9, 4.9, 3.9, 3.9 | 11, 34, 33, 30 | 12, 12, 59, 0 | 0, 0, 95, 1 |
| Arid Sands, title card / countdown / GO! | 154/161, 184/188, 217(first digit cut off)/225 | 5.9, 5.9, 4.9 | 60, 27, 29 | 12, 13, 15 | 134, 88, 128 |
| Rooftop Run, title card / 2.0 s | 103/114, 224/241 | 9.9, 3.9 | 11, 26 | 28, 140 | 24, 267 |
| Cool Edge, countdown / GO! / 3.9 s / 4.7 s | 90/96, 140/157, 123/155, 109/119 | 10.9, 6.9, 7.9, 8.9 | 243, 36, 25, 35 | 0, 12, 40, 14 | 0, 25, 66, 0 |
| Loading screen | 33/35 | 29.9 | 171 | 0 | 0 |

- In play the PVR wait is 25 to 36 ms per SECOND: the CPU is the limit, not fill.
- Code paging (C / updates per second): Rooftop Run about 68 ms per update, Arid Sands 15 to 26, the Chip prompt most of its second.
- Dragon Road is 16 to 39 % slower than the cost model's 187 ms.
- Sideways repeat: each copy is 1.25 x the one before = 640 / 512: the 512 wide back buffer read back from its own capture. Same buffer mix-up as a0ecf67f1 (hw-upload2); to be proved.

## Budget, 2026-12-24 (estimates, about +-10 %; model fitted to console photos of 12-22, not a console measurement)

ms an update, frame skip off:

| | Dragon Road | Eggmanland | Chun-nan | night fight | tutorial |
|---|---|---|---|---|---|
| busy now | 68.5 | 75.0 | 64.4 | ~91 | 48 |
| after all pending streams | 61 | 63 | 58 | ~84 | 43 |
| plus shorter draw distance (80 + 0.8 r), no particles | ~56 | ~54 | - | - | - |

- About 25 ms in Dragon Road and Eggmanland is not drawing (game logic, physics, HUD, sound, system, paging). Those groups were searched
  and closed as flat tails (docs/PERF_LEDGER.md: hw-snd3, hw-prep3; hw-other: 743-779 functions, the top 15 are 2-3 ms).
- No list of known cuts reaches 33 ms in Dragon Road or Eggmanland. The tutorial is the only scene of the five within reach.
- hw-wait removes 16-18 ms of waiting in the model on top of this table; the console's own waits were 6-18 ms an update (bench 15a).
- Next check: console photos of the first bench disc with hw-wait.
