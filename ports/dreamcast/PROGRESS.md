# Progress

## Milestones
- M1-M2 (2026-12-06): KOS toolchain, ELF + GDI boot in Flycast; ONEPS2.AFS extracted and catalogued (4,783 entries, 240,883 nested files).
- Asset conversion, all deterministic build-time scripts: textures VQ/PVN1 native leaves, DC AFS (DCZ2 chunked), audio to AICA streams/banks, movies 320x176. Disc fits the 1 GiB GDI cap; the release CDI (real movies) is 684 MB.
- AOT game pipeline (sessions 4-5, 2026-12-06/08): original code translated on the host (mwabi C++ ABI rewrite, mips2c incl. VU0, bin2asm, vtable closure, VU1 translator, per-unit gamelink cache). About 8,100 units linked.
- Platform layer: PS2 kernel/threads/SIF RPC replaced; GS -> PVR2 backend (src/pvr); AICA audio; Sofdec movies; VMU saves; Maple input; GD-ROM DMA; DC button prompts.
- Stock 16 MiB (sessions 6, 2026-12-09/10): code paging (COLD.BIN, VRAM L2), ANON/zram data paging, SE bank bypass, texture diet. Real hardware boots (user, b43).
- Sprint (session 7, 2026-12-13/14, b57-b150): direct VIF -> native kernel -> TA render path, about 60 exact game natives, translator 64-bit fixes, VMU save fix, newgame crash fix. DR 5.43 -> 7.33 updates/s (136.5 ms/update).
- Release (session 8, 2026-12-14, b151-b169): frame skip with options-menu row, draw distance x0.75, heaviest textures 1/8, GIF parse speedup, Havok broadphase native, release builds without stats/profiler, easy builder GUI. DR 134.7 -> 82.05 ms/update (g151). Release = `make dist` GDI + `make dist-cdi` CDI, both with real movies (HANDOFF.md).

## Known issues
- 30 fps (33 ms) is not reached: DR 82 ms per update at b151 (Flycast, dev PROF build); b152-b169 not measured. Next levers: HANDOFF.md, docs/ROADMAP_30FPS.md.
- Real-hardware behaviour of builds after b43 is unverified; the VRAM L2 (`fmov.d` to 64-bit VRAM) is unverified on a console.
- Frame Skip menu row: pad PASS, screenshot black (not visually confirmed).
- SE during gameplay unverified; reverb not reproduced; ARAM full (SPU2 mirror).
- User-reported 2026-12-10 and not re-verified: freeze after the opening Werehog movie; movie frame flicker.
- Non-English languages are not on disc (ids alias to English). Unknown formats: som, fco/fte, nep, mop, set, dat, spac.
- Git: Dreamcast work lives on `dreamcast-port` only; `main` is the PS2 baseline.
