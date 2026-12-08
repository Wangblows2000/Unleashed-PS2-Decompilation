# GD-ROM asynchronous I/O and asset loading

Owner: gdrom workstream. Files: `src/platform/dc_disc.[ch]`, `cri_adxf_dc.[ch]`, `dc_inflate.[ch]`, `dc_rpc_cdvd.c`,
`dc_rpc_iop.c`, `tests/gdrom/**`, build output `build-gdrom/`.

## How the game loads (traced)

- All game data comes from `ONEPS2.AFS` through CRI ADXF. The DC disc holds a DC AFS: same ids and order, every
  entry is `DCZ1` (`'DCZ1'`, u32 raw size, u32 compressed size, u32 0, raw deflate). There are 4783 entries.
  Median compressed size is 16 KiB (raw 59 KiB). The largest compressed entry is 2 MiB.
- Loader state machine `func_000D4810` (one file per step, one step per frame):
  1. Open by id: `func_000E3FA0`/`E3FD0` call `ADXF_OpenAfs` 0x6A1BF0.
  2. Poll `ADXF_IsOpenDone` 0x6A16B8 once per frame. The loader gives up after 0x97 (151) polls.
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
    - G1 DMA straight into the buffer (`cdrom_read_sectors_ex(..., true)`) if it is 32-byte aligned and in
      P1/P2. KOS invalidates the dcache range and sleeps on the DMA semaphore, so the CPU is free.
    - Otherwise DMA into a 32 KiB bounce buffer plus memcpy. This covers TLB-mapped PS2 heap addresses, which
      have no physical identity for DMA.
  - Errors are retried 3 times, with `cdrom_reinit` on DISC_CHG/NO_DISC/TIMEOUT.
  - An 8-sector LRU cache serves directory sectors and partial head/tail sectors (`dc_disc_read_bytes`).
- `cri_adxf_dc.c`: true Nw semantics. `ReadNw` returns at once. `GetStat` reports READING until the data is in the
  caller's buffer, then READEND (the status is written last, after the data and counters).
  - Raw entries: chained 64-sector requests, completed on the reader thread.
  - DCZ1 entries: an `adxf` worker thread (PRIO_DEFAULT+1) inflates while the reader streams compressed data
    through a 4 x 16-sector ring. Decompression overlaps the next read.
  - `OpenAfs` reads the header sector asynchronously. It also prefetches the first 16 sectors of the entry into a
    shared 32 KiB buffer, so a small file is fully read by the time the game calls `ReadNw`. No sector is read
    twice.
  - If GetStat is polled less than 4 ms apart (a busy-wait, i.e. the sync path), the worker is boosted to
    PRIO_DEFAULT-1 so the waiter does not starve it. Otherwise the worker runs below the game thread and yields
    every 4 KiB of output.
- `dc_inflate.c`: reentrant streaming inflater (refill callback, yield hook). It has a 10-bit fast Huffman table
  and a bounds-check-free inner loop. It also fixes a stored-block bug that dropped buffered bytes.
- `ADXF_DcReadSync` = ReadNw + wait. `cri_adxf_dc.h` maps `ADXF_ReadNw` to it for platform callers (main.c,
  showcase.c, dc_adx.c), which use the data at once. Game code reaches the asynchronous ReadNw via sdk_map.

## Ledger rows

| System | Status | Notes |
|---|---|---|
| CRI ADXF ReadNw/GetStat/Stop/Close | Replaced (native, async) | CRI status codes and return values kept. Divergences: no 64-byte buffer alignment requirement; a partial read of a DCZ1 entry inflates the whole entry once into a cache. |
| ADXF OpenAfs / IsOpenDone | Replaced (native, async) | Header read is queued at open; IsOpenDone turns true when it completes. GetFsize*/ReadNw/Close wait for the open if needed. |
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
All numbers are EMULATOR (flycast-headless, HLE BIOS, `reicast_emulate_framebuffer=enabled`, RAM32) unless they say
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
