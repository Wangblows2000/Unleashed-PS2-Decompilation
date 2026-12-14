# Progress

## Done
- M1: KOS toolchain, ELF + GDI boot in flycast.
- M2: ONEPS2.AFS extracted/catalogued (4,783 entries, 240,883 nested files); path->id map; audio/SFD inventories.
- Platform: ADXF replacement (disc + host backends, DCZ1 inflate), raw HD-area ISO9660 reader, VQ texture upload, ADX streaming (decoder bit-exact vs vgmstream on MENU/EGG), GDI builder.
- Asset conversion (all deterministic scripts): 9,153 textures 265->101 MB VQ; DC AFS 632 MB raw -> 247 MB stored; audio 530->395 MB; movies 1.57 GB -> 224 MB. Disc 827 MiB.

- Original code on device (2026-12-06): AOT pipeline (mwabi C++ ABI rewrite, mips2c incl. VU0, bin2asm, vtable-slot closure, 4-worker gamelink, `make gdi` + validator). Original main runs static init, IOP boot (replaced), malloc heap init, SEGA NN library init banner. 8,092 units linked, 3.8 MB SH-4 text.

- Session 5 (2026-12-07): build-time caches (nm, discovery, unit class, content keys; no-change gamelink 298 s -> ~110 s, per-stage timings in report.txt); MW ABI classes fixed in bulk: register pass-through (2,409 callers from binary), 64-bit register args (97 functions), aggregates > 8 bytes by reference (GCC plugin), decomp shims without entry symbols (binary fallback); VSync/I_STAT emulation. Boot passes Squirrel VM init and class registration; MW `long` 64-bit storage, split lui/addiu fn addresses (+44), missing-return paths (GCC unreachable suppressed) fixed in bulk -> attract-mode script setup runs.

- Session 5 cont. (2026-12-07/08): mw_vtables per family instance + shape filter (1,866 classes, 0 conflicts); MW 16-byte local alignment; -fno-weak decomp link (inline singleton merge = TMainTask root corruption); memory guard after two thrash freezes. Parallel workstreams (rules: docs/AGENT_RULES.md; register removed 2026-12-10): VMU saves verified in flycast (A/B atomic, 0 lost in kill sweep, 2 VMUs, hot-plug); native PVR2 GS backend 12/12 pixel checks (standalone); VIF walker keeps state across packets (old dropped DIRECT payloads); DMA API (ch2 TA/VRAM, G2 AICA) 25/25 tests.

- Session 5 (2026-12-08): b7-b10 integrated (soft-float ABI, EE division, wide indirect, GD-ROM DMA + DCZ1 PSDATA,
  GS->PVR backend v2 + PVN1 native textures + DC button prompts, full DC AFS, AICA AST1 audio, Sofdec player, input
  tests, final VU1 translator, COLD=1 code paging). Boot passes the TEMP heap budget stop (cfg 1 TEMP = PS2 size).

## Blockers to running the original game (measured)
1. (solved) MWCC C++ ABI: tools/mwabi.py rewrite + recovered vtables. (solved) data symbols / code pointers: data window + fnptr patching.
2. Sourceless code (asm fallbacks, Havok, SDK) is translated from the binary by mips2c/bin2asm on demand; ~63 units still fail (rare EE ops, varargs builtins).
3. PS2 renderer: GS -> PVR backend and (if used) VU1 microprograms; IOP sound -> AICA. Threads/syscalls done.
4. (solved 2026-12-09/10) Memory: stock 16 MiB runs with code paging, ANON paging and the texture diet (see Session 6 below;
   the RAM32 dev mode is gone).
5. b14: first visible frame (CSD caution window). b15: past AUTO_LOAD (mips2c f0 delay slot). b17: clean caution dialog
   (T4 swizzle, Dreamcast VMU wording), strtod hang fixed, attract reached. b19: title screen, attract loop (dummy
   movies) and Start Game -> SELECT FILE; title BGM loops; no fault. Next: title texture garbage, file create -> stage.
6. Real-asset PVR stress (stg174, native VU1 + direct TA, emulator): 451 ms/frame at 1x, 333 ms of it the VU1 clipper
   fallback on terrain; objects + characters 99 ms native. Exact native clipper + per-vertex cuts: 175 ms (b19);
   TA list streaming and PT->OP in b19. Next: asm clipper, pass fusion, lazy UNPACK.

## Outstanding
- In-game verification of audio, movies, input, VMU saves and button prompts (all integrated; boot not in game yet).
- Dist size (2026-12-08: 701.71 MB on the MOVIES=1 tree): superseded; COLD.BIN is now raw (no DCC1). The GDI cap is 1 GiB; the 700 MB CD-R limit is low priority.
- Unknown formats: som, fco/fte, nep, mop, set, dat, spac.

## Session 6 (2026-12-09/10): stock 16 MiB + real hardware
- **Stock 16 MiB is the only target.** DR loads and runs the countdown plus 30 s at 16 MiB with no FATAL (z2 relink). That needed:
  - SE banks sent straight to AICA from SEBANK.BIN;
  - the texture diet;
  - the zram refusal fix;
  - the VRAM L2 code cache;
  - the co-access cold order.
- **Real hardware (user, b43).** It boots. Slowness and the hang after the logo were cold-code seeks: the order was missing because of a stale cold.ld. Fixed, and the build can't drop it silently again.
- **Emulators.** Stock Flycast 2.7 boots through dc_mmucheck.c. Emulators without an MMU get a message.
- **Fixed:**
  - texture jitter (interlace OFY);
  - VMU game-data save (MC_FULL from the KOS heap);
  - stage music CHN.AIX open (KOS heap OOM).
- **Tooling.**
  - `[io]` projected-HW seek model.
  - LT+RT+Y perf HUD.
  - Test steps capped at 2 emulated minutes.
  - Build switches condensed into defaults.

## Session 6 cont. (2026-12-10 evening, b48)
- **ANON paging** (drop/re-read, faster codec, block store): zram 830 to 180 ms/s.
- **Disc:** chunked AFS; raw COLD.BIN; adaptive VRAM code cache.
- **Fixed:** stock-Flycast title hang (cold-code preemption).
- **Results:** DR load 23 s; 7/7 sampled day stages load; DR at 0.27 fps, not yet playable.

## Known issues
- DR gameplay is CPU-bound: zram churn about 830 ms/s, SNDFI copy about 14%, scheduler about 14%. See docs/ROADMAP_30FPS.md.
- The VRAM L2 (fmov.d to 64-bit VRAM) is unverified on real hardware.
- SE during gameplay is not verified. Reverb is not reproduced. ARAM is full (SPU2 mirror).

## Session 7 (2026-12-13/14 sprint, b57-b150)
- DR 5.43 -> 7.33 game updates/s (g147, 136.5 ms/update); 30 fps not reached. Direct VIF->TA render path, ~60 exact game natives, translator 64-bit correctness fixes, ANON/zram/L2 paging work, VMU saves 96 -> 24 free blocks required.
- Newgame talk crash fixed (mwabi implicit-ctor vptr, b147). Final release: dist (MOVIES=1) GDI + dummy-movie CDI from the tip, gated as gF (see HANDOFF.md).

## Session 8 (2026-12-14 evening, b151-b164 release)
- Frame skip (Auto default, options menu row), draw distance x0.75, heaviest textures 1/8, GIF parse speedup, Havok broadphase native, release builds strip stats/profiler, easy builder GUI + self-contained zips. DR 134.7 -> 82.05 ms per update (g151, frame skip Auto).
