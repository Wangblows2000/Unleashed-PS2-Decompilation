# DMA / memory transfer / cache workstream

Owner files: `src/platform/dc_ps2hw.c`, `src/dma/**`, `tests/dma/**`, this file, `build-dma/`.
All timings are **flycast emulator numbers** (dynarec, `reicast_emulate_framebuffer=enabled`, MMU on as in the game)
unless marked otherwise. They are not Dreamcast hardware timings; see "Emulator model" and "Needs real hardware".

## API (src/dma/dc_dma.h)
| Function | Mechanism | Use for |
|---|---|---|
| `dc_dma_pvr(src, dst_off, len, DC_DMA_TA/VRAM64/VRAM32/YUV, flags, cb, arg)` | SH-4 DMAC ch2 -> Holly (KOS `pvr_dma_transfer`, async), FIFO queue, completion IRQ chains the next request; the end of the last one queued is masked and polled (`c2d_mask`, `c2d_poll`) unless a thread sleeps on it (so bit 19 set in the hang report's IST N is normal while its dma line says `end`) | TA parameter lists, texture uploads >= ~4 KiB |
| `dc_dma_aica(aram_off, src, len, flags, cb, arg)` | G2 DMA ch0 (KOS `spu_dma_transfer`, async), FIFO queue; `len % 32` tail by PIO | sound RAM uploads >= ~512 B |
| `dc_dma_wait / dc_dma_done / dc_dma_last / dc_dma_wait_all / dc_dma_poll` | tickets (per-engine sequence numbers) | synchronisation |
| `dc_dma_phys(p, &contig)` | P1/P2/P3 mask; P0 via UTLB array lookup (MRU cached) | DMA from/to PS2-original (dc_psmem) addresses |
| `dc_dma_wback / dc_dma_purge` | `ocbwb` / `ocbp` per line; whole-cache op at >= 64 KiB / 40 KiB | cache maintenance before device access |
| `memcpy` / `memset` (src/platform/dc_memfast.c) | link-wide `--wrap`: SH4ZAM movca.l + FMOV.D blocks where exact, newlib otherwise (docs/SH4ZAM_ADOPTION.md; replaced `dc_memcpy_movca`, deleted 2026-12-13) | RAM->RAM bulk copies and fills |
| `dc_sq_copy`, `dc_sq_copy_aram` | KOS `sq_cpy` / `spu_memload_sq` | small synchronous device writes |
| `dc_game_memcpy / dc_game_memmove` (dc_gmem.c) | same result as the game's EE memcpy 0x67EB10 / memmove 0x67EBC0 for every overlap; quad path when 16-aligned, newlib otherwise | sdk_map targets for the two game routines (integration hunk 6) |

Rules (also in the header): sources are written back at submit on the caller's own pointer (handles 4 KiB-page cache
synonyms; the request then uses the P2 alias so KOS does no second cache pass); the buffer must not change until the
ticket completes; callbacks run in IRQ context (`DC_DMA_FREE_SRC` defers `free()` to thread context); a TA transfer
must complete before anything else is written to the TA (`pvr_list_finish`, SQ); a texture upload must complete before
the scene that samples it is rendered; **every user of SH-4 DMAC ch2 / G2 DMA ch0 must go through this queue** (a
direct KOS `pvr_dma_*`/`spu_dma_transfer` call while a queued request runs gets EINPROGRESS; a queue start that finds
the channel busy is retried from thread context: `dc_dma_stats.start_fail`).
**Store queues to the TA / texture port (0x10000000-0x13FFFFFF) never overlap a PVR DMA** (System Architecture, ch2-DMA: a CPU
burst there loses DMA data; hw-texfix 2026-12-23), nor start before the port's FIFO is empty (same manual, SH-4 access table): every `sq_lock` goes through `__wrap_mmu_set_sq_addr`
(src/platform/dc_sqmmu.c), which calls `dc_dma_sq`: for such a
destination it returns once the queue and the FIFO (SB_TFREM, SB_FFST) are empty. The other direction: `enqueue` takes KOS's store queue mutex
first when another thread set the queues to that port last, so no DMA starts inside its burst (`sq4_hold`). Before, a
texture pack record under 4 KiB could go out by store queues behind larger records still on their way by DMA (0 cases in a
Spagonia day load and run, so not the cause of the 23 December photos). Flycast finishes a
DMA in its start write, so waits for one never show there; the "TEXCHK:" line gives them as if a DMA took 5 ns a byte (`model_wait`). A refused request (unmapped page)
waits for its queued part and completes its ticket. irq_done compares SAR2 / TCR2 with the request's end (`end_bad`). Flycast never
moves SAR2: "still at the start" is counted apart (`end_start`) until one DMA has moved it, and as wrong from then on, those before included.
Test: tests/mem/vramtest.c.
Requests are split where the physical backing of the source is discontiguous (e.g. PS2 window page boundaries).

KOS facts found while building this (relevant to every agent):
- `genwait_wake_cnt(obj, -1, ...)` returns 0 even when it woke threads (it counts only for `cntmax > 0`). Code that
  reschedules only when the count is nonzero never reschedules: the woken thread then waits for the next timer tick.
  Measured: `dc_dma_wait` on a 256 B G2 DMA took 3.5-10 ms instead of 15 us until `cntmax` was made positive.
- `spu_dma_transfer` / `g2_dma_transfer` do **no** cache write-back of the source (only `pvr_dma_transfer` does, via
  `dma_map_src`). Callers of raw G2 DMA must write back themselves (dc_dma_aica does).
- KOS DMA address helpers (`dma_map_src`, `hw_to_dma_addr`, `g2_dma_transfer`, `cdrom_read_sectors_ex`) compute the
  physical address as `addr & 0x1FFFFFFF`. For PS2-original addresses (P0, UTLB-mapped by dc_psmem) that is wrong:
  translate with `dc_dma_phys()` and pass the P2 alias `0xA0000000 | phys`.
- `cdrom_read_sectors()` is PIO (`cdrom_read_sectors_ex(.., false)`).

## What the CPU may do while channel 2 runs (hw-pwait 2026-12-23)
Since then the CPU writes on while the lists of a spill go to the TA (docs/PVR.md, "The CPU does not wait for a spill"). Sources: *SA* =
Dreamcast/Dev.Box System Architecture, 99/09/03. The same prohibitions stand after each kind of ch2 transfer (texture, YUV, display list).

| Access | Where | Rule | Source, how it is kept |
|---|---|---|---|
| CPU burst (store queue) to 0x10000000-0x13FFFFE0: TA, YUV, texture port | `pvr_prim`, `pvr_list_begin / finish`, `pvr_sq_set32` (KOS pvr_scene.c, pvr_dma.c), `pvr_txr_load` (gs_pvr.c `rec_vram`, blob texture; dc_tex.c), `sq_set32` / `dc_sq_copy` (dc_movie.c) | **forbidden**, waits | SA 2.2 TA FIFO; "could result in the loss of some data". One place: `__wrap_mmu_set_sq_addr` -> `dc_dma_sq` (queue and FIFO empty). The lists' only bursts are `sq_send` (`ta_sync`, then the lock) and `ends_again`; a list's end goes by DMA if one is on its way (below) |
| Another ch2 transfer; writes to SAR2, DMATCR2, CHCR2, SB_C2DSTAT / LEN / ST, SB_LMMODE | dc_dma.c `engine_start` | **forbidden**, waits | SA, same list. One queue, started by the end interrupt; no other user of the channel in the link; LMMODE written at init only |
| TA registers (TA_LIST_INIT / CONT, OL_BASE, limits) during a TA transfer | pvr_ta.c `ta_pass_begin`, `ta_set0`; KOS `pvr_sync_reg_buffer` (render start in the list interrupt) | **forbidden**, waits | used by the transfer. All come after the lists have ended, and the end is the last thing in their transfers. Dev builds check (`bus_free`) |
| YUV converter registers (TA_YUV_TEX_BASE, TA_YUV_TEX_CTRL) | dc_movie.c `row_cb` | **forbidden** during a YUV transfer, waits | used by the transfer. `ta_yuv_begin` waits for the last render and then for everything in the channel 2 queue |
| *Reading* the TA's position (TA_NEXT_OPB) in an open list | pvr_ta.c `ta_opb_sent` | waits | not forbidden, but it lags behind what was sent, and the pointer bound (`opb_ok`) would come out too low: lost triangles. `ta_sync` first; by then the transfer is long over |
| RAM the transfer reads: TA pool chunks | every writer of the pool, `movca.l` ones too | **forbidden**, waits | DMA does not see the cache. `ta_grow` alone hands out chunks and waits for the chunk's ticket. A line belongs to one entry, a chunk is 4 KiB: none is shared. Written back before the first transfer of the run starts. A `movca.l` in a chunk not handed out is an error even if nothing is stored: the line is dirty and will be written back |
| RAM the transfer reads: texture sources | `rec_vram` | waits or pinned | as before: `sync`, or pages pinned for 3 s (ANON); the TA pool is resident .bss in P1 and has no pages (checked at boot) |
| VRAM by CPU, 0x04 / 0x05 / 0xA4 / 0xA5: L2 code pages (dc_cold.c), dc_zvram.c, dc_zram.c, tile matrix (`multi_write`), perf line and event rows (dc_hud.c in the vblank interrupt, dc_crumb.c), hang report (dc_hwwatch.c), texture check | | free, slower | SA 2.6.1: with all DMAs running "the CPU can still freely access those areas which it is normally permitted to access"; it shares the bus. 32-byte bursts as Table 2-1 wants (dc_vramrd.h); the overlays write 1 to 4 bytes through the 32-bit area, as before. What the *render* reads is another matter (retirement clock) |
| PVR registers that no transfer uses: palette RAM, fog colour, stride, clip value, FB_R / SPG, STARTRENDER | pvr_ta.c `render_regs`, `ta_pal`; gs_pvr.c; KOS `pvr_irq` / `vid` | free beside ch2, but palette RAM, fog colour and clip value **not while the PVR draws** (docs/PVR.md, "Registers during a render") | SA 2.6.1; Sega, Notes concerning Drawing System Registers |
| Store queues to other areas (sound RAM: `spu_memload_sq`, `snd_stream`) | aica_*.c, dc_rna.c, KOS | free | the prohibited range is 0x10-0x13; the DMAC does not use the store queues |
| Sound registers and RAM by CPU (KOS `g2_lock`) | aica_*.c, KOS spu / sound | free, may wait | KOS spins there, interrupts off, until SB_FFST shows the SH-4 side's FIFO (bit 5) empty. By the manual ch2 does not pass that FIFO: in SA fig. 2-1 it goes DDT IF -> TA bus -> TA FIFO, whose free space has its own register (SB_TFREM); the SH-4 IF and "RLIF & FIFO" are the root bus's side. SB_FFST names no TA FIFO. Inferred from the figure, no sentence says it. If a console shows otherwise, a sound call stands until the bit drops, at most the rest of the transfer that runs (0.8 ms for 128 KB), all of them together never more than the CPU used to wait. Then: send the register writes of an update together, in a wait for the TA. No deadlock: the transfer ends without the CPU |
| G2 (AICA), G1 (GD-ROM), Maple DMA | KOS, dc_disc.c | free, slower | SA 2.6.1: ch2 and all root bus DMAs may run at once |

**A transfer that loses data is counted, nothing more.** One that never ends: whoever needs it waits, without a limit, and the hang report comes after
10 s with DMAOR, CHCR2, TCR2, C2DST, the queue, SB_ISTERR. The queue goes on after every end, right or wrong. After one with units left (TCR2 not 0) the channel is still on, and
KOS's next `dma_transfer` would wait for it for ever: `irq_done` turns it off (`dma_transfer_abort`) once SAR2 / TCR2 are saved. Counted (perf line field X, hang report):
- `e`: SAR2 / TCR2 not at the request's end (`end_bad`), and the TA's errors: input FIFO overflow (data lost), illegal parameter (a strip without its end:
  one bad strip is enough, a lost line gives one too). KOS reads and clears *all* of SB_ISTERR at every Holly interrupt, so nobody else may look for these bits
  there: `ta_err` is KOS's handler for both events. They are not enabled and cause no interrupt; the count is that of interrupts that found the bit.
  Hang report: ` e<ended wrong>:<SAR2 - start>/<TCR2> o<overflows> i<illegal parameters>`, only when one is not 0.
- `j`: a scene of which the TA stored less than the entries sent must give (src/pvr/ta_itp.h, bench and stats builds; one large scene in 61 or 3). Lost data, or
  the vertex memory was full. Bytes of objects that touch no tile are left out (the TA drops them), so a small loss can hide behind them. This is the
  check that needs no error bit. Flycast's position never moves: no reading there, only a console can show it.

SB_ISTERR 0x04 / 0x08 (vertex or pointer memory full) are not the transfer's and stay in the report's E. Test: tests/pvr/ta_dma.sh.

**Bus.** SB_C2DMAXL stays at its default (bursts of 128 bytes, the CPU goes between them). 800 KB are 6,400 bursts of about 28 bus clocks: 1.8 ms of a
33 ms update in which a cache miss waits its turn. Estimate: 0.7 to 1.8 ms of the 3 to 8 ms no longer waited come back as a slower CPU.

## A list ends without the CPU (hw-tailq, 2026-12-28)
Before: at a list's end the CPU waited until the DMA has sent the rest of the list (`ta_sync`), because the end went by store queue. Three times a scene, and once
more for the uploads (`ta_close`). Column TA of the bench table: 0.5 to 1.1 ms an update, 2.1 in 0x4E (how much of it is these waits, a full pool or the pointer
register is not measured). Now the end is a request in the same queue (pvr_ta.c `list_end`). The CPU goes on; KOS starts the render from the list interrupts, as it does already.

**Order of one scene.** T = thread, Q = channel 2 queue (first in, first out), I = interrupt.
1. T `ta_open`: waits until the scene before is handed over (`ta_busy` 0; the queue first, rule 4), then writes what KOS's `pvr_start_ta_rendering` writes: `curr_*` =
   `next_*`, `ta_checked_ready`, `ta_busy` = 1. No register. TA registers are KOS's `pvr_sync_reg_buffer` (I, at the last render start) and `ta_set0` (T, TA idle).
2. T per list: edits of its entries (`ta_depths`), then write-back, then Q: the entries. No edit after that: `tz_rest` writes a clip line over an entry
   already sent, so `ta_scene` waits before it, if there is such a line (`ta_sync`).
3. T `fog_next`, then Q: the end piece = clip strip if one is due, KOS's blank header (0x80840012 | list type), 32 zero bytes. Then `lists_closed` |= the list,
   `list_reg_open` = none. After the last end piece is queued the render may start at any instruction: nothing it reads is written behind it.
4. T `ta_close`: no wait. The scene's uploads were queued before its last end piece. `pvr_scene_finish` finds all lists closed and sends nothing.
5. I list end: `lists_transferred`; with the last one `render_regs`, `scene_over`, STARTRENDER, TA_LIST_INIT for the other set, `ta_busy` = 0.

**What must hold**
| # | Rule | Kept by |
|---|---|---|
| 1 | No store queue burst to 0x10-0x13 while the queue holds anything | `dc_dma_sq`, as now. The list path takes no `sq_lock` any more, but for a small piece with an empty queue |
| 2 | A piece goes by store queue only if the queue is empty and nothing of ours is pending, else by DMA, however small | one function for all small pieces. A refused DMA: `ta_sync`, lock, store queue |
| 3 | A piece's memory is not written before its ticket is over: pool chunks as now, small pieces from a ring of 8 | `ta_grow`; the ring waits for the ticket of the slot it takes |
| 4 | Every wait for the TA or a render waits for the queue first | KOS's wait sleeps 100 ms and does not look at our queue; `dc_dma_wait` looks every 10 ms and starts a queue that stands (`stalled`) |
| 5 | TA registers by T only with `ta_busy` 0 or all three lists in (`ta_set0`, `ta_pass_begin`) | as now, `bus_free` checks |
| 6 | Position registers (`ta_opb_sent`, `ta_vb_sent`) only after `ta_sync` | as now: this wait stays in the first step |
| 7 | YUV: `ta_yuv_begin` waits for `ta_busy`, the render, then the queue | as now, with rule 4 |

**If something goes wrong**
| Case | What happens | Bound |
|---|---|---|
| DMA end interrupt late | the next request starts later, nothing overtakes | - |
| lost | the event stays in SB_ISTNRM; every Holly interrupt and every wait finds it | a vblank; 10 ms in a wait |
| twice | dropped: an end counts only when C2DST has fallen (`c2d_irq`, 16 reads; `end_early`). Before, a second one that met the next request running stopped the DMAC in the middle with C2DST left on, and no transfer could start again. The reads also catch a C2DST that falls a little after the event, which would refuse the next start (`start_fail`) | a few us |
| gone, SB_ISTNRM bit too | `c2d_wait`: channel off for 5 ms and the request not taken = over; `irq_done` sees by SAR2 / TCR2 what was sent (`end_lost`). Before, every wait went round for ever | 10 to 20 ms in a wait; with nobody waiting, until the next one |
| end piece lost (FIFO overflow, a transfer cut short) | **new**: before, an end by store queue came behind every loss. The list never ends, no render, `ta_open` waits. After KOS's 100 ms, `ends_again`: queue and FIFO empty, interrupts off, no list event pending, no list open: the first closed list that is not in `lists_transferred` gets header and zero line by store queue; the next one, if one lacks, 100 ms later. If list k's end was lost, the entries of k+1 probably went into k, k ended with k+1's end, and k+1 is the one missing: one picture is wrong | 100 ms a list, reported as `render_tmo` and `list end sent again` |
| list event late | the scene is drawn later. Later than 100 ms: a second end goes to a list that has ended; what the TA does then is **not known** (before: only the wait). The look and the burst are one, interrupts off, so a second end cannot reach the next scene | - |
| Holly error (pointer or vertex memory full, illegal parameter) | `scene_over` in the render start reads bits and positions, with all lists in: exact as now. The scene is held | - |
| queue full (64) | `enqueue` waits for one request, as now | one request |
| draw thread switched off between two pieces | the TA waits inside a list; it has no time limit | - |

**Pause, stage change:** nothing of their own: both draw through `ta_open`. VRAM given back at a stage change is reused by scenes *closed*, and a closed scene
could be waiting for its render before, too. **Movie:** rule 7. **Video mode:** set at boot only (dc_mmucheck.c, before `ta_init`); nobody else calls `vid_set_mode`
or `pvr_shutdown`. **Exit** stops the machine.

**Assumed, no console has shown it here**
- A1: when the TA reports a list's end, the transfer that brought the end is over, so TA_LIST_INIT in that interrupt is not beside a TA transfer. KOS's own DMA mode
  relies on the same (zero line at the end of the buffer, the render started by the list interrupt). In that interrupt the queue may still count the transfer as
  running (the handlers go from the low bit up, the DMA's is behind the lists'): nothing in the render start may ask it.
- A1b: *texture* transfers of the next picture may run while that interrupt writes TA_LIST_INIT. Possible before, more often now.
- A2: the TA takes the next list's header right after the zero line, without a pause. KOS's store queue mode does that today, DMA has not.
- A3: single transfers of 32 to 192 bytes are as good as long ones. (Tails under 4 KB of open lists go so since hw-pwait.)
- A4: a list may be ended by hand after a loss (header and zero line).

**What it cannot give:** the wait on a full pool stays (the pool is what is being read), so does the time the TA needs: where the next scene opens at once, the wait
moves to `ta_open`. Each end piece costs an interrupt, about 6 us, 3 to 5 a scene.

**Checks.** `sh tests/pvr/ta_tail.sh`: the whole channel 2 queue, the send, open and close side of pvr_ta.c and KOS's PVR interrupt against a model of DMAC, Holly and TA that
moves on at every basic block, so interrupts fall at each of them; then transfer ends lost, reported twice, late, end-of-lists lost, list events 3 ms late. Every scene must be drawn
once, with all its entries in order, its textures and its fog. Flycast ends a DMA in its start write and shows none of this.

## Emulator model (why some numbers below are not hardware numbers)
flycast (`~/src/flycast`, core/hw/sh4/sh4_cycles.cpp, sh4/modules/dmac.cpp, aica/aica_if.cpp):
- CPU time is an issue-cycle model; the first 3 memory operations of every dynarec block cost +5 cycles with the MMU
  on (+2 off), later ones are free. Tight loops (one block per iteration) are penalised, unrolled loops are not.
  There is no operand-cache model (non-STRICT builds): cache hits/misses, write-back traffic and bus contention
  cost nothing, and missing cache maintenance is **not detected** (integrity tests here cannot catch coherency bugs).
- SH-4 DMAC ch2 (TA / texture) completes instantly inside the start register write (zero transfer time).
- G2 (AICA) DMA is modelled at 16 bit @ 25 MHz = 50 MB/s (completion IRQ after `len * 4` SH-4 cycles).
- G2 FIFO waits for PIO / SQ to sound RAM are not modelled.

## Benchmark matrix (tests/dma/dmatest.c, emulator, us per operation; MMU on)
Source/destination 32-byte aligned, P1 RAM unless noted. "submit" = CPU time of the call (incl. cache write-back),
"wait" = until data has arrived. Raw output: `build-dma/run_test/serial.txt` (`BENCH name bytes ns MB/s`).

| Path | 64 B | 256 B | 1 KiB | 4 KiB | 16 KiB | 64 KiB | 256 KiB | 1 MiB |
|---|---|---|---|---|---|---|---|---|
| memcpy (newlib SH-4) RAM->RAM | 1.2 | 4.1 | 15.6 | 64.4 | 247 | 987 | 3949 | 15781 |
| game memcpy 0x67EB10 (mips2c), 16-aligned | 0.8 | 1.8 | 5.8 | 21.6 | 85 | 340 | 1360 | 5424 |
| dc_memcpy_movca (pref + movca; deleted 2026-12-13) | 0.6 | 1.6 | 5.8 | 22.2 | 88 | 349 | 1397 | 5589 |
| dc_game_memcpy, 16-aligned | 0.8 | 1.8 | 6.7 | 20.4 | 80 | 319 | 1275 | 5097 |
| SQ -> RAM (sq_cpy) | 3.3 | 4.0 | 7.0 | 19.1 | 67 | 260 | 1031 | 4110 |
| SQ -> VRAM (pvr_txr_load) | 3.7 | 4.4 | 7.4 | 19.4 | 68 | 260 | 1032 | 4117 |
| CPU 32-bit stores -> VRAM (P2) | 1.2 | 4.3 | 16.8 | 66.9 | 277 | 1069 | 4280 | 17105 |
| ch2 DMA -> VRAM64, submit | 13.2 | 13.0 | 13.2 | 14.3 | 18.0 | 48.7 | 48.8 | 48.9 |
| ch2 DMA -> VRAM64, wait | 13.1 | 13.2 | 13.5 | 14.4 | 18.2 | 48.9 | 48.9 | 49.0 |
| PIO -> sound RAM (spu_memload) | 3.2 | 10.9 | 41.8 | 165 | 659 | 2632 | 10528 | 42106 |
| SQ -> sound RAM (spu_memload_sq) | 6.5 | 7.3 | 10.3 | 22.3 | 71 | 302 | 1035 | 4118 |
| G2 DMA -> sound RAM, submit | 10.8* | 5.5 | 5.7 | 6.7 | 10.5 | 41.5 | 41.2 | 42.7 |
| G2 DMA -> sound RAM, wait | 11.0 | 21.9 | 37.6 | 98.9 | 349 | 1363 | 5294 | 21024 |
| cache write-back, range (above dirtying) | 0.2 | 0.3 | 0.6 | 1.7 | 6.5 | 26 | (whole) | (whole) |
| cache write-back, whole OC | 35 | 34 | 34 | 34 | 34 | 34 | 34 | 34 |
| cache purge, range | 0.2 | 0.3 | 0.5 | 1.4 | 5.3 | 21.6 | (whole) | (whole) |
| cache purge, whole OC (movca+ocbi 16 KiB) | 21 | 21 | 21 | 21 | 21 | 21 | 21 | 21 |
| cache invalidate, range | 0.1 | 0.2 | 0.4 | 1.4 | 5.2 | 20.6 | 82 | 328 |

\* 64 B G2 DMA completes inside the submit in flycast (<= 512 cycles), so the IRQ is counted there.
The cache rows subtract the cost of dirtying the lines (memset of min(n, 16 KiB)) from the measured total.

TA submission per scene (OP list of 3-vertex strips, parameter bytes):
| Path | 992 B | 4 KiB | 16 KiB | 64 KiB | 256 KiB |
|---|---|---|---|---|---|
| SQ (pvr_prim) | 4.7 | 16.7 | 64.7 | 257 | 1039 |
| ch2 DMA + wait | 13.7 | 14.7 | 18.5 | 33.9 | 49.2 |

Alignment (4 KiB / 64 KiB, MB/s): newlib memcpy 66 (aligned or s=d+2/+8/+16) and 39 (src or dst odd);
game memcpy 0x67EB10: 189 when src and dst are both 16-byte aligned, **15 for every other alignment** (byte loop:
the EE routine has only a 16-byte quad path and a byte path). dc_game_memcpy: 200-205 (16-aligned), 63-66 (same
4-byte phase: s2/d2, s4/d0, s8/d8), 39 (odd). `test_gmem`: byte-exact vs the translated originals, 6000 cases.

### Crossovers (emulator)
| Destination | CPU path | DMA beats it (CPU time) above | Notes |
|---|---|---|---|
| texture VRAM | SQ (pvr_txr_load) 19.4 us @ 4 KiB | ~2.5-4 KiB (fixed ~13 us submit) | per-request cost is IRQ + KOS DMAC setup; on HW the transfer itself also overlaps with CPU work |
| TA | SQ (pvr_prim) 16.7 us @ 4 KiB | ~3.5 KiB | DMA TA must finish before `pvr_list_finish` |
| sound RAM | PIO 41.8 us @ 1 KiB, SQ 10.3 us @ 1 KiB | PIO: ~128 B; SQ: ~512 B | flycast models the G2 bus rate for DMA only; HW PIO/SQ also wait on the G2 FIFO |
| whole-cache vs range write-back | range 26 us @ 64 KiB, whole 34 us | ~86 KiB (emulator) | KOS uses 64 KiB (65560) / 39 KiB (39936) from HW; dc_dma keeps KOS's values |

## Transfer ledger
Path / mechanism / size / frequency / before -> after / hardware verification. Frequencies come from the code
(static audit) and the snapshot run. The instrumented game run is pending (see Audit / Runtime).

| # | Path | Mechanism now | Size | Frequency | Before -> after (emulator) | HW verified |
|---|---|---|---|---|---|---|
| T1 | EE DMAC ch0/ch1/ch2 chain walker (dc_ps2hw.c) | zero-copy: consumers read packets in place through the dc_psmem map | per kick: tags + data | see Audit | VIF payloads in the following packet were lost (TTE `ref`+UNPACK/DIRECT, split UNPACK/MPG/DIRECT, FIFO writes): 7 of 10 chain tests failed -> 10/10; split payloads are staged (copy only when actually split) | no (logic only) |
| T2 | dc_ps2hw report (serial) | printf every 64 kicks -> first 4 kicks then every 10 s | ~600 B text | per 64 kicks -> per 10 s | removes a frame-rate-proportional polled-serial cost (~50 ms per report at 115200 baud, estimate) | no |
| T3 | TA parameter lists (pvr_ta.c / dc_gs_pvr.c flip) | SQ (pvr_prim) / KOS pvr_dma_load_ta blocking | up to 576 KiB / frame (arena caps) | per frame | 256 KiB: 1039 us SQ -> 49 us DMA (+ async overlap possible) | no |
| T4 | GS IMAGE -> texture VRAM (dc_gs_pvr.c view_convert) | SH-4 conversion into memalign buffer, then pvr_txr_load (SQ) | 128 B .. 2 MiB | per new texture | 64 KiB: 260 us SQ -> 49 us DMA submit, buffer freed by DC_DMA_FREE_SRC | no |
| T5 | GS IMAGE payload -> raw upload buffer (dc_gs_pvr.c xfer_feed) | memcpy | <= 1 MiB per upload | per upload | not converted: the conversion reads the raw buffer later (lazy) | - |
| T6 | VQ textures (dc_tex.c) | pvr_txr_load (SQ) | file size | showcase only, not reached by the game | no change | - |
| T7 | sound driver SIF DMA -> AICA PCM ring (dc_rna.c dma_one) | spu_memload (PIO) | per SIF descriptor | per PCM transfer | hunk 4: 1 KiB 41.8 us PIO -> 5.7 us G2 DMA submit; 64 KiB 2632 -> 41 us | no |
| T8 | GD-ROM reads into PS2-mapped buffers (dc_disc.c) | G1 DMA into 32 KiB bounce + memcpy (PIO before) | sectors | per file read | hunk 5: G1 DMA straight to the physical pages, no bounce memcpy (newlib memcpy 66 MB/s emulator: ~16 ms SH-4 time per MiB saved) | no |
| T9 | game memcpy 0x67EB10 / memmove 0x67EBC0 (translated EE newlib) | mips2c C -> dc_gmem.c via sdk_map (hunk 6) | see Audit | see Audit | not 16-aligned: 15 -> 39-66 MB/s; 16-aligned: 193 -> 205 MB/s; byte-exact (test_gmem) | no |

## Audit
### Static: every bulk-transfer site in platform code (grep of src/, 2026-12-07)
| Site | Mechanism | Size | Trigger | Action |
|---|---|---|---|---|
| dc_ps2hw.c vif_stream staging | memcpy into 4 KiB per-VIF buffer | payload words | only when a VIFcode's payload is split across DMA packets | none (zero-copy otherwise) |
| dc_gs_pvr.c:159 / pvr/gs_pvr.c:224 xfer_feed | memcpy GS IMAGE payload -> raw upload buffer | up to the texture size | every GS IMAGE transfer | keep (conversion reads it later) |
| dc_gs_pvr.c:298 / pvr/gs_pvr.c:408 view_convert | SH-4 conversion, then `pvr_txr_load` (SQ) | 128 B .. 2 MiB | first use of a texture view | hunk 3: ch2 DMA >= 4 KiB |
| dc_gs_pvr.c:690 / pvr/pvr_ta.c:35 | `pvr_prim` (SQ) / `pvr_dma_load_ta` | lists, up to arena size | every frame | hunk 2: shared ch2 queue >= 4 KiB |
| dc_tex.c:18 | `pvr_txr_load` (SQ) | VQ file size | showcase.c only (not the game) | none |
| dc_rna.c:287 dma_one | `spu_memload` (PIO) | SIF DMA descriptor size (PCM ring) | every PCM transfer from the sound driver | hunk 4: G2 DMA >= 512 B, else SQ |
| dc_rna.c:298 | memcpy <= 0x880 B command packet | <= 2176 B | per sound command | none (small) |
| dc_disc.c:73 raw_read | G1 DMA into 32 KiB bounce + memcpy | <= 32 KiB per chunk | reads into PS2-mapped (P0) buffers | hunk 5: DMA straight to the physical pages |
| dc_disc.c:199 | memcpy from the sector cache | < 2 KiB | partial-sector reads | none |
| cri_adxf_dc.c:246 | memcpy zcache -> jbuf | <= one slot | compressed-entry reads | none (inflate dominates) |
| dc_adx.c:92 | memcpy ADX frames into the decode ring | frame size (18 B/ch) | ADX streaming | none (small) |
| dc_inflate.c:174 | memcpy stored blocks | block size | inflate | none |
| dc_psmem.c:65 | memcpy + PSDATA read | 4 MiB once | boot | none (one-time) |
| translated game code | `func_0067EB10` memcpy / `func_0067EBC0` memmove (EE newlib, mips2c) | any | every game copy | see "game memcpy" below |

### Runtime
Game snapshot `build-snap/gdi/disc.gdi` (2026-12-07 22:13, SQCHECK=1, RAM32=1, 1800 fields = 30 emulated s; raw:
`build-dma/run_base/serial.txt`). The game is still in setup (Squirrel scripts, no GS frame yet), so per-frame
transfers (TA lists, texture uploads, PCM streaming) do not occur in this window.
- EE DMAC: 4 VIF1 kicks, 0 GIF kicks, 58 tags (49 `ref`, 3 `call`/`ret`/`end`), 27 UNPACK (1764 B), 4 MPG (6432 B),
  27 DIRECT with **0 qwords delivered** and **322 "bad" VIFcodes**: this is the old walker losing the payload that
  follows a VIFcode in the next packet (TTE `ref` packets). The rewritten walker passes the same patterns in
  `tests/dma/viftest.c` (old: 7 of 10 fail; new: 0 fail, staged words 0 for TTE cases).
- GS-PVR: frames 0, uploads 0. Disc: AFS partition load + `.one` archive reads (adventure.one 193 sectors,
  test_tes_npc.one 164 sectors) at boot. psmem: 4 MiB PSDATA window read + 13 MiB heap setup once.
- Instrumented run (per-function calls/bytes/alignment/time/top callers: `tests/dma/instr.c` via `--wrap`,
  `build-dma/Makefile.game`): built objects are ready, the whole-game link is pending. Reason: the current game build
  hangs early in the async ADXF open (GD-ROM agent fixing), and whole-game links are exclusive machine-wide.
  Command once the game boots past it: `tools/memguard.sh 1500 make -f build-dma/Makefile.game
  build-dma/game/unleashed_instr.elf`, then `python3 tools/make_gdi.py build-dma/game/unleashed_instr.elf
  build/disc_dev build-dma/game/gdi` and `OUT=build-dma/run_game tools/run_flycast.sh
  build-dma/game/gdi/disc.gdi 1800`; read the `DMAI` lines (callers: `sh-elf-addr2line -f -e <elf> <pc>`).

### game memcpy (T9)
The translated EE memcpy 0x67EB10 is the copy routine of all translated game code. It copies by bytes unless src
and dst are both 16-byte aligned (15 MB/s emulator), e.g. any 4- or 8-byte-aligned struct/array copy.
`dc_game_memcpy` / `dc_game_memmove` (src/dma/dc_gmem.c) give the same bytes and return value in every overlap and
alignment case. `test_gmem` checks this byte-for-byte against the translated originals: 6000 cases, 3722 of them
overlapping, 0 mismatches. They are 2.6-4.4x faster for unaligned copies and 6% faster for 16-aligned copies.
Recommendation: map both in sdk_map (integration hunk 6). This does not depend on the runtime profile, because no
case is slower.

## Needs real hardware
None of the following can be measured or verified in flycast (no operand-cache model, instant ch2 DMA, no G2 FIFO
wait model, block-based memory cost). Run `build-dma/dmatest.elf` on a console (serial output) to settle them.
1. Cache coherency of every DMA path (missing write-back/purge is invisible in flycast). dmatest `pvr_vram64_dirty_src`,
   `aica_dma_*`, `concurrent_data` check data integrity and would catch it on HW.
2. ch2 DMA transfer time and its overlap with CPU work (flycast: 0). Bus contention with SQ/CPU traffic.
3. Whole-cache vs range write-back crossover (KOS uses 64 KiB / 39 KiB from HW; flycast says ~86 KiB).
4. G2 FIFO cost of PIO/SQ writes to sound RAM (spu_memload, spu_memload_sq): HW waits on the FIFO, so the
   PIO -> G2 DMA gain should be larger on HW than measured here.
5. Ranking of newlib memcpy vs game memcpy 0x67EB10 vs movca for the 16-byte-aligned case (flycast penalises
   the first 3 memory ops per block, so per-iteration cost of short loops is distorted).
6. OC RAM mode (CCR.ORA, 8 KiB on-chip RAM at 0x7C000000) is untested: KOS does not enable it; flycast emulates the
   addressing but not the timing.
7. Serial `printf` cost of the dc_ps2hw report (estimated ~50 ms per report at 115200 baud).
8. GD-ROM G1 DMA straight into UTLB-mapped pages (hunk 5): the physical address is correct by construction, but the
   G1 bus behaviour with 4 KiB-page fragments is HW-only.
