# Console diagnostics disc: reading a photo

Written for disc cc29e8dd (2026-12-21); the perf line and the hang report are in every later disc, also in `NOSTATS=1` builds. Console discs are built with `NOSTATS=1` (discs without it cost 8 to 20 ms an update). Photograph the whole screen, sharp and straight.

## Perf line (top left, always on)

    U33.4/61 29.9/s F4.1/8 P120 D15 A3 C40 R11 X0 H250

Values cover the last second (longer, up to 5 s, if no game update landed in it).

| field | meaning |
|---|---|
| U a/w | ms per game update: average / worst (`-`: no update, e.g. a movie) |
| /s | game updates per second |
| F | new pictures shown per second, then after `/` the frame skip at that moment: one picture in so many updates (`/1`: every update is drawn; discs before 27 Dec 2026 do not show it). With Frame Skip Auto (default) it is far below the updates per second; the drawn frame's own time is near U's worst value |
| P | ms per second waiting on the PVR (render wait, TA / texture DMA) |
| D | ms per second the GD-ROM drive was busy |
| A | ms per second on AICA / G2 (sound RAM copies and DMA waits) |
| C | ms per second in code page-ins (includes their disc reads, also counted in D) |
| T | PVR render timeouts since boot; only shown once there was one |
| K | n/m: n scenes not rendered because the TA ran out of room; the last picture stayed. m, a sum over all of them: 8 object pointers past their limit (SB_ISTERR bit 3), 4 vertices (bit 2), 1 / 2 the TA's position of the pointers / vertices behind the limit, 16: 32 scenes had a bit although the positions said there was room, the bits are not heeded any more, 32: large objects were left out of later scenes so that they fit. Only shown once there was one |
| R | revision of the console's system bus chip (Holly), always the same on one console: 8 = 2.2, 9 = 2.3, 10 = 2.4 / 2.41, 11 = 2.42. **8 or 9 (10 in part): the chip itself can show and even store wrong texture data** (its maker's bug list, no. 28; VQ textures most), no program can prevent it. 11: ruled out |
| X | faults in video memory (VRAM) since boot, see below |
| Q | store-queue bursts to the graphics chip that found its FIFO not empty and waited, since boot; only shown once there was one. Not a fault |
| N | textures lost since boot for want of VRAM or palette units (the draw is left out: a hole), and blocks freed too early; only shown once there was one |
| H | microseconds the line itself costs per drawn frame (330 = 1% of 33 ms) |

### Field X

`X0`: no fault seen, and the test at boot proved that a damaged line would be seen. `X?`: that test did not run; `X!`: it failed.
With `X?` or `X!` a missing count proves nothing. Otherwise a letter and a count per kind, for example `Xc44f3`; A and H are then left out.

| letter | meaning |
|---|---|
| a | textures wrong right after their upload |
| b | textures right at first, changed later |
| c | L2 pages (code, overlay or game file data kept in VRAM) damaged there; they are read from the disc again |
| d | L2 pages only misread, right the second time |
| e | PVR DMAs that ended at the wrong place, or errors the TA raised (input FIFO overflow, illegal parameter); the hang report's `dmaP` line tells them apart |
| f | game memory kept in VRAM: 32-byte lines that arrived damaged and were written again |
| g | the same memory: came back damaged, no good copy left. The game goes on with bad data: expect broken textures or a crash |
| h | the same memory: only misread, right the second time |
| i | the same memory: lines that three rewrites did not repair; the data went elsewhere |
| j | large scenes of which the graphics chip stored less than was sent: triangles are missing. One scene in 61 is compared (BENCH=1), one in 3 (stats builds), none in a release. The check takes about 5 ms of that picture (estimate), left out of the update times (U, avg, p90, wst). **Stats builds are not for timing**: this and the other checks of dev builds slow them (cache, waits), also where their time is left out |

Textures are checked by samples: 8 lines each, once after the upload, then one older texture per drawn frame. **When textures
look broken, photograph the perf line too**: a = transfer, b = something writes over textures, f / g / i = the game's own
memory in VRAM, N = no room for the texture, R 8 to 10 = perhaps the chip, X0 = the VRAM is right where it was looked at and the fault is in the palette, the binding or the source data.

P, D, A, C near 1000 means that wait is the whole second. All low with a high U means CPU-bound.

## Hang screen (black, up to 28 rows)

It appears after 10 s without a new frame in stage play, after 60 s anywhere else (loads, boot, menus, movies: a real disc can be slow), repaints every 10 s, and also at the 20th render timeout (first row `PVR HANG`).

A load of over 60 s without a frame paints it too. That may not be a hang: wait 30 s. If the game goes on, the screen goes away and the perf line comes back; if not, photograph it.

| row | meaning |
|---|---|
| `HANG#n b.. ..s ee cur.. pd do di mw ml` | n: repaint count; b: frames shown (same on two photos: stuck); uptime; game scheduler state |
| `DMAOR.. C2 chcr/tcr C2D AD GD MD` | SH-4 DMAC and DMA start bits (TA ch2, AICA, GD-ROM, maple); 1 = still running |
| `IST N.. E.. X.. revP/S` | pending Holly interrupts: normal, error, external. E non-zero is a hardware error. Chip revisions: PVR (0x005F8004) and system bus (0x005F689C); also on the serial line at boot. PVR 1 or 2 has TA bug 17 (docs/PVR.md) |
| `dmaP b q s / dmaA b q s` | port DMA queues (PVR, AICA): busy, queued, stalled. Then, only after a fault: ` e<transfers ended wrong>:<SAR2 - start>/<TCR2 left> o<TA FIFO overflows> i<illegal parameters>`. Photograph it |
| `disc ph cmd ms lba x q done` | disc reader: phase, age of the running command, sector and count, queue, completed |
| `pvr tmo.. pN/L rtt WxH/S or fb, op pt tr K` | timeouts, TA pass / lists finished in it (hex bits 1 OP, 4 TR, 10 PT, 80 never), scene last awaited, TA KiB per list |
| `perf ...` | last perf line |
| thread rows | name, priority, state (R r W), wait kind, object, game thread, two return addresses |
| `main <` / `hold <` | call chain of the main thread / the game token holder |
| `gate:` | game threads parked normally |

## Fatal screen (black, first row `FATAL ...`)

The program stopped for good: CPU fault, KOS panic, assert, abort or a fatal port trap. It never goes away. Photograph it.

| row | meaning |
|---|---|
| `FATAL reason addr` | `CPU fault`; `unhandled exception` or `double fault` + EXPEVT; `abort from` + caller; a memory fault reason + address; `no loader to return to` = a port trap or exit, named in the console text below |
| `ev.. pc.. pr.. tea..` | exceptions only: KOS code and event (last 4 digits: 0040/0060 TLB miss, 00e0/0100 address error read/write, 0180 illegal instruction, 01a0 the same in a delay slot), registers, fault address (TLB and address errors only) |
| `thread.. beat..` | running thread, frames shown (hex) |
| perf line | last values |
| rest | last console text (a fault's register dump, the panic, assert or trap message) |

No screen at all during a freeze means a lock-up with interrupts masked (no fault was raised) or dead video: say so, and whether the perf line is visible.

Test: `tests/input/game/fatal_{fault,trap,unhandled,abort}.pad` poke `dc_hw_report_test` 2..5 at the title; the run itself ends as a fault, the check is the PNG.

Addresses: type the rows into a text file and run `tools/hang_symbolize.py` with the `build/unleashed.elf` of this disc.

## Bench disc (`make BENCH=1 NOSTATS=1 gdi`)

Boot it and leave the controller alone: it drives itself through act 1 of the 7 areas by day, then by night (14 stages, 30 s run
each), then shows the table and stops. Photograph it. About 20 minutes if loads stay near a minute.

| column | meaning |
|---|---|
| marks (after the name) | `c`: the countdown did not reach 150 game updates in 180 s, so the run was measured inside it. `!`: the run left normal play during the 30 s (died, reached the goal, restarted): its numbers include time outside play |
| load s | stage request to in-stage, seconds |
| avg | ms per game update: wall time from the first to the last update end in the 30 s run over the updates between (the update already running at the start is skipped) |
| p90 | 9 of 10 completed updates were at most this (10 ms steps above 1000; 9990 = that or more) |
| wst | the longest update, including the one still running when the 30 s ended |
| P D A C | ms per second waiting, as on the perf line (capped at 999 = the whole second) |
| `P ms` (block under the finished table, two stages a line) | the P column by cause, in ms per game update: **TA** = the lists' DMA and the TA working them off, **rend** = the picture before is still drawn, **flip** = it waits for the vertical blank, **upl** = texture uploads. Also on serial after each stage |
| skip | frame skip the measured updates really ran with: must read `off` (every update drawn); `auto` / N / `mix` = numbers not comparable |

`no update` in place of avg / p90: no update completed in the run; wst is how long it had been open. `NOLOAD`: not in the
stage 5 minutes after the request. Serial has, per stage, the countdown (updates, seconds) and the run (updates, ms), and
the mode / state when `!` was set.

The line `fpu/10` is gone (2026-12-28): the console of 2026-12-27 answered it, `mul6 81 div 121 +mul6 121 sqrt 111 +mul6 111`: other FPU instructions
run beside FDIV / FSQRT, as the manual says.

Last line, `sq 0/512 w0 p0|0 0|61 9 88|44.1>31.7 x5400` (dc_sqbench.c, strips through the store queues): the first number, w, p and the next two must be 0, the three planted
ones must not be; then cycles an entry in the cached loop and by the queues; x = entries an update that went by the queues. x * (difference) / 200000 = ms an update saved in the
loops. The misses the other data no longer have are not in it: only avg against the disc before shows those.
The gain of the lists' ends without a wait is in column TA of `P ms`, against the disc before. So the two patches of 2026-12-28 can be told apart, but for the misses.

Row under the table, `holly errors: 8 CHNd EGBd c SEAn` or `holly errors: none`: Holly's error interrupts (SB_ISTERR, hex) of each stage with its load, a
value stands for all names up to the next value. 4 vertices past TA_ISP_LIMIT, 8 object pointers past TA_OL_LIMIT; `(start: 8)` before the first scene (dc_holly_start), `boot` from there to the first stage; ` +` more
stages than fit in one row (serial has them all, `BENCH: holly <stage> <bits>`). In a bench disc the `S` of a HANG report is that of the stage it hung in. The
test of scenes with several passes (src/pvr/ta_passtest.h) is no longer on the disc, only in tests/pvr: a console hung in it.

Next row, `TA: pool 0.31 reg 0.12 open 0.45 e0 l0 a0` (only if the error row left it room): column TA by place, ms an update over all stages: **pool** = the CPU wants a pool chunk
that the DMA still reads, **reg** = the TA's position registers are read (they lag behind a transfer), **open** = the next scene waits until the TA has the last one. The rest of the column is the
store queue bursts and the copy's clip line. Until hw-tailq most of it was the wait at each list's end. `e` transfer ends reported while the transfer ran, `l` ends that never came, `a`
list ends sent again (docs/DMA.md, "A list ends without the CPU"): all three should be 0.

Very last line, `DONE 1400s c cap ! left ? lost gd 1234, 812/75s`: the sweep's length, the marks in short, and the GD drive since boot: its longest read
that was good at the first try (ms), then the first good read after its longest pause (ms / seconds of the pause; a drive that had stopped spinning
shows here). The time limit of a read is 15 s (dc_gdread.h).

Older bench discs (before this layout): a 1000 in avg / p90 / wst means "at least 1000 ms" (each update was clamped), and
their countdown gave up after 30 s (slower than 200 ms per update: measured inside the countdown, not marked).

Stage names: area + d (day) / n (night). A hang or FAULT mid-sweep shows the finished rows above the HANG / FATAL screen: photograph
it; a reboot starts again from the first stage.
