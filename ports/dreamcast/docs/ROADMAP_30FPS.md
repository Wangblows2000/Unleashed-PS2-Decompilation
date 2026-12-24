# Roadmap: 30 fps with audio on a stock Dreamcast (16 MiB)

State at release b169 (2026-12-14). Numbers are Flycast 2.7 (stock 16 MiB, framebuffer emulation on) unless marked HW. Flycast hides GD-ROM seeks and runs the SH-4 at about 1 cycle per instruction, so judge with the `[io]` projected-HW time and the LT+RT+Y HUD on hardware.

## Measured trajectory (Dragon Road, per game update)
| Build | updates/s | ms/update |
|---|---|---|
| b67 | 5.43 | 184 |
| b105 | 6.46 | 154.8 |
| b132 (laptop) | 6.86 | 145.8 |
| b147 | 7.33 | 136.5 |
| b150 | 7.42 | 134.7 |
| b151 (g151, frame skip Auto, dev PROF build) | 12.19 | 82.05 |

Target 33 ms per update is not reached. b152-b169 (draw distance x0.75, textures 1/8, GIF parse, i20) are not yet measured in DR.

## Ranked next levers
1. Measure b169 with a dev PROF build (DR, night) and re-rank from `tools/prof/symbolize.py` output (docs/SH4_PERF.md).
2. AFS inflate during DR: `dc_inflate_fast_sh4` 4.6 ms/picture late in DR; streamed AFS entries are zlib. Faster codec, or raw storage for streamed entries (build time).
3. L2 code-page copies: `vram_copy` 3.2 ms/picture (elastic code pool B conflicts with b154+).
4. Direct render path kernels (VIF -> native kernel -> compact TA records): VU1 kernels 6acba9e3 / c7a466da / skinned, VIF1 run, TA convert. Flycast cost model: every branch ends a block and MMU-on block heads cost 5 cycles per memory op, so branch and block discipline is the remaining kernel lever.
5. Translated-code quality (tools/mips2c.py, gamelink): 2.35x MIPS size; spills through the universal 8+8 argument ABI, leaf inlining of hot getters.
6. Real-hardware verification: VRAM L2 `fmov.d`, PREF on P0, `movca.l` in `vram_copy`; read the HUD (fps, ms/frame, page-ins/s, seeks/s).
7. Audio completeness: SE during gameplay, reverb (no AICA DSP program), ARAM headroom (SPU2 mirror 1680 KiB).

Dropped (measured, no gain): nncull flag-0x10 cull, disc read-ahead, sound-RAM zram tier, read-ahead of page p+1, extra cold frames taken from ANON.

## Game behaviour policy (2026-12-14, src/platform/dc_gamecut.c)
User-approved cuts that change when game work runs, never what gameplay computes (exact replacements stay in dc_gamefast.c). Steady stage play = mode 0x87099C == 4 and [0x872CAC]+0x1C == 8 (as play_watch).
- HUD half rate (plan b94 #2): CsdDisp_vfunc03 0x3B5FA0 skipped every 2nd steady call, dt carried; full rate for 360 dt units after CsdDisp_vfunc02, under h4&4 / busy / dt override / other task / pause menu / a new pad press, and after an outside 0x28E420 node rebuild. Expected -1.4 DR / -1.3 night ms/f.
- Havok pool GC throttle (plan b94 #3): 0x1F0DB0 runs 1 in 16 steady-play calls, plus on pool page growth >= 2 or a new pool; no time-gap guard (it would fire on every 100-170 ms frame). Expected -0.65 DR / -0.7 night ms/f.
- Counts: `gamecut:` line in PROF windows. Gate: memtrace `0x00872F64+0xD2C` max <= baseline + 2, no drift.
