# Handoff (2026-12-24, night)

Goal: 33.3 ms per game update in every stage on a stock, real 16 MiB Dreamcast, clean audio, frame skip off.
Plan: docs/HW_33MS_PLAN.md. Not reached: console photos read 41 to 111 ms with test checks in, about 34 to 96 ms without
(estimate). Old notes (release b169 to console build 13, hardware boot fixes): end of PROGRESS.md.

## Branches (Dreamcast work is pushed only to `dreamcast-port`; `main` is the PS2 baseline)
- `hw-c18` 0ae127911 = disc c18v (`NOSTATS=1`), the tested fallback. Holds code order, hw-pin, hw-raise, hw-cut, hw-vc,
  hw-quad, hw-far2d.
- `hw-c19-disc` / `hw-c18` 1fd5a3342 = the discs of 2026-12-25, 01:00 (tag c19x; `hw-c19` 7078e820a + two lines of the code
  order list). In it since c18v: hw-afsx, hw-proxy, hw-nearskin, hw-hot, three VU0 translation fixes, hw-boss, hw-pgo2,
  hw-pins, hw-small, hw-critick, hw-sweep, hw-setup. A later relink with a new order list has the tag c19y (log).
- `hw-c20` = the next batch (hw-tex2, hw-prep4, hw-sys3, hw-opb2, hw-critick2, hw-solver, new order list), built on the laptop.
- Parked: hw-lod2 (shorter draw distance: far enough to show the SEA headland cliff, nothing beyond), hw-occ
  (small gain). The log says which parked work was taken up again.

## Log
`/media/wobbles/MAINSTORAGE/dcport/coord_state.md` (merged, parked, rejected, who runs what). Ledger: docs/PERF_LEDGER.md.
Scripts of 2026-12-24: `/media/wobbles/MAINSTORAGE/dcport/scripts-1224/` (`final2.sh TAG`, `results.sh`, `deliver.sh TAG HASH`,
`chain.sh`, `chain2.sh` = build + save + tests on the Deck itself, `README20.txt`). `/tmp` and `/dev/shm` are lost at power off.

## Build the two console discs (from `ports/dreamcast`, on the Steam Deck)
```
tools/deck/deck.sh build NAMEbench BENCH=1 NOSTATS=1 gdi    # diagnostic disc: plays 14 stages, ends with a table
tools/deck/deck.sh wait NAMEbench                           # then on the Deck move build/gdi to build-snap/NAMEbench/gdi
DECK_NOSYNC=1 tools/deck/deck.sh build NAMEgame MOVIES=1 NOSTATS=1 gdi    # game disc, real movies
```
- Never leave out `NOSTATS=1`: discs before the night of 2026-12-24 carried test checks of 8 to 20 ms an update.
- Both builds write `build/gdi`: move the first away before the second. `final2.sh` does all of this and starts the tests.
- Local build: `. ./env.sh && tools/memguard.sh 4200 env MEMGUARD_EXCL=gamelink make -j6 gdi` -> `build/gdi/disc.gdi`.
  Release: `make dist` / `make dist-cdi`.

## Test (emulator; docs/TESTING.md)
- `python3 tools/input/run_script.py PAD build/gdi/disc.gdi --out build-deck-run/TAG --wall 14000`
- Pads: tests/stage/dragon_road_a1.pad; tests/input/game/{vis_chip_tut,story_pause,title_menu,story_tutorial_clear_b}.pad;
  tests/input/bench/bench_wait.pad on the diagnostic disc (`--until-serial 'BENCH| DONE'`). Gate: `tools/gates.sh N`.
- Guard lines do not print in `NOSTATS=1` discs: run the pads on a build without it too.
- Flycast milliseconds are for regression checks only. Cache model: factor x 1.22 +-0.03 to console ms (`NOSTATS=1` traces).

## Open
- Console results for tonight's discs (the disc README lists what to photograph): bench table with its `PASS2` row, perf
  line in tutorial / Dragon Road / Eggmanland, night radar, VMU save and load, any HANG or FATAL screen.
- No night stage and no `PASS2` row has been photographed yet.
- Repack of thin code pages (planned tool `tests/mem/coldfit.py`, not on hw-c19 yet; needs block logs of all stages).
- hw-sys3 (IRQ dispatcher, PVR DMA start): reviewed by reading, first on the c20 disc; a hang there shows only on a console.
- Where the next ms are: last section of docs/HW_33MS_PLAN.md (budget per stage, ranked list).
- Running streams on 2026-12-24 (hw-tight, hw-sys, hw-skin2, hw-tex2, hw-opb2 and others): state in the log.

## Hard rules
- Stock 16 MiB only. No new build switches; proven paths are the defaults. All conversion at build time.
- Real hardware is the truth; stability before speed. Any measured gain counts if nothing regresses badly.
- Caps: 4 emulators, 4 game links (`tools/memguard.sh`, dcport.slice 7 GiB). Never search from `/`.
