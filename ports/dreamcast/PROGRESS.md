# Progress

## Done
- M1: KOS toolchain, ELF + GDI boot in flycast.
- M2: ONEPS2.AFS extracted/catalogued (4,783 entries, 240,883 nested files); path->id map; audio/SFD inventories.
- Platform: ADXF replacement (disc + host backends, DCZ1 inflate), raw HD-area ISO9660 reader, VQ texture upload, ADX streaming (decoder bit-exact vs vgmstream on MENU/EGG), GDI builder.
- Asset conversion (all deterministic scripts): 9,153 textures 265->101 MB VQ; DC AFS 632 MB raw -> 247 MB stored; audio 530->395 MB; movies 1.57 GB -> 224 MB. Disc 827 MiB.

## Blockers to running the original game (measured)
1. Decomp C++ was matched for MWCC; GCC's class ABI differs (vptr position: 861+ classes have data before first virtual; vtable header). 3,741 files use virtuals. Needs automated rewrite.
2. Not decompiled: 1,714 asm functions, Havok 2,857, CRI 3,095 (CRI replaced where used), SDK 803. Havok is required for physics.
3. Data symbols / code pointers in data not yet symbolised.
4. PS2 renderer (GS/VU1), IOP sound, threads/syscalls need DC replacements.
5. Memory: PS2 heaps ~22 MB vs DC 16 MB RAM total.

## Outstanding
- Movie player, AIX playback, Maple input mapping, VMU saves, PS2 button graphics replacement.
- Unknown formats: som, fco/fte, nep, mop, set, dat, spac.

## Known issues
- `unleashedps2/PS2ROOT` is incomplete; use `~/Desktop/game`.
