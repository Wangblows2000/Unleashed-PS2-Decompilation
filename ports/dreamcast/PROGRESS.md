# Progress

## Done
- M1: KOS toolchain, ELF + GDI boot in flycast.
- M2: ONEPS2.AFS extracted/catalogued (4,783 entries, 240,883 nested files); path->id map; audio/SFD inventories.
- Platform: ADXF replacement (disc + host backends, DCZ1 inflate), raw HD-area ISO9660 reader, VQ texture upload, ADX streaming (decoder bit-exact vs vgmstream on MENU/EGG), GDI builder.
- Asset conversion (all deterministic scripts): 9,153 textures 265->101 MB VQ; DC AFS 632 MB raw -> 247 MB stored; audio 530->395 MB; movies 1.57 GB -> 224 MB. Disc 827 MiB.

- Original code on device (2026-12-06): AOT pipeline (mwabi C++ ABI rewrite, mips2c incl. VU0, bin2asm, vtable-slot closure, 4-worker gamelink, `make gdi` + validator). Original main runs static init, IOP boot (replaced), malloc heap init, SEGA NN library init banner. 8,092 units linked, 3.8 MB SH-4 text.

- Session 5 (2026-12-07): build-time caches (nm, discovery, unit class, content keys; no-change gamelink 298 s -> ~110 s, per-stage timings in report.txt); MW ABI classes fixed in bulk: register pass-through (2,409 callers from binary), 64-bit register args (97 functions), aggregates > 8 bytes by reference (GCC plugin), decomp shims without entry symbols (binary fallback); VSync/I_STAT emulation. Boot passes Squirrel VM init and class registration; MW `long` 64-bit storage, split lui/addiu fn addresses (+44), missing-return paths (GCC unreachable suppressed) fixed in bulk -> attract-mode script setup runs.

- Session 5 cont. (2026-12-07/08): mw_vtables per family instance + shape filter (1,866 classes, 0 conflicts); MW 16-byte local alignment; -fno-weak decomp link (inline singleton merge = TMainTask root corruption); memory guard after two thrash freezes. Parallel workstreams (docs/WORKSTREAMS.md): VMU saves verified in flycast (A/B atomic, 0 lost in kill sweep, 2 VMUs, hot-plug); native PVR2 GS backend 12/12 pixel checks (standalone); VIF walker keeps state across packets (old dropped DIRECT payloads); DMA API (ch2 TA/VRAM, G2 AICA) 25/25 tests.

## Blockers to running the original game (measured)
1. (solved) MWCC C++ ABI: tools/mwabi.py rewrite + recovered vtables. (solved) data symbols / code pointers: data window + fnptr patching.
2. Sourceless code (asm fallbacks, Havok, SDK) is translated from the binary by mips2c/bin2asm on demand; ~63 units still fail (rare EE ops, varargs builtins).
3. PS2 renderer: GS -> PVR backend and (if used) VU1 microprograms; IOP sound -> AICA. Threads/syscalls done.
4. Memory: PS2 heaps ~22 MB vs 4 MiB currently available above the window on DC; code 3.8 MB.

## Outstanding
- Movie player, AIX playback, Maple input mapping in game, VMU saves in game (backend verified), PS2 button graphics replacement (in progress).
- Unknown formats: som, fco/fte, nep, mop, set, dat, spac.

## Known issues
- `unleashedps2/PS2ROOT` is incomplete; use `~/Desktop/game`.
