# Roadmap: 30 fps with audio on a stock Dreamcast (16 MiB)

State as of b45 (2026-12-10). All numbers are measured at 16 MiB in Flycast 2.7 unless marked HW (real console) or
"projected HW" (the dc_disc.c `[io]` GD-ROM model: 70 ms + 130 ms x sqrt(distance/360k sectors) per seek, 2 ms per
command, 1.8 MB/s outer edge).

## Where the time goes now

| Area | Measured | Cost |
|---|---|---|
| Real HW, b43 (user) | boots; menus about 5 fps; Sonic Team logo about 0.1 fps; hang after the logo | cause: cold-code seeks (fixed below) |
| Cold code paging, DR load | b44: 2455 disc page-ins = 274.5 s projected HW; now 60 = 6.6 s (VRAM L2 + co-access order) | solved for loads |
| Cold code paging, DR after load | b44: 2027 disc = 225.8 s per 107 s; now about 47 disc + 6.2 L2 hits/s (0.29 ms each) | about 0.2% CPU |
| ANON data paging (zram), DR gameplay | 90 stores + 90 restores per s, 5.5 / 3.6 ms each | **about 830 ms per s: the main limiter** |
| SNDFI status block (IOP timer -> EE SetDma) | 12416 B x 100/s into TLB-mapped ANON, about 1.4 ms each | about 14% CPU |
| EE thread scheduler (dc_ps2k_thread) | token handoffs and async preemption | about 14% CPU (self time) |
| IOP timer under load | 343-374 ticks per 2 s instead of 400 | symptom of CPU starvation |
| PVR / VU1 (real-asset stress, older build) | stg174: 175 ms per frame after native clipper work (b19); terrain clipper was the hot spot | re-measure once the CPU is free |

Emulator note: flycast hides GD-ROM seeks and runs the SH-4 at about 1 cycle per instruction with no cache-miss cost.
Judge with `[io]` projected HW time and the LT+RT+Y HUD on hardware, not flycast fps alone.

## Ranked work (biggest expected gain first)

0. **Gameplay must reach the screen.** In b45, DR loads, plays music and passes its pad, but the display stays on NOW LOADING through the countdown and run (0 of 30 run PNGs change). In the run window cold paging is quiet and disc I/O is only the music stream. Profile the run window first (REPORT relink + blk4). Items 1-3 are the expected CPU fix.
   - Add a visual gate to the DR pad: PNG change rate in the run window.
   - Fix the intermittent boot "SH4 exception when blocked" (dc_mmucheck probe with IRQs masked) before the next hardware test.

1. **Free the DR working set: drop clean file-backed pages** (src/mem/dc_vmem.c, DMA).
   - Problem: 55 of 59 incompressible resident frames are cold TEMP file reads (0x1700000-0x19FFFFF) held after the load. Only about 10 frames remain for the live set, so zram thrashes.
   - Fix: mark such pages clean + file-backed. On eviction drop them; on touch re-read them, which is rare, and only cluster-read during loads.
   - Expected gain: about 55 frames and zram 830 to under 100 ms/s, so main gets most of the CPU back. Spec in docs/MEMORY_FIT.md §19.2.
   - Better still, find why the game keeps those TEMP buffers. If they are load-time scratch, release them at state 7 (heaprel).
2. **SNDFI status-block copy** (src/aica/iop_env.c, AICA).
   - Measure one copy first (TLB refills, cache).
   - Then either copy only the changed bytes, if the EE never writes the block, or move it with SH-4 DMAC ch2/3. DMAC needs a pinned, physically contiguous destination.
   - Proof: identical audio.wav and a lower memcpy share.
   - Expected gain: about 10-14% CPU.
3. **EE scheduler overhead** (src/platform/dc_ps2k_thread.c).
   - Cut token handoffs: batch IOP RPC completions, and preempt async only at the original priority points.
   - Profile switches per frame with blk4 (build-sh4/load/dc_prof_blk4.c).
   - Expected gain: 5-10% CPU.
4. **Calibrate the emulator to HW** (tools).
   - Find the reicast_sh4clock value at which flycast fps matches the user's HW numbers, then use it for tests/stage/bench.py.
   - Have the user read the LT+RT+Y HUD (fps, ms per frame, page-ins/s, seeks/s) on real hardware for the next CDI.
5. **SH-4 code quality** (tools/mips2c.py, gamelink). Translated code is 2.35x the MIPS size: about 11 MB, 970 KB resident.
   - VU0 lqc2/sqc2 inline (done, exact).
   - Keep VU0 vf registers in locals.
   - FTRV/FIPR for 4x4 transforms (SH4ZAM headers, MIT, in ~/src/sh4zam).
   - Fewer spills through the universal 8+8 argument ABI (argmask), and leaf inlining of hot getters.
   - Expected gain: a smaller hot set and fewer cycles per frame. Measure with a PROF=1 stage profile.
6. **PVR2 / VU1 frame cost** (src/pvr, VU1; the PVR agent, frozen until 1-3 land).
   - Re-profile DR gameplay frames.
   - Batch TA lists by material, DMA the vertex lists (TA DMA ch2), and skip per-frame texture uploads (VRAM residency).
   - Remaining queued items: adc_ref, pvr tests, vu1_alts.patch.
7. **GD-ROM.**
   - Asynchronous stream reads with prefetch.
   - Order the stage AFS entries by load order.
   - Keep SEBANK/COLD/AFS adjacent (done).
   - Target: projected HW stage load under 15 s.
8. **Audio completeness.**
   - Verify CHN.AIX stage music: the b45 fix moves the loop-transition buffers to the ANON pool.
   - Verify SE during gameplay.
   - Reverb: no AICA DSP program yet.
   - ARAM is full (SPU2 mirror 1680 KiB). Shrink the mirror to what banks really use, to give streams and future raw eviction room.
9. **Loading screens.**
   - Confirm that NOW LOADING animates through the DR load (b45 PNGs).
   - Remaining blocked time is overlay and FILEIO reads, which are already sequential (1.4 s projected HW).

## Done this session (for context)
- Co-access cold order restored, and a build fix so the order can't silently drop again.
- VRAM L2 code cache.
- zram refusal fix.
- SE bank bypass (SEBANK.BIN to AICA).
- Texture diet and fixed gfx policy.
- MMU check (stock Flycast 2.7 runs; clear message elsewhere).
- Texture jitter fix.
- VMU save fix (MC_FULL from the KOS heap).
- Stage-music buffer fix.
- `[io]` HW seek model, and the HUD.
- Test caps of 2 min per step.

## Update 2026-12-10 evening (b48)
Paging went from 830 to ~180 ms/s (zram), and cold code to ~489 ms/s. DR shows 0.27 fps. Next, ranked:
1. **EE scheduler spin** (dc_ps2k_thread.c, 25% of busy CPU). Find why the token holder or idle path spins. Since b48, cold-code threads can be preempted (game_pc fix), so re-profile b48 first.
2. **Gameplay cold-code order.** Fold the src/mem/cold_phases/g1210/ traces (DR + 0x12 gameplay) into cold_order.txt with tests/mem/coldtiers.py, then rebuild.
3. **Translation cost** (38% of busy CPU, diffuse across hundreds of functions). Needs a whole-translator review: per-function overhead, spills, the universal 8+8 argument ABI, indirect-call resolution (mips_resolve 2.9%). Re-run the unbiased review agent (it was stopped before writing).
4. **SIF/RNA memcpy** (7.5%): copy only the changed bytes, or use DMAC.
5. **SH4ZAM** for PVR/VU transforms and copies. Integrate the whole library per its AGENTS.md (built with kos-cmake), not cherry-picked routines.

## Game behaviour policy (2026-12-14, src/platform/dc_gamecut.c)
User-approved cuts that change when game work runs, never what gameplay computes (exact replacements stay in dc_gamefast.c). Steady stage play = mode 0x87099C == 4 and [0x872CAC]+0x1C == 8 (as play_watch).
- HUD half rate (plan b94 #2): CsdDisp_vfunc03 0x3B5FA0 skipped every 2nd steady call, dt carried; full rate for 360 dt units after CsdDisp_vfunc02, under h4&4 / busy / dt override / other task, and after an outside 0x28E420 node rebuild. Expected -1.4 DR / -1.3 night ms/f.
- Havok pool GC throttle (plan b94 #3): 0x1F0DB0 runs 1 in 16 steady-play calls, plus on pool page growth >= 2 or a new pool; no time-gap guard (it would fire on every 100-170 ms frame). Expected -0.65 DR / -0.7 night ms/f.
- Counts: `gamecut:` line in PROF windows. Gate: memtrace `0x00872F64+0xD2C` max <= baseline + 2, no drift.
