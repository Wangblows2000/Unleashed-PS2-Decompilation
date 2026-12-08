# Performance ledger (lead-maintained; numbers from agents' docs after verification)

Conditions unless noted: flycast (dynarec, `reicast_emulate_framebuffer=enabled`, RAM32 dev mode), i5-3210M host.
**Emulator numbers are not Dreamcast hardware numbers**; rows marked HW? need physical-hardware confirmation.
Targets: 30 FPS (33.3 ms frame), 16 MB RAM / 8 MB VRAM / 2 MB ARAM (stock DC).

| Area | Metric | Baseline (date) | Current | Target | Source / notes |
|---|---|---|---|---|---|
| Frame | avg / min / worst frame time | n/a: no GS frame rendered yet (2026-12-07) | n/a | 33.3 ms | boot reaches attract-mode task loop |
| RAM | KOS heap + PS2 heap | PS2 heap 13 MiB + 2x64 KiB at 0xA00000, data window 4 MiB; KOS heap used 17,074 KiB (RAM32) | same | 16 MB total (stock) | serial `psmem:` / `WD:` lines; stock-16 MiB plan pending (demand-paged code) |
| VRAM | free after init | 5,188,352 B free | same | <= 8 MB used | `UNLEASHED-DC: ... PVR VRAM free` |
| ARAM | used | 0 (game audio silent) | same | <= 2 MB | AICA stream |
| CPU | hot functions | not profiled | - | - | SH-4 stream (src/prof) |
| VU1 | vstress stg174 frame, VU1 + GS->PVR (tests/vu1/vstress.c; 176 KiB TA pool) | 1x 451 ms, terrain only 352 ms, objects 99 ms (2026-12-08, b17 tree) | 1x 181 ms, terrain 84 ms, objects 97 ms (build-vu1/vu1_clip.patch: native library path + clipper, exact) | 33.3 ms | docs/VU1.md "Stress with real content", "Library path"; clipper 47.6 ms of the terrain frame is the next lever; HW? |
| PVR | TA submission CPU / frame | not measured | - | - | PVR stream |
| Audio | SH-4 % per stream, underruns | ADX SH-4 decode (tests only) | - | AICA-side | AICA stream |
| Load | boot to attract-mode | not measured | - | - | GD-ROM stream |
| Save | VMU save / load time | not measured | - | non-blocking | VMU stream |
| Build | incremental game build | 19 s (platform file), 2m35s (vtable CSV change; was 11m23s), full decomp recompile ~11 min | - | ~25 s typical | build/game/report.txt stage lines |
