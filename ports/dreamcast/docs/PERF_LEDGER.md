# Perf ledger (docs/PERF_RESCUE.md). Measured values only.
Metric: ms per game update, Dragon Road Act 1 (tests/stage/dragon_road_a1.pad), frame skip off (PROF builds force it), Flycast reicast_emulate_framebuffer=enabled, Deck host.

| build | commit | ms/update | conditions | top hotspots | hardware |
|---|---|---|---|---|---|
| b190p (PROF=1) | 9ac42693 | PENDING (run b190pdr finished on the Deck 2026-12-20, output not yet fetched: Deck ssh locked out by sshd penalty) | gdi PROF=1, wall 2400, png-every 600, Deck | PENDING symbolize | untested |

Linkage gate b190p: 47 trap stubs, 154 compile_fail, 0 GAME: MISSING (serial not yet fetched). build-gate/b190p.txt.
