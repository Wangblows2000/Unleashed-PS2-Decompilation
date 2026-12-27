# Fitting the game into the stock 16 MiB Dreamcast

Owner: memory-fit workstream (src/mem/**, tests/mem/**). Heap config tables: docs/MEMORY_HEAPS.md. Stock 16 MiB is the only target (`RAM32=1` / `--ram32` are hard errors). Condensed 2026-12-14: the RAM32-era census, heap-layout and budget sections (old 1-11, 13, 14, 16, 17.1-17.2) were removed; `git log -- ports/dreamcast/docs/MEMORY_FIT.md` has them. Kept: CLZ1 cold pages (12b), ANON demand-backed memory (15), the 16 MiB design (17.3), the VRAM L2 (18), zram/ANON paging (19), VRAM store (20), and the DR main-RAM map (21). All timings are emulator numbers (Flycast, framebuffer emulation on); the real-hardware list is at the end.

## 12b. COLD.BIN as CLZ1 pages (integration17, 2026-12-14)

**Why.** g62 night: 18-21 disc page-ins/s at 38.9 ms each. The drive was 82 % busy and the main thread 76 % idle,
all of it in dc_disc_wait. A least-squares fit over 115 `[io]` lines (g57/g62) gives flycast's drive as 7.75 ms per
command + 0.92 ms per sector (median residual 5 %), so a 32-sector page-in is transfer-bound. Reading fewer sectors
shortens both the wait and the drive's busy time.

**Format.** `src/mem/tools/coldlz.c` (host, Makefile `build/coldlz`, run after `coldpack.py` writes `build/COLD.plain`):
- each 64 KiB page is one independent LZ4-sequence block (no entropy stage, page-local offsets), the smaller of a lazy
  and an optimal parse;
- the blocks sit back to back after a sector-aligned index (`src/mem/dc_lzp.h`), each block at the END of its own
  sectors;
- a page is stored plain (32 sectors) unless it saves a sector and is safe to decode in place.

**Reader.** `src/mem/dc_lzp.c`, `dc_lzp_read_page` reads the page's sectors into the end of its own frame with one
urgent command, then decodes them towards the frame start. The frame is exactly 64 KiB and the next frame holds live
code, so:
- the decoder copies exactly (no wild copy, nothing past out + 64 KiB);
- the packer accepts a page only if no sequence that starts before the block's last 256 bytes writes at or past its
  next unread input byte. The decoder moves those last bytes to a 256-byte stack buffer first;
- the packer then runs the decoder on that exact layout, with guard bytes after the frame.

Without the side buffer, 40 of the 122 pages would have to be stored plain (1.23x). With 16 bytes 22 would, with 64
bytes 6, with 256 none.

Cache: KOS `cdrom_read_sectors_ex` invalidates the DMA target before the transfer, and dc_vmem's `frame_clean` writes
back the decoded frame and invalidates the I-cache before mapping it (unchanged).

L2 head at boot (`l2_init`): the head's compressed sectors are read with one command into pool frames 1.., each page
is decoded into frame 0, then copied to VRAM. L2/L3 hold decoded pages. A plain COLD.BIN (`f->size == .cold size`,
e.g. `tools/prof/mkgdi.sh`, tests/mem coldtest_fatal) still works: one read per page, as before.

**Measured, real COLD.BIN (the main tree's assets/converted/disc/COLD.BIN of 2026-12-13, 7,995,392 bytes, 122 pages).**

| codec | sectors | ratio | SH-4 decode per page (flycast) | flycast page-in, 7.75 + 0.92/sct + decode |
|---|---|---|---|---|
| plain | 3904 | 1.00x | 0 | 37.2 ms |
| CLZ1 (this) | 2804 | 1.39x | 2.71 ms avg, 3.25 worst | 31.9 ms |
| DEFLATE -9 per page, `dc_inflate` + SH-4 fast loop | 2493 | 1.57x | 8.96 ms avg, 12.1 worst | 35.5 ms |

Per disc page-in, CLZ1 takes about 5.3 ms off the wait and 8.4 ms off the drive's busy time. The decoder's copy
loops (two bytes per step, library memcpy only for runs of 32+ bytes) took 2.71 ms against 3.00 ms with
memcpy / memmove for every copy. Word copies for co-aligned runs were slower (3.34 ms).

Tests:
- `tests/mem/lzp/host.sh [COLD.plain]` (`make th-lzp`, in test-host): every page through `dc_lzp_read_page` into an
  exactly 64 KiB ASan frame, `dc_lzp_read_pages` with 5 stage sizes, the plain path, stale and corrupt index, 1,256
  corrupt-block decodes, and synthetic in-place hazards;
  - 8 mutants are each detected: no side buffer, read to the frame start, memcpy for overlapping matches, no zero
    tail, no index check, stage offset, no in-place check, no front padding;
- `tests/mem/lzp/run.sh COLD.plain`: the SH-4 decode time in flycast, with each page's hash checked against the
  plain image;
- `make -C tests/mem` coldtest (CLZ1, 10.67x on its blob pages) and coldtest_fatal (plain): check `lzp_pages` (each
  page read in place == the paged .cold bytes); flycast: DONE 0, 16 PASS each.

## 15. ANON: demand-backed PS2 memory (item 1; src/mem/psmem_anon.patch)

**What the patch does.**
- **dc_psmem.c.**
  - [0x800000, EndOfHeap 0x1F30000) becomes one dc_vmem ANON region in each of the 3 EE views; the views 1 and 2
    are aliases and share one page table.
  - The window page [0x700000,0x800000) and the 4 KiB text data page stay DIRECT. The game's sbrk and EndOfHeap
    are unchanged (0x1F30000), so every heap keeps its PS2 base and size.
  - **Pool.** The KOS heap left after a 1.5 MiB reserve. Grain 64 KiB.
  - **Image.** The image above 0x800000 is copied in per non-zero 4 KiB, so only the pages that hold data are
    backed.
  - **Knobs (.data, patched into the ELF by the tests).**
    - `dc_psmem_anon_grain`: 16 forces 64 KiB, 20 forces 1 MiB.
    - `dc_psmem_anon_4k` (64 KiB grain only): 1 = window bss [0x870000,0x8D0000) in 4 KiB pages (item 8);
      2 = everything in 4 KiB pages (measurement).
  - `DC_PSMEM_PHYS=1` builds the old physical block.
- **dc_vmem.c.**
  - Region kind ANON. A page is zero-filled on its first touch (`movca.l`, nothing read from memory) and never
    evicted. Out of frames is FATAL with the address.
  - DMA: `dc_vm_phys` backs an untouched page before it returns the physical address. That fill purges its lines
    (`ocbp`), so no stale zero line sits in front of the engine's data. A CPU first touch writes back (`ocbwb`) and
    keeps the lines.
  - 4 KiB ANON regions use 4 KiB slots of 64 KiB pool frames, picked with the VA's cache colour (bits 13:12), so
    there are no operand-cache synonyms.
  - `dc_vm_anon_peek` gives diagnostics a non-backing lookup.
- **Diagnostics.**
  - dc_cold.c: the report-build heapscan reads backed pages through P1, and now prints the `vmem: anon` line. It no
    longer backs the whole heap on its first scan.
  - dc_stackguard.c: the htop line peeks the last heap page. Before, `dc_vm_phys` backed it: +64 KiB.

**Tests.** `make -C tests/mem anon` (anontest.c: zero fill, aliases, UTLB-flush persistence, DMA backing and purge, 4 KiB colour, out-of-frames FATAL); `tests/input/title_state.pad` reads the MTitle object on the heap through the live ANON page table (`src/mem/harness_anon_table.patch`, tools/input/input_engine.c `in_anon_pa`) and expects "vmem: anon table va 00800000". Grain is 64 KiB; the 64 KiB grain backs about 13.2 MiB for the 12.35 MiB of non-zero heap, where the PS2 layout reserves 24 MiB.

## 16. Design: clean file-backed frames dropped and re-read (implemented; measurements in section 19.3 onward)

1. **Pressure instead of FATAL.** `dc_vm_anon_frame()` finds no free frame: today FATAL. New order: (a) free list, (b) bump pointer,
   (c) evict a clean file-backed frame, (d) FATAL with a census of what holds the frames.
2. **File-backed extents.** The loader read path (`dc_disc.c` / `cri_adxf_dc.c`, the one place where file bytes enter PS2 memory) records
   `{va, len, file id, file offset}` for every read that lands in an ANON region. A 64 KiB frame is *clean* when it lies wholly inside
   such extents (it may span several reads) and has never been written since the read. Texture leaves (native PVR records, uploaded
   to VRAM at transfer time and never read again except for the 64-byte fingerprint), model/animation payload read-only after load,
   and `.one`/`.fco` file buffers qualify. Pointer-patched data does not (it is written, so dirty).
3. **Write detection.** Clean frames are mapped read-only: the UTLB entry has D=0, the first store takes the initial-page-write
   exception, the handler clears the clean bit and sets D. Instruction cost: one exception per page per load.
4. **Eviction policy.** Clock over the clean list; a reference bit comes from the soft TLB misses `dc_vmem` already takes (the
   UTLB holds 64 entries, so every working page re-misses); evicted frames keep their extent record so a later touch refills them: the
   miss handler reads the pieces back through the existing page-in path of `dc_cold` (GD-ROM chained read, DCC1 not needed). Cost per
   refill measured for `.cold`: 33 ms emulator, hardware unmeasured.
5. **Refill needs random access, and the disc has none.** Every ONEPS2.AFS entry on the DC disc is a DCZ1 deflate stream (583 DCZ2
   segment lists, `cri_adxf_dc.c`); re-inflating one 64 KiB page would mean inflating the entry from its start (up to several MB).
   Build-time fix, same idea as `.cold` DCC1: a new entry type (DCZ3) of independently deflated blocks of 64 KiB inflated size plus a
   block index, written by `build_dc_afs.py`; the reader inflates sequential reads exactly as today and refills a single page with one
   chained GD-ROM read plus one block inflate (21.7 ms in the emulator for 64 KiB). The loader records `{va, len, entry id, inflated offset}`
   in the extent list, so frames are refilled from the entry's inflated offsets. Entries read stored (not deflated) refill directly.
6. **Pinned classes.** Frames under DMA (8 dma-backed), code, stacks, and extents the loader cannot refill (transformed after the read; the
   loader must say so) are never clean.
7. **Overlay images (item 4)** use the same refill path with a fixed link address.

## 18. L2 page cache in VRAM and the steady-phase cold order (2026-12-10, b45)

On hardware every `.cold` disc page-in is a GD-ROM seek (projected about 100 ms, `[io]` lines of dc_disc.c). b44 at 16 MiB made
2,488 disc page-ins in the first 130 s of the Dragon Road load (274.5 s projected HW), and SELECT FILE thrashed 11 pages
through the 16 frames (1,347 page-ins in 70 s, the b19_save "A does nothing" timeout).

- **L2** (`src/mem/dc_cold.c`, `L2_SLOTS` 28 = 1,792 KiB of PVR VRAM, `pvr_mem_malloc` at dc_cold_init): uncompressed page
  images. Slots 0..`L2_HEAD`-1 (18) hold `.cold` pages 0..17, read at init with sequential reads through the still unused frame
  pool (emulator 624 ms). The other 10 slots are an LRU victim cache: a page >= 18 whose frame the clock takes is copied to
  VRAM first. A page-in of a page in L2 is a VRAM copy (fmov.d, four 64-bit loads then four stores per 32 bytes: 0.29 ms emulator; a one-load loop took 0.57 ms), with no disc access and no inflate.
- **Order** (`src/mem/cold_order.txt`, `tests/mem/coldtiers.py`, inputs `src/mem/cold_phases/b44/`): the title/attract/SELECT
  FILE loop first, then DR state-7 + DR core, boot, then the DR load cluster, then the b44 order (other stages, title, base).
  Tiers 1-4 end at `.cold` page 14, inside the head. Fault lists: DC_VM_FAULTLOG builds print one `cold: pi PAGE VA disc|l2` line
  per page-in (`build-sh4/hw/phasefaults.py` maps them to functions per pad window).
- Measured at 16 MiB, emulator, `[io]` cold commands / projected HW seconds (b44 = before, tree order without L2; w2 = this
  change: order refined from w1's exact `cold: pi` lists, `build-sh4/hw/ph_w2`):

| phase | b44 disc | b44 HW s | w2 disc | w2 HW s | w2 L2 hits |
|---|---:|---:|---:|---:|---:|
| boot (to AUTO_LOAD) | 14 | 1.4 | 13 (with the L2 fill) | 1.6 | 4 |
| AUTO_LOAD -> attract | 111 | 12.4 | 9 | 1.1 | 20 |
| attract -> title | 36 | 4.1 | 13 | 1.4 | 13 |
| title steady (26-88 s) | 1 | 0.2 | 0 | 0.0 | 0 |
| SELECT FILE + A press (66-70 s; before = f2, the b44 order) | 1,347 | about 150 | 28 | 3.3 | 71 |
| DR load to state 7 + 107 s, 130 s | 2,455 | 274.5 | 60 | 6.6 | 743 |
| of it after state 7 (107 s) | 2,027 | 225.8 | 46 | 4.9 | 669 |

  w1 (first order) had 15.8 L2 hits/s after state 7; w2 6.2/s. With 8 cold frames instead of 16 (w2 order) the same DR window
  makes 19,001 L2 hits (about 170/s): keep 16. 0 texture evictions; minimum free VRAM 594 KB (DR load). DR gameplay is not
  reached within the 2-minute cap (stall after state 7 is ANON thrash, not cold paging). b19_save: the SELECT FILE A press now
  works (the old timeout was this thrash); the save then ends with `VMU: close -> -3` (VMU path, open).
- RAM cost 0 frames (VRAM only). The alternatives cost ANON frames: the title/SELECT FILE loop resident is about 75 KB (2 frames),
  DR state-7 + core about 415 KB (7 frames), more cold frames 1 per page of working set.
- Needs hardware: 64-bit (fmov.d) reads/writes of the pvr_mem block (0xA4xxxxxx) from the SH-4; the L2 copy cost.

## 19. zram at the Dragon Road stage: refused pages, slot classes, the working set (2026-12-10, z1/z2)

zram (`src/mem/dc_zram.c`, store/restore in `dc_vmem.c`) compresses the coldest 64 KiB ANON page when the 154-frame pool
is empty. Relinks of the w1 layout (snap44 + `cold_w1.ld`, `build-mem/zr/mk.sh`), DR pad at 16 MiB, `build-mem/zr/ph_*`.

- **w1 (before)**: 20,474 refusals against 3,609 stores. A refused page (output over 32 KiB) was retried every second clock
  sweep; `compress 24 ms avg` was the refusals' cost charged to the stores. DR never reached CHN.AIX in 2 minutes.
- **Fix 1, refused pages are remembered** (`FR_NZ` in `fref`): a refused page is mapped D=0 (same mechanism as the CLEAN
  census class); its first store raises the initial-page-write exception, which clears `FR_NZ`. The clock skips `FR_NZ`
  frames, so a page is never compressed again while unchanged. Frame reuse resets the flag.
- **Fix 2, sampled early abort** in `dc_lz_compress`: from 1/8 of the page on, every 1/16, give up when the output so far
  (pending literals included) is more than cap/4 ahead of the cap line. Random data: 1 µs (host), refused cost 3.4 ms
  (emulator) against 5.2 ms per real store.
- **Fix 3, slot classes by slots per frame** (32, 16, 10, 8, 7, 6, 5, 4, 3, 2), not by power-of-two KiB: the old 24 KiB class
  held 2 slots per frame, so every 17-24 KiB page (the common size, ratio 3.3x) cost 32 KiB.
- z1 (fixes 1-2): refusals 59 in the whole run (was 20,474); DR load 5,963 fields (99 s) to CHN.AIX, countdown and the 30 s
  run PASS, no FATAL, title_idle PASS. But the thrash stays: 85-95 stores + as many restores per second, zram CPU 730-840
  ms/s during the load and 829 ms/s during gameplay; max reclaim 147 ms -> 29 ms.

### 19.1 What holds the 154 frames (census at DR gameplay, z1)

Per heap, resident other/clean/tex/dirtied, zN compressed, nzN resident refused:
`STATIC 2/1/0/0 z34 nz3 PLAYER 2/0/0/0 z7 nz2 AREA1 0/3/0/0 z10 nz3 AREA2 0/1/0/0 z13 nz1 TEMP_SMALL 4/0/0/0 z19 TEMP 5/37/0/0 z77 nz41`.
Frames: 67 resident pages (59 of them refused, incompressible: TEMP 41, of which 37 file-read CLEAN pages in
0x1700000-0x19FFFFF held since the load), 70 zframes holding 168 pages (3.31x), 8 DMA-pinned, 1 scratch. Demand 235 pages.
What is left for the working set is about 10 frames; that is the thrash.

- z2 (fixes 1-3, the tree): DR load to CHN.AIX in 3,843 fields (64 s; z1 99 s), countdown and the 30 s run PASS, no FATAL;
  65-66 zframes for 162-163 pages (z1 67-70 for 159-168). Gameplay: 85-96 stores + as many restores per second,
  5.5 ms per store, 3.6 ms per restore, **zram CPU 825-830 ms/s**; max reclaim 45 ms.
  b19_reload PASS; b19_save stops at step 56 (game-data save, `VMU: close -> 0` never seen) exactly like the w1/w2 baselines,
  with zram idle in that run (0 pages): not from this change.
- Refused frames touched per clock pass (z2 `touched` counter: a pass clears the reference bit of refused frames too):
  3,487 touches in about 1,350 passes = 2.6 of the 59 refused frames per pass. **About 56 refused frames are cold.**

### 19.2 Next (roadmap)

1. **The cold incompressible frames** (about 55-56; 41 in TEMP, 37 of them CLEAN file reads in 0x1700000-0x19FFFFF held
   from the load through gameplay; also STATIC 3, AREA1 3, PLAYER 2, AREA2 1). They hold 3.5 MiB while the working set
   gets about 10 frames: that is the 830 ms/s.
2. **Free ARAM/VRAM budget**: sound RAM none in DR (2 MiB = 4 KiB ARM stub + 1,680 KiB SPU2 mirror + stream rings; z1/z2
   log `AICA MISS stream CHN.AIX: no AICA channel / sound RAM`). VRAM: 594 KB minimum free in the DR load (textures 1.1-1.2
   MB, RTT 1 MB, cold L2 1,792 KiB), so at most 9 raw pages, and a texture spike would then evict. Raw eviction to
   ARAM/VRAM over DMA can hold at most about 9 of the 55 frames: not the fix.
3. **Fix: drop CLEAN file-backed pages, re-read on touch** (17.2 item 6, 17.3). A refused CLEAN page is dropped at no CPU
   cost (no compress); `dc_vm_note_file` records {va, AFS entry, offset}; a touch re-reads it through a thread-context
   ANON page-in (the `dc_cold` pager path; raw-stored entries with one read, DCZ1 entries need DCZ3 blocks). Measured
   touch rate of these frames: 2.6 per pass (rare), so re-reads happen mostly at the next load. Expected: about 55 more
   frames for the working set (10 -> 65); with the demand of 235 pages the compressed remainder falls from 163 pages to
   about 50, and gameplay zram CPU from 830 ms/s to an expected under 100 ms/s (estimate, unmeasured). Dirty refused pages
   (STATIC/AREA/PLAYER, about 15) stay resident.
4. Cold frames stay at 16 (SH-4: 8 frames = 170 L2 hits/s, about 10% CPU).

### 19.3 Done (2026-12-10, b47): clean file pages dropped, faster codec, chunked AFS

All numbers are flycast at 16 MiB, Dragon Road (DR) run window unless noted.

**File-backed pages** (`dc_vmem.c`, `cri_adxf_dc.c`, `dc_disc.c`).
- Loader reads record {AFS entry, offset} per page. A page whose hash still matches its disc bytes is dropped on eviction, with no compression, and re-read on touch in thread context.
- A page that had to be re-read is compressed on its next eviction rather than dropped again.
- Up to 29 file pages sit dropped instead of pinned.
- The two buffers are `sonic_always.one` and `stage_model.one`: whole-file loader buffers (func_000D4810 / calloc func_000D6690+0x3A), freed only at stage end (func_000FD190).
- 30 other TEMP file-buffer frames are written after the read, so they are not droppable.

**Codec** (`dc_zram.c`).
- Word-based LZ, bit-exact; round trip over 1078 real pages in `tests/mem/zram_rt.c`.
- A 512-word sample rejects incompressible pages in about 0.1 ms.
- Store 5.2 -> 3.6 ms, restore 3.6 -> 1.5 ms.
- 2 KiB block store: 87% use (slab store was ~70%).
- Restored pages keep their compressed copy (capped at 512 KiB), so an unchanged re-evicted page is freed without recompressing. 60% of re-evictions were unchanged.

**Carve** (`dc_vm_anon_carve`).
- When neither the zone top nor a free run fits, it takes the window of adjacent frames with the fewest evictable pages and evicts them.
- Fixes stage music failing to open in stage 0x12 (KOS heap OOM fallback).

**Chunked AFS** (`build_dc_afs.py`, build time).
- Entries over 64 KiB are DCZ2 with every stream at most 64 KiB, cut at 64 KiB entry offsets. The segment table is the index.
- A page re-read takes 203/400 -> 83/113 ms (average/max) and 8.8 -> 2.75 disc commands.
- Disc +3.8 MB. Round trip: `tests/gdrom/afs_rt.py OLD NEW`.

**Result.**
- zram CPU: 830 -> about 180 ms/s.
- Stores + restores: 90-142 -> about 34 each per second.
- DR load: 62 -> 23 s emulated.
- DR still shows only 0.13 fps. The bottleneck is now cold CODE paging in gameplay (~13 page-ins/s, ~590 ms/s): gameplay code paths are outside the boot/load co-access order and the VRAM L2.
- Taking cold frames from ANON (24 frames) made things worse: 175 stores/s.
- Next: profile the gameplay hot set into the build-time hot/cold split (coldsplit `--keep` / cold_order from a DR run window), and a bigger VRAM L2.
- Rejected: saving/restoring translated-call globals in `dc_ps2k_mutex_unlocked`. It broke b19_save: Start on the title never leaves MTitle. Likely a foreign (non-holder) caller snapshots the running EE thread's globals.

### 19.4 DR gameplay ANON working set by owner; re-read loop; delta drop (2026-12-13, b49d + this, Deck, Flycast, PROF=1)
> **Void numbers.** The runs below used Deck assets built without VQ textures, so every number in this section is void; the mechanisms stand. Re-measured on correct assets in 19.5. The re-read source is gs_pvr `stub_block` (PC 8c046936), not func_005343A0 (19.5).

**Instruments** (always on, `src/mem/dc_vmem.c`, printed from the anon rate thread each active 2 s window):
- `anon: own`: per heap (descriptors 0x877280), `img` (< 0x9B0000) and `oth`. Columns: resident / touched / cold frames; refused (nz) / touched refused; compressed; pinned; file records resident / dropped; restores.
- `anon: hot`: top restored pages with the faulting PC (`|1` = DMA / P1 copy path), plus the reuse distance of each restore (evictions since the page's own eviction).
- `anon: rr`: re-reads (page@PC/tid). `anon: delta`: changed 4 KiB sub-blocks per hash miss.
- Summary script: `tests/mem/anonattr.py SERIAL_FIELDS LO HI [ELF]`.

**What holds the 150 frames** (base, fields 8110-9910):

| Holder | Frames |
|---|---|
| ENM_DAY overlay | 14 |
| Refused by the codec (nz) | 48 |
| zframes (151 stored pages, 2.5 MB, plus 0.5 MB kept copies) | 47 |
| Evictable | about 36-40 |

| Owner | Resident | Touched | Refused (touched) | Restores/s |
|---|---|---|---|---|
| TEMP | 52 | 23 | 36 (7) | 41 |
| TEMP_SMALL | 10 | 10 | 0 | 25 |
| STATIC | 6 | 5 | 3 | 8 |
| PLAYER | 2 | 2 | 0 | 8 |
| img | 14 | 10 | 9 (5) | 4 |

- **Working set.** About 60 pages are touched per window against about 36-40 evictable frames: a cyclic working set. 33% of restores come within 16 evictions of the page's own eviction, 90% within 256.
- **Refused cold frames (about 30): TEMP stage-file data stored to after the read** (34 file pages written). A written page changes a median of about 10 of its 16 sub-blocks (fixups all over the page), so only about a third qualify for a delta.
- **Re-read loop.** 13 pages 0x1900000-0x19CFFFF hold refused texture data in a TEMP file buffer. The game's per-update texture upload reads each texture's PVRT/GBIX chunk header (func_005343A0+0x16, via func_00535360 / func_0051EEE0).
  - HEAD dropped a re-read refused page again at the next sweep (FR_RR + FR_NZ). Result: each page re-read 7 times in 30 s, 2.2 re-reads/s, 270 ms/s (about 120 ms each).

**Change**:
- **FCOLD.** A re-read page the codec refuses is dropped again only after 10 s unseen. Fallback: after 3 sweeps without a victim it is dropped anyway.
- **Delta drop.** A file page stored to keeps its record and its 16 sub-block hashes. If it is refused with at most 8 changed sub-blocks:
  - the changed sub-blocks go raw to zram (`czh`), and the frame is dropped;
  - `file_refill` re-reads the page, puts them back (`dc_zr_data`, checked), and checks the whole-page hash.
- `fdelta()` marks the DELTA-DROPPED state explicitly (`sdm`). `fforget`, release and note_write free the delta.

| DR run window, 30 s (Flycast) | base | shipped (FCOLD + delta) | + loop protection (rejected) |
|---|---|---|---|
| game updates/s (ms per update, p50) | 0.30 (3337, 3070) | 0.33 (3003, 2069) | 0.23 (4290, 2553) |
| anon stores / restores per s | 88 / 87 | 126 / 126 | 148 / 147 |
| re-reads per s, ms/s | 2.2, 270 | 0.40, 57 | 0.33, 80 |
| zram ms/s (anon rate) | 385 | 520 | 519 |
| anon CPU ms/s (zram + re-read) | 654 | 575 | 597 |
| delta drops (pages held as deltas) | - | 10 (4.7 pages in 97 KiB) | 11 |

- The 13 texture pages now stay resident. That costs about 13 evictable frames, which shows as more zram traffic, but the re-reads it saves cost about 24 times more per access.
- **Rejected: loop protection.** Pages restored within twice the evictable count of evictions were protected from the clock, with the cap set to evictable minus 12. Restores rose 17% and 3072 restores came within 16 evictions, because the 12 unprotected frames thrash.
- **Validation.**
  - `tests/mem/deltatest.c` (build-mem/deltatest.elf) on the DC: 14/14 PASS. It covers plain / delta / big drops, contents after re-read, FCOLD kept and dropped, and release of a delta.
  - DR pad: PASS, with no FATAL and re-read bad 0.
  - stage_0x12 pad: PASS, 0 faults.

**Next, ranked:**
1. **Texture staging.** The per-update upload path reads each texture's chunk header (func_005343A0), and gs_pvr `rec_fp` reads its first and last 64 bytes. So texture source pages whose pixels already live in VRAM stay in the working set: at least the 13 frames above. A header/fingerprint copy kept outside ANON would free them. Owner: PVR / lead.
2. **About 30 refused cold TEMP frames.** Keeping them in RAM gains nothing. Options:
   - a word-granular delta, which needs the original bytes, so a background re-read;
   - a VRAM or ARAM tier.
3. **Store cost.** 3.6 ms per 64 KiB compress. Recompressing only the changed 4 KiB sub-blocks of a page with a kept copy needs a per-sub-block stream format.

### 19.5 Texture staging: leaf reads that do not page (dc_vm_peek snapshots); TA pool 128 KiB (2026-12-13, Deck, Flycast, PROF=1)
**Problem (19.4, measured on the invalid assets).** During DR gameplay, all 77 re-reads in the window came from `stub_block` (gs_pvr.c, PC 8c046936), not from game code.
- The game's per-update GS texture uploads name the native leaf in a TEMP file buffer as the DMA source. gs_pvr then reads, every upload:
  - the PVN1 stub at the source address;
  - the block (header, records, src offsets);
  - 2 x 64 bytes of the data (`rec_fp`);
  - the CLUT entries.
- The pixels are already in VRAM (parked or held), yet those reads kept the source pages in the paged working set.
- They are refused, re-read file pages: 13 frames, FCOLD-held since 19.4.

**Change.**
- **`dc_vm_peek(va, dst, n)` (dc_vmem).** Copies bytes of an ANON 64 KiB page without paging it.
  - A resident page is read through P1. There is no UTLB load, so the read does not set REF for the clock.
  - An evicted page is read from a snapshot.
  - dc_vm_peek registers the 32-byte lines it read from a resident page (want sets: 64 pages).
- **Snapshots.**
  - When such a page leaves residency (zr_store / fdrop, carves included), its wanted lines are copied from the frame into a 48 KiB line pool.
  - A non-resident page cannot change: a store faults it in first. So the snapshot is exactly its content until `anon_back` / `file_refill` back it, or a release frees it.
  - A line not in the snapshot returns 1, and the caller reads in place (the page comes in, as before).
- **gs_pvr.** The stub, block (copied to `iblk`), fingerprint ranges and CLUT entries go through `lrd()` = dc_vm_peek, falling back to an in-place read plus registration. The bytes are the same as reading in place. `rec_vram` (a real VRAM load on a park miss) still reads in place.
- **TA pool.** `TA_POOL_ENTRIES` 8192 -> 4096 (256 -> 128 KiB, memory plan item 3).

**Validation.**
- `tests/mem/deltatest.c` on the DC: 20/20 PASS. New cases:
  - peek_resident;
  - peek_snapshot: two evicted pages, one dropped file page and one compressed page, read with no refill or restore;
  - peek_unread_miss;
  - peek_backed_frees;
  - peek_release;
  - contents_5.
- DR, stage_0x12 and title_bgm runs: see the table. Baseline = 19.4 (FCOLD + delta) with the old gs_pvr.c and a 256 KiB TA pool. Same Deck tree for all builds, with the laptop's disc assets copied in (ONEPS2.AFS sha1 8bd01df7, SEBANK.BIN, ADX; the ELF takes no converted-asset inputs).

**Cost.**
- 48 KiB line pool plus 64 want sets of 268 B, in .bss: about 65 KiB, 1 frame.
- The TA pool cut gives 128 KiB back, 2 frames.

**Limits.**
- Lines that don't fit the pool ("no room") and pages without a want set ("full") page in on their next read, as before. Until 2026-12-23 that was
  nearly every miss: a want set had 12 line ranges and closed the smallest gap when full, so a page of small leaves and CLUTs asked for up to 1353 of the
  576 lines and never had a snapshot. A full set now goes on in unused sets, without gaps, and each part has its own run of pool lines
  (src/mem/dc_vmpeek.h; host test peekwant_host; numbers: PERF_LEDGER.md, hw-peek).
- Lines first read while the page is evicted are registered only after that read pages it in.
- The TA pool at 128 KiB flushes mid-frame ("flush scn / pool" counters) on scenes over 128 KiB of waiting lists; stress stg061 had 229 KB per frame.

| DR run window, 30 s (Deck, Flycast, correct assets, 1 run each) | 19.4 state | 19.5 |
|---|---|---|
| game updates/s (ms per update, p50) | 0.60 (1668, 1702) | 0.50 (2002, 1702) |
| anon stores / restores per s | 124 / 124 | 111 / 110 |
| re-reads per s, ms/s | 0.00, 8 | 0.07, 18 |
| anon CPU ms/s (zram + re-read) | 598 | 549 |
| codec-refused resident TEMP frames (touched in window) | 32.1 (13.4) | 29.9 (8.7) |
| peeks in window: resident / snapshot / miss | - | 4.5k / 3.8k / 11 |
| DR load, emulated s | 25.9 | 29.3 |
| TA pool peak, flushes (scene / pool) | 76 of 256 KiB, 0 / 0 | 76 of 128 KiB, 0 / 0 |

- **Correct assets change the picture.** The 19.4 re-read loop is absent in the 19.4 baseline: VQ leaves compress, so the texture source pages are compressed and restored, not refused and re-read.
- The peek saves those restores: decompress 126/s -> 110/s, and anon CPU -49 ms/s.
- The updates/s and load-time differences are within single-run noise (p50 identical) and are not claimed.
- **Gates (19.5 build):** DR PASS, 0 FAULT; stage_0x12 PASS, 0 faults; title_bgm PASS, 0 faults. TA flush scene/pool 0/0 on all three.
- The X4 DR and stage_0x12 runs started together from one CWD, before ecc81e3c. Both passed.

### 19.6 Arithmetic delta (AD) for heavily stored-to file pages (2026-12-13, Deck, Flycast, PROF=1)
**Problem (19.5 variant run, correct assets).** TEMP holds about 28 codec-refused resident frames, about 19 of them cold (not touched for 8 s).
- Most are stage-file pages stored to after the read in more than DELTA_MAX (8) of 16 sub-blocks. The DR hash-miss histogram: 17 of 26 misses had 10-15 changed sub-blocks.
- Until now such a page lost its file record and stayed resident for good: refused, so never compressed; no record, so never dropped.
- The stores are fixups (offsets turned into pointers). Word by word, the page minus the file's bytes is mostly zero words plus a few repeated values, so it compresses well.

**Change (dc_vmem.c).**
- **Queue.** A big hash miss now keeps the record and queues the page (`adq`) instead of forgetting it.
- **Build (`ad_pass`).** On each 2 s tick, the anon thread takes up to 2 queued pages that have been unseen for FCOLD_MS. For each one it:
  - re-reads the file's bytes into a fresh frame (+ the 2 refill temps, like `file_refill`);
  - with IRQs off, writes `page - file` into that frame and hashes the page;
  - compresses the delta into the store (`adh`, page hash `adv`). If the store is full, one temp frame becomes a zframe.
- **Drop.** The clock drops the page when its hash equals `adv`, keeping only the delta (DELTA-DROPPED, `sdm = SDM_AD`).
- **Refill.** `file_refill` re-reads the file page, inflates the delta into a temp frame, and adds it word by word. The page hash is checked as before. The delta then stays with the resident page (`adh`, like a retained copy), so the next drop of unchanged bytes needs no new re-read.
- **Stale or refused.**
  - A store after the AD was made gives a hash mismatch at the drop. The AD is freed and the page is queued again.
  - A delta that does not compress (`adq 2`) makes the page an ordinary dirty page, as before.
  - Release, note_write and a new file read free the AD with the record.
- Queued pages skip the clock's drop attempt, so no repeated 0.3 ms hash.

**Validation.** `tests/mem/deltatest.c` on the DC: 26/26 PASS. New cases:
- ad_drop;
- ad_kept;
- ad_reuse: no re-read made for an unchanged page;
- ad_stale: stored to after the AD;
- contents_ad / contents_ad2;
- delta_big now expects the page queued.

**Measured:** not yet in game. It ships in the batch build (b52) and is gated there. Expected: about 15-19 cold refused TEMP frames become evictable, against a compressible working set that exceeds the evictable frames by only a few.

**Stage play (hw-adstall, 2026-12-22): no disc for an AD, and no page can get stuck.** In stage play (`dc_cold_in_play`, which since hw-rays holds until the next load starts: the heap pages of a stage that is torn down were read back only to be freed) `ad_pass` makes a
delta only from file bytes that an L2 slot in VRAM holds. The frame of a page in every state leaves like this:
| state | way out in play |
|---|---|
| not queued (`adq` 0), stored to all over | the first drop attempt queues it |
| queued (`adq` 1, `adh` 0), raw slot free | clock: record forgotten, page to the raw tier (19.20) |
| queued, no raw slot, file bytes in VRAM | `ad_pass`: AD from VRAM (3.5 ms, no disc), then the AD drop |
| the same, and pages come back (restored or read again since the last flip) | `dc_vm_vraw_grow` takes a code slot that costs little (`dc_cold_l2_give`: empty, a spare copy, idle for 64 flips; never below 8) for the raw tier (2026-12-27) |
| queued, no raw slot, bytes not in VRAM | stays resident; after play the AD is made from the disc; if a demand fault finds no other frame: `rt_last` |
| stored to in at most DELTA_MAX sub-blocks, bytes in VRAM | delta drop; the return is a copy + the sub-blocks |
| the same, bytes not in VRAM | delta drop too; the return reads the disc once (on purpose, below) |
| AD made (`adh`), page unchanged, bytes still in VRAM | AD drop; the return is a copy + the delta |
| AD made, bytes gone from VRAM | AD freed, queued again (rows above): the return would read the disc |
| AD made, page stored to since | AD freed, queued again |
| `adq` 2 (delta refused) | record forgotten: ordinary refused page (raw tier, `rt_last`) |
| `rt_hold` 1 (a raw slot is being given back, IRQs off) | no raw store and no `rt_last`; the release fails (`migfail`), nothing is lost; ends in the same IRQ-off section |
A page stored to since its file read is no spare copy's owner: `iwrite` (console) or the first clock visit that sees the changed hash (`fdrop_`,
mode 0 too) tells `dc_cold.c` so (`fk_in` 0), or L2 would take the only VRAM copy of its base first. When the record goes (`fforget`, or a new
read noted over it) the copy is a spare one again (`fk_in` 1): nobody needs it, and it must not outrank code pages.
Tried and left out: queueing small-delta pages too when VRAM lacks their base. With the raw tier short of VRAM they stay in their frames; in
one of three ch.pad runs night 0x3C then dropped and re-read ~260 clean file pages/s for 8 s (27 updates in a row of ~280 ms, 131.1 ms per
update; same base without it 119.6). The small VRAM code cache of those runs (9-13 victim slots, control 21-23) is not its doing: a run without
it fell from 36 to 9 slots too, when texture memory took about 25 scattered idle slots instead of one run of 10.
`rt_last` (end of `zr_squeeze`): one refused page, whatever its record / queue / AD, to a raw slot made from an L2 victim slot
(`dc_cold_l2_yield`: a copy of disc data) or free VRAM. No disc, no other thread. The pool is exhausted only when VRAM is too.
Before this a queued page depended on the anon thread's disc read, which a squeeze skips and which needs three free frames itself.
Tests: `tests/mem/deltatest.c` play_no_stuck (14 refused pages on 9 frames, no raw slot, no disc read, contents exact), play_ad_vram,
play_ad_base_gone, play_flag_small / _queue / _ad / _mode0 / _iwrite (called directly) / _forget / _reread, play_small_base_gone, play_ad_late (play starts while
`ad_pass` waits for `refill_mtx`), raw_grow_full (`rt_last` takes the last slot index inside `dc_vm_vraw_grow`), play_last (with an AD; inside `rt_hold`), play_raw_release.

### 19.7 GCLOCK use counts; changed-sub-block census of retained copies (2026-12-13, code-first batch)
- **Problem (19.5 run, 1-bit clock).** About 110 evictions/s over about 48 evictable frames means the hand passes a frame every ~0.44 s.
  - So a page untouched for one pass is evicted, even if it is touched several times per update.
  - TEMP_SMALL (all 16 resident pages touched each window) took 62 of 247 restores per 2 s window, and PLAYER took 24.
  - 60 of 247 restores came within 16 evictions of the page's own eviction.
- **Change.** Compressible pages carry a 2-bit use count (FR_CNT in fref).
  - A pass that finds FR_REF adds one (max 3). A pass without it takes one, and the page is a victim only at 0.
  - A page restored within 16 (64) evictions of its own eviction starts at 2 (1): the clock chose badly.
  - After 3 sweeps without a victim, the counts are ignored, so the clock always finds one.
  - File-page drops, FCOLD and refused pages are unchanged.
- **Census.** Retained copies now keep 16 sub-block hashes (same hashing cost).
  - A changed re-eviction logs how many 4 KiB sub-blocks changed (`anon: kchg` histogram).
  - This decides whether a per-sub-block store (recompress only the changed sub-blocks against the retained copy) pays.

### 19.8 zram codec: SH-4 asm decoder, contiguous blocks, decode in place (2026-12-13, code-first batch)
- **Emulator cost model.** In Flycast (full MMU), the codec is bound by memory operations, not instruction count.
  - Decoding a page that is only fills (16,384 stores + 2,048 movca.l) takes 1.24 ms.
  - So the codec's cost is roughly its loads and stores. The real-hardware cost will differ: there the cache misses matter.
- **Decoder (dc_zram.c `lz_dec_sh4`, SH-4 asm, same format).**
  - Short literal runs and matches are copied in 4-word groups past their end (LZ4 style) while the group stays 12 bytes inside the page.
  - The extra words are rewritten later and never read first; offsets 1-3 stay exact.
  - Destination lines are still allocated with movca.l ahead of the output (no line fills on hardware).
  - `tests/mem/zrtest.c` (DC), 35 record-like pages averaging 16.4 KB compressed: decode 1032 -> 748 us per page (-27%). Output identical, no write past the page.
- **Block store.**
  - `dc_zr_put` takes nb consecutive free blocks in the fullest zframe that has them: one copy, no per-block 192-zframe scan.
  - `dc_zr_ptr` returns the bytes of a handle whose blocks are consecutive, so `zr_restore` and the AD refill decode straight from the zframe.
  - This drops the ~19 KB gather copy (about 10k memory operations) per restore.
  - A fragmented store still chains blocks (zrtest block_store covers both paths).
- **Not done.**
  - A per-handle page hash to skip the restore-time hash: it adds a hash per compress, nets about 0 at 64 compressions vs 73 kept restores per second.
  - An asm compressor: a constant search step did not change the time (2146 vs 2175 us), and GCC's search loop is within ~10% of a hand version. (Done for the whole main loop in 19.26: -10% with the MMU on.)

### 19.9 Page patches: recompress only the changed 4 KiB sub-blocks (2026-12-13, code-first batch)
- **Problem.** A retained copy whose page changed is freed, and the whole page is compressed again.
  - On Dragon Road that is 26 of the 64 stores per second, at 3.85 ms each.
  - The kchg census (19.7) counts how many of the 16 sub-blocks changed.
- **Patch.** When at most PT_MAX = 4 sub-blocks differ from the retained copy (by the 16 sub-block hashes kept since the restore), only those sub-blocks are compressed. They go into a second handle, the patch (`pth`/`ptm`, indexed by the copy's handle).
  - The mask covers every sub-block that differs from the copy, so a later patch replaces the earlier one (never a chain).
  - A restore decodes the copy, then each patch stream straight into its sub-block. A drop or release frees both handles.
  - More than PT_MAX sub-blocks (or a sub-block that does not fit) means the page is compressed anew, as before.
- **Codec.** `dc_lz_compress_n` / `dc_lz_decompress_n` run the same word LZ over a 4 KiB range (no probe, matches inside the range). The asm decoder takes the output size.
  - zrtest: a sub-block compresses in 133 us (1/16 of the 2112 us page) to 1437 B average, and decodes in 44 us.
- **Memory.** The copy keeps the stale bytes of the patched sub-blocks: at most 4/16 of its size, ~1.2 KB per changed sub-block on DR pages.
- **Census.**
  - The `anon: kchg` line adds patched stores, patches held and failed patches.
  - It also adds "released while compressed": copies the game freed (dc_heaprel) before any restore, which is the only case where the compress bought nothing but the frame.
  - dc_heaprel already gives back wholly free pages at the game's free, before they can be evicted, so there is no separate skip-compress path until this count says one is needed.
- **Tests.**
  - tests/mem/deltatest.c: patch_store / grow / full / release / count, contents after each step, and a check of every pressure page (pressure writes a growing set of sub-blocks).
  - tests/mem/zrtest.c: sub_block (C and asm sub-range decode against the page, neighbours untouched).

### 19.10 Background evictor: compression off the fault path (2026-12-13, code-first batch)
- **Problem.** A fault that found no free frame ran zr_reclaim itself: clock sweep plus a full compress (3.85 ms) with IRQs off, on the faulting thread.
  - On Dragon Road that is 64 stores/s, while the EE is ~50% idle (scheduler census).
- **anon_evict.**
  - A KOS thread at PRIO_MAX (no ageing; the idle task is PRIO_MAX + 1).
  - KOS's thd_schedule switches to any READY thread at a tick or timer wake, whatever the priorities: the running thread is not part of the choice. So priority alone does not make the evictor idle-only.
  - Before each unit of work it checks (thd_each) that no other thread is READY, and goes back to sleep if one is. It works only while every other thread waits. When a game thread wakes, at most the rest of one unit (a compress, ~4 ms) runs first.
  - It keeps BG_RESERVE = 3 frames free, so a fault takes a free frame and only decodes and maps. It polls every 3 ms and does at most 32 units per wake.
- **Cheap stores run with IRQs off, as before.** The victim comes from the same clock (zr_reclaim_ with a background flag). These are retained copies that are unchanged or patchable (19.9), zero pages and file drops.
- **A full compress runs with IRQs on**, into a free frame used as the output buffer. It is committed with IRQs off (zr_store_p with the precompressed bytes) only if all of these hold:
  - the frame still holds the victim;
  - no UTLB load touched it (the sweep flushed its entry, so any access sets FR_REF);
  - it is not DMA-pinned;
  - its hash equals the one taken when it was picked.
  Otherwise the work is dropped and counted as "raced". The shared LZ hash table is validated per candidate, so a compress on the fault path that interrupts it cannot corrupt either output.
- **No free frame at all:** one zr_reclaim with IRQs off ("sync") makes the first. If the game never idles, the fault path reclaims exactly as before.
- **Wake-up latency.** KOS reschedules IRQ-woken threads at the scheduler tick (10 ms) when the idle task runs. The evictor hands over at the end of its current unit, which is usually sooner.
- **Census:** "anon: bg evict: compressed N (ms, IRQs on) cheap N sync N raced N refused N, free frames N".
- **Tests (tests/mem/deltatest.c):**
  - bg_reserve: the reserve is refilled by full background compresses while the test thread sleeps.
  - bg_race_hash: a P1 store between the compress and the commit is caught by the hash.
  - bg_race_ref: a touch through the page's VA is caught by FR_REF.
  - bg_contents / bg_contents2: every fresh and pressure page is verified.

### 19.11 Sequence prefetch in idle time (2026-12-13, code-first batch)
- **Problem.** With the pool smaller than the working set, the same pages are restored in the same order every update. Each restore is a decode (~0.75 ms) plus the retained-copy hash on the faulting thread.
- **History.** Each 64 KiB page remembers the page restored after it (`anx`, 4 B per page in the attribution block).
  - A demand restore, or the first touch of a prefetched page, is an event. It links the previous event to it and restarts the prefetch chain from it.
- **anon_evict.** Once the reserve is full (19.10), it walks the chain from the latest event (PF_DEPTH = 6 steps) and restores ahead (zr_restore with the prefetch flag) the next page that is compressed and not resident. Then it refills the reserve, and repeats.
  - Each prefetch is one restore with IRQs off, as on the fault path, but in idle time.
  - A prefetched page starts unreferenced with use count 2 (FR_PF). Its first touch is a TLB load (counted "hit"); the hit is itself an event, so the chain keeps running ahead.
  - anon_evict's own sweeps never take a prefetched page. When only prefetched pages are left to refill the reserve with, it stops, and prefetching stops with the reserve below target. The faults' clock decays the count: untouched for two of its passes, the page is evicted again. Its retained copy usually makes that free; it is counted "wasted".
  - At most PF_MAX = 4 untouched prefetched pages at a time.
- **Accounting.**
  - Prefetches are not demand restores (zs.restored, restore distance, attribution unchanged), and their decode time is reported separately.
  - Census line: "anon: prefetch N (ms) hit N wasted N".
- **Test (tests/mem/deltatest.c):**
  - prefetch_hit: 4 pages are restored in the same order for 6 cycles and evicted after each one; the test thread sleeps between cycles. From the third cycle on, the touches are prefetch hits.
  - prefetch_contents: every fresh and pressure page is verified.

### 19.12 Hash sums stored with the page (2026-12-13, code-first batch)
- **Problem.** A restore that keeps the retained copy hashed the restored frame (fhash_sub, ~0.3 ms) on the fault path, so that the next eviction could tell whether the page changed.
- **Fix.** Every stored page carries a 128-byte trailer: the per-sub-block running sums (a, b) that fhash_sub is made of (fhash_ab), for the page as stored.
  - A patch carries the sums of its own sub-blocks.
  - At restore, the page hash and the 16 sub-block hashes are derived from the sums (ab_hash): the base trailer, overridden by the patch's sums. The frame is not read again.
- **Where the sums come from.**
  - A store with a retained copy already computes them for the change check.
  - The background evictor (19.10) computes them at its commit check, which used to be a plain page hash.
  - Only a full store on the fault path without a retained copy pays one extra hash (0.3 ms), and the evictor makes those rare.
- **Cost.** 128 B per stored page (about 0.7% of the 19 KB average). Pages that compress to more than 32 KiB - 128 B are refused, as pages over 32 KiB were before.

### 19.13 Hot pages: pages the game touches every update stay resident (2026-12-13, code-first batch)
- **Evidence.** SH4ZAM's line-level b52 DR profile (b52 predates GCLOCK) shows ~5.8% of samples on single faulting loads.
  - Functions: task-dispatcher list walk func_000E48A0 (8 heap pages in 0x0EE0000-0x1310000), func_001139B0, func_00551310, func_002896A0, func_005F3840, func_0028C200.
  - Restores ran at 84/s, with 382-451 clean re-evictions: the clock evicts pages the game touches every update.
- **Rule.** A page restored before half the pool turned over since its own eviction (zn/2 evictions; ~55 on DR's ~110-frame pool) starts at the maximum GCLOCK count (3). Within two pool turns (2 zn) it starts at 1.
  - Before (19.7): 2 for within 16, 1 for within 64.
  - The threshold is relative to the pool. With a fixed 64, a working set far over the pool (deltatest's 32 pages on 9 frames) made every page max-count, and the clock then dropped FCOLD-protected file pages through the sweep limit.
- **anon_evict** (reserve refill, prefetch room) never takes a max-count page and does not age it. Only the faults' clock ages it, by one count per pass.
  - So while the reserve can be met from colder pages, task lists and per-frame objects stay resident.
- **Sweep limit.** A max count needs 3 decrements, so the clock now ignores counts, and drops an FCOLD-protected file page anyway, only after 4 sweeps without a victim (was 3). Otherwise a pool where every page is hot would drop the protected file pages first.
- **Prefetches** are protected from anon_evict for PF_TTL (~0.27 s). After that an untouched prefetch is stale: it no longer counts toward PF_MAX and can be taken back.

### 19.14 Block-store compaction in idle time; 4 KiB touch census (2026-12-13, code-first batch)
- **Problem.** A zframe goes back to the pool only when all 32 of its blocks are free. The holes left by freed copies keep whole zframes alive.
  - b52 DR: 1.64 MiB of copies and deltas sat in 32 zframes (2 MiB). Beyond per-handle rounding that is ~4.5 frames that could hold resident pages: fewer faults per update.
- **dc_zr_compact** (dc_zram.c).
  - It takes the zframe with the fewest blocks in use and moves every handle that has a block there into free blocks of the other zframes. Allocation is blk_alloc: consecutive blocks in the fullest zframe first, with the target zframe excluded.
  - Handles keep their numbers, so patches, retained copies and deltas are unaffected. It runs only when the other zframes have room for all of its blocks.
  - Every user of a zram pointer (dc_zr_ptr / decode) runs with IRQs off, and so does compaction, so no reader sees a block move.
- **anon_evict** compacts one zframe per unit when three things hold: the reserve is full, nothing is left to prefetch, and at least 48 blocks (1.5 zframes) are free. So 16 or more blocks stay free for the next stores after the reap. Each unit copies at most 62 KiB.
- **Census.** The "anon: bg evict" line adds zframes, compactions, free blocks and zero-fill backings (fresh pages zeroed on the fault path). The zero-fill count decides whether a pre-zeroed reserve is worth adding.
- **4 KiB touch census, PROF builds only** (dc_prof_dump linked; weak reference).
  - **Mapping.** A demand-restored page is mapped with 4 KiB UTLB entries for ~200 ms (TRK64 = 3 now64 units, about 6 game frames). Each first touch of a 4 KiB part is a miss that sets its bit.
  - **End of tracking.** The first miss after that window, or the eviction, ends it. The page is mapped 64 KiB again after a full UTLB flush, because 4 KiB and 64 KiB entries over the same range would be a multiple hit on hardware.
  - **"anon: pg" lines.** Per window: `anon: pg w<N> <va8>:<restores>:<mask4> ...`, one item per page restored in the window. The mask is the 4 KiB parts its residencies touched. Format as parsed by tests/mem/heapws.py.
  - **"anon: touch" line.** A histogram of restored pages by the number of parts touched (0-16).
  - **Purpose.** Few parts per restored page means 4 KiB residency would cut the heap working set (carve: ~210 pages wanted vs ~128 frames).
- **Tests.**
  - tests/mem/zrtest.c compaction: a fragmented 4-zframe store compacts to 2 zframes, and every live handle reads back exactly.
  - tests/mem/deltatest.c defines dc_prof_dump, so every test runs with the census (4 KiB maps) on. touch_census checks it counted.

## 20. Compressed store in VRAM (2026-12-13; src/mem/dc_zvram.c)

**Since hw-floor (2026-12-23):** the two buffer sets are unequal (1,040 and 32 KiB of vertices, docs/PVR.md "Two buffer sets of unequal size"); still 13 zframes,
110 KiB more for textures. **Since hw-shards (2026-12-22):** `DC_GS_PVR_VBUF` 640 KiB per set and 13 VRAM zframes (`DC_GS_PVR_ZVRAM` 864 KiB). The
512 KiB, 16 zframes, 3/2 bound and 202 KiB cap below are the first version. Now: 5/4 of the input, or the bytes counted by
`ta_pack` (docs/PVR.md "Budget of a streamed scene").

**Why.** At Dragon Road gameplay (g52, w11-17) the store held 108 pages, 1,586 KiB of compressed copies (~14.7 KB
per page), in 32 pool zframes: 2 MiB of main RAM that ANON could not use for resident pages.

**VRAM at DR (8,192 KiB, g52).**

| Use | KiB |
|---|---|
| PVR fixed: 2 x 1 MiB vertex buffers, 1,200 KiB framebuffers, ~390 KiB TA bins | 3,638 |
| .cold L2 (18 head + 32 victim slots; the victims take all but L2_KEEP) | 3,202 |
| Render targets (2,048 later in DR) | 1,024 |
| Textures (peak 1,157) | 225 |
| Free | 103 |

Nothing in it was idle. The vertex buffers were sized for the synthetic stress scenes (STRM_CAP 880 KiB). The largest
game scene measured is 118,496 B of TA input (DR, b53); the title peaks at 100,192 B and stages 0x12 / 0x3C at 84,832 B.

**Change.**
- `DC_GS_PVR_VBUF` goes from 1 MiB to 512 KiB per buffer set.
- The caps are now in VRAM terms. The TA stops storing at TA_VERTBUF_END, which would silently drop geometry, so the
  backend never sends a scene that could pass it.
  - Every cap counts input bytes x 3/2. That is an upper bound for the parameter format: 20-28 B stored per 32 B
    vertex, plus a 12 B header and 2 repeated vertices per TA strip split (<= 1.3). stg061 measured 0.86.
  - A scene from the 128 KiB pool alone (<= 208 KiB) fits; a `_Static_assert` checks it.
  - STRM_CAP is 202 KiB of input, 1.7x the largest measured game scene. A second assert keeps it >= 160 KiB, and
    keeps the u32 from wrapping.
  - The GS-PVR line now prints KOS `vtx_buffer_used_max` ("used max"). It is real on hardware only: flycast reads 0
    and does not enforce TA_VERTBUF_END. Use it to replace the 3/2 bound with
    measured data before shrinking further.
- The 1 MiB this frees becomes 16 fixed zframes, which `dc_zvram_init` takes right after `pvr_init`, before any
  texture or L2 slot. The texture pool and the L2 cache keep exactly the VRAM they had.
- `dc_zram.c` registers these zframes in `dc_zr_init`:
  - It fills them before any pool zframe: VRAM first, then the fullest.
  - It never reaps them, so they never go to `afree`; reaped frames are always pool frames.
  - `dc_zr_ptr` returns NULL for them. A whole-page decode gathers into the scratch (`dc_zr_data`, checked), and `dc_zr_read` (sub-page
    restores) reads VRAM directly with no bounce.
  - `dc_zr_frames` counts pool zframes only. The `zram: rate` line adds `vram <used> of <total> KiB`.
  - Compaction (19.14) empties pool zframes only, into free blocks of the others, VRAM first. So once VRAM blocks
    free up, anon_evict moves pool-held copies into VRAM in idle time and reaps their frames. `dc_zr_free_blocks`
    counts VRAM blocks too, so ZC_SLACK can be met by VRAM.
    - A handle wholly in the victim zframe moves whole.
    - In a chain that also has blocks elsewhere, only the victim's blocks move, so a source block is always main RAM.
    - Every copy is one `zb_put`.
- Access is CPU only, in 32-byte cache-line bursts (src/mem/dc_vramrd.h; until hw-texfix 2026-12-23 64-bit fmov.d) with
  interrupts masked per 256 B, as the L2 slots do. Every line written is read back and rewritten if it differs
  (~0.61 us a line on the console: 0.3 ms for a compressed page of 15 KiB, 1.25 ms for a raw one); a block that stays wrong is left for another
  one, a raw slot is refused. Each entry, each raw slot and each 4 KiB part of an SP page has a sum, checked when it comes back from VRAM: a
  difference is read again (misread) or, damaged for good, counted and decoded with a bounded decoder (`dc_lz_decompress_bad`). It never uses the store
  queues (TA submission owns them) and never DMA: the store runs with interrupts off, in the TLB-miss handler, and the
  ch2 queue is shared with TA and texture transfers and completes by interrupt.
- Emulator cost: 267 / 272 us per 64 KiB write / read (the L2 victim / hit copies), so ~60 us per page copy, against
  ~1.5 ms of decompress.

**Overflow.**
- A streamed scene that would pass STRM_CAP is sealed, and drawing continues in a new scene that starts from its
  capture (`list_spill` refuses, `pool_short` calls `batch_flush`). Nothing is dropped; depth is not carried over.
- This path is unchanged. Only its threshold moves.
- Game scenes stay below it. The tests/stress all-assets scenes (up to 1 MB) flush more often than at 1 MiB.
- `-DDC_GS_PVR_VBUF` (tests/stress) works again, for the big-pool variants. The asserts reject a pool the buffer
  cannot hold.

**Tests.** `tests/mem/zvram_rt.c` (host, `make -C tests/mem zvram_rt`, part of `th-mem`) runs the block store with
fake VRAM zframes plus pool frames through 200k random put / get / read / ptr / free / reap / compact operations
against a reference copy. It checks:
- VRAM blocks are taken first;
- reap never returns a VRAM zframe;
- compaction never picks a VRAM zframe, and every reap after it returns a pool frame;
- dc_zr_ptr is never a VRAM pointer;
- every byte read back is exact;
- the copy routines' head and tail handling at every alignment.

### 20.1 Lent L2-head VRAM during stage play (2026-12-14, plan item A)

**Why.**
- In g84 Dragon Road the compressed store held 40-44 RAM zframes, and steady play ran 2-3 frames short.
- The w10/w11 bursts came from zvram yielding to texture pressure (1024 -> 0 KiB).
- At the same time, the L2-head slots of the code pages pinned for stage play (core 21/21 pinned) held copies that
  nothing could use until the pins went. 'cold: play pages' named only pages 11 and 16.

**Change.**
- src/mem/dc_cold.c play_watch, after 4 s of play: each head slot whose page the stage list pinned is lent.
  - The lend checks, with IRQs masked, that the slot is not busy, l2_page = p and l2_of = p + 1. It then clears both
    and sets the lent bit in the same section, so l2_victim never files into a lent slot.
  - dc_vm_zr_lend then adds the slot to the store as a zframe with zfv = 2.
- Every tick, dc_vm_zr_migrate(4) runs one dc_zr_compact per IRQ-off step while half a zframe of VRAM is free. This
  moves RAM zframes into the lent VRAM, and their pool frames go back to ANON.
- The store already fills VRAM first, both on store and on compaction.
- Texture pressure never takes a lent zframe: dc_zr_vyield considers only zfv = 1. The head block is a single pvr_mem
  block the texture allocator never had, so texture VRAM and its order are unchanged.
- Out of play, each tick calls dc_vm_zr_reclaim, which uses dc_zr_vtake, the vyield protocol aimed at one zframe.
  - Blocks go to free blocks elsewhere, plus free pool frames above the evictor's reserve. It never compresses, so a
    pause causes no storm. With no room it is asked again on the next tick.
  - On the first tick out of play the pinned pages are still pinned. A slot reclaimed then gets its page copied back
    from the frame, before the unpins.
  - A slot reclaimed later stays empty. l2_victim refiles the page into its own head slot when its frame is taken.
  - A lent page (l2_of = 0) that faults after the unpin pages in from a victim slot or the disc.
- play_hot pins are never lent. The menu and load head pages (18-21: 371-500 hits at night) keep their slots.
- l2s[] keeps every head address, so dc_cold_l2_grow's test of l2s[0] still works.
- Census:
  - zram line: "vram U of T KiB (yielded Y, back B, lent L)".
  - anon bg evict: "free blocks F, lent L (migrated M, back K, no room N)".
  - cold: "l2 lent N head slots" and "l2 took back N head slots".

**Fixed on the way.** blk_alloc / blk_free1 now count a lent block as 1 in vfree (zfv was added as a number). Found by
zvram_rt: vfree drifted to 184 blocks over the VRAM total.

**Tests.**
- tests/mem/zvram_rt.c test_lend (host):
  - 6 zframes are lent while zvram is full and pool zframes are in use.
  - A texture release of every zvram zframe leaves the lent ones alone.
  - Compaction migrates 14 pool zframes into the lent VRAM.
  - With fewer than 32 blocks free and no pool frame, every vtake fails with need > 0, changes nothing, and blocks
    compaction (dc_zr_excl) until vabort.
  - With pool frames, all 6 leave. The lent memory is then poisoned, and every entry reads back exactly.
- deltatest:
  - lend_migrate: 3 lent, migrated; RAM zframes go down and free frames go up.
  - lend_contents: restores and stores go through the lent zframes.
  - lend_reclaim: reclaim uses only free frames above the reserve. While there is no room it is refused (counted);
    room appears once the pressure pages are stored, as menus free frames in the game. Then a pause-like second lend
    and reclaim, and the poisoned slots. Every page and the pressure pages verify.
  - Result: 85/85. Host zvram_rt and zram_rt pass.

**Gate.** In DR after 'cold: play start' plus 4 s:
- "cold: l2 lent ~21 head slots".
- zram "vram" total up by about 1.3 MiB, and "lent 21".
- RAM zframes in "anon: bg evict ... zframes" down by up to 21.
- "anon: rate" st/rs and the reuse <16 count fall in steady play.
- "cold: pi ... disc" at the next play start shows what the lazy reclaim cost.
- The 0x3C, 0x12 and VMU gates pass.

### 20.2 The second screen capture buffer: one contiguous hole (2026-12-14, i19z)

**What squeezes zvram** (g105 DR; also the b84 w10/w11 bursts). It is not texture growth and not L2 grow.
- Play starts background copies (bgcopy 0 -> 4 -> 80). The first one that needs both screen capture buffers asks gs_pvr for the second 614400 B buffer (rtt 614400 -> 1228800).
- KOS refuses it with 842 KiB free: the free VRAM is fragmented.
- The fragmentation chain then frees the idle L2 slots, textures, the raw tier and L2 code slots down to the floor. L2 victims go 33 -> 8 and free VRAM reaches 1.9 MiB, still with no hole.
- Then 10 zvram zframes go. They are the only adjacent 64 KiB blocks, and they make the hole.
- The buffer lands in the zvram range and stays there all stage: zvram 1024 -> 384 KiB, "back 0".
- b84 freed the buffer after 3 s idle and made it again (zvram 1024 -> 384 -> 640 -> 0). Since scr_idle_ms doubles, g105 has one squeeze and no oscillation.

**Change.**
- gs_pvr vram_alloc: when KOS refuses a target of 256 KiB or more for fragmentation, it calls dc_zvram_release_run right after the idle L2 slots, before textures, the raw tier and L2 code slots.
- dc_zvram_release_run picks a run of adjacent held zframes that coalesce into one chunk of at least the request (10 for 614400 B).
  - It takes the run with the fewest blocks in use, and the highest run of equals.
  - It frees them with targeted yields (dc_zr_vyield_at through dc_vm_zv_yield_at).
  - Census line: "zvram: N adjacent zframes from A for a B B VRAM request (U blocks moved), H held".
- Tried and dropped: letting a yield that lacks room drop aged retained copies before taking pool frames. Its deltatest
  showed a kept-copy count off by one after a yield that also took a pool frame. Not chased: the gain was unmeasured.

**Not done: a zvram floor during play.** VRAM is zero-sum: the buffer has to displace 600 KiB of something.
- With a floor, the request either fails (the effect breaks) or takes scattered L2 slots and textures that make no hole.
- The steady state is the same either way: 6 zvram zframes plus about 21 lent head zframes (20.1).

**Tests.**
- zvram_rt test 6: the run choice, exactly those zframes, a run longer than the zframes held changes nothing, contents exact, grow back.
- deltatest zvram_yield_at: a zvram zframe holding stored pages is yielded by address; it leaves the store, and every page is exact.

**Measure on the gate.** At the first in-play bgcopy:
- the "zvram: ... adjacent zframes" line;
- L2 victim slots do not drop (cold: rate min);
- zram cpu ms/s in that window vs g105 (300 ms/s).

### 20.3 VRAM allocator: two-ended placement, exact holes, no refusals (2026-12-20, ws-vram)

**Census (b199p, before).** Serials of the story runs (stg011 pause, tutorial), DR and the b199p stage sweep
(0x00 0x14 0x16 0x1A 0x1C 0x28 0x2E 0x3A 0x3B 0x46 0x4C).
- Textures were never refused: gs_pvr texture "fail 0, short 0", "no-tex 2" (boot), "PVRTEX MISS" 0 in every run.
  UI textures are resident when drawn; the invisible in-stage UI (HUD, pause items, windows) is a draw-order bug
  (ws-vis: depth-tested UI states skip the 2D promotion and land in OP/PT, under every TR prim), not VRAM.
- In-stage texture VRAM is small: max "VRAM tex" 75-230 KiB per stage; render targets 600-1200 KiB (screen captures).
  The rest of the ~6.3 MiB texture VRAM belongs to the tenants: L2 code head + victims, zvram zframes, raw tier.
- The "out of PVR memory" lines: title (field ~2446) 8 gs_pvr refusals of 131 KiB / 64 KiB textures with 200-320 KiB
  free; movie texture creation 1-2 per movie; every stage load 1-7 from the tenant grow probes (L2 victim, zvram,
  raw tier slots asking dlmalloc for 64 KiB with the free VRAM in smaller pieces). All were recovered, each cost a
  release chain and a serial line.

**Change.** `src/mem/dc_pvrmem.c` replaces KOS's pvr_mem_* (weak in libkallisti) for the game link.
- No in-VRAM headers; a RAM table of blocks and a sorted, coalesced hole list.
- pvr_mem_malloc (textures, targets, movie textures): lowest address that fits. dc_pvrmem_alloc_top (L2 head and
  victims, zvram zframes, raw tier slots): highest address that fits. The tenants stack down from the top; L2 and the
  raw tier give back their lowest slots first (dc_cold.c l2_release, dc_vmem.c rt_victim), so releases widen the one
  gap above the textures.
- dc_pvrmem_largest(): the largest hole. gs_pvr vram_alloc asks the allocator only when the request fits (vram_fits);
  the release chain runs until it does. The movie player does the same with L2 slots. Tenant grow probes that find no
  hole return NULL silently (counted: "top probes missed").
- Report line after GS-PVR: "pvrmem: used (textures/targets, tenants) free largest, blocks holes | window peak |
  refused, top probes missed, bad frees, lost". A free of a non-block is ignored and logged (dlmalloc corrupted).
- Host test: `sh tests/mem/pvrmem_host.sh` (200 k random ops vs a byte map: no overlap, coalesced holes, exact
  largest, placement, a request fails only without a hole).
- Backend harnesses (tests/pvr) keep KOS's dlmalloc: no dc_pvrmem_largest, so vram_alloc sizes its releases by the
  free total plus VRAM_SLACK and asks dlmalloc whenever the bytes themselves are free (as before). Regression fixed
  2026-12-21: the first version asked only with the margin free, and pvrtest_inl_tight failed 283 allocations
  ("largest hole 0 B": no dc_pvrmem there). Gate: the whole pvrtest family equals 3fdd75fd (inl_tight 31/31 rows,
  1 not served, fail 1, same line; adc == adc_c8 == 3fdd75fd).

### 20.4 L2 victim slots under texture pressure: floor on all slots, textures before code, hysteresis (2026-12-21, ws-vram)

**Bug (ws-page p5n42, night stage 0x42).** Fields 7075-7798: page-ins 15-17/s, L2 victim slots min 0, grown/released
~200 per 2 s window (1225/1217 by field 7677), floor counter +150. The floor (8) counted only slots holding a page no
frame holds, so texture pressure released empty slots to 0 every frame (dc_cold_l2_release_idle), dc_cold_l2_grow
refilled the free VRAM with empty slots every flip, and a code page the frame clock evicted while L2 had no slot went
back to the disc (185 of 235 page-ins re-reads). The span release (run of slots for a > 64 KiB texture) also took
runs holding code pages before any texture was evicted.

**Policy (src/mem/dc_cold.c, src/pvr/gs_pvr.c vram_alloc).**
- Texture pressure (release idle / keep / span) always leaves L2_FLOOR = 8 victim slots, empty ones counted: they
  take the pages the clock evicts. Only the movie player (dc_cold_l2_release) may go lower.
- Order: slots holding nothing unique, re-creatable textures of retired frames, raw-tier ANON pages, then code pages.
  The span release takes a run with code pages only after the texture evictions (code 0 before, 1 after).
- Growth (hw-thrash 2026-12-22, replaces the hysteresis margin): the slot count grows only into VRAM that nothing but
  code slots needed in the last 1-2 s: `dc_pvrmem_other_peak` gives the peak bytes of everything else (textures, targets,
  raw ANON tier, zvram) in the last two 1 s buckets, and l2_keep = 256 KiB + (peak - now). For one bucket after a
  release the count does not pass what it was. The old margin was the sum of all bytes pressure ever took (to 2 MiB)
  and fell one slot per 16 flips after 256 quiet flips: 2-4 minutes at 1-3 updates/s, so one texture burst left the
  cache small for the rest of the stage and disc reads kept the update rate low (0x4E: margin 1408 KiB and 24
  slots from the first scene to the end of the run, 103 disc page-ins in 53 s of play).
- Report: `cold: rate ... slots H+V (min, max, grown, released, idle, dup, span, floor N, keep K KiB max M)`.
- Host tests: `sh tests/mem/l2span_host.sh` (floor counts empty slots, code 0 skips runs with unique pages),
  `sh tests/mem/l2policy_host.sh` (idle / keep stop at the floor, the movie release does not; churn model: 6 MiB,
  textures 2 MiB + a 640 KiB burst per frame -> the margin settles, no regrow after frame 100 until the quiet probe).

### 20.5 Lent head slots at play end: head pages back from the disc (2026-12-21, ws-page; plan, not implemented)

**Evidence (laptop DR XL runs lap2b59dr / lap4519dr, 2b59475e / 4519c504).** After each play end the game runs
~20 s of result / reload code at ~170 disc page-ins per 10 s window. Of the 1,309 disc page-ins after the first
play start but outside play (three runs), 838 entered functions placed past the L2 head (rare / unlisted). The
next layout round moves them into the load tier, inside the head. Another 407 entered functions that already sit
in the head tiers: play 206, play2 125, night 47, pt 28, menu 1. A head page should never come from the disc. It
does here because of the lend (section 20.1, PH_LEND):
- play_watch calls l2_reclaim(1) at play end, then unpins the stage list. l2_reclaim takes back only the slots
  the ANON store can return now. lap4519dr: 4 of 18 taken back at the first play end (14 still lent), then 1-4 per
  tick over ~6 s; at the second and third play ends, 4 and 6 taken back, 11 still lent each time.
- An unpinned head page whose slot is still lent is evicted by the frame clock (menu / load code pages in).
  l2_victim cannot file it in its own slot (lent), so it competes for the victim slots: 9 under DR texture
  pressure, refused when the incoming page is due later. A refused page is dropped, and its next use reads the disc
  (~34 ms).

**Plan (src/mem/dc_cold.c play_watch / l2_reclaim; broad: every stage end, day and night).** At play end, keep a
page pinned while its head slot is still lent. Unpin it in the tick where l2_reclaim copies it back
(l2_unlend(p, 1)), not before. A head page then always has a copy, in its frame or in its slot. The frames stay
pinned for the ~6 s the store takes to give the slots back. That is <= 18 of 29 frames, the same set as in play,
so menu / load code keeps the 6 spare frames plus the frames of pages whose slots came back. Check: the
out-of-play disc page-ins on head-tier names (407 above) should go to ~0 in a DR XL run. Gate: DR XL peak
ms/update and KOS low-water against lap4519dr.
**Done** (0ddabf19, laphdr): DR XL disc reads 314 -> 227, 32.96 ms/update; 19 / 12 / 12 pages held at the three
play ends, released over 1-8 ticks.

### 20.6 Night round: night-tier promotion and a day pin trade (2026-12-21, ws-page; measured, not committed)

**Tried** (on e476beb9; patch kept off-tree at dcport/tmp/ws-page/night_round.patch):
- Night tier: coldpromote --night laph3c added 20 functions (13,802 bytes, 1,661 night play page-ins; 15 from rare).
  Tiers: night 8.00-9.37, load ends at 21.54.
- Day stage list: pages wholly inside the night tier were skipped by day, so that pin goes to the cluster tail /
  play_hot.

**Result** (laptop, laphdr / laph3c baselines):

| Run | Change | ms/update | Updates ≤33.3 ms | Peak 240-update window | L2 copies in play | Disc reads |
|---|---|---|---|---|---|---|
| DR XL (lapndr) | regressed | 32.96 -> 33.73 | 86.2% -> 85.9% | 162.9 -> 164.4 | 28-30/s -> 38-42/s | 227 -> 275 |
| Night 0x3C (lapn3c) | no gain | 104.27 -> 105.00 | — | — | 62.4/s -> 74.8/s | — |

- DR XL: the skipped page 8 took 68 L2 copies by day (1 when pinned). play_hot pinned page 22 with the freed pin.
- Night 0x3C: page 21 dropped from 171 to 32 L2 copies, but total L2 copies rose (the cluster shifted).

**Findings.**
- The night tier is not night-only. 11 of its 286 functions (2,164 bytes) take 209 page-ins in DR XL day play.
  coldpromote keeps a name where it already is when it is in play or night, so code seen first at night stayed
  in the night tier after day evidence.
- Night 0x3C is CPU-bound, not paging-bound. Play window (fields 6055-8645): 102.6 ms/frame, 101.2 ms non-idle,
  platform class 69% (71 ms/frame: VU1 VIF1 run, xfer_feed, vu1n_p2_S2, dma_chain1, ta_iv_fuse). Paging is
  ~5%: l2_get 3.3 ms/frame and dc_vm_peek 1.9 ms/frame. The night gap to 33 ms is the render / VU1 path, not code
  placement.

**Plan.**
- (a) coldpromote: day play evidence moves a night-tier name into play. play is pinned by day and by night, so
  nothing is lost at night.
- (b) Then retry the day skip of pages wholly inside the night tier: 1-2 day pins freed for play_hot.
- (c) Night speed belongs to the render / VU1 workstreams.

### 20.7 Code pages in stage play: why a page was in neither RAM nor VRAM (2026-12-22, hw-thrash)

**Cause** (night 0x4E and 0x54 at 345-1000 ms an update in the bench sweep; the other stages lost 130-280 ms per read):
1. The VRAM code cache did not come back after a texture burst: its grow margin was the sum of all pressure of the stage (20.4). 0x4E kept
   24 slots to the end of the run.
2. The code of one update (290-460 KiB) lay on 20-26 pages plus 3-4 overlay pages, against 23 pins. 283 of 461 disc page-ins of play were
   functions in no tier: the order came from samples and page-in logs, which miss what runs rarely.

**Changes.** Growth by the peak use of the other VRAM owners in the last 1-2 s (20.4). `cold_order.txt` from the code whole stages execute
(docs/SH4_PERF.md "Which code a stage runs"; cache simulator windows of all 14 stages, block logs of 8: 0x12 0x18 0x1E 0x3C 0x42 0x48 0x4E
0x54), with a `day` tier next to `night`; play_watch pins the common tier, the stage type's own tier, then pt / play2.

**Scenes without pins (2026-12-23).** The first order looked at pinned play only and spread the rest: the load freeze before `cold: play start`
runs 700-1100 KiB of functions, on 35-42 pages a second against 25 frames, all copied round from VRAM (0x3C: 2717 copies; freeze 6266 ms before
hw-thrash, 8550 with that order: `HANG` painted), and the Chip talk loop went from ~500 to ~870 copies/s. Now the code of one scene (day load,
night load, talk, stage end to next load, functions that faulted in play) stands side by side inside every tier (`coldexec.py --keep --scene
--fault`), and `tests/mem/coldreplay.py` replays an order against loads, plays and scenes before a build. Block logs: 14 stages, one talk scene.
What no log and no fault line saw is still placed blind (story menus, results, bosses, water).

**Memory: 25 code frames** (29 until 2026-12-23; the first comparison counted the th12 runs, a 29-frame build, as 25). The 4 frames go to ANON
(256 KiB). With 29, the ANON store in VRAM is larger at first (1856 KiB), but the stage's 600 KiB capture buffer then empties 10 adjacent zframes
(gs_pvr.c vram_alloc asks `dc_zvram_release_run` before `dc_cold_l2_release_span`; serial "zvram: 10 adjacent zframes") and the store stays at
1216 KiB in 0x3C / 0x4E; with 25 the buffer takes code slots (35 -> 21) and the store keeps 1536 KiB. ANON codec, ms per whole play, all runs:

| stage | 25 frames | 29 frames |
|---|---|---|
| night 0x3C | 132-243 | 503-742 |
| day 0x18 | 511-642 | 891-1281 |
| night 0x4E | 1278-1655 | 1484-4852 (medians 1.5 / 3.1 s) |
| night 0x54 | 414-616 | 511-693 |

Load freeze with 25 (th11): 3484 / 3705 / 4256 ms on 0x3C / 0x54 / 0x4E, 25-52 copies. Replay of 16 plays: 840 copies from VRAM with 25, 223 with 29
(not seen that clearly in runs: 0x4E 445-2500 against 439-2038). Largest free hole smaller than before hw-thrash (0x4E 233 -> 69 KiB, tutorial 160 ->
76). Sound RAM as a further store: not tried. HANG margin: a freeze part of 1.0-2.3 s is not drive time; a console that needs 1.6 x that passes the
6 s of the report on Rooftop Run (2.3 x Dragon Road); the stage-end update of the chain took 5700 ms
(emulator, stage end forced by the pad; no console figure). hw-rays shortens it: docs/PERF_LEDGER.md.

**Two crashes met on the way** (fixed in 2e2bff317): dc_vm_anon_carve stored an ownerless frame when the clock, making room in a full store,
took the frame being carved (the stage music's open: tutorial and Chip talk pads faulted, pass since; no unit test); SNDFI key on of a slot no sound had used (irx2c.py KEYON).

Results: docs/PERF_LEDGER.md "hw-thrash".

### 20.8 Code pages still read from the disc in stage play: the next tier (2026-12-23, hw-playcode)

**What was read** (14-stage sweep of build 15a, every `cold: pi N .. disc` between a stage's countdown and its last update): 36 pages in 10 of 14
stages; Cool Edge day 17, the others 0-5. Two causes:
1. *Capacity (all stages).* 23 of the 36 were pages of the warm tier, read in the load and lost again. The tier had 1116 KiB on 19 pages, of
   which stage play ever ran 171 KiB, spread over 6 and more of them; L2 has 12-40 victim slots in play. l2_due ranked all 19 alike and behind the
   file pages, and the textures take a slot by its address, whatever it holds.
2. *Order (Cool Edge).* The bobsleigh code (`CSonicStateBobsleigh*`, seen by no log) lay on 8 pages of the rare tier.

**Changes.**
- `tests/mem/coldnext.py` splits the warm tier: `next` = every function outside the pinned tiers that a block log or a page-in line saw in stage
  play (236 KiB: 0.65 page inside the VRAM head and 3 past it), `warm` = the rest (loads, talk, hubs). The rare tier now follows the PS2
  image, i.e. source file by source file. warm_load reads both tiers as before: the same pages in the load.
- l2_due in play: file pages this play has asked for, code used in this play, the next tier, the other file pages of the load, then head /
  microcode / rare pages run since the load, the warm tier. File pages filed in a load filled 30 of 32 slots of Cool Edge and were asked for 0-3
  times a play in 9 of 11 stages (night 0x4E 13-52, one play of Arid Sands 28); with all of them in front, the next tier was lost before the first update.
- hw-fkrank (2026-12-23): once the game has asked for 4 different file pages in a play (FK_MANY; first misses count, the bases of deltas do not), the load's file
  pages it has not asked for go before the next tier. A page asked for once that no slot held stays behind the next tier (it may never come back: with a first miss
  ranked as asked for, 24 such pages took the slots of all next-tier and play code pages, host test `oneshot`); a hit or a second ask puts it in front. The page-in
  periods are cleared at a load and at the first play start after it (l2_phase): in play the page-in clock moves by ~30, so load code with a period of 14-149
  measured in the load stood in front of every file page for the whole play (slot dump of night 0x4E: 9 of 21 slots at the play start). Back in play without a load they stay.
- l2_move: a slot the textures take first hands its page to the slot of a page worth less (serial `moved`). The move checks
  the page's sum, reads once more on a difference and drops a damaged slot.
- next_keep / next_poll: once the stage list is pinned, the cold-rate thread queues the read of a missing next page, one at a time, and a later tick files it in L2: play_watch
  (unpins, stage-end load, dc_cold_in_play) never waits for the disc. A page a second time only into a spare slot. It takes a code frame meanwhile (dc_vmem.c
  dc_vm_frame_take / _give) and asks for a slot again after that, since the page of that frame is filed first. Not urgent, no pager lock: a page-in of the game goes first; of the
  same page it is a second read. Serial `cold: next tier: page N read ahead`.

**Replay** (17 loads and plays of 10 block logs, 25 frames, 26 slots, coldreplay.py): load 1135 copies / 107 disc -> 1080 / 108, play 1586 / 5 -> 995 / 3.
Held out: an order made without the sweep's own page-in lines puts 29 of its 36 play page-ins into next or a pinned tier (Cool Edge 14 of 17; an earlier run of that route was in the input).
Code no log saw still comes from the disc at its first use.

### 20.9 Night battle: more code pages per update than frames (2026-12-23, hw-l2night)

**What cycled** (night 0x4E on ba2d7d86f, updates ~4930-4985 of the pad, `cold: pl` lines and the page list of a simulator dump of updates 4938-4957):
an enemy fight ran code on 27 pages in every update: play / night / play2 pages 0-6, 10-17 and 9, next tier 20-23, VU1 81 and 83, ENM_NIGH
pages 0, 1, 2, 14, 15. There are 25 frames, 19 of them pinned (one, VU1 page 82, for code this fight does not run). The rest went round the 6
free frames: 7.7 copies out of VRAM per update. The next tier does not cure it: it keeps pages from the disc, it does not save a frame.
Cause: placement. No input of the order had seen a fight. 1.0 KiB of it lay on 4 next-tier pages, 40 KiB on six play2 pages (at most every few updates
in the logs so far), and 49 of the 69 overlay functions outside the hot block of the overlay.

**Changes (order only, no new code in the pager).**
- `src/mem/cold_order.txt`: what a fight runs in every update moved to the night tier (94 names), or to play when a day stage runs it too (34 names):
  the rule of coldexec.py, applied with coldpromote.py --files to the dumps at hand (night 0x4E, 0x3C; Dragon Road, tutorial, Cool Edge).
- `src/platform/dc_overlay_hot.txt`: the overlay functions of the same dumps (`tools/overlays.py hot`).
  The rest of the two enemy images stands by enemy type: `src/platform/dc_overlay_order.txt` (`tools/ovl_order.py`, by hand after a change of the hot list).
- `tools/overlays.py`: the hot block has the functions a log saw run first, then their direct callees no log saw.

**Result** (updates 4954-4973 of the same fight): 21 pages, 15 of them in every update (.cold 0-6, 10-16, 20-22, 81, 83; ENM_NIGH 0 and 1),
no copy to or from VRAM; docs/PERF_LEDGER.md "hw-l2night".

**All night stages (second round).** Each stage's fight ran code the 0x4E dumps do not hold: at 0x37 (mission 60) 98 ms per update went into page copies.
Input now: block logs (tests/mem/flycast_blocklog.patch, 500 ms) of the fights below, each function by the share of 1.5 s windows with >= 26 ENM_NIGH functions in
which it ran; >= 50% counts as "every update". Rule: night tier unless a day dump runs it every update too, then play (a rare call by day does not
take room in the play tier: day starts at page 6.44, was 6.39).

| stage | fight in the input | enemy types that fought |
|---|---|---|
| 0x30 | act start, ~35 s forward | Nightmare |
| 0x36 / 0x37 | mission 60 | Nightmare, Spooky |
| 0x3C | mission 36 | DarkFloatCannon |
| 0x42 / 0x43 | mission 42 | Nightmare |
| 0x48 | mission 73 | Nightmare |
| 0x4E / 0x4F | act (pad z4e), mission 79 | ReckLess, Nightmare |
| 0x54 / 0x55 | none reached (act 70 s, missions 98-100 20 s each) | rests on the others |

Set data (`set_stageNNN`, object type 0x200000xx, type -> class from the factory checks in ENM_NIGH.BIN): 12 Nightmare, 14 KillerBee, 15 DarkFloatNormal,
16 DarkFloatCannon, 17 ThunderFloat, 18 BigMother, 19 Titan, 1a CureMaster, 1b FireMaster, 1c SpookyMaster, 1d ThunderMaster, 1e ReckLess, 1f Spooky,
21 EggTyphoonNight, 22 EggFlameNight, 23 EggBlizzardNight (13: not found). Night 0x54 uses 12-15, 17-19, 1b-1e. Its two most common types (12, 1e) are in the input.
No log holds a fight with 13-15, 17-1d or 21-23: their own code lies outside the hot block.
VU1 microcode: the programs seen to run come first in the order, so they lie on two pages (81, 82) instead of three; play_hot gives up the pin of a
microcode page that is not run when a hot page needs a frame (dc_cold.c ph_trade).
The overlay's pinned size ends at the last function a log saw run: ENM_NIGH 2 pages (173 functions, 96 KiB); with the unseen callees it was 3.
A fight whose code no dump holds can go round again: `cold: pl` lines that name the same pages 4 times a second show it; add a dump of it
(lists and logs: MAINSTORAGE/dcport/l2night-lists/v2).

### 19.15 Sub-page residency (SP) (2026-12-13, code-first batch)
- **Problem.** Carve's DR measurement: the heap working set is ~210 x 64 KiB pages against ~128 frames. Restores by heap: TEMP 50%, TEMP_SMALL 15%, STATIC 13%, AREA1 10%, PLAYER 8%. 62% of re-touched pages come back within 16 evictions. If those pages are touched in only a few 4 KiB parts per update, whole-page residency wastes most of each frame.
- **Store.** A page evicted after it has come back at least once (aes set, no file record, spx 0) is stored as an SP blob.
  - Blob layout: the patch format with all 16 parts (pt_make_to mask 0xFFFF), i.e. 16 u16 lengths, 16 separately compressed 4 KiB streams, then the 16 (a, b) sums.
  - anon_evict compresses it with IRQs on, like a full page. The fault-path store does the same with IRQs off. zero pages stay DC_ZR_ZERO.
- **Fault.** A UTLB miss on an SP page restores only the touched part (sp_fault):
  - The stream is decoded (~44 us) into a 4 KiB slot of a slab frame. The slot has the cache colour of the VA (slot index & 3 = part & 3), and is mapped with a 4 KiB entry D=1.
  - A descriptor (NSPD 240) records the page's resident parts and their slots. A miss on a part that is already resident only reloads its entry.
- **Slots.**
  - A clock runs over the slots of the colour wanted (sref: set at each load). An unchanged part (its hash = the blob's sum) is freed. A changed part gets its stream replaced in the blob (sp_write: one 4 KiB compress and a copy of the rest of the blob).
  - A new slab (a pool frame) is taken only when every slot of the colour was loaded since the hand last passed, at most zn / 3 slabs.
  - Empty slabs go back to the pool. anon_evict packs the emptiest slab into the others' free slots when the reserve is full (sp_compact).
- **Promotion.** At SP_PROMOTE (8) parts resident, or when a caller needs the page in one frame (anon_back: dc_vm_phys DMA / P1 copies), sp_flat rebuilds the page: the blob is decoded and the resident parts are copied over it. The UTLB is flushed and the page is mapped 64 KiB. It then stays a full page for SP_DENSE (8) evictions.
- **Interactions.**
  - Prefetch skips SP pages.
  - The first part restore drops the page's dc_vm_peek snapshot.
  - dc_vm_anon_release frees the parts and the blob.
  - The attribution counts part restores (ars) and marks the parts (atm, PROF builds).
- **Census.** `anon: sp pages N (with M parts resident in S slabs) | demoted, part restores (us avg) hits, slot evictions (written back, failed), promoted fallback released, slabs packed`.
  - Part restores are not in "anon: rate rs" (full restores only).
- **Test.** tests/mem/deltatest.c:
  - sp_parts: pressure pages become SP; parts restore, slots evict and write back.
  - sp_flat_dma: dc_vm_phys merges one SP page into a frame.
  - sp_contents: every part is read back, with promotions.
  - sp_release and sp_contents2.
  - The prefetch test keeps its pages full (dc_vm_phys, spx).


### 19.16 SP-part prefetch (2026-12-13, code-first batch)
- **Problem.** With SP (19.15), thrashing pages leave the 19.11 prefetch chain, which restores whole pages only, so their part restores stay on the fault path.
- **Chain.** An SP page joins the restore sequence as an event (pf_event) at the first part restore of a residency, and at the first touch of a part restored ahead.
- **Masks.** Each SP residency records the parts it touched (descriptor `seen`). When its last part leaves, that mask becomes the page's prediction (`spl`, 2 B per page).
- **Prefetch.** anon_evict walks the chain as for full pages (reserve full, PF_DEPTH). For an SP page, sp_prefetch restores the predicted parts that are not resident.
  - Slots come from free slots first, then from slots the clock already found unloaded (no REF clearing, no other prefetched part, no new slab), with one UTLB flush after any eviction.
  - Parts are restored up to SP_PROMOTE - 1 resident, start referenced (one clock pass of grace) and are marked spf.
- **Accounting.**
  - The first touch of a prefetched part counts a hit and walks the chain on from that page.
  - A prefetched slot that leaves untouched counts as waste.
  - The census `anon: sp` line adds "parts prefetched N (ms) hit N wasted N".
- **Test.** tests/mem/deltatest.c sp_prefetch: 12 pressure rounds with sleeps between them. Parts are prefetched and hit, and sp_prefetch_contents verifies every page.
### 19.17 ANON CPU: TLB-miss vector, decoder fast path, evictor yield, snapshot tables in the scratch frame (2026-12-13, code-first batch)
- **TLB-miss vector.** Every UTLB miss used to go through KOS's full exception entry (all GPRs, both FPU banks, control registers), irq_handle_exception, the fault hook chain (dc_mips_rt.c) and miss() -> find() -> anon_load.
  - dc_vm_init installs dc_vm_vbr, a copy of the KOS vector table, but only when VBR is the stock table. Its +0x100 and +0x600 vectors jump to _irq_save_regs as KOS does.
  - Its +0x400 vector refills a resident 64 KiB ANON page itself. It uses register bank 1 with SR.BL = 1, touches only P1 / P4 addresses and returns with RTE.
  - The refill does what miss() + anon_load do: atw = awin, fref |= FR_REF, bg_mark, the D bit from pst / FR_NZ, LDTLB, dc_vm_stats.miss_anon++.
  - Everything else takes the old path with no side effects: other region kinds, non-resident pages (restore, SP part, dropped file page), FR_PF frames (the C path counts the prefetch hit), frames under the PROF 4 KiB census, more than 4 regions, no frame tracking.
  - dc_vm_fast holds the regions (dc_vm_add_anon / dc_vm_add_alias) and the pointers the vector reads.
  - Census: "misses: anon N (vector M)" in the vmem report; "refills N/s (vector M/s)" at the end of "anon: rate".
- **Decoder.** lz_dec_sh4 (format unchanged) adds a fast path for sequences without extension bytes that end at least 12 bytes before the output end (79% of sequences on the zrtest corpus).
  - The two lengths come from a 512-byte LUT. One bounds check and one movca.l allocation pass cover the whole sequence. Literals and matches are copied in wild 4-word groups. Control bytes are read with displacements.
  - The slow path keeps wild copies while the sequence stays inside, including offset-1 fills.
  - The literal stream is prefetched a line ahead (pref). The destination lines are allocated with movca.l, as before.
- **Evictor yield.** anon_evict's IRQs-on compress used to finish a whole page (~2-4 ms) after a game thread became READY.
  - dc_lz_yield (dc_zram.h) is called about every 4 KiB of input. It stops the compress when another thread is READY and a frame is still free.
  - The frame goes back and the victim is picked again later. Counted as "yielded" in "anon: bg evict".
  - The same line now shows the evictor thread's own CPU time (KOS thread time). The "ms" there and the "zram: rate" store timings are wall time with IRQs on, so preemption is included and they overstate the CPU cost of background stores.
- **Snapshot tables (19.5).** The dc_vm_peek tables were 65 KiB of .bss: a 256-byte line bitmap per want set (17 KiB) and a 48 KiB line pool. DR b53 used 31 want pages and at most 322 lines.
  - Want sets are now pieces of 12 line ranges (4 KiB for 64 pieces). A full piece goes on in a free one (2026-12-23); only with none free do the two closest ranges merge, gap included.
  - The line pool is the scratch frame's unused tail after the block store metadata (DC_ZR_META 14 KiB): 576 lines. dc_zr_init now gets DC_ZR_META bytes.
  - dc_vm_anon_carve's loose-scan sort buffer (4 KiB) moves to the scratch frame's compress half (IRQs off there).
  - dc_vmem.o .bss: 112436 -> 46025 B (-65 KiB). Text +3.3 KiB (the vector table is 1.5 KiB).
- **Measured (flycast).**
  - Resident refill (deltatest vector, 8 pages x 500 flushes): 4121 -> 1086 ns per miss on the laptop, 9140 -> 1077 ns on the Deck.
  - Decode (zrtest corpus, 35 pages): 745 -> 752 us per page with pref, 745 without; short sequences 330 -> 307 ns each. Flycast charges pref like a load, and its other gains there are small; on hardware the fast path saves ~15 instructions per sequence and the pref covers literal-stream misses.
- **Tests.** tests/mem/deltatest.c:
  - want_ranges: 300 random ranges against xc_line.
  - vector_refill: values, FR_REF, hits.
  - vector_dbit: the UTLB data word for CLEAN (D = 0) and DIRTIED (D = 1) pages is identical to the C path's. Flycast's dynarec skips the D = 0 exception, so the entry is read back.
  - vector_faster.
  - INFO restore line: full / prefetched / SP part restore times.

### 19.18 Demand frames under starvation: zr_squeeze, bounded re-read wait (2026-12-13)
- **Bug.** DRAGOON (0x57, b55 + overlay i6) aborted about 120 s into the boss with "FATAL re-read of a dropped file page failed".
  - State at the abort: frames free 0, nz 11, kept 40 (511 KiB of retained copies in the store).
  - file_refill needs 3 frames: page, window, input. A failed anon_frame, or a reader error, was fatal with no reason given.
- **zr_squeeze.** anon_frame (faults, re-reads, SP flats) calls it as a last resort after the clock and sp_shrink.
  - Step 1: free the compressed store's caches: retained copies of resident pages and ADs.
  - Step 2: compact the holes out and return the reaped zframes to the pool.
  - Step 3: run the clock once more, now that the store has room.
  - Step 4: drop any CLEAN file page that is not DMA-pinned, in clock order, until a frame is free. It is re-read on its next touch.
  - It fails only when the pool holds nothing but live compressed data and pages that are incompressible, stored to or pinned. A "anon: squeeze" line reports each run.
- **Optional work never squeezes.** Prefetch restores and ADs use anon_frame_opt, which runs the clock and the slabs only. A cache never evicts another cache.
- **file_refill wait.** When the 3 frames are still short (pins, the evictor's in-flight frame, the game about to free memory), the frames go back and the re-read sleeps 10 ms unlocked, then retries.
  - The wait is bounded by RF_WAIT_MS = PIN_MS + 0.5 s; after that, pinned frames are evictable again.
  - A reader error is retried once.
  - A failure logs its reason ("no frames" or "reader error, twice") with the file, the wait and the pool state before the fatal.
- **Census.** "anon: rate" ends with "squeeze N (found M), re-read waits W retries R".
- **Tests (tests/mem/deltatest.c).**
  - squeeze_kept: every frame is pinned or held, and three resident pages have 28 KiB retained copies. anon_frame returns a frame through zr_squeeze; the copies are gone and the contents are intact.
  - starve_refill: the pool is starved. Two CLEAN incompressible file pages are all the clock can take (stores refused), and the third frame comes 150 ms later from a helper thread. Reading a dropped file page re-reads it without failing.
- **i11 fix.** bg_yield now answers only on the evictor thread. Before, a fault-path compress that preempted the evictor's compress saw its yield hook; when that hook fired, the page counted as refused (FR_NZ) and stayed resident.

### 19.19 Protected frames against cyclic thrash; census of refused pages (2026-12-13)
- **Data (DR, b55a, windows w13-w19).** The working set cycles a little over the pool.
  - 55% of restores were of pages evicted fewer than 16 stores earlier (about 100 ms), 81% under 32 and 95% under 64.
  - The hot pages were restored 7 times per 2 s window by the same code.
  - A clock evicts exactly the page the cycle needs next, so every touch of the cycle misses.
- **Protected set (LIRS-like).** A demand restore whose reuse distance is under 2 pool turnovers is protected in either of two cases:
  - The protected set has room: all evictable frames but max(zn / 16, BG_RESERVE + 2).
  - Its reuse distance is shorter than the age of the protected page used longest ago. That page loses its protection.
- **Reuse distance.** Measured in stores, from the page's last seen use (flr, kept per page as alu at its eviction), not from its eviction. Distance from the eviction undercounts by the time an unprotected page sits resident before the clock takes it. With it, every restore of a cycle looked hotter than the protected pages and swapped one out.
- **Clock.** It never takes a protected frame before its fourth sweep of a call. It only notes the frame's uses (flr) and unprotects a frame unused for 4 pool turnovers.
  - Restores that are not protected start with no use count, so a cycle's excess passes through the unprotected frames.
  - The evictor's reserve comes from those unprotected frames too.
  - A frame's protection belongs to the owner it was given to (pown). A frame freed or given to another page is unprotected.
- **Measured (tests/mem/prottest.c, 40-frame pool, compressible pages), restores before → after:**
  - 48-page cycle: 48.0 → 17.4 per cycle.
  - The same cycle shifted by 16 pages (the set follows): 48.0 → 17.4.
  - 40-page cycle: 24.7 → 8.0.
  - Uniform random over 48 pages: 22.0 → 22.1 per 100 touches.
  - Hot 24 pages + a scan of 40: 4.0 → 3.3 per round.
- **Census.**
  - "anon: prot N frames protected (of zn), admitted / swapped / rejected / went cold".
  - "anon: nz N resident (touched, with a file record): no word repeats K, over the cap M (projected <40/<48/<56/<64/more KiB)". dc_lz_why / dc_lz_est give the reason for the codec's last refusal. DR b55a held 22-25 untouched refused frames in TEMP (17% of the pool); this line says whether a bigger cap or another codec would free them.
- **Fixes.**
  - A DMA pin stamp is now (now - 1) | 1. now | 1 was ahead of now_ms() for an even now, so the pin did not hold in its first millisecond.
  - ad_pass (optional: 3 frames, and a temp frame may become a zframe) skips a report window in which a demand frame needed zr_squeeze ("passes skipped (squeeze)").
  - deltatest's starvation tests hold the slab frames and pin with the same stamp.

### 19.20 Raw tier: refused pages in VRAM; the evictor leaves predicted returns (2026-12-13, i14)
- **Data (DR, b55a).** 28-40 pool frames held pages the codec refuses (FR_NZ), 13-15 of them touched in a 2 s window. So 22-25 frames (17% of the pool) held untouched TEMP pages and could never be evicted.
- **Raw tier.** An unreferenced refused page goes to a 64 KiB VRAM slot as it is, and its frame is freed.
  - The clock takes it like any victim: a refused page found unused since the last pass. Refused pages with a file record are still dropped instead. Protected ones keep their protection.
  - The copy uses carve's 64-bit VRAM path (dc_zvram_write / dc_zvram_read). A touch or dc_vm_phys copies the page back into a frame, with no codec, and frees the slot.
  - dc_vm_peek reads a raw page straight from its slot. anon_evict prefetches raw pages like compressed ones. carve (dc_vm_anon_carve) can now evict a refused page into the tier. dc_vm_anon_release frees its slot.
  - Flycast: about 280 us per store and 290 us per restore, against about 1.5 ms per decode restore in the same test.
- **No copy is kept while the page is resident.** A kept copy would be valid only while the page is unchanged, and that rests on the UTLB D bit. Flycast's dynarec skips the D=0 exception for a store after a read (see the fhash comment). deltatest showed it: the first version kept the copy, and a page written after a read came back stale. A hash at both ends would cost as much as the copy. So every eviction copies.
- **Slots.** The texture backend thread owns pvr_mem_*, which has no lock, so only it takes or frees VRAM (src/pvr/gs_pvr.c, integration14-wire).
  - dc_vm_vraw_grow(free VRAM) runs once per flip, before dc_cold_l2_grow. It adds at most 4 slots a call, for the demand: resident refused pages with no file record that the clock found unused. It leaves DC_VM_VRAW_KEEP (320 KiB) free and gives back spare empty slots (more than 2 over the demand, one a call). The L2 victim slots take the VRAM that is left.
  - dc_vm_vraw_release(bytes) handles texture pressure. It runs after the texture evictions and before any L2 slot: a raw page costs a RAM frame, a code page a disc read. Empty slots go first, then pages moved back into frames the clock can give (anon_frame_opt; no raw stores meanwhile). After a release the tier does not grow for 2 s.
- **Predicted returns (anon_evict).** A restore whose reuse distance is under 2 pool turnovers is a predicted return. When the protected set rejects it (the set is full), the frame is marked. anon_evict then does not store it ahead in its first 2 sweeps, because it would come back (a store and a restore for nothing). The faults' clock takes such a page as before.
  - Giving those pages a use count was tried and dropped. prottest got worse: the 40-page cycle went from 8.0 to 9.0 restores per cycle.
- **Measured.**
  - prottest (40-frame pool): the 48-page cycle with idle time (2 ms per 4 touches, so anon_evict runs) went from 13.6 to 12.5 restores per cycle. Evictor stores went from 28.9 to 33.2 per cycle, all in idle time. The fault-path patterns are unchanged: 17.4 / 17.4 / 22.1 / 3.3 / 8.0.
  - deltatest (68/68 pass, 10 of them for the raw tier). Refused pages are stored by the clock and directly, and read back through a fault, dc_vm_peek and dc_vm_phys. A page rewritten after a read is evicted again with its contents checked. A page released in the tier frees its slot. dc_vm_vraw_release moves every page back, and the tier does not regrow for 2 s.
  - Flycast costs: 277 us per store, 291 us per restore or move. Decode restores in the same run average 1516 us.
- **Census.** "anon: raw N VRAM slots, H pages held (hw) | stores (us each), restores (us each) ahead, moved back (failed), slots added / given back". The prot line adds "returns left by the evictor". Raw pages count as z in "anon: own".
- **Fix.** dc_vm_phys pins the pages of a run with (now - 1) | 1 like its first page. now | 1 was not pinned in its first millisecond for an even now.
- **Not done: an AICA RAM raw tier.**
  - A G2 DMA completes by interrupt, and an ANON restore runs in the TLB-miss handler with interrupts off. AICA pages would need the thread pager (fatal for threads that cannot block, as for dropped file pages) or a PIO read of about 10 ms with the G2 DMA suspended.
  - Sound RAM lending (aica_sd.c, integration13) was removed with L3 (integration18): a tier there would need it back.
  - At DR the lendable sound RAM (about 0.45 MiB) is what the L3 code cache already takes.
- **Next.** Measure the tier at DR on hardware-like timing: slots held, restores per window and their cost, and the VRAM that L2 and the textures give up.

### 19.21 Pager CPU: where it goes, flushes only when a translation can exist (2026-12-13, i15)
- **Where the time goes.** Most pager PROF samples sit on the first instruction after an IRQ re-enable. So they measure IRQ-masked sections, not the code at that PC (tools: per-PC counts from the PROF P records plus sh-elf-addr2line).
- **g55 (b55a), DR windows 12-15.** This is the act start, at 534-3051 ms per frame; the gameplay frames are a few dozen in 34 s. The four pager functions take 1.8-2.5% of the samples each:
  - pager_entry: 561 samples. 425 are frame_publish with IRQs masked (64 KiB D-cache write-back + CCR.ICI). 52 are pick + evict (TLB flush).
  - anon_evict: 488 samples. 129 cheap or IRQs-off stores, 115 prefetch restores, 85 commits, 84 picks, 43 idle checks.
  - lz_compress_n: 616 samples, IRQs on.
  - dc_vm_peek: 126 samples, its IRQs-off copy.
- **g58 (b58), DR gameplay windows 10-12, 195 ms/frame.** The data pager is small: the evictor thread is 0.5%, and lz_compress_n and inflate are not in the top 30. Code paging dominates:
  - vram_copy (L2 code fills): 33.9 ms/frame, 300-700 page-ins/s. That is 16 frames for 7.7 MiB of .cold.
  - pager_entry: 6.7 ms/frame. 759 of its 1028 samples are after frame_publish, about 50 us of IRQ masking per page-in.
  - dc_vm_peek: 2.3 ms/frame.
  - Each page-in also flushed the whole UTLB, so every dynamic translation (code and ANON data) missed again: hidden exception time, spread over game PCs.
- **Flush generation.** tlb_flush_dyn counts flushes (tlb_gen; the count goes up before the TI). A PAGED frame records the count at each UTLB load (fr[i].ld, at both PAGED ldtlb sites).
  - A frame with no load since the last flush has no translation anywhere: UTLB, ITLB copies, or flycast's lookup cache. All of them are filled only from loads and all are emptied by TI.
  - Such a frame is evicted without a flush. A flush done elsewhere only makes a frame look mapped, which costs an extra flush and never leaves a stale entry.
  - Census: "anon: bg evict ... | TLB flushes: code evictions N (saved M), commits saved K".
- **pick_victim.** For the first two turns of the hand, a frame loaded since the last flush counts as used, like the second-chance bit. Victims are then frames untouched since the last flush (NRU per flush epoch). When every frame is loaded, the old second-chance pick applies and its flush starts a new epoch.
- **Evictor commit.** The commit requires !bg_touched, which means no UTLB load of the victim since the pick's sweep flushed it. So its own flush was redundant; it is dropped with a 64 KiB grain (a 1 MiB entry covers frames that bg_mark does not see).
- **Thread fill.** The 64 KiB write-back and CCR.ICI now run with IRQs on, between the fill and the IRQs-off map. The frame is busy and unmapped until then. The sync-fill path, inside the exception, is unchanged.
- **Not changed.**
  - Codec: the search-skip variants in zrtest were at most 11% faster for 5% bigger output.
  - Single-entry invalidation: flycast keeps invalidated entries until TI (19.x note at tlb_flush_keep_wired_p2).
  - SQ fills: stale clean O-cache lines would need the same 2048 line operations.
  - The owner census "touched" counts come from misses, so with fewer flushes they can undercount in quiet gameplay. They are diagnostics only.

### 19.22 Hot entries: a re-read file's other pages are compressed, not dropped (2026-12-14, i16)
- **What re-reads cost.** g62 and g67 DR play (30 s) each re-read 32 dropped file pages (adxf census): 62 disc commands, 1448 ms of disc and 501 ms of inflate, about 61 ms per page. They come from 4 dcz2 AFS entries: 3051 (14 re-reads, 4 of them pages re-read a second time), 737 (12, 0), 3043 (4, 2), 3053 (1, 0). So most are first re-reads of different pages of one entry. Each page was dropped at its first eviction although a sibling page had been re-read already.
- **Change.** file_refill files the re-read page's entry in a 16-entry FIFO (fhot). The record word fsa is the entry's first sector (cri_adxf_dc.c), so it names the entry. At its next clock visit, a file page of a hot entry gets FR_RR, as if it had been re-read itself:
  - CLEAN and compressible: compressed (its record forgotten), not dropped. That is a ~4 ms compress and a store slot instead of a ~61 ms re-read.
  - Refused by the codec: dropped only after FCOLD_MS unseen (the 19.4 rule for re-read pages).
  - Carve and squeeze drops are unchanged: they need the frame now.
- **Census.** The "anon: rate" line ends with "hot entries N (pages kept M)": entries filed, and pages that got FR_RR from their entry.
- **Test.** deltatest hot_entry_add, hot_entry_kept, hot_entry_other_dropped, hot_entry_contents: page 0 of entry 8 is dropped and re-read, which makes entry 8 hot. Then pages 1 (entry 8, never re-read) and 2 (entry 9) get their records. Under pressure, page 1 is compressed (record gone) while page 2 is still dropped, and every page reads back correctly. A negative control (the clock mark removed) fails hot_entry_kept.
- **Not changed.** Refused pages of hot entries do not go to the raw tier. The raw tier holds only pages without a record (rt_store), and a refused page without a record can never be dropped again. Under VRAM pressure it would move back into a RAM frame for good. The 4 + 2 second re-reads above are probably such pages, unseen for FCOLD_MS (or carve drops, which skip FR_RR).
- **TLB-flush check (i15, in b65+).** g67 census "TLB flushes":
  - DR, end of run: code evictions flushed 244, saved 2916 (92%); evictor commits saved 97.
  - Night (n3c), end of run: code evictions flushed 325, saved 3701 (92%); evictor commits saved 125.
- **Work thrown away** (2026-12-24, bench29b night SNW). One pick of anon_evict sweeps the clock until it finds a victim, so with a pool
  in use all over it took pages the game wanted back at once: 2 frames free, no fault asking for one, compresses thrown away without end,
  a TLB flush each. A touched page now ends its compress at the next poll (bg_yield). After BG_WASTE (2) compresses thrown away because
  of the page (raced, refused), or when no victim is found, the evictor waits until the number of free frames changes or BG_WAIT_MS
  (300 ms) passed ("waited" in the "bg evict" line). An abort for a READY thread does not count. Host test: `sh tests/mem/bgevict_host.sh`.
- **File pages in a circle** (2026-12-24, bench29c night Eggmanland 127 -> 156 ms: 20-45 drops and returns a second, bench26c 1-3).
  Since the file pages keep their VRAM slots (hw-fkrank, hw-spike) they return from VRAM, without FR_RR, and were the clock's first
  victims again, in use or not; each return asked for three frames (two only a disc read needs), so it pushed the next one out.
  Now a return from VRAM takes one frame; in stage play a file page seen in the last FWARM_MS (1 s) is dropped only after 4 sweeps, and the
  evictor takes no page in use, with or without a file, while a frame is free ("in use passed over" in the "anon: rate" line). Host test: `sh tests/mem/filedrop_host.sh` (old code: 17 drops an update).
- **anon_evict at night** (g67 n3c PROF windows 9-11, 99.5 ms/frame, 16.5% idle):
  - The anonevict thread is 1.6% of the samples (1.6 ms/frame), and anon_evict's own samples are 0.6 ms/frame.
  - Of those own samples: 40% are the IRQs-off pick (clock sweep plus victim hash), 25% idle checks (thd_each, the reserve test), and 15% the IRQs-off cheap stores. lz_compress_n is 0.77 ms/frame, fault path included.
  - Not the 4 ms/frame expected, so nothing was changed. The night frame goes to the kernel thread (71%), dc_vu1_vif1_run (4.2 ms/frame), inflate (3.3), dc_vm_peek (2.5) and vram_copy (L2 code fills, 2.5).

### 19.23 dc_vm_peek fast path; the resident hot set at -O2 (2026-12-14, i17)

**Peek.** g67 night: 10-14k `dc_vm_peek` calls/s from gs_pvr `lrd`, about 3 us each in flycast. Most of that cost is per
call, not per byte (pbench, build-anon/test/pbench.c: resident 16 B 2980 ns vs a 490 ns memcpy). Now:
- the last region is cached, so `find` is skipped;
- a range inside one resident page takes the fast path: an inline word copy up to 64 B, and the lines are known to be
  wanted already. "Known" means a 256-entry memo of (va, length, want set, set generation): `xg` bumps when a set is
  given to another page, which is the only time its ranges shrink. Failing that, the last range `xw_add` found is
  tried. Failing that, `xw_add` does a binary search;
- everything else goes to `peek_slow`, the old loop.

A stale memo entry can only skip a registration. A line missing from a snapshot is a peek miss: never wrong bytes.
- Results (pbench): repeated 16 B peeks 2980 -> 1675 ns, 64 B 3707 -> 2520 ns. Cycling over 1536 spots: 16 B 2959 ->
  2546 ns, 64 B 3508 -> 3248 ns.
- New: an SP page peeks the parts it has resident from their slots (`sp_peek`). Before, SP pages always missed, because
  their snapshot went when they became SP.
- New census fields on "anon: peek": want scans, SP, and the miss causes: SP page, no want set, no snapshot, lines
  never read while resident. render-helper cuts the calls on the gs_pvr side.

**-O2 for the resident hot set** (tools/gamelink.py `hot_o2`). Units whose address is in src/mem/hot.txt minus
src/mem/demote.txt compile at -O2. Named entries resolve through config/symbols.txt. Everything else stays -Os, the .cold
tier and the pinned-only units included. The behaviour flags (-fno-strict-aliasing, -fno-optimize-sibling-calls,
-ffp-contract=off, ...) still follow, so this is the same C at another optimisation level.
- `<obj>.o2` marks an object built at -O2, so the up-to-date check sees a change of the set. The Makefile reruns
  gamelink when hot.txt or demote.txt changes.
- Measured over all 693 resident units (S/i17 meas17, exact compile inputs):

| | -Os | -O2 |
|---|---:|---:|
| hot units (267) | 77,840 B | 89,008 B (+11,168) |
| pinned-only units (426) | 96,160 B | 109,696 B (+13,536), not done |
| rodata | | unchanged |

- Samples (g67 night W10-12 + DR W9-11, 462 frames): resident game self time is 4.3 ms/frame. Hot units carry 1994 of
  the 1995 samples, the top 100 functions 99% of them. So the pinned-only units stay -Os.
- Host tests: test_unit_cache (4 new O2 checks + "hot.txt edit re-runs gamelink") and test_unitcc pass.

**Model-checked paging stress** (deltatest `stress_contents`, after the ng67b zero-payload crash): 52-byte objects in
64-byte slots of 14 pages, written at random with versions over the 10-frame pool, peeked and read back against the
model, then every slot verified. 3423 stores, 3144 restores, 4233 SP part restores, 2907 patched re-evictions: PASS.

**g75 DR f7000-7300 (367-633 ms frames).** The VRAM squeeze took the compressed store in VRAM from 1024 to 384 KiB, and
zram zframes in RAM went 18 -> 33. The pool lost about 15 frames, and the DR working set thrashed for about 5 s:
- 119 evictions and 90 restores per 2.16 s;
- hot pages restored 9 times per window;
- reuse under 16 stores: 111;
- zram 544 ms.

The lever is the order in which VRAM gives way: zvram before the L2 code slots costs RAM frames here. This is not a
dc_vmem clock problem. A "clean first" fault reclaim was tried here and dropped: it takes recently restored pages before
cold copyless ones, and deltatest peek_snapshot failed.

**Page history** (i17b, always on). Each ANON 64 KiB page keeps its last 7 transitions, one halfword each (event,
argument, seconds mod 256): 16 bytes per page, about 6 KiB for the PS2 block. fatal_r prints them for every register
that points into a page.

Letters: Z zero-fill, S store (1 = as SP), C clean re-eviction, P patch (n sub-blocks), R restore (1 = prefetch),
p/W/F SP part k restored / written back / freed unchanged, L SP flat, E SP release, V/v raw tier store / restore,
D file drop, d re-read, X release, B evictor commit.

Purpose: ng67b (b67, CSoundSq at 0x01844860). Its pool trailer was intact (link = item + 0x40, pool 0x877478,
0xFEFEFEFE: as D55A0 laid it out at the cfg 6 switch) and its 13 payload words were zero. So the page did not lose its
init, the object's writes were missing:
- either a stale version of the page came back;
- or the game kept a pointer to an item it never wrote.

D5680 only writes the link word, so a free does not explain the zero payload. The model-checked stress does not
reproduce a lost write on b76 code. The next ng67b serial names the page's last transitions.

**vraw grow backoff** (carve / SH4ZAM rule, g84 "out of PVR memory" probes). After a failed pvr_mem_malloc,
dc_vm_vraw_grow does not retry until vram_free is 64 KiB above the lowest value seen since the failure, or 64 grow calls
have passed. "anon: raw ... grow failed N".

- **Texture stubs without a call (2026-12-24).** `run_stub` (gs_pvr_run.h, 155 looks an update at Dragon Road) compares the stub's four words in the
  resident page: `dc_vm_apt` gives the word that holds the page's address, read again after them. A page that is away goes through `dc_vm_peek`.
  The look does not renew the use of the page's want set; 29-34 of the 64 pieces were in use in three stages, none dropped for lack of room.
- `dc_vm_anon_release` skips pages with nothing in them (a free in the nearly empty PARTICLE heap named all its 13 pages each time).

### 19.24 Kept copies age out (2026-12-14, i18)

**Steady-play ANON CPU** (g84 DR, 2 s windows f9300-10830): about 63 ms/s, made of:
- stores: 9/s × 3.5-4 ms (31 ms/s);
- restores: 9/s × 1.4 ms (13 ms/s);
- patched 4 KiB sub-blocks: 62/s × 0.26 ms (16 ms/s).

**Every eviction in those windows was a ping-pong.** All had a reuse distance under 16 stores. The pages were the same
3-5 VU1/VIF packet and model pages, restored 8-10 times per 2 s (restore PCs dc_vu1_vif1_run, vif_unpack, qcopy,
dc_gs_gif_stream). LIRS keeps those misses near the minimum the pool allows: the working set is 2-3 frames over it.

**What made the misses expensive:** 16 of every 20 stores were full compresses.
- The kept-copy budget was full: 36-37 copies, 509-511 KiB of 512.
- Per window, clean re-evictions rose by 0 and changed ones by 0-4. The copies belonged to pages that had stayed
  resident since their restore, not to the pages that cycle.

Night (g84 n3c) shows the same pattern: kept 497-504 KiB, every eviction under 16 stores.

**Change.** fkt[frame] records zs.stored when the copy was kept. When a restore finds the budget full, it drops copies
kept KEEP_AGE (max(zn, 64)) or more stores ago, oldest first, until its own copy fits. The budget size is unchanged;
it now goes to the pages that come back, so their re-evictions become clean (hash only, about 0.3 ms) or patches
instead of 3.5-4 ms full compresses.
- New census field: "anon: rate ... kept N (K KiB) clean re-evictions C changed G aged out A".
- deltatest:
  - kept_age: aged copies go, fresh ones stay, kbytes stays consistent;
  - kept_age_contents: contents unchanged, a store and restore after the drop are exact;
  - stress_after_age: the model-checked stress continues and verifies every slot;
  - 78/78 pass.
- Measure on the next gate: in steady DR, full stores per window, and clean + patched re-evictions.

### 19.25 Aged copies give way to frames (2026-12-14, i18b)

**The problem.** The ping-pong in 19.24 is a cyclic working set 2-3 frames over the pool, while the compressed store
holds 8 frames of retained copies (509 KiB, 37 copies) of pages that stay resident.
- A copy saves 3-4 ms only if its page is evicted again.
- A frame stops the cycle: no store, no restore.

**The change.** Before the clock compresses a page for a frame, kept_frame tries the aged copies first. This happens at
three points: the fault path (anon_frame_opt), the evictor with no frame free, and the evictor's full-compress victim.
- Aged means kept KEEP_AGE or more stores ago; they go oldest first.
- It stops when dc_zr_compact can empty a zframe (ZC_SLACK free blocks), or when a drop empties one. That frame goes
  back to the pool.
- It only starts when the aged copies' blocks plus the free blocks reach ZC_SLACK, so no copy is dropped for nothing.
- It also needs those blocks, counted as zframes, to cover the cycle's excess. That excess is rd16: the EMA of the
  restores' reuse distance (stores since the page's eviction). In a cyclic set over the pool, a page comes back after
  the excess's other evictions.
  - A cycle far over the pool (a stage load, deltatest's pressure) gains nothing from a few frames, and its copies make
    most of its evictions cheap, so its copies stay. A first version without this gate lost every patch in deltatest's
    pressure (patch_count: 0 held).
- Cost: one zframe of block moves (at most 31 × 2 KiB) with IRQs off, instead of a 3.5-4 ms compress plus a 1.4 ms restore.
- A clean or patched re-eviction still comes first: the evictor calls kept_frame only for a victim that needs a full compress.
- It is bounded by the copies: at most KEEP_MAX (8 frames). New copies are fresh until KEEP_AGE more stores, so in steady
  play the store gives back frames until the cycle fits, then evictions stop.

**Census.** "kept ... aged out A, D for F frames (reuse ~E)": D copies dropped to make F frames; E is the excess estimate.

**Tests (deltatest).**
- kept_frame_long: with a long cycle (excess 20), every copy stays.
- kept_frame: every copy is marked aged, with a short cycle. A frame is made exactly when the aged blocks plus the free
  blocks reach ZC_SLACK; zframes go down, and the kept count and bytes stay exact.
- kept_frame_contents: contents, then a store and a restore.
- fault_kept_frame: 6 zero-fill faults back to back with no frame free, as a short cycle. The fault path takes aged
  copies first, and the new pages and the copy pages verify.
- The block runs first, on the empty 9-frame pool: 5 pages of 16 KiB compressed plus their copies fit only there.
- patch_count now requires its patches before pverify's restores, not after. How many patches survive those restores
  depends on the evictor's timing: the longer census printf alone took it from 32 to 0, and the same code with the old
  format passed.

**Measure on the gate:** in steady DR and night, the zram store/restore rates, cpu ms/s, and "for F frames".

### 19.26 Compressor main loop in SH-4 assembly (2026-12-14, i19)

**What.** lz_seg_sh4 (dc_zram.c) runs lz_compress_t's loop between two output checks: search, backward extension,
match_end, room check, literal copy, token and extension bytes, table update. The C keeps the output check, the yield, the
last literal run and the compaction. Same bytes written in the same order and the same table writes.
- The search keeps ip as a pointer and an offset. The skip step (4 + 4 × floor(d / 128)) is recomputed only where it
  changes. A probe is 19 instructions with a stale table entry and 23 when the first word differs (C: 29 / 32).
- match_end compares 8 words per block with one branch (as the C). A first version that branched per word was slower than
  the C under Flycast's MMU model.

**Emulator cost model.** Flycast charges the first 3 memory operations of each block 5 cycles with the MMU on (2 without),
plus issue cycles with pairing. A probe costs at least one such block (two loads, the table load and store), so cutting
instructions gains less than their count suggests. zrtest now runs with the MMU on, as the game does.

**Result (zrtest, MMU on, 35 record-like pages).**
- Page compress: 3127 -> 2800 us (-10.5%).
- 4 KiB sub-block (patches, SP parts): 201 -> 179 us (-11%).
- On real hardware the instruction cut (and no spills) should count more.

**Exactness.** compress_same compares the compressor with its all-C twin from the same starting table: output bytes,
length, refusal reason and estimate, and the whole table. 807 cases, 0 differ: the 35 pages, their sub-blocks, and 160
more pages at caps 32/16/6/2 KiB (records, runs of random / zero / repeated words up to 600, 463 refusals). Output buffers
are pre-filled: the compaction keeps the 0-3 bytes below the first control byte as they were (both runs see the same).

**(2) Partial paths, checked on g84 DR.** Patches already take the 1-4 changed sub-block re-evictions: kchg[1..4] = 123,
patched stores 122. Most full stores have no retained copy to diff against (about 690 stores vs 172 changed re-evictions
with a copy), so a wider PT_MAX reaches few (kchg 5-15: 43). One-part restores of pages that came back are SP part
restores (636, 207 us vs 1.3 ms); the full restores are pages stored whole (first store, a file record, or the SP_DENSE
evictions after a promote).

### 20.10 All stages: bosses, act 2 / 3, missions (2026-12-23, hw-l2all)

**Where pages still went round** (`cold: rate` lines of block log runs on the hw-l2night order, first 4 s of play left out; a copy is 0.67 ms, a disc page ~160 ms):

| play | copies/s | disc ms/s | |
|---|---|---|---|
| missions 101 / 102 (stg015, 035: day bosses) | 211 / 278 | 43 / 20 | code in every update on 36 / 37 pages |
| mission 105 (stg125, night boss) | 175 | 0 | 28 pages |
| missions 103 / 109 / 104 (stg065, 175, 145) | 49 / 32 / 44 | 754 / 407 / 268 | 40 / 35 / 29 pages; victim slots down to 8 |
| missions 106 / 107 / 108 (stg155, 174, 075) | 73 / 53 / 19 | 72 / 42 / 19 | 24-29 pages |
| missions 80, 98, 99, 61 (night, on f813b3a06) | 5-14 | 59-93 | stage objects |
| act 1 day / night (bench22w) | 1-8 / 0-3 | 0-10 | |

**Cause.** A boss runs about as much code as a stage (350-420 KiB in its updates, most of it in the play and day / night tiers) and 10-30 KiB of its own, in
no tier: one or two functions on each of 15-25 rare-tier pages. The same for VU1 microcode (57 KiB on 5 pages) and for the boss overlays
(20-65 KiB of 60-210 used, on 3 pages).

**One order for all** (`tests/mem/coldall.py`, input: block logs of 100 ms steps reduced to the first run of each function per step).
A stage needs a function when some 5 s stretch of its play runs it in 8 of 10 windows of 500 ms: over the whole play a boss phase would not count.
Needed in >= 20 % of the stages of a kind (at least 2) -> play / day / night; needed in fewer -> stage groups at the front of play2: functions with the same stages side
by side, the groups in the order that touches the fewest pages. VU1 microcode likewise, its groups right after the pinned microcode; overlay functions
through `tools/overlays.py hot`. The tiers hardly grow, so no order per stage group is needed: play 6.8, day 4.1, night 3.4 pages, pin limit 19, head 21.94 of 22.
What a play ran at all but lay in warm / rare (360 functions, 71 KiB on ~40 pages) lies at the end of the next tier: a new phase in mission 102 had begun with 8 pages from
the disc, one update of 1.6 s.

**What it cannot do.** A stage that no log holds gains less (leave-one-out table in docs/PERF_LEDGER.md "hw-l2all"): its own code stays where it was. Enemy classes no input
reached (KillerBee, DarkFloatNormal, ThunderFloat, BigMother, Titan, the masters): their object updates did run (the objects exist, asleep) and are in the
hot block. Their state code was not added from the call graph: of the 95 functions the static closure gives for the four classes that did fight, only 36 ran and 29 ran every
update, and 120 functions that ran are not in any closure (virtual calls); all classes together are 121 KiB of MIPS code, 4-5 pages pinned for states of which one runs at a
time. The code of one class is contiguous in the image: such a fight costs 1-2 more pages.

**VRAM: a screen capture took three times the slots it needed.** In missions 103, 104 and 109 the victim slots fell to the floor of 8, so the pages came from the disc.
Not the textures: these and the targets need 775 KiB, 1367 KiB with the second screen capture buffer (600 KiB, one hole). `dc_cold_l2_release_span` only took slots
that touch each other; after the release of the slots that hold nothing unique there were free holes between them, no run of 10 was left, and slots were released one by one
until a hole of 600 KiB came about: 34 slots (2.1 MiB). Then 1.5 MiB lay free, because the slot cap ends after 2 x 8 flips and the boss made one flip per 2.4 s.
Now `dc_pvrmem_span` counts free holes between, before and behind the slots and takes the run with the fewest pages that are nowhere else, and a window of the slot cap ends
after 4 s even with fewer than 8 flips. Tests: tests/mem/pvrmem_host.sh (against every run on a byte map), l2span_host.sh, l2policy_host.sh.

### 20.11 Overlay code that runs once in a play, or only in a load (2026-12-24, hw-deltaslot)
- **Problem.** The first fight of night 0x4E began with an update of 730-1320 ms. 320 ms of it: two pages of ENM_NIGH from the disc, each behind a command
  of the music. Those two pages (14 and 15) hold 9 functions, 3.9 KiB, that the fight needs once (cache simulator dump, 200 updates). The hot list had only
  what runs all the time (`coldall.py --hot`: 8 of 10 windows of 500 ms), so whatever a class runs at its first spawn stayed spread over the image.
  Loads: up to 15 of the 17 pages, a disc command of ~105 ms each.
- **Change (order only).** The list has two more kinds: -N = seen in N plays, not all the time; 0 = seen only outside the plays. The image link puts them behind the
  hot functions, in front of the callees no log saw. The hot block that gets pinned frames ends where it did: same bytes, same frames.
  Input: the 12 block logs of 20.10 (each with the images of its own build) and the 0x4E and Dragon Road dumps.
- **Overlay pages touched, same logs, old -> new order.** Enemy fights: day 4-5 -> 2-3 a play; bosses 1-3 -> 1-2, mission 107 (Moray, night enemies) 7 -> 4; act loads 15 -> 4
  (night), 10-11 -> 3 (day), boss loads 4-9 -> 2-6. The two pages of 0x4E are now in the pinned block's second page.
- A class no log saw fight still costs a page or two at its first spawn.
- **First updates of a play.** Dragon Road read 4 pages in its first two updates, one drive command each: the second page of ENM_DAY's hot block and the three
  microcode pages. `warm_load` had read the microcode at the start of the load, and the code of the load had pushed it out again.
  Keeping these pages in VRAM through the load (211a73163, not merged) was worse: every slot is in use at the play start, so file pages of the stage went
  (longest update in play of 0x4E 316 -> 615 ms, DR 551 -> 1418 ms by the update counter; one run each).
  Now `play_watch` reads and pins them in the last step of the load (action object +0x1C = 7, +0x20 = 8: the stage is set up, the game still loads), the same rule for every stage.

### 19.27 Changed file pages come back from VRAM (2026-12-24, hw-deltaslot)
- **Problem.** Mission 60 (0x37) stopped for 320-380 ms in the first fight. RAM dump: the page at 0x01090000 (entry offset 330176) had been in RAM
  since the load, the clock dropped it, the game asked for it about 1 s later. 7 of its 16 blocks were changed, so only these were kept (delta
  drop) and the file's bytes came from the disc: they were not in VRAM. A clean page is filed in a victim slot when it is dropped, a changed one was not.
  The codec does not take it (45.9 KiB, limit 32), as 44 of the 51 file pages resident in that dump.
- **Change.** A delta drop whose file bytes are not in VRAM files the page itself, as it is, in a victim slot: the key is the file page's with
  offset + 1, the rank that of a clean file page (`l2_due`). At the return the copy must have the hash the page had when it was dropped; then
  nothing is read or merged. Slot lost or copy damaged: the disc and the delta, as before. Each drop writes the slot anew.
- "changed pages back from VRAM N" at the end of the "anon: rate" line. Tests: `deltatest.c` play_own (4 cases), `l2file_host.c` (filed again).
- The "slow:" line names the time of the disc page-ins of the overlays, a line "OVL: pi PAGE ADDRESS disc" each of them (`overlays.py hot` reads it).

### 19.28 "In use" goes by game updates, not only by the wall clock (2026-12-27, hw-coll)
In play a file page seen in the last second (FWARM_MS) is no victim as long as another page can go, a refused re-read one for 10 s (FCOLD_MS).
By the wall clock a page used once in every update is "unseen for a second" as soon as an update takes one: it left, came back from the disc
(188-198 ms) and kept the next update long. `use64()`, the clock of `fseen`, takes at most 5 units (335 ms) for one update in play: 1 s is at
least two whole updates, 10 s about 30. Below 335 ms an update nothing changes. 6 bytes of state, one call per flip.
Test: tests/mem/filedrop_host.sh, 34 pages in use in 32 frames, updates of 2 s: 29 file pages dropped and 16 disc reads before, 0 and 0 now.
That the console enters this loop late in a stage is a hypothesis; no run or console number yet.

### 19.29 Every rule that decides by time, looked through for slow updates (2026-12-27, hw-coll)
Question for each: does an update of 1-2 s make it take away what every update uses? Changed (`dc_vm_quiet`: the time, and in play 8 flips too, or
four times the time):
- raw ANON slots in VRAM (RT_CALM_MS 2 s) and the store's VRAM zframes (DC_ZV_CALM_MS 2 s): given back to textures and taken again in every update;
- the empty spill arena of the KOS heap (KSP_KEEP_MS 2 s): a spill once an update carved it anew each time (a carve may compress pages);
- the evictor's wait after two wasted compressions (BG_WAIT_MS 300 ms): in play also until the next update. Host test, 6 updates of 2 s with every
  page in use: 80 compressions thrown away before, 2 an update now (tests/mem/bgevict_host.sh);
- a prefetched page counted as stale (PF_TTL64) within the update that asked for it: 4 -> 6 units of `use64()`, one update is 5.

Right as they are: code slots (L2_IDLE_FLIPS, EP_FLIPS, PH_KEEP), texture copies (PARK_TICKS) and textures (`last_used`) count flips; the L2 window needs
8 flips or 4 s, and a peak of every update is seen in each window; an unused screen capture buffer (3 s) is looked at once a flip against its last use, and
the time doubles when it is wanted back; PIN_MS / RF_WAIT_MS are DMA safety; ADXF_IDLE_MS (3 s) gives back load buffers; sound, disc and VU1 waits follow the
hardware's clock. TRK64 is a census. No run or console number for these changes yet.

### 19.30 Which page goes when every page is in use (2026-12-27, hw-coll)
Replay with the real `zr_reclaim_` and `prot_admit` (tests/mem/victim_host.sh: 160 frames, every page used once an update or more). Two faults of the
order of victims, not of the protected set (its size and the rule that swaps its members changed nothing in the replay):
- the evictor, which only wants 3 free frames in reserve, took protected pages after its fourth sweep: `fseen` was not kept for them, so the test
  "seen in the last second" let them through. It takes none now, and their uses are noted. 2 pages over: 8.7 -> 5.5 stores an update;
- a file page with its bytes in VRAM was held for a second like one that has to come from the disc, and compressed pages went instead. For a fault it
  is a victim like any other now. 8 pages over: 26.5 stores -> none, 24 copies from VRAM instead of 5. A copy is about 2 ms (20.12), a store and a
  restore 12 ms and more in the emulator (console: not measured).
The return of such a page rests on its VRAM slot: when a code page takes the slot meanwhile, it comes from the disc (190 ms). Watch `max reread` in
"anon: rate". Host replay only so far, no run.

### 20.12 Code pages come in by 4 KiB parts (2026-12-25, hw-preplay)
**Why.** A copy of a 64 KiB code page out of VRAM costs 2.06 ms: 2,048 bursts of 0.61 us (1.25 ms), the checksum, the write-back. Of the bursts only fewer bytes save
time. The pages that go round the 6 free frames run very little of themselves before they leave again: replay of the block logs (tests/mem/coldreplay.py's
frames and pins on 4 logs, 7 stage plays, 987 stays): **1.8 of 16 parts of 4 KiB per stay, median 1**, 90 % at most 5.

**What.** A page-in from L2 copies the part that faulted; each further part is copied by its own TLB miss, inside the exception (about 0.1 ms, no thread switch; `sp_fault`
does the same for ANON pages). Pages from the disc, overlay pages and builds without COLDSUM.BIN come whole as before.
- src/mem/dc_vmem.c: `fr[].have` = the valid parts, `PT_PART` in the page table = mapped by 4 KiB entries. The miss vector reads the bit as "not resident" and leaves
  the page to the C path, so whole pages cost what they did. A frame that is whole gets its 64 KiB entry at its first miss after a flush: an SH-4 stops on two
  UTLB entries for one address, and the emulator does not show that.
- src/mem/dc_cold.c: `l2_part`, `cold_part`, `l2_page_in`. A frame's page keeps its L2 slot; a slot that is needed elsewhere first fills the frame up (`l2_drop`), so the slot
  rules (a page in a frame has a spare copy) hold and no page is read from the disc more often than before. A pin fills the frame up too: a pinned page lends its slot.
- COLDSUM.BIN: a 16-bit sum per part (32 bytes a page, 3,872 for 121 pages; the buffer grows from 2 to 4 KiB). Every part is checked before it runs. The file and the ELF
  must be of one build: with a file of another size the port runs without sums.

**Expected** (bus model, same logs): time of all page copies in play to 31-37 %. Not measured yet (PERF_LEDGER.md "hw-preplay").
**Tests.** tests/mem/parts_host.sh (UTLB, write-back and I-cache modelled; 5 mutations detected), l2policy_host.sh (parts under random preemption, damaged slots),
coldsum_host; on the emulator tests/mem vmtest ("part_*") and coldtest.
**Log.** "cold: rate ... l2 hits N (.. us each, +M parts)": N page-ins, M further parts; "us each" is the time of both by N.

Mixed frames (2026-12-25, hw-repack). In stage play, once the stage list is pinned, four of the six free frames hold 4 KiB parts of any .cold pages
that L2 holds, 16 places a frame, 4 per cache colour (`mx_miss`, src/mem/dc_vmem.c). Replay of 35 plays (estimate): page-ins 18.2 -> 6.6 a 100 ms step,
parts copied 76 -> 54 (sums over the plays). Overlay pages, pages from the disc and pinned pages still take whole frames, so two free frames are
left for them; when both are busy the four go back to the clock (`pick_victim`).

## 21. Main RAM map at Dragon Road gameplay, ranked reductions, i12 (2026-12-13; b53 serial + ELF + code)

**Sources.**
- build-run/b53_dr/serial.txt: release build, stock 16 MiB, DR act 1 gameplay; census windows w19-w22.
- g52 (b52 PROF): the same lines plus PROF.
- `nm -S` / `size -A` of build-snap/unleashed_b53.elf.
- The thread, buffer and init code in src/.
- b54+ changes are noted in the rows. 1 frame = 64 KiB.

**The 16,384 KiB.**

| region | KiB | frames | contents |
|---|---:|---:|---|
| system area 0x8c000000-0x8c010000 | 64 | 1 | fixed |
| ELF `.text` | 1,078 | 16.8 | game hot set 423; KOS, libc, platform 653 (largest: printf/scanf family ~55, VU0/VU1 microcode C ~40) |
| ELF `.rodata` + `.eh_frame` | 291 | 4.5 | `game_funcs` 203 (PS2 -> SH-4 table, binary search in dc_mips_rt), `dc_entry_amb` 13; both left the image on 2026-12-27, see "KOS heap low point and image size" |
| ELF `.data` | 146 | 2.3 | `sndfi_img` 130 (SNDFI.IRX image) |
| ELF `.bss` | 942 | 14.7 | `ta_pool` 128 (peak 128 at DR), cri_adxf `g_ring` 128 + `g_pf` 64 + `g_hdr` 32, gs_pvr `upl` 66 + `views` 35, aica_sd `wv` 64, dc_vmem `xln` 48 + `xw` 17 + `sbh` 8, `card0` 22, `rmt` 17, dc_vu1 33, psmem scratchpad 16, dc_disc 32, KOS cache-purge buffer 16 |
| KOS heap used before psmem init | ~139 | 2.2 | KOS init (fs_iso9660 cache 64; i12 removes it), maple, gdrom/zram-rate threads |
| cold frame pool (DC_COLD_FRAMES) | 1,024 | 16 | .cold and overlay code pages: 17.9 page-ins/s at DR (L2 VRAM hits, 0.3 ms each) |
| PS2 window page [0x700000,0x800000) DIRECT | 1,024 | 16 | image .rodata/.data; resident whether used or not (i12 makes it ANON) |
| **ANON pool** | **10,688** | **167** | b53; b54+: +200 KiB (reserve 896 -> 696) |
| KOS heap reserve (free at psmem init) | 919 | 14.4 | b53; b54+: 719 |
| KOS main stack (top) | 64 | 1 | fixed |

- 2026-12-21 (ws-kern): dc_vu1.c `mpg_cw` +16 KiB .bss (the MPG re-upload key cache, docs/VU1.md): the ANON pool
  is 16 KiB (0.25 frame) smaller than the table's census. Gone since hw-top 2026-12-23 (uploads known by address: 1.8 KiB; `seg_at` 4 KiB gone too).

**KOS heap after psmem init (from the reserve).**
- Known consumers, KiB:
  - EE thread stacks 80 (8/16/16/32/8);
  - KOS thread stacks: cold rate 32, pad 32, mcserv 32, intc 32, iop 3 x 16, adxf 16, aica-adxt 16, iop-timer 8, anon 2 x 6;
  - mips_rt resolve table 97;
  - adxf sector table 37;
  - aica_ast 34;
  - adxt worker 32;
  - SNDFI AllocSysMemory 200 (b53 only; ANON-backed from b54).
- Free: 278 at the last EE thread start; DR low-water not printed in b53. The reserve is sized so that the stage low-water stays about 90 KiB (dc_psmem.c comment).

**ANON pool at DR (b53 w22, frames).**

| state | frames | detail |
|---|---:|---|
| resident | 131 | TEMP 63, TEMP_SMALL 23, STATIC 13, img 13, PLAYER 8, AREA1 7, MESSAGE / CSD / PARTICLE / AREA3 4 |
| zram store | 32 | 1,418 KiB of copies (101 pages) |
| free | 0-3 | |
| not resident, in zram | (81 pages) | TEMP 50, STATIC 15, AREA2 10, img 3, TEMP_SMALL 2 |
| not resident, dropped file pages | (49 pages) | TEMP 36, STATIC 6, AREA1 4, AREA2 3 |

- The game's data footprint at DR is about 261 pages (16.3 MiB), and about 124 pages are touched per 2 s window.
- The heaps' reserved sizes cost nothing beyond the pages touched: ANON backs only touched pages, and cold ones go to zram or are dropped and re-read.
- A smaller heap size would only help by packing live data into fewer pages. That needs the live bytes per heap (the HL owner log, carve i9 / i10) before it can be ranked.

**Thread stacks are not a big lever.**
- All stacks together: about 318 KiB of KOS heap plus the 64 KiB main stack.
- What can be trimmed is about 90-160 KiB (1.5-2.5 frames):
  - the four 32 KiB default-stack threads (b25 high water <= 1,276 B) down to 8-16 KiB;
  - EE 4x -> 2x;
  - iop / adxf / aica-adxt 16 -> 8 KiB, which needs a fresh high-water run first: SNDFI and inflate changed since b25.
- The saving reaches the pool only when PSHEAP_RESERVE_ANON drops by the same amount, because these threads start after psmem init.

**Next reductions, ranked (frames at DR, risk).**

| # | reduction | frames | risk / owner |
|---|---|---:|---|
| 1 | Window page [0x700000,0x800000) as ANON pages instead of one DIRECT 1 MiB block | 16 gross. The net is its cold share: est. 5-10 (the image/bss pages above it run 13 resident of ~26) | medium: more UTLB misses on hot rodata (emulator 4.2 us per soft miss). **i12** |
| 2 | 4 KiB residency for sparse heap pages (ANON i8 touch census decides) | est. 10-30 | medium-high (UTLB reach); ANON |
| 3 | DC_COLD_FRAMES 16 -> 12 | 4 | low; CPU: more L2 copies (17.9/s now, 0.3 ms each); memory, after a gate measurement |
| 4 | cri_adxf `g_ring` / `g_pf` / `g_hdr` (224 KiB .bss) carved from the pool only while a load runs | 3.5 in gameplay | medium (load path); platform. **i13** |
| 5 | Static PVR/AICA/IOP buffers: `upl` + `views` 101, `wv` 64, `sndfi_img` text part (most of 130), `card0` 22 | 3-5 | low; PVR / AICA / platform. b55 already has `wv` 16 (MAXW 2048) and `sndfi_img` 66 (irx2c kept_lo): -115 KiB since b53 |
| - | fs_iso9660 (64 KiB cache allocated before the pool is sized; nothing opens /cd) | 1 | low. **i12** |
| - | KOS thread stacks to measured high water + reserve cut | 1.5-2.5 | low-medium; platform / AICA |

**i12 (code-first).**
- dc_psmem.c: ANON_LO = 0x700000.
  - The window page is no longer memalign'ed and mapped DIRECT. Its non-zero 4 KiB pieces are copied into ANON frames at init, exactly like the image above 0x800000.
  - At boot the pool is 16 frames larger and those frames hold the window: net 0. In gameplay the cold window pages go to zram.
  - Census: they count as `img` (below 0x9B0000) in "anon: own". The harness reads them through the "vmem: anon table" line (va 0x700000 now). The text data page at 0x6FF000 stays DIRECT.
- dc_psmem.c: no-op fs_iso9660_init / fs_iso9660_shutdown.
  - fs_iso9660.o is no longer linked (link test: absent from the map). cdrom_init stays.
  - Its 64 KiB aligned_alloc cache was taken before psmem init, so the pool gains 1 frame without a reserve change.
- **Gate checks.**
  - `psmem: ANON [0x700000,0x1f30000)`, and the pool larger by 1,088 KiB (17 frames).
  - "anon: own" img resident at DR, against 13 in b53. The window's hot pages = the increase; the rest is the gain.
  - DR fps and the anon restore rate (UTLB misses on the window).
  - title / VMU save / DR / 0x12 / 0x3C as usual.

**i13 (code-first): ADXF buffers only while loading.**
- cri_adxf_dc.c, DC build (the host build keeps the static arrays):
  - The read ring (2 x 64 KiB = 2 frames; 4 x 32 KiB until 2026-12-20) and g_pf (64 KiB = 1 frame) are carved from the ANON pool.
    - An inflate job carves both (ring_get).
    - The boot read-ahead carves g_pf (ra_kick).
    - The worker hands both back after ADXF_IDLE_MS = 3 s without a job (adxf_bufs_idle). Boot loads leave 0.3-3 s CPU gaps between files.
  - OpenAfs reads the prefetch (16 sectors, 32 since 2026-12-20) only while g_pf exists (a load is running). Otherwise it reads the header sector alone, as with adxf_dc_prefetch = 0.
  - g_hdr is replaced by one 32-byte-aligned sector per handle slot, allocated by the slot's first OpenAfs and kept with the slot: peak handles x 2 KiB instead of 16 x 2 KiB.
  - Fallback when the carve fails: KOS heap memalign(32).
- Other loaders are unaffected:
  - DR gameplay runs no inflate job (b53: the adxf thread shows 0 ms in every gameplay PROF window), so it holds none of the 3 frames.
  - Stored-entry reads (ADX / AFS streams, movies) DMA straight into the caller's buffer.
  - File-page re-reads use dc_vmem's buffers.
  - Neither path ever used the ring or g_pf.
- Net: .bss -224 KiB (229,376 B; cri_adxf_dc.o .bss now 12,324 B), so the pool grows by about 3.5 frames. A load holds 3 frames back for up to 3 s after its last job.
- **Gate checks.**
  - The pool is about 224 KiB larger than i12's.
  - "ADXF: idle 3000 ms: read ring 128 KiB + prefetch 64 KiB back to the pool" after the DR load.
  - ADXF stats: prefetch hits and read-ahead hits close to b55 at boot.
  - Boot-to-title and DR load times within noise.
  - tests/gdrom host_adxf: 4,783 entries, CRCs identical to i12 (ASan/UBSan).

**i14: thread stack high water + first stack cuts.**
- PROF=1 (src/prof/dc_prof.c, no new switch): the sampler walks the KOS thread list every 32 ticks and paints each new
  thread's stack with the stack-guard canary below its saved sp (interrupt context: KOS handlers run on their own stack).
  - Every PROF window ends with one "stk: <label> tid N size S hw H (painted at depth D | from create)" line per thread.
  - The same lines precede every fault / watchdog STK report (dc_stack_report hook).
  - Canary-filled stacks (EE threads, guarded threads below) are measured from creation.
- dc_thd_create (src/platform/dc_stackguard.h): allocates the stack, fills it with the canary and registers it before
  the thread exists, so the hot-path and watchdog guard checks catch an overflow; weak fallback for test ELFs.
- Cut (tiny call depth: a printf or a maple frame, plus ~3 KiB when a page fault runs the pager on the thread's stack):
  cold-rate 32 -> 12 KiB, pad 32 -> 12 KiB, mcserv 32 -> 16 KiB = 56 KiB. All three start after psmem init, so
  PSHEAP_RESERVE_ANON drops by the same 56 KiB (release 696 -> 640, dev 1336 -> 1280): the KOS free low-water stays
  where it was and the pool grows by 56 KiB.
- Unchanged until the stk: numbers exist: the EE threads, [kernel] (64 KiB), intc (32 KiB, labelled "intc" now), the
  watchdog thread (dc_mips_rt.c, 32 KiB), iop x3 / adxf / aica-adxt (16 KiB), iop-timer / gdrom (8 KiB).
- **Gate checks.**
  - The last "psmem: KOS low-water" line within 8 KiB of b56's.
  - No "STACK GUARD BREACHED".
  - The PROF run's stk: hw for cold-rate, pad and mcserv (VMU save run) below 75% of their new size.
  - A pool 56 KiB larger than b56's.

**i21: elastic KOS reserve (spill into the ANON pool).**
- Why: PSHEAP_RESERVE_ANON has to cover the KOS heap's worst low point over the whole run (stage loads, about
  90 KiB above empty), so most of it sits unused in gameplay while the pool pages to zram.
- src/mem/dc_kosspill.c wraps malloc / free / calloc / realloc / memalign (ld --wrap).
  - Every KOS, newlib (_malloc_r via koslib), libstdc++ and port allocation goes through the wraps; a KOS link test
    shows thd_create's aligned_alloc reaching them.
  - The real allocator always runs first. When it returns NULL, the block comes from a spill arena: 64 KiB-multiple
    dc_vm_anon_carve blocks, first fit with boundary tags.
  - An arena goes back to the pool (uncarve) when its last block is freed. At most 6 arenas, because carve slots are
    shared (NCARVE 16).
  - There is no carve in interrupt context.
- The reserve is 256 KiB smaller in both profiles (release 640 -> 384, dev 1280 -> 1024): 4 more pool frames. A
  shortfall borrows pool frames only while it lasts.
- "kosspill:" after the "heaprel:" line: KiB / arenas held now and at peak, allocations spilled and failed, live bytes.
  If gameplay keeps arenas, they show how much of the cut came back.
- Host test: tests/mem/kosspill_host, 2 M random operations against a budget-limited "KOS heap" and a 24-frame pool.
  Contents, alignment (16-4096), calloc zeroing, realloc prefixes and spill-block overlap are checked, and every arena
  is back at the end. A mutation without the previous-block merge leaves arenas behind and fails.
- **Gate checks.**
  - The "psmem: ANON" pool 256 KiB larger than b58's.
  - "kosspill:" at DR / night / VMU save: arenas held in gameplay (0 = the whole cut reached the pool) and failed 0.
  - No allocation failure messages; DR fps and the ANON restore rate.

**i22: CSD UI data in a never-paged arena.**
- Why: the HUD reads CSD project / scene / cast / keyframe data every frame (the 0x287070-0x28C200 walks and their
  strcmp). In TEMP those blocks are spread over 30+ ANON pages shared with other owners, so every frame touches pages
  the clock has just compressed.
  - g55 DR peak (w13-w19, 14.9 s, tests/mem/heapws.py): CSD blocks own 411 of 1765 restores (TEMP 346, STATIC 61).
  - CSD code is 47% of the faults on the per-window top-8 hot pages.
  - TEMP CSD set: 930 KiB at DR, 530 KiB at night (g55 live sets).
- src/mem/dc_csdarena.c wraps func_00222D40, the Alloc method (slot 3) of the allocator object the CSD library uses
  (D_00873170: csd SetAllocator 0x28DEC0 / GetAllocator 0x28DEE0; Alloc 0x28DEF0 and the aligned slot 5 end in slot 3).
  - Routed: calls on that object that the original Heap_Alloc would put in TEMP itself (heap stack top 11, not the
    TEMP_SMALL path: flag bit 0 and size < 0x401).
  - They go to the game's own block allocator (func_000D5BE0) on a 13th heap descriptor. Its memory is 832 KiB at
    0x01F30000, the VA hole above EndOfHeap (the original crt0 main stack, unused on DC).
  - The hole is mapped DIRECT (64 KiB pages, the three EE views) onto one block carved from the ANON pool at the
    first routed call. It is never paged: no restores, stores or zram for those bytes.
  - Same headers, 64-byte alignment and best fit as TEMP. Frees are the game's (func_000D54F0 -> func_000D57A0 by the
    owner word). dc_heaprel.c hands non-ANON addresses to it; dc_heapshadow.c leaves foreign descriptors to the
    originals.
  - Lifetime is TEMP's: a func_000D5F50 / D5E20 on TEMP's descriptor (layout switch, heap reset) lays the arena out
    again too (dc_heapshadow.c hook), and csdmemo forgets it.
  - Arena full: the call goes to TEMP, as before. No carve or no mapping: everything stays original ("csdarena: off").
- RAM: the pool is 13 frames smaller for good. The CSD bytes leave ANON, and so does the frame demand of the 30+ pages
  they shared. Expected from g55 (upper bound, before b58's protected set):
  - DR: about 21 restores/s cut of 119/s at peak (89% of the TEMP CSD set fits), plus the matching stores. That is
    about 100 ms/s of zram CPU (restore 1.16 ms, store 3.6 ms).
  - Night: about 5 restores/s of 49/s (all of it fits).
  - STATIC's CSD block (192 KiB, 4 restores/s at DR) stays paged: it lives across layouts.
- "csdarena:" after the "heaprel:" line: blocks / KiB now, high-water, extent, allocations served, fallbacks to TEMP
  (count, KiB, largest), TEMP layouts and the blocks they dropped.
- Host test: tests/mem/csdarena_host (freestanding i386, decomp heap units through dc_heapshadow.c's wraps).
  - Checked: 3 x 400 k random operations over TEMP / STATIC / CSD / TEMP_SMALL, the routing rule, header size and owner,
    overlap (patterns), arena used bytes = live blocks, fallback, TEMP layouts (arena empty, csdmemo told), and the
    whole arena back at the end. The carve-fail and map-fail variants stay all-original.
  - 9 mutations detected: flag rule, any object, any heap, no reset, no csdmemo, 0x20 headers, no fallback, pointer
    off by a header, reset on any heap.
- **Gate checks.**
  - "csdarena:" at DR / night: served > 0, fallbacks few, high-water under 832 KiB; no "csdarena: off".
  - "anon: hot" / pg: pages that held CSD blocks (g55 0x015c-0x0170, 0x01c0) gone from the hot lists; the DR restore
    rate down.
  - "psmem: ANON" pool 832 KiB smaller than b59's; no "FATAL out of ANON frames", no HEAP EXHAUSTED, HUD pixels
    unchanged.

**i23: 1 MiB for code frames (resident i12: DC_COLD_FRAMES 16 -> 32).**
- Why: code paging is the top cost now. g57 (b57a): DR play touches 33-36 .cold pages per window with 12 unpinned
  frames, so about 555 L2 copies/s at 300 us each (31 ms per frame). At night, disc code page-ins run at 15-19/s.
- Where the RAM comes from: the ANON pool. dc_cold_prealloc takes the frames before dc_psmem sizes the pool, so 16 more
  frames make the pool 1 MiB smaller with no other change.
  - g57 data side: ANON restores about 0/s in DR and night play.
  - Per 2 s window, 176-190 frames are resident but only 143-148 (DR) or 158-164 (night) are touched. That leaves 30-36
    (DR) or 25-32 (night) untouched frames, plus 3-6 free. The clock compresses the untouched ones once.
- Offsets in i23 (real cuts, about 5 frames):
  - CSD arena 832 -> 576 KiB (4 frames). Night's TEMP CSD set is 530 KiB; DR's first-loaded project blocks are
    233 + 202 + 75 KiB, the most-read ones. The rest falls back to TEMP. With data paging near 0 in g57, the arena only
    matters under pressure.
  - Thread stacks from the g57 stk: census (DR + night): 68 KiB in all. PSHEAP_RESERVE_ANON is 64 KiB smaller (release
    384 -> 320, dev 1024 -> 960).

    | Thread | Old | New | hw (B) |
    |---|---|---|---|
    | intc | 32 KiB | 8 KiB | 1772 |
    | iop x3 | 16 KiB | 8 KiB | 776 |
    | adxf | 16 KiB | 8 KiB | 1332 |
    | aica-adxt | 16 KiB | 8 KiB | 808 |
    | pad | 12 KiB | 8 KiB | 660 |

    intc, adxf and aica-adxt are canary-guarded now (dc_thd_create). The iop threads keep KOS-owned stacks (the driver
    may restart them).
  - Not cut:
    - mcserv (hw 7376 B of 16 KiB; no VMU-save numbers in g57).
    - gdrom and iop-timer (8 KiB).
    - cold-rate (12 KiB, hw 908 B; resident's file).
    - The EE threads (4 x the PS2 size, 8-32 KiB, hw at most 1748 B; dc_ps2k_thread.c): cut in integration15 to 2 x
      the PS2 size, 8 KiB floor (tid 20 32 -> 16, tids 18/19 16 -> 8 KiB); PSHEAP_RESERVE_ANON 32 KiB smaller again
      (release 320 -> 288, dev 960 -> 928). Gate: "STACK GUARD" silent, stk: hw of tids 17-21 under 50%.
- Net ANON pool against b59: -16 (code) - 9 (arena, which takes about 9 frames of CSD data out of ANON) + 1 (stacks).
  The scheduler's 56 KiB serial ring is about -1 more.
  - Expected headroom over the touched set: about 30 frames in DR and about 15 at night.
- **Gate checks.**
  - DR and night "anon: rate": restores under 10/s in play; "frames free" above 0.
  - No "FATAL out of ANON frames" and no "zram: full".
  - "kosspill:" arenas in play at most 1, failed 0.
  - No "STACK GUARD BREACHED".
  - PROF stk: hw of the trimmed threads under 50% of 8 KiB.
  - "cold: rate": L2 copies and disc page-ins down (resident's gate).

**i24: KOS heap at its top (g62 sbrk print storm), reserve right-sized.**
- g62 (b62, reserve 320 KiB) printed "Out of memory. Requested sbrk_base ..." 4.6 k times in DR and 14 k times at
  night, about 100/s in night play; the night run timed out.
  - The KOS heap reached its sbrk limit at boot (EE thread starts, "arena free 1 KiB").
  - From then on, every allocation that missed a free fragment ran the KOS allocator into mm_sbrk, which printed, then
    spilled (kosspill).
  - 99.8% were 4 KiB increments: small blocks.
- Two sizing errors.
  - KOS sbrk stops THD_KERNEL_STACK_SIZE (64 KiB, the main stack) below _arch_mem_top. psmem's free count (pool sizing,
    "KOS low-water", heaprel) counted that 64 KiB as free, so the usable reserve was 256 then 224 KiB, and every
    low-water read 64 KiB high.
  - The demand after psmem init is about 450 KiB: g57's usable peak was 551 KiB at 640, minus the i23 / i15 stack cuts.
- Fixes.
  - dc_psmem_kos_free(): usable free = malloc free + sbrk room below the kernel stack. Used by the pool sizing, the
    low-water sampler and "heaprel: kos free".
  - PSHEAP_RESERVE_ANON: release 288 -> 512 KiB, dev 928 -> 1152, usable. The pool is 288 KiB smaller than b64's on
    paper; most of that was already held by spill arenas.
  - mm_sbrk is wrapped: the same refusal, silent and counted ("KOS sbrk refusals").
  - kosspill sends a request straight to its arenas when the KOS allocator refused that size or less since its last
    free (no doomed bin search + sbrk); any KOS free clears that.
  - A spill that meets another thread's carve waits for it instead of failing.
  - An emptied arena is kept 2 s, one at a time, so a trickle of transient spills does not carve / uncarve each time.
    It makes room when all slots are full.
  - "kosspill:" status lines without a report build: on carve / uncarve (at most one per 2 s), every 4096 spills, and
    on the first 16 failures. Each line has the top spilling callers (return address:count/KiB).
- AFS reads in DR play (g62, 30 s, about 104 AFS commands):
  - 31 are the game's own ADXF reads (no new opens).
  - About 63 come from 32 re-reads of dropped file-backed ANON pages: 1474 ms disc, 503 ms inflate.
    - Four entries: id 3051 x13 (3 dropped again), 737 x12, 3043 x4, 3053 x2.
    - 18 of the 32 missed the DCZ2 segment-index cache. RF_TCR 32 -> 64 rows doubles its window to 4 MiB.
  - The re-reads themselves are ANON's drop policy under the smaller pool (pages of those entries could be compressed
    instead of dropped).
- Host test: tests/mem/kosspill_host (2 M ops, clock-driven kept arena, refusal floor counted): PASS.
  - Mutations detected: no zero fill on a direct calloc, kept arena never released, no floor, memalign served by
    malloc.
- **Gate checks.**
  - No "Out of memory. Requested sbrk_base" line.
  - "psmem: KOS low-water" (usable now) above 0 in play.
  - "kosspill:" failed 0, arenas in play at most 1, callers listed if any.
  - Night run completes; "adxf: page re-reads" index misses down.

**i25: CSD free hook O(1); the VRAM compressed store yields before L2 code slots.**
- dc_csdmemo_freed runs on every game heap free: block frees, pool frees, plus layouts.
  - Before: each call walked the 64 scene-map entries. A free inside the bounds of the bsearch memo's tables (most of
    the heap) also walked the 128 bsearch entries.
  - Now: a 1 KiB filter with one bit per 2 KiB page (address bits 11-23) covers every address an entry dies by: table
    starts, tree headers and returned nodes. A store sets its bit.
  - A free whose pages have no bit returns after one to two word tests. A hit, or a range of more than 32 pages, scans
    as before and rebuilds the filter from the entries left.
  - The cm_lo / cm_hi bounds are gone.
  - Report: "csdmemo: ... frees N, M scanned". M / N is the filter's hit rate in play.
  - Host test csdmemo_host:
    - adds 300 k frees between the memoised blocks: 0 scanned;
    - checks the filter invariant every 1000 operations: every live entry's addresses have their bit.
    - All 8 mutations are detected: no bit at table / tree / node store, no rebuild of the bsearch or bound bits, skip
      always, last page unchecked, wrong bit index.
- VRAM order under texture pressure, agreed with the src/pvr owner (sh4zam i10 wires it in gs_pvr.c vram_alloc,
  shortfall and fragmented paths):
  1. L2 slots that cost nothing: empty, or their page is also in a RAM frame.
  2. The texture LRU.
  3. The raw tier (dc_vm_vraw_release).
  4. The compressed store's VRAM zframes (dc_zvram_release).
  5. L2 slots holding unique code pages, down to an 8-slot floor only (dc_cold_l2_release_keep).
- Why the zstore goes before L2: a released zframe costs about one RAM frame. Its blocks move to a pool zframe, as a
  raw-tier slot's page moves to a frame. A code page that leaves L2 comes back from the disc: 38.8 ms each at night
  in g62, 18 page-ins/s, against 0.29 ms for an L2 hit.
- At each flip, regrowth runs in the reverse order: dc_zvram_grow, then the raw tier, then the L2 victims.
- dc_zvram (carve):
  - The zframes are 16 separate 64 KiB pvr_mem blocks, so each can go back alone. The extra chunk overhead is 1 KiB.
  - dc_zvram_release(bytes) asks dc_vm_zv_yield (dc_vmem.c) for whole zframes and pvr_mem_frees them.
  - dc_zvram_grow(free) takes them back:
    - only above DC_ZV_KEEP (256 KiB) + 64 KiB of free VRAM;
    - at most 4 per flip;
    - only once 2 s have passed since the last release.
    - only blocks inside the boot range (zframes never scatter through texture space).
  - The code slots stand in that range when they grew during those 2 s. Then `dc_cold_l2_give` (dc_cold.c) hands over one slot of the
    range a flip, if the store has zframes in main RAM and its VRAM is full. L2 pays with its cheapest page: an empty slot, a spare
    copy, or a page unused for L2_IDLE_FLIPS flips, never one read ahead for this stage; the page in the way moves there (an only copy in
    use that cannot move stays, and the store waits).
    Without this the store stayed without its 832 KiB for the rest of the session (bench29b, from 17f6a925e on: "yielded 13, back 0",
    code slots 49; bench26b had 7 back by luck of the order): 6-9 zframes in main RAM in night SNW, the pool short by as many frames.
- dc_vm_zv_yield (dc_vmem.c), with IRQs off:
  - dc_zr_vyield (dc_zram.c) picks the VRAM zframe with the fewest blocks in use and excludes it from new blocks.
  - If the other zframes have room, it empties that zframe into them, other VRAM zframes first, and unregisters it.
  - Otherwise the caller adds a pool zframe (anon_frame_opt) and asks again, up to 4 times. If that fails,
    dc_zr_vabort, and nothing has left the store.
  - The pool copies move back into VRAM through the existing compaction once the zframes return.
- Compaction's move loop is shared (zf_empty / blk_move). A VRAM source is read over the 64-bit bus. VRAM to VRAM
  copies go through a 256 B bounce, in a noinline helper, so the fault-path stack is unchanged.
- Report: "zram: rate ... vram U of T KiB (yielded N, back M)". T drops while zframes are out.
- Host test zvram_rt:
  - Directed:
    - A release with no pool frame fails and leaves VRAM usable.
    - All 16 zframes are released (512 blocks to pool frames), then grown back after the calm time and compacted
      back into VRAM. Data stays exact throughout.
  - Random: about 1.4 k releases and 2 k grows among 200 k store operations. Blocks in use stay unchanged, and
    released zframes are poisoned.
  - 10 of 11 mutations are detected. The one not detected is the room pre-check: without it the move is partial,
    and the same frame-add retry completes it.
- **Gate checks.**
  - "csdmemo: ... frees N, M scanned" with M / N small.
  - "zram: rate ... (yielded N, back M)": yields only around texture peaks.
  - "cold: ... released" down from g62's 67 per night run.
  - No "Out of memory. Requested sbrk_base" line; "kosspill:" failed 0.

## Needs physical hardware

- UTLB/ITLB miss cost: the emulator gives 4.2 µs per soft miss including a flush.
- GD-ROM seek and 64 KiB read latency for page-ins (emulator 33 ms). Interaction with ADX streaming: page-ins are
  queued at the front.
- I-cache invalidate (CCR.ICI) cost per page-in.
- DCC1 inflate time per 64 KiB code page (emulator: 21.7 ms, about 3 MB/s) against the GD-ROM time of the 12.8
  sectors it saves per page-in (section 12).
- GD-ROM cost per extra command for consecutive sectors (emulator: 12-14 ms, which sinks the chained overlap;
  the drive's read-ahead may make it far cheaper: `coldpack.py --chunk 8` discs test it without a rebuild).
- Parked (lead decision 2026-12-08, cannot be verified in flycast): DCC1 overlap with one command per page, the
  inflate following the G1 DMA progress (SB_GDSTARD). First check on hardware: does SB_GDSTARD advance per sector
  during one CD_CMD_DMAREAD? If yes, expected page-in ≈ command latency + max(transfer, inflate) (section 12).
- `ldtlb` with SH=1, C=1 for 64 KiB pages of P1 RAM, and the eviction flush keeping the wired entries (reads the
  0xF6/0xF7 arrays through P2).
- CPU-cached access to VRAM, if VRAM-backed heap pages are pursued.
- CPU 64-bit read / write cost of VRAM for the compressed store (section 20; emulator ~270 us per 64 KiB), and its
  contention with PVR rendering.

## KOS heap low point and image size (hw-pin, 2026-12-24)
- The ANON pool takes whole 64 KiB frames of what is free above PSHEAP_RESERVE_ANON at psmem init. So the KOS low-water is
  reserve - demand + (free before - reserve) mod 64 KiB: with every change of the image it jumps within 64 KiB, and says
  nothing about a saving. c18q: "free before 11968, pool 11456, reserve 512", remainder 0: 43 KiB, 18 in story_pause.
- Reserve 512 -> 560 KiB: at least 66 KiB in story_pause, the largest demand known (494 KiB), whatever the image does.
- What the image grows by comes out of the pool, one frame when a 64 KiB step is crossed. END_LIMIT (Makefile, checked by
  tools/place.py after each release link) is the highest _end that keeps the pool at 11,456 KiB with this reserve.
- Image, release profile: _end 8c292b30 (c18q) -> 8c283530 (69b45587f + hw-pin, hw-gif included): listed functions' empty slots filled, .bss
  alignment padding used (.holebss), KOS romdisk / ramdisk / urandom / vmu file systems and fs_pty out (they alone linked
  newlib's sscanf, strtod, localtime), scratch of skin_run and skin_two shared (docs/SH4_PERF.md "Placement").
- 2026-12-27 (hw-coll): `game_funcs` (26,115 rows, 209 KB) lies at the end of .cold (section .coldro, coldsplit.py), four pages of its own.
  Computed calls come with the SH-4 address (fa78ebdf2), so only a raw PS2 address that misses mips_resolve's memo reads it: the
  resident first key of each page picks the page, an answer reads one. `dc_entry_amb` (26 KB, tools/entry_amb.py) had no reader left: gone.
  235 KB together; END_LIMIT 8c287000 -> 8c257000, three frames more for the pool. Host test: every address of 0xD0000..0x8CEA00,
  0 wrong. Computed for late1: _end about 8c24ed00, 33 KB below the new limit.
- 2026-12-27 (hw-coll), second part, 149 KB: the 1,935 destructor and 154 constructor wrappers of gamelink's stubs.c share one body per
  kind (dc_mwdt, dc_mwct; 122,876 -> 33,520 bytes); static constructors of cold objects (.text.startup, 15 KB) in .cold; the operand
  cache purge without KOS's 16 KiB buffer; movie tables with the movie (13 KB), 1,024 wave records (8 KB), 16-bit ring chunks (8 KB).
  END_LIMIT 8c257000 -> 8c237000, five frames under late1's. Computed for late1: _end about 8c22a700, 50 KB below the limit; no link yet.
- 2026-12-27 (hw-frame), about 109 KiB on the game disc: the console ring is its static 8 KiB there, not 64 KiB of heap taken before the pool
  is sized (dc_dbgio.c; a full ring drops text and says so, it never waits); the memory cards' state is pageable (docs/VMU.md); `views` 384 ->
  256 (peak of live views in the logs of c20 to c22: 142; ghosts give way when the places run out); one driver of 0.1 KiB in place of KOS's
  five for Maple devices the game does not use (dc_maple_none.c); no RPC histogram with NOSTATS. Computed for c22's game disc ("free before"
  12367 KiB, 184 frames): about 12476, 186 frames with 12 KiB over. 186 needs 12464; the next is at 12528. No link yet.
  Not the IOP's block for the cards: SNDFI fills its first page (62,260 bytes seen), the 7.9 KiB of one log line were an early state.

## Order of cold code by what runs all the time, and by structure (tools/cold_order.py, 2026-12-27)
- Class: a function of 12-300 bytes that runs every update stands on a .cold page with nothing else of the kind. The page is
  thrown out and comes back update after update. In 0x18 area C 24 such functions, about 4 KB, made 85 % of the page returns.
- Rule: such functions of next, warm, rare or no list go on one common page in front of the last page of next, those that run
  most (over all runs) first. Those of the other tiers stay, because another kind of stage has them in a pinned page; the
  small ones of these are in hot.txt (45, 4,888 bytes at -Os).
- Code that no run touched is laid out by structure. Weights: a call 1 / sqrt(callers); two functions called by the same one
  3 / what it calls; neighbours in a table of methods 0.3; neighbours by PS2 address 0.1 and less. Eight sets of weights were
  tried with runs held out: with the 0x06 jumps held out, disc page-ins in play 14 -> 13 by address alone, 10-11 by structure.
  2D mode (gate_ap7) gained nothing: 16 -> 14-16.
- Held out (page copies in play, replay, mean of 6 settings): stage 0x11 section 2 7,367 -> 6,943, boss 0x2E 14,846 -> 20,666.
  **A stage without a log can lose up to 40 %.** A block log or a serial with "cold: pl" lines of each kind of stage is what helps.
- Page borders follow the function sizes. Run the tool on an ELF of the present sources, older logs with "OTHER.elf:" in front.
- 2026-12-27 (hw-frame), never-paged game code 163 -> 46 KB, 75 KiB of it leaves RAM (tests/mem/pinned.py). 148 KB were held as "called by an interrupt
  handler", nearly all below three handlers the link does not contain (0065B7B0, 00663350, 006893E0: CRI / SDK vertical blank servers, their start is
  native). Now nothing outside the link gives a seed, and a computed call ends at such a function; direct calls through natively replaced functions are
  still followed. The CRI servers that dc_critick.c only compares addresses with are no edge either (`COMPARED`). Checked in c22's game disc: the three
  callback pointers the analysis cannot resolve (873C04, 873F54, 77FEDC) have no setter in the link; no native interrupt handler reaches a game function
  through its relocations. Of the 535 game functions 78 ran in the 20 play traces of c21b; those and 80 more stay resident by hot.txt. The others now lie together at the end
  of .cold. Computed for c22's game disc with the above and the reports out: about 12556 KiB, 187 frames with 28 KiB over. No link yet, not run.
  Rule after a second reading: direct calls made with interrupts masked are followed through native replacements as well; computed calls that end at a
  natively replaced function are logged and followed (c22: none). No linked PS2 function calls through a pointer while interrupts are masked.
  Watch on the stats discs: `src/mem/unpinned.txt` (396 functions; those of them the link has), stubs of 8 bytes in front of them (tools/maskwatch.py, 5 KB, not on the game disc),
  src/platform/dc_maskwatch.c. "maskwatch: .. entered inside an interrupt / with interrupts masked / on the interrupt thread" must never come, whether the page is there or not;
  "maskwatch: ran (play): .." names the ones that ran in play (candidates for hot.txt). Not seen: functions a native file wraps, and what
  hot.txt keeps resident anyway. Stub test: tests/sh4/maskwatch.sh.
  Sound: streams are read by the native worker (cri_adxt_dc.c), which calls no game function while it plays and shares no lock with game code held over a
  page read; the disc reader runs no game code, so no read waits for itself. A page read is one more command in front of a refill, against a ring of 1.0-1.5 s.
  The CRI server threads can wait for a page at the start or end of a track: the game waits with them, the sound does not.
