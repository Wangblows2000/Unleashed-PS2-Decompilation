# NN mesh registry (dc_nnmesh.c): handover, 2026-12-20, ws-render

Worktree: /home/wobbles/Desktop/unleashedps2/repo/.claude/worktrees/ws-render (branch ws-render, tex-b57 104986a2 merged).
Commits: 6533866d (refusal memory, no signature on a known registration, sd_try counter), 4e7a58c6 (frequency admission).

## What was found (b196p)
- "9 % hit rate" is no key mismatch: `miss` counts every VIF1 packet. Of 84,035 mesh registrations 49,464 ran from the table.
- Cost = refusals: pool full (58 packets, 1,792 / 1,792 entries); 30,213 refusals each ran a full code parse (nm_parse 2.7 %).
  The refused-packet memory had 16 direct-mapped slots.

## Done
- 6533866d: refused packets kept with their batch count (512 entries, +4 KiB), parsed again only when nm_fits says a way and
  pool room exist; known-packet registration = way probe + stamp (the lookup still checks the signature);
  `dc_sd_try_calls` (one DC_STAT line in dc_vu1.c sd_try) and a second `nnmesh:` line (refused set, parse-free refusals).
- 4e7a58c6: draw-frequency admission (nm_use / nm_ruse, halved every NM_HOT; a refused packet drawn > 2x as often as a table
  packet takes its place). Reason: rn1 below served fewer draws than b196p.
- Host: tests/vu1/nnmesh_reg PASS (steady overload: 0 refusal parses, was 2,280 of 3,200; frequency case 215 -> 344 of 600
  draws from the table); tests/vu1/nntest.sh registered path == VIF1 loop on 7 corpora, both pool sizes, for both commits
  (negative controls NEG=1 not rerun). kos-cc -Wall -Werror clean; BSS 38.3 KiB.

## Measured (Deck, PROF=1, dr_xl.pad)
- rn1 = 6533866d only. rn1dr 60-update ranges: 58.9 75.2 178.9 175.6 184.8 212.8 201.2 191.9 ms (mean 159.9).
  b196p (18a6791d, not the same base): 58.3 79.9 184.5 181.4 199.2 226.1 211.1 197.1. Ranges 120-480: 190.9 vs 199.9.
  The proper "before" is b197p (lead, int-b196 tree): not compared yet.
- rn1dr nnmesh: registered 83,020, parsed 129, refused with a parse 509 (was 30,213), 10,851 without; hit 33,677 packets /
  719,549 batches (b196p 49,464 / 825,148: FEWER, hence 4e7a58c6); refused set 85 packets / 2,346 batches, so DR's working
  set is about 4,140 batch entries against a pool of 1,792; sd_try calls 1,244,489.
- rn1dr ended rc 1: FAULT pc 4002aa94 (func_000D57A0, game heap free) pr 8c073b5a (do_free, dc_heaprel.c:181) tea 0x14 at
  about u 540 after stage start. b196p faulted near the same update at another pc. Not shown to be the registry's (it
  writes no game memory); check whether b197p has it.
- Memory: `psmem: KOS low-water 103 KiB free (reserve 512 KiB)` in rn1dr: already under the reserve.

## In flight on the Deck (ws-render Deck tree)
- rn1s3c: stage 0x3C run of build rn1 (st3C.pad, --out build-deck-run/rn1s3c), running when this was written.
- Nothing else queued. build/gdi there is rn1: do not start a build before rn1s3c ends.

## Next steps
1. Read rn1s3c (bench.py, nnmesh lines); compare with b197's 0x3C run.
2. Build 4e7a58c6 (`deck.sh build rn2 gdi PROF=1`), run DR dr_xl + 0x3C; expect more table batches than rn1 / b196p.
3. Pool variant the lead asked for: NM_POOL 3584, NM_SETS 32 (+32 KiB BSS; unit test passes with those values, 232 of 400
   packets instead of 115). Given the 103 KiB low-water it needs the lead's decision; measure as rn3 only after rn2.
4. If rn2 does not beat b197p on both stages: remove the registry (hooks A-D in dc_ps2hw.c, dc_vu1.c, dc_sd.c,
   dc_heaprel.c, dc_heapcfg.c, the GAME_WRAPS line, dc_nnmesh.c/.h, tests), no switch.
5. docs/VU1.md "NN mesh registry" and docs/COMPATIBILITY.md are not updated for these two commits yet.
Deck leftovers to delete when superseded: rsk1, rsk1dr, rn1, rn1dr, rn1s3c (build-deck-run/ in the ws-render Deck tree).
