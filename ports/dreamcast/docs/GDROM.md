# GD-ROM asynchronous I/O and asset loading

Owner: gdrom workstream. Files: `src/platform/dc_disc.[ch]`, `cri_adxf_dc.[ch]`, `dc_inflate.[ch]`, `dc_rpc_cdvd.c`,
`dc_rpc_iop.c`, `tests/gdrom/**`, build output `build-gdrom/`.

## How the game loads (traced)

- All game data comes from `ONEPS2.AFS` through CRI ADXF. The DC disc holds a DC AFS: same ids and order, every
  entry is `DCZ1` (updated 2026-12-10: entries > 64 KiB are DCZ2 with streams <= 64 KiB) (`'DCZ1'`, u32 raw size, u32 compressed size, u32 0, raw deflate). There are 4783 entries.
  Median compressed size is 16 KiB (raw 59 KiB). The largest compressed entry is 2 MiB.
- Loader state machine `func_000D4810` (one file per step, one step per frame):
  1. Open by id: `func_000E3FA0`/`E3FD0` call `ADXF_OpenAfs` 0x6A1BF0.
  2. Poll `ADXF_IsOpenDone` 0x6A16B8 once per frame (at boot: in a tight loop). Each failed poll increments a
     global counter (gp-0x52F8 = 0x872C78); at 0x97 (151) the loader closes the handle and reopens the file.
  3. Call `ADXF_GetFsizeSct` 0x6A29F8 and shift left by 11, then allocate.
  4. Read through `func_00502080` with a3=1, which calls `ADXF_ReadNw` 0x6A2370 asynchronously.
  5. Poll `ADXF_GetStat` 0x6A2D00 once per frame until READEND, then call `GetNumReadSct` (result ignored) and Close.
- Synchronous path: `func_00502080` with a3=0 busy-loops on `GetStat` + `func_006A62F8`.
- CRI contract (from disassembly):
  - ReadNw returns -3 on bad arguments, 0 while a read is running, and -1 with ERROR status if the open failed.
  - Otherwise it returns n = min(nsct, fsize - pos). n == 0 gives READEND.
  - Stop: READING becomes STOP with nread = sectors done and pos unchanged; READEND becomes STOP.
  - GetStat is a pure read.
- The IOP paths are `dc_rpc_cdvd.c` (sceCdRead by LSN) and `dc_rpc_iop.c` (FILEIO). Both are synchronous RPCs in the
  original client and stay synchronous.

## Design

- `dc_disc.c`: a single reader thread `gdrom` (prio PRIO_DEFAULT-1) issues every drive command. Requests are
  `dc_disc_req` {lba, nsct, buf, done-callback}, queued FIFO; synchronous reads go to the front of the queue.
  - Transfer mode per request:
    - G1 DMA straight into the buffer (`gd_read`, src/platform/dc_gdread.h) if it is 32-byte aligned and in
      P1/P2. The reader sleeps until the DMA's end interrupt, so the CPU is free.
    - TLB-mapped PS2 addresses (P0, 32-byte aligned): `dc_dma_phys` (src/dma) gives the physical address and the
      contiguous length; the range is purged from the operand cache through its own virtual address, and the
      DMA goes to the uncached P2 alias, split at physical page breaks. Needs `src/dma/dc_dma.c` in the link (weak
      symbols); without it, or for unaligned buffers, the transfer uses the 32 KiB bounce buffer plus memcpy.
  - A failed read is repeated (`dc_gdread.h`): nine tries with growing pauses, about 30 s, the drive started again from the third failure on; then the FATAL screen
    (a drive that never answers: four tries of 15 s and the starts between them, 1 to 2 minutes).
    A read-ahead gets two tries at once. Music (`rd_piece`, cri_adxt_dc.c) pauses on its own thread and plays silence for a piece that stays bad.
  - Every read is judged by the BIOS's first answer (it gives it once, then "not found", which KOS takes for good) and by a mark in the
    last 32 bytes. A failed, lost, short or endless read (15 s + 10 ms a sector) is aborted and repeated up to 8 times, with drive
    restarts. One that stays bad stops the game with file and sector on the screen; a read-ahead only fails. `gd rt.. f..` in the hang
    report and `G a/b/c` in the perf overlay count repeats, drive starts, wrong pages. Host test: `make th-gdread` (fake BIOS).
  - A 5-sector LRU cache serves partial head/tail sectors (`dc_disc_read_bytes`).
  - File table: `dc_disc_init` reads every directory once (one pass, breadth first as `make_gdi.py` lays them out) into a
    table path hash -> lba, size (345 files, ~4 KiB); `dc_disc_open` never reads the disc. The directories lie at the
    inner edge, the data at the outer one: a lookup on the disc cost 0.17-0.75 s of seeks per stage load.
- `cri_adxf_dc.c`: true Nw semantics. `ReadNw` returns at once. `GetStat` reports READING until the data is in the
  caller's buffer, then READEND (the status is written last, after the data and counters).
  - Raw entries: chained 64-sector requests, completed on the reader thread.
  - DCZ1 entries: an `adxf` worker thread (PRIO_DEFAULT+1) inflates while the reader streams compressed data
    through a 2 x 32-sector ring (64 KiB slots, one ANON frame and one drive command each; 4 x 16 sectors until
    2026-12-20: same RAM, 44% fewer DCZ4 commands, tests/gdrom/host_loadcount.c). Decompression overlaps the next read.
  - `OpenAfs` reads the header sector asynchronously. It also prefetches the first 32 sectors of the entry into a
    shared buffer (parsed there in place, no header copy), so a small file is fully read by the time the game calls `ReadNw`. No sector is read twice.
  - `IsOpenDone` is 1 at once for a valid handle (CRI: an AFS open needs no disc access, the partition table is
    resident). So are the inflated sizes: ONEPS2.AFS has a size list behind its table (from the next sector: 'USZ1', entry
    count, inflated bytes / 32 of each entry, 0 = not listed; `build_dc_afs.py` `write_table`), packed into the resident
    table's free bits (no RAM). GetFsize* answers from it while the header is on its way, and the game's `ReadNw` returns at
    once: the job waits for the header on the `adxf` worker; a header that cannot be read ends it with ERROR. Entries
    without a listed size, platform reads (music) and Close wait for the header. Once the header is there, its size counts.
  - Boot read-ahead: when a file's read ends (READEND of its inflate job, else Close) and after each partition
    load, the head (up to 32 sectors, 64 KiB) of the file the measured boot order says comes next is read into the
    shared buffer, queued behind other work, as one request. A matching OpenAfs (same absolute LBA) takes it over:
    no open wait, and a small entry is already in RAM. A claim while it is in flight waits for it (never longer
    than the open's own prefetch). A wrong guess
    costs one background read. Reads issued through `ADXF_DcReadSync` (platform self-test/tools) do not drive it.
    Stage files are not in the table: they lie in load order (`assets/afs_order.txt`), so after one stage file the next
    entry on the disc is read ahead, for every stage (`stage_next`; after the last one the start timetable, 4666 day / 4676 night).
    Table: `g_ra_def` in cri_adxf_dc.c (from `tests/gdrom/parse_trace.py` ids); `ADXF_DcSetReadAhead` replaces
    it, `adxf_dc_readahead = 0` (or `-DADXF_DC_RA_DEFAULT=0`) disables it.
  - DCZ2 entries (build agent's `--leaf-share`, patch `assets/tools/dcz2_adxf.patch` applied 2026-12-08): segment
    list of raw-DEFLATE streams at output offsets, read in disc order through the same ring; the open's head
    (prefetch / read-ahead) serves the first span.
  - `dc_disc_read_file_z`: whole file into memory; a DCZ1 file is inflated while its later chunks (2 x 64 KiB in
    flight) are read; a stored file is read as is. Candidate loader for PSDATA.BIN (integration patch).
  - Sync objects (mutex/condvar/semaphores) are initialised at run time on first use: a soft restart (exit ->
    entry after HEAP EXHAUSTED) clears .bss but keeps .data, so static initialisers kept stale semaphore counts.
  - If GetStat is polled less than 4 ms apart (a busy-wait, i.e. the sync path), the worker is boosted to
    PRIO_DEFAULT-1 so the waiter does not starve it. Otherwise the worker runs below the game thread (no yield:
    see "Rejected" below).
- `dc_inflate.c`: reentrant streaming inflater (refill callback, yield hook). It has a 10-bit fast Huffman table
  and a bounds-check-free inner loop. It also fixes a stored-block bug that dropped buffered bytes.
- `ADXF_DcReadSync` = ReadNw + wait. `cri_adxf_dc.h` maps `ADXF_ReadNw` to it for platform callers (main.c,
  showcase.c, dc_adx.c), which use the data at once. Game code reaches the asynchronous ReadNw via sdk_map.

## Ledger rows

| System | Status | Notes |
|---|---|---|
| CRI ADXF ReadNw/GetStat/Stop/Close | Replaced (native, async) | CRI status codes and return values kept. Divergences: no 64-byte buffer alignment requirement; a partial read of a DCZ1 entry inflates the whole entry once into a cache. |
| ADXF OpenAfs / IsOpenDone | Replaced (native, async) | Header read is queued at open; IsOpenDone is 1 at once (CRI: AFS open needs no disc access). GetFsize*/ReadNw/Close wait for the header. |
| ADXF boot read-ahead | Added (DC only) | Head of the next boot file read during the game's CPU gap after Close. Game-visible results unchanged (same sizes, status sequence, data); only timing differs. |
| GD-ROM DMA into PS2-mapped memory | Native (src/dma) | Physical address + cache purge + P2 alias instead of bounce + memcpy. Data identical (test ELF). |
| ADXF LoadPartitionNw | Replaced (sync) | Called once at boot; returns READEND. |
| cdvd N-cmd Read, FILEIO read | Replaced (sync, via the reader thread) | Same data. The bounce buffer moved into `dc_disc_read_bytes`. |

## Correctness tests

- `make -f tests/gdrom/Makefile host` (host, zlib reference):
  - `host_inflate`: 40 synthetic streams x 4 decode modes, plus every DCZ1 entry with random refill spans. Result:
    ok, 4783 entries.
  - `host_adxf`: ADXF over the DC AFS for all 4783 entries (whole read, EOF, partial read, Stop rules). It writes
    `build-gdrom/afs_crc_host.txt`. Result: ok.
- DC (flycast): `gdbench` verify mode reads each entry through the async ADXF path and through the old synchronous
  algorithm, then compares the CRCs with the host list.

## Measurements
All numbers are EMULATOR (flycast-headless, HLE BIOS, `reicast_emulate_framebuffer=enabled`; early runs used the since-removed RAM32 dev mode, now stock 16 MiB only) unless they say
otherwise. Flycast's HLE GD-ROM is not a timing model of the real drive:
- DMA is modelled at about 1.96 MB/s, with at least 1 vblank per request.
- PIO completes instantly but holds the CPU (0% free).
So emulator transfer times are not hardware predictions. The CPU-side numbers (inflate, overlap, CPU free) are
meaningful within flycast's SH-4 timing.

### Test ELF (`make -f tests/gdrom/Makefile runbench`, build-gdrom/run/serial.txt)

Raw transfer (CPU free = a PRIO_MAX counter thread vs its idle calibration):

| mode | 1 sct | 16 sct | 256 sct | CPU free |
|---|---|---|---|---|
| G1 DMA direct | 0.12 MB/s | 1.92 MB/s | 1.96 MB/s | 99.5-99.7% |
| DMA + bounce memcpy (PS2-heap buffers) | 0.12 | 1.89 | 1.90 | 98.3-99.5% |
| PIO | 45 | 1556 | 24966 (HLE artifact) | 0% from 16 sct up |

- Seek: 48 random 1-sector reads, avg 16.7 ms, max 26.7 ms (1 vblank per request).
- Inflate (`dc_inflate`, SH-4): 3.80 MB/s out. The previous inflater measured 2.49 MB/s. Host: 76.5 -> 206 MB/s.
- Correctness: 71 entries (every 64th unique AFS entry), async ADXF == old synchronous algorithm, and all 71 CRCs
  equal the host zlib reference (`build-gdrom/afs_crc_dc.txt` vs `afs_crc_host.txt`: ok 71, bad 0).

Load of the same 71 files (19.2 MiB inflated, 6.3 MiB on disc), loader pattern as in the game (open, poll
IsOpenDone, size, ReadNw, poll GetStat):

| variant | load time | frames run during load | late frames | CPU free |
|---|---|---|---|---|
| old: synchronous read + inflate in the caller (pre-workstream code) | 9255 ms (read 3689 + inflate 5554) | 0 (caller blocked) | - | 70% |
| async, 60 Hz loop with 8 ms CPU work per frame, 1 poll per frame | 9917 ms | 438 | 63 (14%) | 42% |
| async, 60 Hz loop with 14 ms work per frame | 7619 ms | 232 | 128 | 42% |
| async, caller busy-waits (sync-path pattern) | 4834 ms (1.91x faster) | - | - | - |

- Control, frame loop with no loading: 8 ms work gives 17/120 (14%) late frames; 14 ms work gives 120/120. So
  loading adds no late frames over the KOS baseline.
- The baseline lateness has a cause outside this workstream: KOS applies IRQ wakeups (vblank sem_signal) at the next
  10 ms tick.
- In the frame loop the worker only gets idle CPU: 19.2 MiB at 3.8 MB/s = 5 s CPU over ~8.7 ms idle per frame.

Drive model (ASSUMED 1200 KB/s and 100 ms per request, not a measurement), 24 files / 3.1 MiB:

| variant | time |
|---|---|
| old-sync | 4109 ms (game blocked) |
| async frames-8ms | 4684 ms (94 frames run, 17 late) |
| async frames-14ms | 4271 ms |
| async busy-wait | 3620 ms |

### Rejected: inflater yield (thd_pass every 4 KiB)

KOS `thd_pass` hands the CPU to any other ready thread, lower priorities included: `thd_schedule` scans the run
queue before it re-enqueues the caller.

Matrix with 32 files, an 8 ms frame loop and the PRIO_MAX meter:

| yield | prefetch | load time | disc wait |
|---|---|---|---|
| on | on | 13544 ms | 0 ms |
| off | on | 3151 ms | 94 ms |
| on | off | 13588 ms | 367 ms |
| off | off | 3380 ms | 671 ms |

- The yield is now off by default (`adxf_dc_yield_bytes`, a test hook).
- The open prefetch saves 7% here and cuts the disc wait by a factor of 7.

## Storage format decision (per file class)
(Updated 2026-12-10: the disc cap is 1 GiB (the 700 MB CD-R limit is low priority); ONEPS2.AFS entries > 64 KiB are DCZ2 with streams <= 64 KiB; COLD.BIN is raw. The 700 MB reasoning below is historical.)

Rule (coordinator, 2026-12-08): data on disc is in its final in-memory format; load-time decompression only where it
is a measured net load-time gain that overlaps the GD-ROM reads; disc < 700 MB.

| class | stored as | reason |
|---|---|---|
| ONEPS2.AFS entries (all 4783) | DCZ1 deflate (2.70:1, 915 -> 339 MiB) | Uncompressed does not fit 700 MB. Deflate is a measured net gain: 71 files load in 4834 ms async (inflate overlapped) vs ~10 s to read 19.2 MiB raw at the emulator's 1.96 MB/s; read-bound on hardware too (below). No entry compresses worse than 1.1:1. |
| PSDATA.BIN (3.83 MB, read once at boot) | recommended: DCZ1 (0.74 MB, 19.4%) | Raw read is the biggest boot read (1.95 s emulator, ~3.2 s at 1.2 MB/s). `dc_disc_read_file_z` inflates while the rest streams: see "PSDATA" below. Lead files: integration patch. |
| LZMA for the AFS | rejected for load-path data | See below. |

### LZMA vs deflate (decode time vs read time)

Measured (host, 656-entry sample, 194.9 MiB raw): deflate 72.0 MiB (0.369), LZMA1 58.5 MiB (0.300): LZMA stores
18.8% fewer bytes (the build agent measured -33.5 MB on the whole AFS). Host decode: zlib 194 MB/s, liblzma 52 MB/s
(3.77x slower).

SH-4 estimate (200 MHz, 16 KiB operand cache, in-order, no branch prediction):
- deflate: measured 3.80 MB/s out on flycast's SH-4 = ~53 cycles per output byte.
- LZMA: range decoder is bit-serial (per bit: 16-bit prob load, 32x32 multiply, compare, unpredictable branch,
  prob update, normalise: ~15-20 instructions); literals cost 8-9 bit decodes. With the host ratio (3.77x) that is
  ~200 cycles/byte = ~1.0 MB/s; the 14-16 KiB probability tables plus window/output streaming exceed the 16 KiB
  operand cache, so 0.6-1.0 MB/s (200-330 cycles/byte) is the expected range. ESTIMATE, needs hardware check.
- Per MiB of loaded data, read at an assumed 1.2 MB/s: deflate reads 0.37 MiB (0.31 s) and inflates in 0.26 s,
  overlapped: ~0.31 s (read-bound). LZMA reads 0.30 MiB (0.25 s) but decodes in 1.0-1.7 s: ~1.0-1.7 s
  (decode-bound), 3-5x slower loads, with the CPU busy (the game's frame loop loses it).
- Decision: keep deflate everywhere on the load path. Disc space is not the constraint today (AFS 358 MB + PSDATA
  + ELF < 400 MB without movies). Only if the final disc with movies exceeds 700 MB, LZMA for rarely-loaded large
  entries would be the fallback, chosen by measured load frequency.

## Game boot hang (2026-12-07/08): root causes and fixes

1. Stale objects in the lead link (build race): main.c/dc_adx.c/showcase.c compiled against the old header called
   the async `ADXF_ReadNw` and used the buffer at once ("id 0 ... magic BAD"). Fixed by the header mapping platform
   callers to `ADXF_DcReadSync` and a clean rebuild.
2. `IsOpenDone` returned 0 until the header DMA (>= 1 vblank) landed; the loader's 151-poll counter then closed
   and reopened id 3 forever (wait in `ADXF_Close` -> `wait_open`). Fixed: 1 at once (CRI semantics, above).
3. Soft restart after HEAP EXHAUSTED kept .data semaphore counts from the first run: `dc_disc_init` waited forever
   ("DISC: wait stuck ... reader up phase 0"). Fixed: runtime init of every sync object. `dc_disc_wait` now prints
   a stuck-wait report every 16 s (request, queue, reader phase).
Verified: game boots load 10 files (3 4198 1 4199 1842 4723 4217 4229 12 4218) and reach the TEMP heap exhaustion
(lead's issue) at field ~750, soft-restart and repeat it (EMULATOR).

### DMA straight into PS2-mapped memory (test ELF, `GDBFLAGS=-DGDB_P0`, build-gdrom/run_p0_serial2.txt)

1 MiB read to 0x680000 over two 1 MiB TLB pages mapped physically swapped (crosses a discontiguous break):

| path | data | time (EMULATOR) | sectors |
|---|---|---|---|
| P0 direct (dc_dma_phys + purge + P2 alias) | ok, also checked through the P2 physical view | 534 ms | 512 p0-dma, 0 bounce |
| bounce (32 KiB chunks + memcpy) | ok | 548 ms | 512 bounce |
| unaligned destination (+4) | ok, takes the bounce path | - | - |

- In the game boot no transfer goes into P0 memory today (DISC trace: p0-dma 0): ADXF entries are DCZ1, so the DMA
  lands in the ring (P1) and the inflater writes the destination. The P0 path serves stored entries and cdvd/FILEIO
  reads into PS2 buffers. Game runs new vs bounce: identical timelines (deterministic emulator).
- The 19-sector partition table read used the bounce (malloc'd, 8-byte aligned): now memalign(32), DMA in place.

### Boot read-ahead (test ELF, boot list, 300 ms idle gap before each file, open -> READEND summed)

| drive | read-ahead off | on | caller blocked off -> on |
|---|---|---|---|
| EMULATOR (1.96 MB/s, >= 1 vblank per request) | 843 ms | 642 ms (-24%) | 228 -> 27 ms |
| model: ASSUMED 1200 KB/s + 100 ms seek | 1848 ms | 812 ms (-56%) | 1084 -> 129 ms |

Hits 9/9 in the timed runs (the first file has no predecessor in that loop), 10/10 in the verify pass, where every
claim happened while the read was still in flight (condvar path). Verify: async == sync for all 10 boot files.

### Whole-file DCZ1 load with overlapped inflate (`dc_disc_read_file_z`, test ELF)

Boot list + largest AFS entry (id 735, 2.0 MB -> 3.7 MB), 11 files, 6.6 MiB out, vs serial read then inflate:

| drive | overlapped | serial (read + inflate) |
|---|---|---|
| EMULATOR | 3451 ms | 5136 ms (1495 + 3305) |
| model 1200 KB/s + 100 ms seek (ASSUMED) | 5465 ms | 7159 ms (3591 + 3250) |

## Physical-hardware checks (not verifiable in flycast)

1. GD-ROM sustained DMA rate (inner/outer AFS positions) and per-command latency for sequential 16/32/64-sector
   requests: gdbench `GDB raw dma` lines. The drive model (1200 KB/s, 100 ms seek) is an assumption.
2. Random-seek time across the AFS (`GDB seek`), and the gain of the boot read-ahead (`GDB readahead model` vs real).
3. SH-4 inflate rate (`GDB inflate`, 3.80 MB/s on flycast) and, if LZMA is ever reconsidered, an LZMA decoder on the
   real CPU (estimate 0.6-1.0 MB/s).
4. P0 direct DMA with dirty cache lines over the destination (`GDB p0 direct`: the test pre-fills through the cache;
   flycast has no cache model). A failure shows as 0xA5 bytes in the data or a FAIL line.
5. KOS wakeup latency of the reader/worker threads (10 ms tick) under game load: ADXF stats "caller blocked".
6. PSDATA.BIN load time raw vs DCZ1 (`psmem:` timestamps; expected ~3.2 s -> ~1.0 s at 1.2 MB/s).
7. Disc-change / no-disc error path (repeats + drive restart) by opening the lid during a load.

## In-game boot (EMULATOR, RAM32, lead GDI copy, game objects snapshot 2026-12-07 23:17)

The boot does not reach attract yet: after 10 files the game stops at the TEMP heap exhaustion (lead's issue,
field ~750) and soft-restarts. "Boot to last load" = KOS start to the Close of id 4218 (the last file before the
stop). Two boots per run (`tests/gdrom/boot_timeline.py build-gdrom/g<variant>/run/serial.txt`).

| variant | first game open (id 3) | last load end | game phase (id 3 -> 4218) | caller blocked in ADXF | read-ahead hits |
|---|---|---|---|---|---|
| old: pre-workstream sync, PIO | 1190 / 1212 ms | 9079 ms | 7889 ms | 1071 ms | - |
| pio: async, PIO (no read-ahead build) | 1171 / 1211 | 9521 / 9557 | 8350 / 8346 | 12 / 16 | - |
| nora: async, DMA, read-ahead off | 3196 / 3218 | 11670 / 11512 | 8474 / 8294 | 166 / 110 | - |
| new: async, DMA, read-ahead | 3295 / 3314 | 11804 / 11763 | 8509 / 8449 | 0 / 0 | 10/10, 10/10 |
| psz: new + DCZ1 PSDATA.BIN (integration patch) | 1908 / 1941 | 10271 / 10123 | 8363 / 8182 | 0 / 0 | 10/10 |

Reading the table:
- The 2 s between PIO and DMA rows before the first open is PSDATA.BIN (3.8 MB): flycast PIO is instant (HLE
  artifact), DMA is modelled at 1.96 MB/s. PIO rows are not hardware predictions.
- DCZ1 PSDATA: first game open 1.4 s earlier (3307 -> 1908 ms), same game behaviour (serial logs equal apart from
  code addresses; the DCZ1 image inflates byte-identical to the raw one, checked on the host).
- Read-ahead: every open, size query and ReadNw of the boot is non-blocking (caller blocked 166/110 -> 0 ms).
  The game phase is dominated by the game's own CPU between loads (0.3-3 s per file), so the total moves within the
  run-to-run noise (+-150 ms) in the emulator; the hardware-relevant gain is the drive-model row above (open ->
  READEND 1848 -> 804 ms over the 10 files: seeks hidden in the gaps).
- The guess after the platform self-test's partition load (main.c reads ids 0 and 1842 at every boot) is wrong
  and costs that self-test ~13 ms; the self-test itself costs ~250 ms per boot.
- Async vs old sync: the inflate worker only gets the game's idle CPU (frames keep running during loads), so loads
  finish later than in a blocking loader (game phase +0.6 s vs old; old also had instant PIO reads).
- new vs bounce (P0-direct off): identical timelines (no P0 transfers in the boot).

### DCZ2 reader (applied 2026-12-08)

- Host `host_adxf`: CRCs of all 4783 ids equal the DCZ1 reference on the DCZ1 AFS, the 7z DCZ1 AFS and the 7z
  leaf-share (DCZ2) AFS. `afs_equiv`: 4200 DCZ1 + 583 DCZ2, 0 mismatches.
- `assets/tools/dcz2_dctest.c` (emulator, build-gdrom/dcz2): 66 ids byte-equal to DCZ1, CRCs equal host. Load time
  DCZ1 -> DCZ2: worst-case set 8254 -> 9193 ms, stage set 7979 -> 7943 ms; drive model (ASSUMED) 15332 -> 21589 ms
  and 12648 -> 13814 ms (one seek per shared group).
- Game boot with the merged file: every non-watchdog serial line equal to the run before the patch (DCZ1 path).

## I/O accounting and the hardware seek model (`[io]` lines, 2026-12-09)

flycast transfers at about 1.8 MB/s and models no seek time, so emulator load times hide the real drive's dominant
cost. dc_disc.c counts every drive command (always on, no switch) on the reader thread:
- class = the opened file whose extent holds the LBA (`dc_disc_open` records it): afs (ONEPS2.AFS), sebank, cold
  (COLD.BIN page-ins), stream (.ADX/.AIX/.AHX/.SFD/.AST), psdata, ovl, other (ISO directory, IOP files);
- seek = a command whose LBA does not continue the previous command (drive head model);
- projected hardware time per command: 2 ms + sectors x 2048 / 1.8 MB/s, plus for a seek
  70 ms + 130 ms x sqrt(distance / 360,000 sectors) (the coordinator's model of a real GD-ROM).
Output: `[io] t=.. ms +.. ms: N cmd N sct N seek, projected HW N ms (seek N), emulator drive N ms | class ...` at most
every 5 s while there is drive activity (deltas), and one `[io] load t=a..b ms (..): ...` summary per load burst
(non-stream commands with no gap of 1 s or more; a game transition is one burst). Stream commands inside a burst are
listed in its breakdown, since every stream refill during a load costs two seeks on hardware.

## Flycast GD-ROM timing model (`FLYCAST_GDLAT`, hw-disc 2026-12-21)

Flycast with `reicast_hle_bios=enabled` completes a DMA read with no seek, at ~2 MB/s anywhere on the disc, so
emulator runs hid the console's dominant disc cost. The fork (~/src/flycast, branch `hw-gdlat`,
core/reios/gdrom_hle.cpp) now delays HLE `GDCC_DMAREAD` completion when `FLYCAST_GDLAT` is set and not `0`
(`tools/run_flycast.sh` and `tools/input/run_script.py` set it to 1 by default; `FLYCAST_GDLAT=0` = stock HLE):
- 2 ms per command;
- off-sequence FAD (not the previous read's end): seek + settle `58 ms + 130 ms x sqrt(distance / 360,000 sectors)` plus
  12 ms average rotational latency (half a turn: 12x CAV at the 58 mm outer radius ~2,570 rpm). Total 70..200 ms, the
  same projection as the `[io]` lines above, so `emulator drive` ms on a GDLAT run ~ `projected HW` ms;
- transfer at 12x CAV: 1.8 MB/s at the outer edge, scaled by the radius: the high-density area (FAD 45150..549300)
  spans r = 33..58 mm at constant linear density, `r(fad) = sqrt(33^2 + (58^2 - 33^2) (fad - 45150) / 504150)`:
  ~1.02 MB/s at its start, 1.8 MB/s at its end (`make dist` uses `--layout end`: data near the outer edge).
Only completion is delayed: the SH-4 keeps running and the waiting KOS thread sleeps, as on a console. PIO reads
(`GDCC_PIOREAD`, unused by dc_disc.c: every read is DMA) are not modelled. The numbers are a model (12x CAV, the
coordinator's seek curve), not drive documentation: calibrate them against the console perf line's disc ms/s
(branch hw-diag) when the photos come in.

### Stage-loop disc traffic, release build (Flycast, before the model; `[io]` projected HW time)
Runs `/media/wobbles/MAINSTORAGE/dcport/runs/hwfix3-chip` (dist, vis_chip_tut) and `hw2m-dr` (dr_xl):
- Windmill Isle tutorial play (t = 117..163 s): per 5 s up to 37 cmd / 34 seek; cold 8-26 cmd (code page-ins: one
  CLZ1 page ~22 sectors each, all seeks), afs 2-13 cmd (game ADXF reads), stream 7-9 cmd (16 sectors each, 2-7 of them
  seeks because they interleave); projected HW 0.8-4.9 s per 5 s, the page-ins on the faulting (game) thread. Plus
  ~13 code pages copied VRAM L2 -> frame per game frame (`cold: pl` counts ~50 per page per 2 s for pages 21 24 26 32
  62 63 64 67 76 78 80): the per-frame code set exceeds the frames left after the core pins.
- Dragon Road play: cold 1-5 cmd, afs 0-6 cmd, stream 7-8 cmd per 5 s; projected HW 1.1-2.3 s per 5 s. The same
  cold pages (22 25 27 28 34 35 41 42 47 50 57 63 74 78 80) come back from the disc in every play window.

### On the model: stage play (Flycast + FLYCAST_GDLAT, dev GDI, hw-disc gdl0..gdl2)

Order round 4 (gdl2 rows) was reverted after review: fewer L2 copies, but more disc page-ins in its only run. Runs before and
after the latency model (FLYCAST_GDLAT) are not comparable: ms, pad wall times and disc figures all shift.
| run | disc drive ms/s | cold cmd/s | afs cmd/s | stream cmd/s (seeks/s) | L2 code copies/s | disc page-ins/s |
|---|---|---|---|---|---|---|
| tutorial gdl0 (cc29e8dd) | 366 | 0.57 | 0.62 | 1.44 (0.76) | 164.8 | 0.45 |
| tutorial gdl1 (order round 3) | 304 | 0.49 | 0.51 | 1.39 (0.63) | 13.4 | 0.55 |
| Dragon Road gdl0 | 546 (incl. the first seconds' ANON re-reads) | 0.16 | 1.53 | 1.59 (1.11) | 3.1 | 0.19 |
| Dragon Road gdl1 | 440 | 0.20 | 1.40 | 1.47 (0.85) | 2.3 | 0.17 |
| tutorial gdl2 (round 4) | 365 | 0.73 | 0.45 | 1.46 (0.75) | 8.7 | 0.96 (victim slots 19, gdl1 29: texture pressure) |
| Dragon Road gdl2 | 481 | 0.13 | 1.77 | - | 2.1 | 0.10 |
A disc code page-in costs ~170 ms on the model and blocks the faulting (game) thread. Left in play: first touches of
pages outside the pinned cluster (~0.5/s in the tutorial), ADXF reads on handles opened at the load (DR 1.4/s, no new
opens), the stage music stream (16-sector refills; every refill after another class's read is a seek), and in the first
seconds of DR play ANON re-reads of dropped file pages (up to 1/s, max 519 ms each).

## Cost of one L2 copy (hw-page 2026-12-22)
From the Dreamcast/Dev.Box System Architecture document, not measured:
- Path of a CPU read of texture memory: SH4 I/F -> root bus (50 MHz, 32 bit, 200 MB/s peak) -> PVR I/F -> VRAM (fig. 2-1).
  64 KiB cannot take less than 0.33 ms.
- Every bus transaction pays the MPX address cycle, 3 programmed waits before the first datum (WCR2.A1W), 1 idle cycle
  (WCR1.A1IW) and the VRAM arbitration (not specified). Access units: 2 / 4 / 32 bytes (Table 2-1); the 64-bit area is
  cache accessible, read and write (Table 2-3).
- Old copy: 8,192 single 64-bit reads through P2, ~250-350 ns each = **2-2.9 ms** (estimate). New copy
  (`src/mem/dc_vramrd.h`): 2,048 operand cache line fills through P1, ~400 ns each = **~0.8 ms** (estimate). Flycast models
  neither, so an emulator run shows no difference. (hw-texfix counts ~610 ns per line read: ~1.25 ms per page.)
- Since 2026-12-25 a code page-in copies 4 KiB parts as they are touched, 1.8 of 16 on average (MEMORY_FIT.md 20.12); the figures here are for a whole page.
- Coherency: each line is dropped (`ocbi`, clean) right after its four loads with interrupts masked, so no cached VRAM line
  outlives its read. Writes (hw-texfix 2026-12-23): `movca.l` + four stores + `ocbp` per line through P1, 2,048 bursts of 32
  bytes; before, 8,192 8-byte P2 stores, a size Table 2-1 does not list. The console had 44 bad L2 pages in one session
  (17 on b174-b180), the emulator none in 4,241 hits. Whether the 8-byte writes caused them is not proven: a bad sum is now
  read twice, so field X of the perf line tells a damaged slot from a misread.
- Not used: PVR-DMA channel 0 with SB_PDDIR = 1 (VRAM -> system memory) crosses the same root bus, has no KOS driver and
  adds a DMA to arbitrate; ch2-DMA has no texture -> system direction; running code in place from VRAM needs wraparound
  bursts, which the PVR I/F documentation does not promise.

## Stage play without the disc (hw-page 2026-12-22)
What still used the disc or the VRAM L2 in play, and what now happens:
| traffic | cause | change |
|---|---|---|
| "afs" commands in play | no game ADXF read: ANON re-reads of dropped file pages (`file_refill`, 2-3 commands each) and arithmetic-delta passes (`ad_pass`, the file page again) | a dropped page goes to a VRAM L2 slot keyed (entry sector, offset); its return is a copy, hash-checked. In play an AD pass only when the raw tier is full (bytes from VRAM first, at most one disc page per 2 s); a refused page stored to since its read goes to the raw VRAM tier |
| code page first touches | functions entered in play, talk scenes or hubs but placed in `rare` or unlisted, spread over ~60 pages | `#tier warm` (after `load`): ~2,000 functions, 8 pages, read in one sequential pass per stage load / scene entry |
| L2 copies in talk scenes | Chip talk ran 36 code pages a frame over 29 frames (~1,100 copies/s) | the functions of the talk scene stand side by side inside every tier (coldexec.py `--scene`, 2026-12-23; at most 17 copies/s, 870 with the first hw-thrash order). Pinning the cycling pages outside stages was tried and removed: pins learned before the scene left 6 frames for it (1,290 copies/s) |
| L2 copies in play | the 23 pinned pages were a fixed list; pages used every frame cycled through the 6 free frames while pinned pages ran about once a second (night 48-125 copies/s) | the page used least gives its pin to a cycling page (`dc_vm_pin_sample`, `ph_trade`; a page whose head slot is lent goes to a victim slot first); the per-frame functions moved into the pinned tiers |
| stage music | 16 sectors a command | 32 sectors a command (`RCACHE_BGM`); the refill logic is unchanged |

Per second of stage play, Flycast + FLYCAST_GDLAT, dev GDI PROF=0, same pads (pg0 = 21497022):
| run | drive ms/s | commands/s | cold | ANON file re-reads (`afs`) | stream | L2 code copies/s | disc page-ins/s | ANON CPU ms/s avg / worst 2 s |
|---|---|---|---|---|---|---|---|---|
| Dragon Road pg0 | 439 | 3.10 | 0.20 | 1.40 | 1.47 | 1.3 | 0.19 | 210 / 740 |
| Dragon Road hp3 | 217 | 1.57 | 0.20 | 0.26 | 0.78 | 1.3 | 0.13 | 107 / 636 |
| tutorial gdl1 (= pg0 order) | 304 | 2.47 | 0.49 | 0.51 | 1.39 | 9.8 | 0.46 | 82 / 259 |
| tutorial hp3 | 171 | 1.32 | 0.29 | 0.08 | 0.78 | 1.9 | 0.28 | 37 / 195 |
| tutorial hp8 | 248 | 1.80 | 0.63 | 0.07 | 0.85 | 2.2 | 0.43 | 26 / 133 |
| night 0x3C pg0 | 299 | 2.42 | 0.50 | 0.63 | 1.07 | 48.5 | 0.18 | 214 / 542 |
| night hp5 (worse: day-only pages held the pins) | 180 | 1.39 | 0.26 | 0.19 | 0.81 | 180.0 | 0.21 | 115 / 575 |
| night hp8 | 251 | 1.94 | 0.77 | 0.19 | 0.69 | 7.8 | 0.35 | 86 / 326 |

hp8 = the final order (one run per row; code page-ins from the disc did not go down at night or in the tutorial against hp3).
Dragon Road was not run on hp8 (last day run: hp5, 1.3 L2 copies/s, 285 drive ms/s). After the review fixes (dbd6984d, one run each):
night 0x3C 10.9 L2 copies/s, 0.38 disc page-ins/s; Dragon Road 3.2 and 0.32 (hp5 counted the same way: 5.6 and 0.17). Open: with
the raw tier full Dragon Road play made 8 arithmetic deltas in 31 s, 1.9 s in all (up to 590 ms each from the disc, ~4 ms from
VRAM); closed below. Chip talk scene (tutorial, not stage
play): L2 copies/s ~1,100 before, ~530 hp3, ~360 hp6, ~490 hp8: still a cycle of more pages than frames.

**Reading on after a file page (hw-spike, 2026-12-23).** Pages dropped together come back together, one fault and one seek (70-200 ms)
each. After a file page came from the disc in play, the anon thread reads the entry's next dropped pages (`ra_pass`, dc_vmem.c) into
VRAM L2 slots. Rules: only while the drive stands exactly there and nobody else has or wants it (`dc_disc_read_on`), 8 sectors a
command, so whoever comes meanwhile waits for one command (10-16 ms); only into an empty slot or over a spare copy, never over a page read
ahead in the same stage (the run ends there), and the slot stays free for anybody else until the game asks for the page
(`dc_cold_file_ahead`, `fk_ah`); it does not count as an ask. The thread runs at PRIO_MAX and looks before every 2 KiB of input (~0.3 ms)
whether another thread is READY (`dc_vm_ahead_pause`): KOS gives every READY thread a turn at each tick, so priority alone would take time
from the game. A run ends and gives its frames back when memory is short (`zr_squeeze`, a re-read without frames) or the game reads
another file page (`dc_vm_ahead_stop`). A page's streams start in the last sector of the page before, which is still in the temp frame the fault leaves
to the thread (no new buffer): asked for again it would be a seek. A fault on the page being read waits for it and raises the thread above the game's. Counters:
"anon: read on", "file pages: .. read ahead N used M". Host tests: `tests/gdrom/host_rf.c` (same bytes, never a seek),
`tests/mem/l2file_host.c` (slots); on the target `tests/mem/deltatest.c` "ahead_*" (hand-off, frames, pauses). Effect on the console model: not measured yet.

**The pages a stage asks for (hw-spike, 2026-12-24).** The next page of the entry was right in 21 % only, but two plays of a stage ask for
much the same pages. `src/mem/file_order.txt` lists them by stage in the order of first demand ("#stage 0x1E", then "partition:index
offset", the offset in the entry's unpacked bytes), written by `tests/mem/coldall.py --files` from the "fp: STAGE SECTOR:OFFSET .." lines of
any runs (stats builds print one for every file page play waited for the disc for). `tools/file_order.py` makes the table at build time, 4
bytes a page; `dc_fileorder.c` turns the entries into sectors when a load begins, so no disc layout is linked in. Pages are cut by the heap
address: offsets less than 32 KiB apart are the same page. Two uses: (1) a listed page dropped during the load keeps its VRAM slot before all others, in play
after the code in use until the play has asked for it (`l2_due`, `fk_ls`), which needs no read at all; (2) from the play start (the countdown) on the
anon thread reads the listed pages that are neither in RAM nor in VRAM, from the one asked for last on, by the rules above except that it may
seek: a game read that comes meanwhile waits for one command, seek included. It needs three free frames (the evictor's reserve) and evicts
nothing for them. Its slot: an empty or spare one, else that of a page of code or file not paged in or asked for since the play began (one that stayed in a
frame until then and was in use does not show) and that is not of the next tier, the head or the microcode (bench26: 0+0 to 2+5 empty and spare slots at the play start); once filed it stands behind the next tier. A request for more than 64 KiB of VRAM takes one run of slots, not every spare one (`vram_alloc`,
tests/mem/l2span_host.c). The slots themselves went to the 2nd and 3rd screen capture buffer (0x0C: 43 -> 18): a scene that goes on from its
own capture now stays in it (PVR.md). A stage without a list reads on in the entry as above. Counters: "file pages: .. read ahead N used M", "cold: free slots".
Tests: `tests/mem/fileorder_host.sh` (list of one sweep, misses of another: 35 and 62 % of the waits spared with 8 slots), `rapass_host.sh` (the reader: a busy
re-read counts for no page, a page is filed twice at most, given up four times at most), `host_rf.c`, `deltatest.c` "list_*".

**Past the end of the list (hw-coll, 2026-12-27).** The lists come from the first ~35 s of 15 stages, and a stage with a list read on in an entry
only for listed pages: later in the stage nothing was read ahead. Now, after a re-read of the game's own and with nothing of the list left to read, the run
goes on in the entry, 4 pages at most, only under the head (no seek) and only into a slot that costs nothing. Expected gain is small: in 42 plays (24 Dec, first 35 s)
137 pages were asked for the first time after 5 s; the 1, 2, 4 pages after an earlier ask covered 23, 33, 39 of them, and at least 6-9 % of the guesses were right
(pages still in RAM count as wrong there). Late in a stage: unknown, not run yet. Counters: "read ahead .. (not of the list N used M)". Test: `rapass_host.sh`.
Stats builds print "anon: file SECTOR at ADDRESS+LENGTH page offset N" for every loaded file with whole pages, for a chunk grid cut at the pages.

**Arithmetic deltas in play (hw-adstall, 2026-12-22).** The stall was the drive, not `refill_mtx` (no file re-read waited in the gap) and
not the IRQ-off part (4-5 ms): an AD reads its file page with 2 commands (216-591 ms in Flycast, 230-370 ms projected on the
console), and a code page-in queued behind it waits that long too. In play an AD is now made only from file bytes in VRAM; the ways
out for every refused page are in MEMORY_FIT.md 19.6. Victim slots whose page a frame also holds are reused first. One run each,
control = the same base (62631828) without the change; drive and afs from 5 s after the start:
| run | ADs made in play | drive ms | afs commands | updates > 200 ms: n / sum ms | worst ms | ms per update |
|---|---|---|---|---|---|---|
| Dragon Road control | 8 (2,408 ms) | 12,898 | 42 | 9 / 4,070 | 1,318 | 114.8 |
| Dragon Road | 0 | 4,766 | 2 | 8 / 2,736 | 734 | 111.8 |
| ch.pad night 0x3C control | 1 (270 ms) | 12,116 | 8 | 16 / 7,357 | 1,218 | 113.3 |
| ch.pad night 0x3C | 0 | 11,828 | 2 | 18 / 7,223 | 951 | 108.2 |
| ch.pad then 0x06 control | 0 | 10,598 | 1 | 14 / 6,706 | 1,068 | 127.5 |
| ch.pad then 0x06 | 0 | 8,273 | 0 | 10 / 4,120 | 701 | 119.7 |
| night n3c.pad control | 0 in the window | - | - | 2 / 567 | 300 | 41.5 |
| night n3c.pad | 0 | - | - | 1 / 233 | 234 | 40.7 |

The AD column follows from the change. The drive time fell by more than the ADs' own 2.4 s: the rest is fewer file re-reads, cause not
separated (a second build with the same AD code: 6,059 ms, 14 afs commands). `rt_last` never ran in these runs (0 squeezes): only
deltatest exercises it. The worst-update columns do not prove it: the Dragon Road control's 1,318 ms gap is at
the start of play, before its first AD (its gaps next to ADs: 500, 517, 384 ms), and the worst one left (734 ms) is two code page-ins,
571 ms. ch.pad had one AD at most, so its gain is the slot reuse or run-to-run spread. The runs of hw-page above are no control: the base
has other drawing changes. What is left above 200 ms is nearly all code pages read from the disc (130-280 ms each).
**After the review fixes, on hw-int 5d1644476** (one run each; control = the same tree with the old dc_vmem.c; drive = sum of the `[io]`
lines' emulator drive from 5 s after the start, counted differently from the table above; worst = `slow:` lines):
| run | drive ms | updates > 200 ms: n / sum ms | worst ms | ms per update |
|---|---|---|---|---|
| Dragon Road (no control on this base) | 1,594 | 6 / 1,593 | 349 | 108.8 |
| ch.pad 0x3C control / fixed | 7,919 / 6,437 | 22 / 9,019, 13 / 6,411 | 1,280 / 1,221 | 119.6 / 114.2 |
| ch.pad 0x06 control / fixed | 6,190 / 5,247 | 13 / 5,662, 11 / 4,834 | 876 / 1,181 | 123.1 / 121.6 |
| ch.pad 0x3C, spare flag set at the first store (as10) | 7,555 | 24 / 9,309 | 1,068 | 121.1 |
| ch.pad 0x06, the same build | 5,155 | 11 / 4,793 | 1,264 | 121.1 |

The differences are within the spread of runs; the worst updates are code page-ins (1.0-1.1 s of them).
as10 was slower on 0x3C than the build before it (one run each): its VRAM code cache fell from 36 to 9 slots, by code this change does not touch.
Tried and backed out, no gain: texture pressure taking pages known to return last, and 82 more functions in the warm tier (ch.pad 117.6
and 125.4 ms per update, worst 1,118 and 1,134).
## Stage loads: where the time goes, and the disc in load order (hw-load 2026-12-22)
Tools: an `ADXFTRACE=1` build prints every drive command (`DISC C start_ms us lba sectors`) and every wait for one (`DISC W
start_ms us lba sectors thread`); `tests/gdrom/load_phases.py RUN STATE.json AFS_HEAD [--list UNIT]` gives per load the time
from `bench:poke` to `bench:loaded`, the action mode's load states, drive time by file class with commands / sectors / seeks / distance,
waits by thread, and with `--list` every read. Pad: `tests/stage/sweep_pad.py 0x06,0x0C,0x12,0x18`: each load tears the last stage down.

One run each, Flycast + GDLAT, s (drive busy in brackets):
| load | before | layout + table + read-ahead |
|---|---|---|
| 0x06 MYK day (from the title) | 16.8 (12.2) | 15.0 (10.3) |
| 0x0C SNW day | 33.8 (28.0) | 27.3 (21.4) |
| 0x12 EUC day | 40.0 (32.8) | 29.3 (21.9) |
| 0x18 CHN day, after EUC | 42.5 (36.6) | 31.1 (24.3) |
| 0x18 CHN day (from the title) | 18.5 (13.5) | 17.2 (11.8) |

CHN after EUC, before: the drive is busy 86 % of the load, unpacking and set-up without the drive 5.9 s.
| cause | before | after |
|---|---|---|
| code pages (COLD.BIN), one seek each | 120 cmd, 16.1 s | 90 cmd, 10.2 s |
| game files (ONEPS2.AFS) | 81 cmd, 8.9 s | 87 cmd, 7.2 s |
| music stream | 24 cmd, 4.9 s | 17 cmd, 2.7 s |
| enemy overlay | 3.0 s | 2.3 s |
| sound banks | 2.6 s | 1.7 s |
| directories | 0.75 s | 0 |
A load after another stage takes 13-17 s longer than one from the title: the teardown (state 11) and the load run ~70 code pages, each
read about twice, between them 8 ms of unpacking.

What changed (same files, same order of requests, same data: `afs_equiv` 4,783 ids 0 mismatches, SEBANK parts identical):
- `make_gdi.py place()`: movies, music, stage music, BIN + small files, SEBANK.BIN, COLD.BIN, ONEPS2.AFS: what a stage reads in turn
  lies together. The groups that change with every link are rounded up, so a rebuild does not move the rest.
- `build_dc_afs.py` stores the entries in the order of `assets/afs_order.txt`: shared stage files first, then each stage's
  files in load order (`tests/gdrom/afs_order.py assets/manifest.csv > assets/afs_order.txt`).
- (2026-12-27) The files that are paged in play are cut into streams where their RAM pages start (`assets/afs_grid.txt`, written by
  `assets/tools/afs_grid.py` from the heap table): a page re-read is one stream. The 107 pages of the two page lists, read by the
  reader of the game on the host: 31.7 -> 17.6 sectors and 1.11 -> 1.00 commands a page (2.00 -> 1.01 streams). AFS +0.13 MB. A file at another address than the table
  says costs what it did before. After a change of a heap size: change `CFG` in afs_grid.py and write the table again.
- Looked at and not done (2026-12-27): stage music between the stage groups of the AFS. By the seek model a page read after a music read
  gets 30 ms (day) / 50 ms (night) shorter, but COLD.BIN is then further from the stages: a code page +8 / +14 ms. About 10-20 ms a read is
  left on a seek model that no console has confirmed, for files that share sectors in the ISO and a CDI with the music twice.
- Looked at and not done (2026-12-27): a disc order of the COLD.BIN pages apart from their page numbers. 25 runs on c20 (faults by function
  name, order learned from runs of another kind): in stage play it put 0 of 20 / 2 of 22 / 2 of 16 page-ins (Apotos route, egb, 0x2E) behind
  the page before; only loads and mode changes repeat (all runs after the boot: 173 -> 786 of 1,034). The function order (cold_order.txt) does
  the same and also lowers the number of pages. Each page is one stream that starts on a sector, so none straddles more than it needs.
  Model per 5 s window with 8 or more pages (45 windows, 9.6 pages): one by one 995 ms, sorted by sector 769, also reading over gaps where
  that beats the seek 694, all pages neighbours about 370.
- SEBANK.BIN parts in load order, bank reads rounded up to whole sectors (no extra command for the tail).
- `BIN/*.SH4` (DCO4): header and tables first, then the code: one command instead of one per table. The code pages are packed as those of COLD.BIN (each on its own sectors, decoded in place; tests/mem/ovlpage_host.sh); their sectors may stay packed in VRAM (src/mem/dc_coldpk.h).
- A dropped file page is read again with several commands and decoding between them. While that goes on, the read-ahead of code pages
  (`DC_DISC_AHEAD`) and the music's next piece (`opt >= DC_DISC_TRY`) stay in the queue (`dc_disc_hold`, called by `adxf_refill`); every other read runs as usual. In play both also stay
  60 ms behind a read the game stood still for (it often needs the next page at once; 2026-12-28), at most 250 ms after they were asked for. tests/gdrom/dischold_host.sh.
- Opening a stream takes some twelve reads in a row, and nobody fills the other streams meanwhile. While pieces of music are asked for, and 150 ms after the last one
  (`dc_disc_music`, `DC_DISC_ROW`; 2026-12-28), the sweep of the next tier reads no code page, and the file read-ahead waits with it. In 0x4E BTL_A opened in 676 ms, before in 2212,
  and the 1.1 s of silence at the battle's start is gone (Flycast, one run each).
- File table and read-ahead: see Design.

Tried, not kept: the drive waits up to 25 ms after a code page for the next one before it goes to another file. Four loads 0.5-1.5 s
shorter (one run), but it is a timed wait and holds the music stream back.

Code pages, the largest rest: a load or teardown runs ~1.2 MB of `.cold` functions that lie on 64-69 of 121 pages (cache simulator,
SNW, EUC, MYK night windows). `tests/mem/coldload.py apply` moves those that the head and warm tiers do not hold to the front of the rare tier
(`tests/mem/cold_load.txt`): 35-36 pages, also on the order of branch hw-thrash. `src/mem/cold_order.txt` is not changed on this branch;
measured with a list of the SNW and EUC windows only (CHN was not in it):
| load | layout | layout + load code together | code reads |
|---|---|---|---|
| MYK day from the title | 15.0 s | 12.4 s | 55 -> 37 |
| SNW day | 27.3 s | 24.3 s | 137 -> 120 |
| EUC day | 29.3 s | 19.2 s | 139 -> 78 |
| CHN day | 31.1 s | 20.7 s | 139 -> 84 |
Code reads from the disc in the whole run, play included: 362 -> 226.
Done in hw-rays (`left` in dc_cold.c): no disc read for an AD between the end of a stage and the next load. Before it:
`anonrate` reads dropped heap pages back during the teardown (up to 18 far reads, 1.4-3.3 s of waits in EUC and CHN): the teardown
is about to free them.

Night, and with the code cache of branch hw-thrash (2e2bff317: L2 growth 4c31d0258, its cold order + `coldload.py apply`: 65-66 -> 37-38 pages), s from
`bench:poke` to `bench:loaded`, one run per column (two for b45d79896 and for this branch alone at night: both given):
| load | b45d79896 | this branch alone | with hw-thrash + load code together |
|---|---|---|---|
| MYK / SNW / EUC / CHN day | 16.8 / 33.8 / 40.0 / 42.5 | 15.0 / 27.3 / 29.3 / 31.1 | 12.4 / 13.2 / 15.8 / 16.2 |
| MYK night (0x30, from the title) | 17.7, 17.6 | 15.0, 17.1 | 14.2 |
| EUC night (0x3C) | 37.5, 37.3 | 32.8, 31.3 | 20.0 |
| PTR night (0x48) | 43.0, 42.5 | 42.1, 52.0 | 21.5 |
| EGB night (0x54) | 47.0, 43.7 | 58.2, 53.2 | 22.4 |
This branch ALONE is slower on the last night load(s) of the chain: the L2 grow margin (hysteresis, here up to 1920 KiB) had less time to
fall between two stages, the victim slots stayed at 8-9 and the teardown and load read their code pages 3-4 times (code commands 144-150 -> 252).
4c31d0258 removes that margin: merge it with or before this branch.

### The update that ends a stage (hw-rays)
MActionSonic_vfunc02 (0xE7DC0) tears the stage down, and the next mode's constructor and state 0 run in the same update, on the PS2 too. 80-95 % of
it was drive time: 10-14 code pages of the next and warm tiers, a seek each; and the enemy overlay, detached and attached again although the same
one was resident (34-45 commands, most of one sector: header, function table, two pointer tables).
- The teardown is wrapped (`func_000E7DC0`): the missing pages are read first, in disc order, as far as L2 has slots worth less (`cold: stage left`).
  While the result screen is up (state 9) play_watch reads one per tick, so that a normal stage end finds them there. Not in state 10: a miss goes
  back to play without a load; for the ranks of the pages in VRAM it is a part of the play (`miss`: the code the play ran keeps
  its rank through the fade and over the next play start; the asks for file pages are counted anew). The enemy overlay's pages rank like the warm tier until the next load (l2_due).
- dc_overlay.c `attach`: the overlay that is resident already keeps its image, function table and main-data pointers; only the words of its own
  data, which the file read just rewrote, are set again. `stream` reads whole sectors, up to 16 KiB per command.
