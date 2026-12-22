# Console diagnostics disc: reading a photo

Base: cc29e8dd (last console-good build). This disc only adds reporting. Photograph the whole screen, sharp and straight.

## Perf line (top left, always on)

    U33.4/61 29.9/s P120 D15 A3 C40 T0 H250

Values cover the last second (longer, up to 5 s, if no game update landed in it).

| field | meaning |
|---|---|
| U a/w | ms per game update: average / worst (`-`: no update, e.g. a movie) |
| /s | game updates per second |
| P | ms per second waiting on the PVR (render wait, TA / texture DMA) |
| D | ms per second the GD-ROM drive was busy |
| A | ms per second on AICA / G2 (sound RAM copies and DMA waits) |
| C | ms per second in code page-ins (includes their disc reads, also counted in D) |
| T | PVR render timeouts since boot (should be 0) |
| H | microseconds the line itself costs per drawn frame (330 = 1% of 33 ms) |

P, D, A, C near 1000 means that wait is the whole second. All low with a high U means CPU-bound.

## Hang screen (black, up to 28 rows)

It appears after 6 s without a new frame (25 s if none was ever shown), repaints every 10 s, and also at the 20th render timeout (first row `PVR HANG`).

| row | meaning |
|---|---|
| `HANG#n b.. ..s ee cur.. pd do di mw ml` | n: repaint count; b: frames shown (same on two photos: stuck); uptime; game scheduler state |
| `DMAOR.. C2 chcr/tcr C2D AD GD MD` | SH-4 DMAC and DMA start bits (TA ch2, AICA, GD-ROM, maple); 1 = still running |
| `IST N.. E.. X..` | pending Holly interrupts: normal, error, external. E non-zero is a hardware error |
| `dmaP b q s / dmaA b q s` | port DMA queues (PVR, AICA): busy, queued, stalled |
| `disc ph cmd ms lba x q done` | disc reader: phase, age of the running command, sector and count, queue, completed |
| `pvr tmo.. rtt WxH/S or fb, TA op pt tr` | timeouts, scene last awaited, TA bytes per list |
| `perf ...` | last perf line |
| thread rows | name, priority, state (R r W), wait kind, object, game thread, two return addresses |
| `main <` / `hold <` | call chain of the main thread / the game token holder |
| `gate:` | game threads parked normally |

No screen at all during a freeze means interrupts are masked or the video is dead: say so.

Addresses: type the rows into a text file and run `tools/hang_symbolize.py` with the `build/unleashed.elf` of this disc.

## Bench disc (`make BENCH=1`)

Boot it and leave the controller alone: it drives itself through act 1 of the 7 areas by day, then by night (14 stages, 30 s run
each), then shows the table and stops. Photograph it. About 20 minutes if loads stay near a minute.

| column | meaning |
|---|---|
| load s | stage request to in-stage |
| avg p90 wst | ms per game update over the 30 s run, frame skip off |
| P D A C | ms per second waiting, as on the perf line |

Stage names: area + d (day) / n (night). A hang or FAULT mid-sweep shows the finished rows above the report: photograph
it; a reboot starts again from the first stage.
