# experimental_disc: slim, minimum-ping disc I/O (experiment)

User goal (2026-12-14): CPU load is the biggest performance cost, mostly disc waits. Replace the PS2-shaped disc path
with a slim Dreamcast one that works with the original game code and assets without crashing. Load times and loading
screens may get longer. This directory holds that experiment; the default build does not use it.

## Current path (map, b183; file:line in src/)
- Every drive command goes through platform/dc_disc.c. Reader thread `gdrom` (prio DEFAULT-1) pops a FIFO
  (dc_disc_submit :317, front=1 = urgent). raw_read :204 does DMA direct, P0 split by physical page, or bounce. cmd_read
  :187 calls cdrom_read_sectors_ex (3 retries). Callers wait in dc_disc_wait :340 (cond_wait_timed 2 s). There is an
  8-sector LRU cache (:446) and a DCZ1 whole-file inflate (:408).
- CRI ADXF (all of ONEPS2.AFS), platform/cri_adxf_dc.c:
  - OpenAfs does an async header read or claims the boot read-ahead.
  - ReadNw :1289 → start_job :919: stored entries are 64-sector chains resubmitted on `gdrom`. Compressed entries
    (DCZ1/2) go to worker `adxf` (inflate ring, 4x16 sectors).
  - GetStat :1256 is polled by the game every frame or in spin loops (s116_func_00502080 a3=0, s116_func_00504D20).
    Polls closer than 4 ms boost `adxf` and thd_pass.
- Other callers, all synchronous dc_disc reads on the calling thread: FILEIO/cdvd RPC (dc_rpc_iop.c, dc_rpc_cdvd.c),
  code overlays (dc_overlay.c), SE banks (aica/sebank.c), ADX/AIX streams (aica/cri_adxt_dc.c, worker `aica-adxt`,
  16-sector reads), movies (movie/dc_mwsfd.c, 16-sector reads on the game thread), PSDATA.BIN (dc_psmem.c),
  COLD.BIN pager (mem/dc_lzp.c, dc_cold.c).
- Cost per async AFS read: game thread → queue → `adxf` ↔ `gdrom` → cond broadcast → the game polls GetStat. That is
  four thread switches plus a poll loop that burns CPU (func_006A62F8 runs CRI server steps between polls).

## Implemented (b188, `make dist EXPDISC=1`; adds -DDC_EXPDISC)
- Item 1 was dropped after the b186 hardware hang. dc_disc stays src/platform/dc_disc.c with its one `gdrom` drive
  thread. Running KOS cdrom on the game's EE threads hung before the first frame:
  - main was spinning in the timer/poll path and every other thread was blocked;
  - EE threads can run with IRQs masked and hold the EE token;
  - the bounce buffer could be re-entered from a page fault during a read.
  The drive thread costs one handoff per command. Fewer, larger commands (items 2-4) cut that cost instead.
- cri_adxf_dc.c, items 2 and 3 below:
  - ADXF_ReadNw completes before it returns.
  - No `adxf` worker: DCZ1/DCZ2 inflate runs on the caller's thread, and the ring/prefetch buffers go back to the
    pool after each read.
  - No boot read-ahead or prefetch.
  - Stored entries are one drive command up to 2 MiB (was 64-sector chunks).
  - No GetStat busy-wait boost.
- Streams, item 4: ADXT and movie reads are 32 sectors (RCACHE in src/aica/cri_adxt_dc.c, STAGE_V/A in
  src/movie/dc_mwsfd.c, under DC_EXPDISC). That is 64 KiB per buffer, not the 64 sectors first planned: +32 KiB per
  stream buffer instead of +96 KiB, to stay inside the 16 MiB plan.
- Flycast real-BIOS run (b186 first cut): boots, plays the opening movie with 7% drops (b183 default build: 76%).
- Hardware (b186, threadless dc_disc): hang before the first frame. Report: `HANG beat 0`, main in __dreamcast_get_ticks called from
  dc_GetTimerSystemTime (a game busy-wait on the system time), every other thread in genwait_wait. Cause taken to be
  the threadless dc_disc (above); b188 keeps the drive thread.

## Design (slim path)
1. **dc_disc without a thread.** Every read runs cdrom_read_sectors_ex on the caller's thread. KOS serialises the drive
   with its G1 semaphore and sleeps on the DMA-end IRQ, so no CPU is used while waiting. Keep the same API
   (dc_disc.h: read_lba / read / read_bytes / read_file_z / open / submit+wait):
   - submit runs the read at once and marks it done.
   - wait returns immediately.
   - done callbacks run inline.
   Drop the queue, the reader thread, the 2 s cond waits, the urgent ordering and the read-ahead. Keep raw_read's
   DMA / P0-split / bounce logic and the retries. Keep a 2-entry sector cache (directory walk, head/tail sectors).
2. **One command per contiguous run.** No 64-sector chunking: read the whole stored AFS entry in one DMA when the
   destination is 32-byte aligned P1/P2 (P0: one command per physical run). Fewer commands = fewer seeks/pings.
3. **ADXF synchronous.**
   - ReadNw reads (and inflates) the whole request before returning and sets the stat to ADXF_STAT_READEND. GetStat
     is then a plain field read, so the game's spin loops exit at once and per-frame polling costs nothing.
   - Remove the `adxf` worker, the read-ahead table, the BUSY_MS boost and the async header read (OpenAfs reads the
     header synchronously).
   - Keep the DCZ1/DCZ2 inflate (it now runs in the caller), the page refill hooks (adxf_refill) and every public
     ADXF_* entry point in cri_adxf_dc.h.
4. **Streams stay as they are.** ADXT and movie streams already use blocking 16-sector reads. Make them 64 sectors to
   cut commands by 4x (ring sizes in cri_adxt_dc.c / dc_mwsfd.c; RAM cost +96 KiB each, check the 16 MiB plan).
5. **COLD.BIN / overlay page-ins** unchanged (already synchronous in the faulting thread). They just lose the
   queue hop.

Risks to watch:
- **Movies and ADX:** they keep reading while the game runs. A long synchronous AFS load stalls them, so audio may
  underrun during loads. That is accepted ("loading times be damned").
- **Disc reads in IRQ / no-block contexts:** dc_cold.c marks `gdrom` no-block. With no `gdrom` thread, check
  dc_vm_noblock_thread callers. No read may run with IRQs masked.
- **CRI server state machines:** a ReadNw that completes before returning must still look like
  "started → busy → end" to code that reads intermediate stats. Look for code that expects ADXF_STAT_READING once:
  grep the decomp for GetStat == 2.
- **Host tests** compile cri_adxf_dc.c (Makefile:368-373, tests/gdrom/Makefile:19-29). The experiment keeps its own
  copies here, so those stay on the original.

## Integration plan
- Files here: `dc_disc.c`, `cri_adxf_dc.c` (start as copies of src/platform/ and slim them down), same headers as src.
- Makefile: `EXPDISC=1` →
  `SRCS := $(filter-out src/platform/dc_disc.c src/platform/cri_adxf_dc.c,$(SRCS)) experimental_disc/dc_disc.c experimental_disc/cri_adxf_dc.c`,
  plus a rule `build/obj/expdisc/%.o: experimental_disc/%.c` with `-Isrc -Isrc/platform`. Add EXPDISC to CONFIG_VARS
  so objects rebuild when it changes. Build with `make dist EXPDISC=1` (or the Deck: `tools/deck/deck.sh build NAME
  dist` with EXPDISC=1 in its make args).
- Test, in this order:
  - Real-BIOS Flycast boot to the caution screen, then the Sega logo and the opening movie (HANDOFF "Real hardware
    boot" has the command).
  - Dragon Road act 1 from the title.
  - Compare `[io]` command counts and the GS-PVR / ps2k CPU lines against the default build in a dev (PROF) build.
- When it is better and stable it replaces src/platform/dc_disc.c and cri_adxf_dc.c (no lasting switch: the
  no-feature-flags rule).
