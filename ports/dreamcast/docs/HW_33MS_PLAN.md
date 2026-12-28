# 33 ms on a real Dreamcast (plan closed)

**Status (28 Dec 2026):** the port is considered finished at release 52676467f; later releases are bug fixes. The speed goal was not met in every stage: figures (console estimates) and open points are in HANDOFF.md.

The plan of 21 Dec 2026 is closed. State and what is left: HANDOFF.md; finished studies: docs/PERF_STUDIES.md. Full text of the plan: git history (9a988fe64).
The console factor below (x 1.22) is the one of this plan; the "expected" values of the release in HANDOFF.md use x 1.34.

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

\* no window of its own: the mean share, 18 %.  The check is bursty: every third update pays all of it (up to c25; since then one large scene in 31; raw busy at Eggmanland about 69, 80, 94 in turn), so p90 on the photos is too high by more than the mean.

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
The budget at the end of this file uses x 1.22.

**Error:** one photo is one second, played by hand, not paired: single photos -6 to +4 % after the fit; the factor 1.19 +-0.03 (2 standard errors of 7 photos), +-0.05 with the scene match. Clock to update number is good to about 4 updates; shifting the window by up to a second moves the model by 0-3 ms, at Arid Sands GO by up to 8.
**To settle which group:** a console timing of its own (a loop of RAM line fills, one of cached FPU code, one of cached integer code, each against the model); more play photos will not do it.
For next photos: frame skip off in the model run too (a game disc boots with Auto: the first set of windows here showed 33 ms everywhere and was thrown away), and separate `mark=` entries of FLYCAST_CACHESIM with `;`, not `,` as the header of cachesim.cpp says.
