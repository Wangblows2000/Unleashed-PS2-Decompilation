# Progress

## Done
- M1: KOS toolchain, ELF + GDI boot in flycast.
- M2: ONEPS2.AFS extracted/catalogued (4,783 entries, 240,883 nested files); path->id map; audio/SFD inventories.
- Platform: ADXF replacement (disc + host backends, DCZ1 inflate), raw HD-area ISO9660 reader, VQ texture upload, ADX streaming (decoder bit-exact vs vgmstream on MENU/EGG), GDI builder.
- Asset conversion (all deterministic scripts): 9,153 textures 265->101 MB VQ; DC AFS 632 MB raw -> 247 MB stored; audio 530->395 MB; movies 1.57 GB -> 224 MB. Disc 827 MiB.

- Original code on device (2026-12-06): AOT pipeline (mwabi C++ ABI rewrite, mips2c incl. VU0, bin2asm, vtable-slot closure, 4-worker gamelink, `make gdi` + validator). Original main runs static init, IOP boot (replaced), malloc heap init, SEGA NN library init banner. 8,092 units linked, 3.8 MB SH-4 text.

- Session 5 (2026-12-07): build-time caches (nm, discovery, unit class, content keys; no-change gamelink 298 s -> ~110 s, per-stage timings in report.txt); MW ABI classes fixed in bulk: register pass-through (2,409 callers from binary), 64-bit register args (97 functions), aggregates > 8 bytes by reference (GCC plugin), decomp shims without entry symbols (binary fallback); VSync/I_STAT emulation. Boot passes Squirrel VM init and class registration; MW `long` 64-bit storage, split lui/addiu fn addresses (+44), missing-return paths (GCC unreachable suppressed) fixed in bulk -> attract-mode script setup runs.

- Session 5 cont. (2026-12-07/08): mw_vtables per family instance + shape filter (1,866 classes, 0 conflicts); MW 16-byte local alignment; -fno-weak decomp link (inline singleton merge = TMainTask root corruption); memory guard after two thrash freezes. Parallel workstreams (docs/WORKSTREAMS.md): VMU saves verified in flycast (A/B atomic, 0 lost in kill sweep, 2 VMUs, hot-plug); native PVR2 GS backend 12/12 pixel checks (standalone); VIF walker keeps state across packets (old dropped DIRECT payloads); DMA API (ch2 TA/VRAM, G2 AICA) 25/25 tests.

- Session 5 (2026-12-08): b7-b10 integrated (soft-float ABI, EE division, wide indirect, GD-ROM DMA + DCZ1 PSDATA,
  GS->PVR backend v2 + PVN1 native textures + DC button prompts, full DC AFS, AICA AST1 audio, Sofdec player, input
  tests, final VU1 translator, COLD=1 code paging). Boot passes the TEMP heap budget stop (cfg 1 TEMP = PS2 size).

## Blockers to running the original game (measured)
1. (solved) MWCC C++ ABI: tools/mwabi.py rewrite + recovered vtables. (solved) data symbols / code pointers: data window + fnptr patching.
2. Sourceless code (asm fallbacks, Havok, SDK) is translated from the binary by mips2c/bin2asm on demand; ~63 units still fail (rare EE ops, varargs builtins).
3. PS2 renderer: GS -> PVR backend and (if used) VU1 microprograms; IOP sound -> AICA. Threads/syscalls done.
4. Memory: RAM32 dev mode holds the PS2 layout with COLD=1 (10.4 MB code paged). Stock 16 MiB needs demand-backed heap
   pages (docs/MEMORY_FIT.md §11.5), gated on gameplay measurement.
5. b14: first visible frame (CSD caution window). b15: past AUTO_LOAD (mips2c f0 delay slot). b17: clean caution dialog
   (T4 swizzle, Dreamcast VMU wording), strtod hang fixed, attract reached. b19: title screen, attract loop (dummy
   movies) and Start Game -> SELECT FILE; title BGM loops; no fault. Next: title texture garbage, file create -> stage.
6. Real-asset PVR stress (stg174, native VU1 + direct TA, emulator): 451 ms/frame at 1x, 333 ms of it the VU1 clipper
   fallback on terrain; objects + characters 99 ms native. Exact native clipper + per-vertex cuts: 175 ms (b19);
   TA list streaming and PT->OP in b19. Next: asm clipper, pass fusion, lazy UNPACK.

## Outstanding
- In-game verification of audio, movies, input, VMU saves and button prompts (all integrated; boot not in game yet).
- Dist size: 701.71 MB on the real MOVIES=1 tree (1.71 MB over); COLD.BIN partial DCC1 (cold pages only) planned; the
  overlapped inflate does not beat plain in flycast (12-14 ms per GD-ROM command).
- Unknown formats: som, fco/fte, nep, mop, set, dat, spac.

## Known issues
- Stage gameplay crawls after load (b34): .cold paging thrash; stage hot set in progress (SH-4).
- VMU save from SELECT FILE stopped starting since b27/b28 (b19_save step 54); ABI bisecting.
- `unleashedps2/PS2ROOT` is incomplete; use `~/Desktop/game`.

## Original plan (moved verbatim from repo/CLAUDE.md, 2026-12-09)

MILESTONES

1. Inspect the repository, available game files and assets. Establish the local Dreamcast toolchain and a minimal native executable that builds and runs.
2. Inspect and extract oneps2.afs. Catalogue its contents and identify the original asset formats.
3. Establish the native platform layer and integrate retained original game code.
4. Bring up original assets, rendering, audio, input and game systems.
5. Achieve playable gameplay while preserving original behaviour.
6. Implement complete controller UI, VMU saves, movies, menus and other essential functionality.
7. Expand compatibility, fix regressions and optimise performance.
8. Produce a reproducible build and final distributable.

Work on original code integration, asset extraction and native platform foundations in parallel where genuinely independent. Do not delay playable progress while attempting to convert every remaining assembly function.

FIRST ACTIONS — BEGIN WORK IMMEDIATELY

1. Inspect the local repository, branch, working tree and existing project instructions.
2. Inspect available original game files, source code, decompilation and assets.
3. Locate oneps2.afs, ADX files and SFD movies.
4. Inspect the AFS archive and establish a reliable extraction workflow.
5. Identify the formats and contents of extracted entries.
6. Inspect the ThinkPad's hardware resources and installed development tools.
7. Establish the local Dreamcast development toolchain.
8. Create the isolated ports/dreamcast/ structure and persistent documentation.
9. Establish and verify a minimal native Dreamcast build.
10. Identify the first original game systems and assets that can be integrated without unnecessary rewriting.
11. Begin implementation immediately.
12. Commit and push meaningful progress to dreamcast-port.

Do not spend the session producing an elaborate plan and then stop. Research only what is necessary to make sound decisions, then start building.

