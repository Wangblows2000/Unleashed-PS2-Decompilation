# Fitting the game into the stock 16 MiB Dreamcast

Owner: memory-fit workstream (src/mem/**, tests/mem/**, build-mem/). The heap config tables are in docs/MEMORY_HEAPS.md
(lead). All timings are **emulator numbers** (flycast, framebuffer emulation on); see the hardware list at the end.

## 1. Census (snapshot 93fa61db, build-snap/unleashed.elf)

`tests/mem/census.py ELF OBJS_LIST --platform-objdir DIR... --csv --funcs` assigns each symbol to the object
that defines it (aliases counted once). Sections: .text 12,800,488, .rodata 432,192, .eh_frame 7,228, .data 15,064,
.bss 1,153,216 (sum 14,408,188). The image ends 14.47 MB above 0x8C000000, which leaves 2.3 MB in 16 MiB: not even
the 3 MiB PS2 data window fits.

| origin | .text | .rodata | .data | .bss |
|---|---:|---:|---:|---:|
| translated MIPS (bin2asm + mips2c asm fallbacks) | 8,177,346 | 76 | 0 | 0 |
| decomp C++ (gameplay, families, unsorted, overlays, library, twins, sinit) | 1,508,656 | 2,287 | 0 | 24 |
| VU1 + VU0 generated (vu1 2,604,848; vu0 15,304) | 2,616,974 | 2,996 | 0 | 0 |
| platform (src/platform) | 104,292 | 1,414 | 9,276 | 1,114,697 |
| KOS, newlib, libgcc, libstdc++, generated tables (game_funcs 207,816, game_fnptr 160,648) | 380,130 | 386,517 | 5,352 | 35,974 |
| other objects + unattributed (padding, unnamed literals) | 13,090 | 38,902 | 436 | 2,521 |

The PS2 data window holds PSDATA.BIN (3,828,096 bytes, SLUS [0x600000,0x9A6980)). It is mapped as 3 MiB of 1 MiB pages
plus a 4 KiB page (the data tail of the old .text page). The RAM behind window page 0 is reused as heap page 0.

## 2. What executes (coverage trap, one exclusive game link)

`tests/mem/covpatch.py` writes `trapa #0xC8` over the first instruction of every translated or decomp function
(27,896 functions, 12,302,128 bytes). The handler in `tests/mem/cov.c` restores the instruction, syncs the I-cache
and records the first-execution order. Validated by tests/mem/covtest.c (all PASS: results unchanged, each function
counted once, also across threads). Game run: RAM32, `build-mem/run_game2/serial.txt`. The final dump runs at
`exit()`, i.e. at the farthest point the boot reaches: heap cfg 1, HEAP EXHAUSTED in TEMP, about field 750.

| origin | functions | bytes | executed | executed bytes |
|---|---:|---:|---:|---:|
| bin2asm | 10,755 | 4,737,374 | 1,262 | 497,250 (10.5%) |
| mips2c asm | 1,429 | 3,438,964 | 179 | 551,846 (16.0%) |
| VU generated | 249 | 2,616,974 | 0 | 0 |
| gameplay | 5,804 | 984,108 | 848 | 138,252 |
| families | 8,640 | 397,266 | 959 | 46,206 |
| sinit / unsorted / other | 1,019 | 127,442 | 185 | 22,928 |
| **total** | 27,896 | 12,302,128 | 3,433 | **1,256,482 (10.2%)** |

At about 5 s (title, heap cfg 0), 2,175 functions had run (618,096 bytes, 5.0%). `tests/mem/covreport.py` turns a log
into this table and into a hot list. At object granularity, `coldsplit.py` keeps 1,303,748 bytes resident and moves
11,097,014 bytes to `.cold`.

## 3. PS2 heap profile (the game's own descriptors at 0x00877280)

Measured by wrapping the game's alloc paths (func_000D53D0 / func_000D5460) and free (func_000D54F0).
used = descriptor size (+4) minus `func_000D5360(desc)` (total free). The peak is tracked per heap.

| config | heap | DC size | PS2 original | peak during boot | largest request |
|---|---|---:|---:|---:|---:|
| 0 (title) | STATIC | 4,505,600 | 0x44C000 | 4,114,560 | 1,454,208 |
| 0 | TEMP_SMALL | 2,048,000 | 0x1F4000 | 1,515,392 | 1,024 (pool) |
| 0 | TEMP | 6,173,568 | ~18.2 MB (block − fixed) | 875,200 | 430,080 |
| 1 | STATIC | 4,505,600 | same | 4,179,392 | 1,454,208 |
| 1 | TEMP_SMALL | 1,843,200 | 0x1C2000 | 130,048 | 1,024 |
| 1 | TEMP | 2,226,048 (lead: 3,208,064) | ~14.2 MB | 1,920,448 + the failed 819,000 | 1,095,680 |
| 1 | PLAYER, CSD, PARTICLE, AREA1-3 (+ MESSAGE, HSM, AREA4) | 4,464,640 (+ 67,584) | same | **0 (not used yet)** | – |

- In cfg 1, the TEMP demand at the failure is at least 2,739,440 bytes plus block headers.
- The cfg 1 fixed heaps take 0xA60800 = 10,881,024 bytes, but 4,532,224 bytes of them are still empty when it fails. Their real
  peaks need gameplay, so do not shrink them on boot data.
- The PS2 asks for a 25,100,288-byte block (0x17F0000). The DC gives 13.4 MB in RAM32 mode.
- Texture payload in the TEMP file buffers at the cfg 1 failure:

  | file buffer | texture (.svr) share |
  |---|---:|
  | ui_loading.one | 48.2% |
  | ui_file_select.sncp | 24.8% |
  | SaveMain_ps2_Save.fco | 66.9% |
  | ui_caution_window.sncp | 32.0% |
  | all 4 file buffers | 600,704 / 1,761,280 = 34.1% |
  | all TEMP demand (incl. 0x42C80 and 0xC7F30) | 21% |

  The .svr payloads sit at arbitrary offsets inside each buffer, so moving them to VRAM needs a build-time repack plus
  a loader change (asset/GS owners).

## 4. Design: cold code on disc, dynamic UTLB

1. **Hot/cold split at link time** (`tests/mem/coldsplit.py`). Every game object not in the measured hot set (plus the
   VU1 function sections) goes to an output section `.cold` at VMA 0x40000000. The section is split out with objcopy:
   `-j .cold` gives COLD.BIN (disc), `-R .cold` gives 1ST_READ.BIN. Only code moves; .rodata/.data stay resident.
   Literal pools and switch tables are inside the function sections, so no data moves with them.
2. **Demand paging** (`src/mem/dc_vmem.c`, `src/mem/dc_cold.c`).
   - An instruction or data TLB miss in .cold redirects the faulting thread to the pager. The pager reads the
     64 KiB page from COLD.BIN through the dc_disc request queue (front of the queue) into a frame pool (clock
     replacement), then a trap restores the full register context and retries the access.
   - The frames are 64 KiB aligned, so the P1 and P0 views share cache index bits. The I-cache is invalidated per
     page-in.
   - A fault with interrupts masked has no blocking path and is reported as fatal with the address. The hot set must
     cover such code.
3. **Dynamic UTLB for the PS2 window and heap** (dc_psmem patch).
   - Today dc_psmem wires about 58 of the 64 UTLB entries, which leaves the pager about 4 slots. This also caps the
     heap at 12 MiB + 3 × 64 KiB even in RAM32 mode.
   - As dc_vmem DIRECT regions (same addresses, same 1 MiB pages, same 3 views + scratchpad) every entry is
     replaceable, and refills cost one exception.
   - Physical backing no longer needs one 1 MiB-aligned block. The alignment slack is < 64 KiB instead of < 1 MiB.
     Free 64 KiB pages anywhere can extend the heap.

### Bytes saved per measure

| measure | saving | status |
|---|---:|---|
| cold code on disc (hot set = farthest boot point) | 11,097,014 − 1,048,576 pool = **10,048,438** | verified end to end in coldtest (emulator); in-game boot pending (§6) |
| dynamic UTLB (psmem DIRECT regions) | alignment slack ≤ 1 MiB → < 64 KiB (this build: 48 KiB); removes the UTLB heap cap | patch, tested in coldtest |
| identical-function dedup | 150 KB as-is, 309 KB with the self-literal masked (1.2-2.5%) | measured only; only matters for hot code |
| compression of code pages | zlib 1.71x / LZMA 1.97x per 64 KiB (12.8 MB → 7.5 / 6.5 MB) | rejected for RAM: cold code compressed would still need 6.5 MB |
| game_fnptr (init-only) | 160,648 | future: reuse its pages as heap pages via DIRECT regions |
| heap slack at boot (STATIC 326 KB, TEMP_SMALL cfg 0 533 KB) | ≤ 859 KB | needs gameplay peaks first |

### 16 MiB budget with cold code on disc

| item | bytes |
|---|---:|
| system area 0x8C000000-0x8C010000 | 65,536 |
| platform + KOS/libs code | 486,430 |
| VU0 code | 15,304 |
| hot game code (boot coverage) | 1,303,748 |
| .rodata + .eh_frame | 439,420 |
| .data + .bss | 1,168,280 |
| KOS heap reserve | 1,048,576 |
| PS2 data window | 3,149,824 |
| cold-code frames (16 × 64 KiB) | 1,048,576 |
| **left for the PS2 heap** | **8,051,522** |

Even with all cold code on disc, the PS2 heap gets 8.05 MB. Measured on stock 16 MiB (section 6, run 6: hot =
boot-final list + pinned.txt, b5 objects): the game block is 7,143,296 B (0x6CFF80). Section 11 has the PS2-layout
consequences. The PS2 asks for 25.1 MB, and the cfg 1 fixed sizes plus
the measured TEMP demand already come to 13.6 MB. Code is the first blocker (now solved by paging). The heap is the
second, and it can only be sized from gameplay peaks. Levers, in order:

1. Measured per-heap sizes (dc_heapcfg) once the boot reaches a stage.
2. Smaller platform .bss (1.1 MB of rings and bounce buffers, owned by other agents).
3. VRAM-backed heap pages through DIRECT regions. Needs the PVR VRAM budget and the CPU cost of VRAM access on
   hardware.
4. Build-time split of texture payload out of the TEMP file buffers (21-34% of them at this point).

## 5. Prototype tests (tests/mem, emulator)

Build: `. ./env.sh && tools/memguard.sh 1200 make -C tests/mem -j2`. The paging tests need real TLB misses:
`FLYCAST_FULLMMU=1`. Without it, the fork's WinCE hack hides the misses.

- **covtest**: `OUT=build-mem/run_cov tools/run_flycast.sh build-mem/covtest_p.elf 600 "UNLEASHED-DC: exit"`.
  8/8 PASS. Trap first call 2.6 µs vs later calls 0.1 µs.
- **vmtest**: `FLYCAST_FULLMMU=1 OUT=build-mem/run_vm tools/run_flycast.sh build-mem/vmtest.elf 900 "UNLEASHED-DC: exit"`.
  16/16 PASS: DIRECT 1M/64K/4K, paged SYNC and THREAD fill, register and FPU state preserved, concurrent faults,
  other threads run during a fill.
  - Soft miss 4.2 µs including a full flush per iteration.
  - SYNC page-in 1.03 ms per 64 KiB.
- **coldtest** (end to end: coldsplit linker split → COLD.BIN on a test GDI → dc_cold over dc_disc, psmem-style
  DIRECT regions first): `FLYCAST_FULLMMU=1 OUT=build-mem/run_cold tools/run_flycast.sh build-mem/coldtest_gdi/disc.gdi 3600 "UNLEASHED-DC: exit"`.
  11/11 PASS: 12 pages and 4 frames, evict and refetch, a call chain deeper than the pool (returns re-fault), 2
  threads, DIRECT data intact during paging.
  - 132 page-ins at 33.4 ms each (emulated GD-ROM seek + 32 sectors), read errors 0, fatal 0.

Flycast caveats:
- The fast MMU caches replaced UTLB entries until MMUCR.TI. dc_vmem therefore evicts with a full flush that keeps the
  wired entries, which is correct on hardware too.
- Without FLYCAST_FULLMMU, misses are resolved by the WinCE hack and P0 code runs garbage.

## 6. In-game status (2026-12-08)

- **The baseline game faults under real MMU semantics.** The unmodified coverage build (same objects as snapshot
  93fa61db), run with `FLYCAST_FULLMMU=1 RAM32=1`, stops at about field 660:
  `FAULT: evt 0040 pc 8c34a152 tea 00000000`. That is a NULL read in func_00549F00, called in a loop from
  func_005533B0 (trace `00549F00 005533B0 ...`). Log: build-mem/run_game_fmmu/serial.txt. In the default fast-MMU
  mode, flycast's WinCE hack satisfies P0 misses without an exception, so this read passes silently.
  **On hardware (MMU on), it is a TLB-miss crash.** Dev runs should use FLYCAST_FULLMMU=1. That is also required
  once dc_psmem uses DIRECT regions or the build has `.cold` code.
- **In-game cold-code boot (D), b5 snapshot, COLD=1, FULLMMU** (`sh build-mem/run_cold_game.sh [HOT]`, env
  FRAMES / FIELDS / RAM32 / RUN; logs build-mem/run_cold_game*/serial.txt; times are emulator numbers):

  | run | setup | result |
  |---|---|---|
  | 1 | RAM32, 5 s hot list, 16 frames | FATAL at field 256: NULL+4 read in KOS `mallinfo` (watchdog thread) |
  | 2 | + fix 1 | system hang at about 5 s, right after a fault dump printed during a cold page-in |
  | 3 | + fix 2 | 3600 fields, no fault. Config 1 reached with TEMP ~0x4EF780 (b5: 0x30F780). 1327 page-ins and 1312 evictions; 46.6 s of the 60 s emulated were page-in fills, so the 5 s hot list misses the title code |
  | 4 | + fix 3, heap uncapped (to 0x02000000); hot = src/mem/hot.txt (boot final); 16 frames | heap 22 MiB, block 0x164FF80. Config 1 TEMP ~0xBEF780. TEMP allocations pass b5's TEMP end (0x01716980) up to 0x018B3380: **past the TEMP budget stop**. Stops at field 750 (below) |
  | 5 | + fix 4 (EndOfHeap cap), fix 5; 24 frames | heap 21 MiB + 3 × 64 KiB = the PS2 block exactly (0x157FF80). Config 0 TEMP ~0xEE3380, **config 1 TEMP ~0xB1F780** (b5: 0x30F780, +8.5 MiB). 20 distinct cold pages (1,280 KiB), 0 evictions. The same stop, at field 924 |
  | 6 | stock 16 MiB, 16 frames | psmem heap 6 MiB + 8 × 64 KiB (11,373 KiB free after the 1 MiB pool), block 0x6CFF80 (6.81 MiB). The PS2 sizes do not fit even config 0, so `fit()` scales (STATIC floor 0x3A0000, TEMP ~0xDF380). STATIC is then exhausted (0x2FF00 request) at field 473 |

  Fixes, all in src/mem/integration.patch or src/mem:
  1. **dc_stackguard htop fill.** It wrote 0xDEADBEEF from the PS2 heap end to the main stack, over KOS blocks
     allocated after the PS2 heap: the dc_cold pool's 64 KiB alignment slack, which held the watchdog and reporter
     stacks and malloc chunk headers. The top chunk size became 0xDEADBEEC, and a bin chain reached NULL. The fill
     now starts above the KOS top chunk (`sbrk(0)` − `mallinfo().keepcost`). In the lead build this is latent:
     nothing is allocated above the PS2 heap before the fill.
  2. **dc_fault_hook vs dc_vmem.** The hook is installed after dc_vmem, so it saw every serviced miss (cold
     page-in, DIRECT refill). For each one it printed a full dump: printf, plus a 9 MB canary scan. A dump while
     the watchdog held the stdout lock stopped the system. Misses inside dc_vmem regions (`dc_vm_owns`) now go
     straight to dc_vmem.
  3. **DMA to DIRECT memory.** `dc_dma_phys` looked up P0 addresses in the UTLB only. With dynamic refill a DIRECT
     page is often not in the UTLB, so a GD-ROM or PVR DMA to or from the heap failed (`dc_disc`: -1) or was
     rejected. Fix: `dc_vm_phys(va)`, the authoritative translation (weak ref; the lead build is unchanged).
     vmtest `direct_phys_flushed`, `paged_phys`: 18/18 pass.
  4. **psmem heap sizing with DIRECT regions.** The UTLB cap (14+1 MiB) is dropped because DIRECT wires no
     entries. The heap ends at the original EndOfHeap 0x01F30000 (crt0 0x000D0198: SetupThread(stack −1, size
     0xD0000), SetupHeap(_end, −1)), so the RAM32 block equals the PS2 block.
  5. **dc_cold frame pool before the heap** (`dc_cold_prealloc`, called by dc_psmem). On 16 MiB the pool failed
     after the heap, because the heap's alignment slack and free-list fragments count as free memory but cannot
     hold 1 MiB: "cold: no memory for 16 frames", then a fault in .cold at field 196.

  6. **htop guard vs KOS heap growth (b10 RAM32 boot, 2026-12-08).** That boot reported `STACK GUARD BREACHED:
     htop [8de30010,8dff0000) … untouched 4, bottom intrusion 196600 bytes FOREIGN WRITE`. It was a false alarm:
     - The word at 8de30004 is a malloc chunk header, 0x00030009: a 192 KiB KOS block directly after the PS2 heap
       (phys end 8de30000).
     - The 4 untouched bytes are the next chunk's prev_size, and the word at 8de6000c is the new top chunk's size.
     - KOS mm_sbrk grows the heap up to the main stack bottom, so htop is KOS heap territory.

     `src/mem/htop_guard.patch` (dc_stackguard.c, lead-owned) checks only [current brk, main stack). It prints the
     PS2 heap's last word through `dc_vm_phys`: in the boot, 01f2fffc → phys 0de2fffc, below brk 8de31000.
     - `tests/mem/htoptest`: 6/6 pass.
     - `htoptest_old` (tree guard) reproduces the b10 numbers exactly: bottom intrusion 196600, untouched 4.
     - Boot `build-mem/run_htop_boot` (b5 game + b10 platform + patch): brk grows 8de31000 → 8de81000 with no
       breach. The same pc = 0x10 fault follows, with the same trace and registers. The main stack has 21,340
       bytes untouched.

     The htop region is not the cause of pc = 0x10.

- **Next stop after TEMP (runs 4/5, deterministic, 0 evictions so not paging).** In MAutoSave, at field 750 / 924:
  `rts` to 0x00000010 (pc = pr = 0x10), `[kernel]` thread.
  - Just before it: `ps2k: sceSifSetDma(2 desc) src 01409e60 dest 00146280 size 0x30000 / 0x2ec80: no IOP
    consumer, NOT delivered`.
  - Trace (newest first): memcpy ×5 … sprintf 0x681230 ← free 0x0D54F0 ← 004FDCE0 (asm fallback, state handler) ←
    006FF040 ← 00515540.
  - The SH-4 stack holds 004FA900 → 004FAE10 (state dispatch, cold).
  - Reading: a saved PR on the native stack was overwritten. The likely cause is a formatted string longer than
    on PS2, from the undelivered IOP transfer or a reply it feeds.
  - Owner: the SIF DMA / mcserv (VMU) side. It is outside the memory-fit area.
  - Root cause (VMU/mc agent, proven by write watch): translated func_004FDCE0 stores 0x10 into its own incoming
    stack-arg slot. Its decomp caller FC550 declares one argument, so that slot is FC550's saved PR (0x8dfff694).
    Fix: volatile stack parameters in mips2c (a patch to the lead). It is not the heap layout.

## 7. FULLMMU-only NULL read: root cause (2026-12-08, build-snap 93fa61db)

**Fault:** `FAULT: evt 0040 pc 8c34a152 tea 00000000`. The faulting instruction is `mov.b @r5,r1`, i.e. MIPS
`lb v1,0(a1)` in func_00549F00 (a string-key hash map insert, hash = h·31 + c). The key pointer is NULL.

**Call chain (original MIPS):**
- func_00553430: `for (p = list; *p; p++) this->vfunc[0x14](this, *p, 0)`.
- That calls func_005533B0: `key = name ? name : func_00553B80(obj)`, where func_00553B80 returns `*(char **)obj`.
  It then inserts into the map at this+8.
- The calls are virtual, through vtables 0x85DB70, 0x861B90 and 0x861BC0.
- This is the Havok class-name registry:
  - `obj` is an hkClass object.
  - Its first word is the class name.
  - The list is the 382-entry class array at 0x7BF060.

**Evidence at the fault:**
- SPRAW[6] = 0x00828280. That stack slot is where func_00549F00 saves its `value` argument (`mov.l r6,@(24,r15)`).
- 0x00828280 is entry 96 of the class list (stored at 0x7BF1E0).
- In SLUS_218.46 the object is all zero. Like every hkClass here, it is built at run time by a static initialiser.

**Who builds it:**
- On PS2, sinit 0x008473F0 (sinit table 0x849AF0) calls the 13-argument constructor 0x00553B30 with
  this = 0x828280 and name = 0x779FC0 ("hkpConstrainedSystemFilter").
- On PS2 the name is therefore never NULL. This is **not** benign PS2 behaviour. It is a **port bug**.

**Root cause (class: build tooling, tools/gamelink.py `index()`):**
- A file whose name ends in `_XXXXXXXX.cpp` is indexed by that address with instance None, and the
  family-marker branch is skipped.
- `src/families/w5_hk_152_008473F0.cpp` is a multi-instance family file named after its template seed. Its
  instances are 0x008415D0 and 0x008424B0, not 0x008473F0.
- It was compiled without `-DFAMILY_INSTANCE`. `#if FAMILY_INSTANCE == 0` is then true, so the **instance-0 body
  (0x8415D0)** was built. Its `__GLOBAL__sub_I_` was exported as `func_008473F0`.
- build-snap's `_func_008473F0` (0x8cb95dc4) constructs D_0081E3E0 / D_0081E420 (0x8415D0's globals) a second time.
  0x828250 / 0x828280 are never built.
- The correct unit, `src/sinit/func_008473F0.cpp`, lost to the family file in `os.walk` order.
- Flycast's default fast-MMU mode serves the P0 read at address 0 from physical memory, so the class gets
  registered under a garbage key and the bug stays hidden.

**Census (`tests/mem/family_census.py build-snap/unleashed.elf`):**
- 517 addresses select a multi-instance family file without an instance number. In 497 of them the seed is
  instance 0, so the right body is built by luck.
- 20 seeds are mis-bound; 14 are linked. Of these:

  | seed | effect |
  |---|---|
  | **sinit 0x008473F0** | hkClass 'hkpConstrainedSystemFilter' (0x828280) never built: this fault |
  | **sinit 0x008428F0** | runs 0x842100's body; hkClass 'hkpShape' (0x81FD20) never built. It is class-list entry 361 (the next NULL-name fault) and the parent class of 4 other classes |
  | **0x0040D5D0** | calls func_00216120 instead of func_0040D690 |
  | **0x0051E680** | tail-jumps to func_005182E0 instead of func_00536A60 |
  | **0x00693520** | different branch targets and constants |
  | 0x0039CCF0, 0x003BCAD0 | aliased to a byte-identical instance-0 body (harmless) |
  | 7 others | translated from the binary (bin_fallback), unaffected |

**Fix (proposal for the lead):** `src/mem/gamelink_family.patch`.
- `index()` indexes a multi-instance family file by its file-name address only when that address is one of its
  instances, and then with that instance number. Otherwise the next unit for the address is used, or the binary
  translation.
- `src/templates` is skipped (generator inputs with `@A0@` placeholders).
- `compile_one()` passes `-DFAMILY_INSTANCE=-1` to a family file compiled without an instance number, so a
  default instance-0 body can never be built again.
- Selection delta against the current index:

  | change | addresses |
  |---|---:|
  | same body (object tag `.0`, recompile only) | 497 |
  | seeds now get their own instance-1 body | 16 |
  | 0x8473F0 → src/sinit | 1 |
  | seeds not in their file → binary translation (not linked today) | 3 |

**Focused test:** `python3 tests/mem/test_family_index.py [gamelink.py]`. Current tools/gamelink.py: 6 FAIL. Patched
copy: 7/7 PASS. After the rebuild, verify with a `FLYCAST_FULLMMU=1 RAM32=1` boot: it must pass field 660 without a
FAULT. Also, `sh-elf-objdump` of `_func_008473F0` must reference `_D_00828280`.

**Zero-base access census** (all MIPS loads/stores with base `$zero`, .text plus sinit code): 21.
- 19 are `sw` to 0x0/0x4, mostly Havok deliberate-crash stores on error paths (func_0054FA20, func_005502D0).
- 2 are `lw 0x4(zero)`, in func_00122000 (guarded by a branch-likely; executed at boot without faulting) and
  func_00156480.
- Data-dependent NULL dereferences can only be found dynamically, so FULLMMU runs are the detector.
- A zero page at VA 0 is **not** recommended. It would hide this class of port bug instead of trapping it.

## 8. Pinned-resident code for COLD=1 (b5 snapshot, 2026-12-08)

`tests/mem/pinned.py build-snap/unleashed.elf src/mem/pinned.txt --report build-mem/pinned.tsv --hot HOT` writes
the SH-4 names of game functions that must never be paged out. `coldsplit.py` always keeps them hot (`--pinned`,
default src/mem/pinned.txt; integration.patch makes the cold.ld rule depend on it). Rerun it after every relink of
the snapshot. Cost: **27-39 s CPU** (user time, nice 10, under memguard 1500 MiB; about 3-6 min wall while the lead
build keeps the load at 16). The target was under 180 s.

**Roots.** 16 roots, 13 of them linked:
- AddIntcHandler (sc 0x10), 6 handlers:
  - GS 0x537000;
  - SDK timer-alarm 0x663350;
  - 0x501150, 0x504B30, 0x557620, 0x6893E0.
- AddDmacHandler (sc 0x12): SIF command dispatcher 0x65B7B0, 0x66BA20, 0x66BB68.
- 7 sceSifCallRpc end functions.

Handlers passed through a wrapper are followed up the callers: 0x502660, 0x672BB0 and 0x65CBD8 (`regwrap` lines in
the report). There are no thread roots. The only no-block thread is the platform `gdrom` reader, and it and the
`adxf` worker run no game code.

**Unresolved registration sites: 4, all accounted for.**
- 0x66F4E0: three end functions loaded from 0x77D7E8. That global's only writer is an uncalled setter
  (0x66F4BC, no jal, no pointer word), so it stays NULL.
- 0x502740: re-registers handlers from the table at 0x89B374. Only the 0x502660 wrapper fills that table, and the
  constant arguments of that wrapper are already roots.

**Masked code.** 97 functions contain instructions that may run with interrupts masked. 8 lock/unlock summaries.
79 functions are pinned for this reason.

| set (b5 ELF, `nm -S`) | functions | bytes |
|---|---:|---:|
| **pinned total** (src/mem/pinned.txt) | **1,200** | **570,932** |
| reached from interrupt / end-function roots | 1,082 | 408,474 |
| masked regions and their callees | 79 | 27,920 |
| SH-4 literal supplement (game entries referenced by pinned SH-4 code) | 39 | 134,538 |
| overlap with hot_boot1_5s (2,168 fn, 629,682 B) | 260 | 144,210 |
| **extra resident beyond hot_boot1_5s** | **940** | **426,722** |
| overlap with hot_boot1_final (3,423 fn, 1,273,678 B) | 284 | 149,838 |
| extra resident beyond hot_boot1_final | 916 | 421,094 |

**16 MiB budget.** The section 4 table counts the whole boot coverage as hot (1,303,748 B at object granularity).
Pinning adds 421,094 B at function granularity, which leaves **about 7.63 MB for the PS2 heap** instead of
8,051,522 B. If src/mem/bss_trim.patch lands (-114,324 B), that becomes 7.74 MB.

**Algorithm (why it is fast and bounded now).**
- Interrupt-mask summaries are demand-driven and per entry state:
  - the masked-entry flow runs only for functions called masked or that may return masked;
  - before this change, "unmask" summaries spread up the whole call graph (4,500+ summaries, not converging).
  - Now: 238 steps, 8 summaries.
- Field calls (`*(x+off)`) resolve only against stores made by the caller's own module (inventory category), plus
  that module's setter functions. Setter facts are propagated through wrappers to a fixed point.
  - Before, one SDK alarm and one SIF-command dispatch site matched every function stored at offset 0x28 / 0x0
    anywhere, which pulled in Havok code.
- The double-load shape `*(*(x+a)+off)` counts as a vtable call only in the MW C++ modules (GAME, HAVOK). In the C
  libraries (SDK, CRI) it is a struct field. This removed the fan-out over all 2,493 MW vtables, which covered 8,000
  of the previous 20,263 closure functions.
- The closure is a BFS that records the edge each function was first reached by. It logs the top keys with the
  shortest root chain, which is the diagnostic for the next explosion.

**Assumptions and limits.**
- Lock/unlock pairing: a lock nested twice in one function is under-approximated.
- A callback field written directly by another module, or initialised in data, is missed.
- MW vslots are over-approximated (no receiver typing). None is reached from the current roots.
- 127 pinned functions have indirect sites with approximate or no resolution (92 field, 28 ptr to a NULL global
  set at runtime, 5 computed, 2 table; `unind` lines). Most are in the CRI range 0x69-0x6D.
- Safety net: a page fault that is still missed under SR.BL / IMASK, or on the reader thread, stops with PC, PR,
  page and thread (section 9).

## 9. Unserviceable page faults: report and stop (dc_vmem, 2026-12-08)

A dc_cold page-in blocks the faulting thread until the dc_disc reader has read the 64 KiB page. Some contexts
cannot block. `miss()` now classifies the context before it redirects the thread to the pager:

| case | before | now |
|---|---|---|
| SR.IMASK != 0 (inside `ps2_di`, platform `irq_disable` regions) | fatal line without PR/page | `dc_vmem: FATAL paged fault with interrupts masked (SR.IMASK), no sync fill: va page pc pr sr thread`, then `arch_abort()` |
| SR.BL = 1 | — | same report (reason `DC_VM_F_BL`). The SH-4 resets on a TLB miss with BL=1, so this branch only covers a spoofed SR |
| fault on the dc_disc reader thread (label `gdrom`, registered by `dc_cold_init` via `dc_vm_noblock_thread`) | **deadlock**: the reader waits for its own page-in, then "DISC: wait stuck" every 16 s | report (reason `DC_VM_F_NOBLOCK`) and stop |
| fault inside a KOS IRQ handler | KOS "double fault" panic (register dump) | unchanged. KOS checks `inside_int` before calling the handler |

- Other fatal paths now give the same report format: write to a paged region, no frame, fill error, too many
  concurrent faults, and a miss outside the regions.
- `dc_vm_fatal_hook` (tests) can repair the context instead of stopping. `dc_vm_resident(va)` is a diagnostic.
- `dc_cold_stats` also prints page-ins per faulting thread label. `-DDC_COLD_REPORT=N` prints the counters every N s
  while page-ins happen, so a run that hangs still shows them.

Tests (`tests/mem/coldtest.c`, FLYCAST_FULLMMU=1, emulator):
- `fatal_masked_reported`: a load from a non-resident cold page under `irq_disable()` is reported with
  reason/va/page/pc/sr, is not paged in, and resumes through the hook.
- `fatal_reader_reported`: the same load from a dc_disc `done()` callback (reader thread) is reported with thread
  `gdrom`. Before this change it hung.
- `after_fatal_pagein`: the page then pages in normally from a thread that can block.
- All 14 coldtest cases pass (run `build-mem/run_coldB`). The production variant (`coldtest_fatal.elf`, no hook,
  `-DCOLDTEST_FATAL`) prints `dc_vmem: FATAL ... va 40020000 page 40020000 pc 8c010138 pr 8c0108d2 sr 400000f1
  thread '[kernel]'` and then `arch: aborting the system`. It does not reach the "NOT STOPPED" line
  (`build-mem/run_coldF`).

## 10. Platform .bss census (snapshot 93fa61db, `nm -l -S` with DWARF; measurement + proposals only)

.bss is 1,153,216 B. 1,152,663 B of it is attributed to named symbols (`build-mem/bss_snap.txt`).

| owner (file) | bytes | main buffers |
|---|---:|---|
| dc_adx.c | 264,372 | g_ring 147,456 (4096 ADX frames x 36 B), g_pcm 65,536, g_rd 32,832, g_ring_idx 16,384 |
| dc_gs_pvr.c | 247,852 | buf_op 131,072 (4096 x 32 B), buf_tr 65,536 (2048), buf_pt 32,768 (1024), views 13,824, upl 3,840 |
| cri_adxf_dc.c | 207,908 | g_ring 131,072 (NZSLOT 4 x 32 KiB), g_pf 32,768, g_hdr 32,768 (16 handles x 2048), g_zctx 8,168 |
| dc_ps2hw.c | 140,504 | hw10 65,536 (EE 0x1000xxxx shadow), dc_vumem 65,536 (0x1100xxxx), gspriv 8,192 |
| dc_disc.c | 51,428 | g_bounce 32,768, g_cd 16,384 (8-sector cache), pvd 2,048 |
| KOS cache.h `arch_dcache_purge_all` static buffer | 49,152 | 16 KiB **per translation unit**: dc_ps2k_sys.c, dc_ps2libc.c, KOS snd_stream.c (+1 more once src/dma/dc_dma.c is linked) |
| dc_rpc_mc.c | 47,848 | P[2] 45,352 (mcc_t card state per port), queue 2,184 |
| vmu/vmu_util.c | 32,768 | head 16,384 + prev 16,384 (LZ hash tables, used only while saving) |
| dc_vu1.c | 23,004 | dc_vu1 17,024 (VU1 regs + 16 KiB data memory), seg_at 4,096 |
| dc_rna.c | 21,604 | rmt 17,536 (32 x 548 B), pk 2,176, obj 1,024 |
| dc_psmem.c | 20,496 | spr 16,384 (EE scratchpad), text_page_data 4,096 |
| dc_ps2k_thread.c / dc_ps2k_intc.c | 9,516 / 5,660 | thr, sema / handler pools, alarms |
| rest (KOS + small) | ~30,000 | |

**High-water marks.** No log has high-water marks for these buffers.
- GS-PVR prints only the last frame's list entries, and gameplay does not render yet.
- dc_adx does not stream music in the boot logs.
- ADXF and dc_disc print totals, not peak occupancy.

So the ring proposals below come from sizing arithmetic. They need one instrumented gameplay run (peak counters)
before anyone applies them.

| # | proposal (owner applies) | saves | basis / risk |
|---|---|---:|---|
| 1 | One out-of-line `dcache_purge_all` helper (single static buffer) for dc_ps2k_sys.c, dc_ps2libc.c and src/dma/dc_dma.c instead of the inline KOS one | 16 KiB now, 32 KiB with dc_dma | Same code, one copy. The address-array variant (no buffer) needs a hardware check of write-back |
| 2 | dc_ps2hw.c: back the EE register page with a compact table (only timer, IPU, GIF, VIF, DMAC channel, INTC blocks; <= 0x200 B per 1 KiB quarter-page) instead of 64 KiB | ~32 KiB | All accesses already go through R10()/dc_hw_r32 |
| 3 | dc_ps2hw.c: dc_vumem has 24 KiB of holes (0x11001000-0x11003FFF and 0x11005000-0x11007FFF). Its VU1 data window 0x1100C000-0x1100FFFF duplicates `dc_vu1.mem`: an EE write there is **not seen by the VU1 programs** (correctness issue). Alias that window to dc_vu1.mem | 24 + 16 KiB | Fixes the incoherence |
| 4 | dc_ps2hw.c: gspriv 8 KiB shadow for ~20 GS privileged registers | ~7.9 KiB | |
| 5 | dc_adx.c: RING_FR 4096 -> 2048 (1.5 s of 44.1 kHz stereo instead of 3 s; a refill is 910 frames). g_ring_idx u32 -> u16 | 72 + 12 KiB | Needs a measured worst-case gap between refills during a page-in burst |
| 6 | cri_adxf_dc.c: NZSLOT 4 -> 2 (64 KiB ahead of the inflater) | 64 KiB | Needs the ADXF line's "disc wait" under load. Inflate is far faster than the 33 ms page-in |
| 7 | vmu_util.c: allocate head/prev only while saving (malloc/free) | 32 KiB steady state | Save is rare. It must not run while the heap is exhausted |
| 8 | dc_rpc_mc.c: allocate port B's mcc_t on attach | 22.7 KiB | Most setups have one VMU |
| 9 | dc_disc.c: g_bounce 16 -> 8 sectors (P0-direct DMA handles aligned transfers) | 16 KiB | More DMA commands for unaligned reads only |
| 10 | dc_gs_pvr.c: add a per-frame peak counter for op/pt/tr and size the lists to peak + 25 % once gameplay renders. pt was 0 in every log | up to ~150 KiB | Overflow drops primitives (counted as `ovf`) |

Total for 1-9: about 330 KiB without changing behaviour, plus #10 once measured.

**Patch for 1, 2, 4 and 9: `src/mem/bss_trim.patch` (2026-12-08). Not applied; the lead integrates it.**
- Measured saving is 114,324 B of .bss (97,940 B in a link without src/dma/dc_dma.c):
  - 1: 16,384 B (dc_ps2libc) + 16,384 B (dc_dma);
  - 2 + 4: 65,172 B, more than estimated, because only 30 blocks of 256 B hold EE registers;
  - 9: 16,384 B.
  Code grows by 1.3 KiB.
- The patch header gives the neutrality evidence:
  - -Wall -Werror builds;
  - `tests/mem/bss_trim_check.py`: every EE and GS-privileged address the port names or the game binary forms is backed, and the map is injective;
  - viftest and dmatest outputs are identical to the unpatched sources;
  - coldtest is 14/14 with the same page-in numbers through the smaller bounce buffer.
- Hand-offs: proposal 3 (vumem coherence) goes to the VU1 agent. Proposals 7 and 8 go to the VMU owner.

## 11. PS2 layout for heaps 0-10, TEMP takes the remainder (2026-12-08)

**Rule** (lead b6 finding, kept here). Heaps 0-10 keep their PS2 base and size in every config. Only TEMP (heap 11,
the last one) may differ. Objects outlive config switches and keep pointers into the old layout, and the original
code frees them later. So `fit()` scaling (proportional or DEV) is ruled out. The savings must come from resident
code/data, and from heap pages that are never touched.

### 11.1 The release after the switch (0xD3BAD8): original order, main thread

- **What the object is.** func_000FE1A0 (ctor) / func_000FD0C0 (dtor) / func_000FD190 (reset) manage a 0x2C-byte
  loaded-file holder:
  - func_000FD610 polls the async load (func_000D4EC0, request id at +0x28) and checks the 4-byte magic.
  - func_000FD750 parses the file. It allocates +0x20 = `new[]` of sub-holders (element dtor FD0C0) and sets
    +0x24 = owns.
  - FD190 releases p4 / p8 (func_000D6700), then the array (__destroy_new_array 0x539630).
- **Who releases.** The mode objects hold these holders in a `boost::shared_ptr<std::map<std::string, holder>>`:
  - control block vtable 0x84A660 = sp_counted_impl_p<map<string,…>>, built at 0x215E40 (MTitle), 0x40D3B0
    (MLoad), 0x33ED40 (MAdventure), 0x481080 / 0x4828A0 (MSaveMain / MAutoSave);
  - dispose F12E0 → map dtor EA000 → FD0C0 per value → FD190.
  - Holders that are re-used for a new load are reset through FD190 directly (StartupDump_UpdateLoad,
    func_00462610, the FD610 error path).
- **Order.** Every mode init (`*_vfunc00`) calls func_000D61D0(cfg) first and only then builds its resources. The
  previous mode's map goes away when its last reference drops, which is after that call. So a config-0 array
  released after the switch to config 1 is the original sequence. It is not a DC reordering.
- **Thread (measured).** COLD=1 build, b5 objects, PS2 layout, RAM32 (`tests/mem/fd190_probe.c`, ld
  `--wrap=func_000FD190`). Every array release ran on the EE main thread (KOS `[kernel]`); none ran on a loader,
  RPC or sound thread:
  - before `DC heapcfg 1`: four config-0 TEMP_SMALL arrays (holders 0xCAF6C8 STATIC via func_00462610, 0x87F808
    .bss via StartupDump_UpdateLoad, two element dtors);
  - after the switch, through field 924 (runs 4 and 5): one release (STATIC holder 0xB0E5D4 via func_00482370,
    autosave; array 0x1277C10 in config-1 TEMP_SMALL).
  - The b6 address 0xD3BAD8 was not released in this b5 run before field 924. Its STATIC address can differ between
    snapshots. The probe logs every owned-array release, with the heap that holds the array now, and the thread.
    A later run on the b6 objects names the 0xD3BAD8 caller directly.
- **On PS2** the stale array lies in the still-empty AREA1 (config 1), so its header and elements are intact when
  FD190 walks them. This is a latent bug in the original code that is benign only with the original layout.
  Keeping heaps 0-10 at their PS2 positions reproduces the PS2 outcome exactly.

### 11.2 Fixed heaps 0-10 per config (PS2 table 0x753F90; -1 = keep, counted at the config-0 size)

| config | selected by | heaps 0-10 |
|---|---|---:|
| 0 | boot (func_000D6080) | 0x69CC00 = 6.61 MiB |
| 1 | MTitle, MLoad, MSaveMain, MAutoSave, MTestHavok, ModeSonicMotionViewer, some MActionSonic stages | 0xA60800 = 10.38 MiB |
| 2, 3, 4, 5, 9, 10, 11 | MActionSonic (by stage id) | 0x969000 - 0xC09400 = 9.4 - 12.0 MiB |
| **6** | **MAdventure** | **0xF65580 = 15.40 MiB** (AREA1 0x4B0000, AREA4 0x2EE000, TEMP_SMALL 0x2D5000) |
| 7 | MMovie, MCredit | 0x6E6A00 = 6.90 MiB |
| 8 | no mode init in the decomp | 0x5CFD80 |

The PS2 heap ends at EndOfHeap 0x01F30000 (crt0: SetupThread(stack −1, size 0xD0000), SetupHeap(_end, −1)). The
game's sbrk then gets a block of 0x157FF80 = 22.5 MB. TEMP on PS2 is therefore 0xEE3380 (15.6 MB) in config 0,
0xB1F780 (11.6 MB) in config 1, and 0x61AA00 (6.4 MB) in config 6.

### 11.3 TEMP remainder with COLD=1 (measured, section 6 runs; emulator)

| build | heap block | config 0 TEMP | config 1 TEMP |
|---|---:|---:|---:|
| b5 lead, RAM32 (static UTLB, all code resident) | — | — | 0x30F780 (3.06 MiB), exhausted at field ~1552 |
| COLD=1, RAM32, 24 frames (run 5) | 0x157FF80 = the PS2 block | 0xEE3380 | **0xB1F780** (11.6 MiB = PS2), not exhausted |
| COLD=1, stock 16 MiB, 16 frames (run 6) | 0x6CFF80 (6.81 MiB) | 0x33380 with the PS2 sizes (< the 0.875 MB boot peak) | **−0x390880**: heaps 0-10 alone exceed the block by 3.74 MB |

- On RAM32 the PS2 layout fits completely: heaps 0-10 at their PS2 positions and TEMP at its PS2 size. The TEMP
  budget stop is gone. Measured TEMP use in config 1 by field 924: at least 0x018B3380 − 0x01407200 = 4.75 MB.
- On stock 16 MiB, with physical backing, the PS2 layout cannot fit:
  - config 1 needs 10.38 MiB of fixed heaps plus ≥ 4.75 MB of TEMP;
  - config 6 (MAdventure) needs 15.4 MiB of fixed heaps alone.
  - Code residency (COLD=1) is already in these numbers. The rest of the resident image is listed in section 4.
- Where stock 16 MiB goes in run 6:
  - ELF image to `_end`: 3,916,416 B (with the 64 KiB system area; .text 2.25 MB = platform + hot boot-final +
    pinned);
  - cold frames: 1 MiB;
  - KOS early allocations: ~0.17 MB;
  - PS2 data window: 4 MiB, of which 1 MiB is reclaimed as heap page 0;
  - KOS reserve: 1 MiB;
  - the rest is the heap: 6.5 MiB, plus the 0x59680 window tail above `_end`, = 6.81 MiB.

### 11.4 Heap pages actually touched (heapscan, run 5)

`DC_COLD_REPORT` builds count the 64 KiB pages of the block that hold a non-zero word, now and at any sample
("ever"). This is a lower bound for written pages: a page written only with zeros does not count. Per heap in the
config-1 layout, as now / ever / spanned:

| point | pages ever non-zero | never touched |
|---|---:|---:|
| config 0, TEMP loads | 54 of 345 (3,456 KiB) | 291 |
| config 1, autosave (field 924) | **143 of 345 (9,152 KiB)** | 202 (12.6 MB) |

- Config 1 detail: STATIC 30/70; TEMP_SMALL 14/29; TEMP 59/179.
- PLAYER 9/12, PARTICLE 9/16, AREA1 14/14 and AREA2 9/14 are stale config-0 TEMP / TEMP_SMALL data under the new
  layout. That data must persist (11.1).
- **No heap range is unused at every config switch in a way a static layout could exploit.** The ranges that are
  empty in config 1 (PLAYER - AREA3) carry config-0 data that the original code still reads. AREA4 / HSM / MESSAGE
  are 0x400 - 0x10000.

### 11.5 Plan: virtual PS2 block, physical pages on first touch

The only layout that is both PS2-exact and fits 16 MiB is a virtual one:

1. **Map the whole PS2 block virtually.** Map [0x009A6980, 0x01F30000) at the original addresses, in all 3 views,
   as a new dc_vmem region kind ANON:
   - RW;
   - a 64 KiB frame is zero-filled in the miss handler on first touch;
   - frames are never evicted (no backing store);
   - out of frames is FATAL with the address.

   dc_heapcfg `fit()` becomes a no-op: every config keeps the PS2 sizes, TEMP included.
2. **Physical need = pages touched.** So far that is ≥ 9.15 MB by the autosave in config 1. Gameplay (config 6
   AREA1 4.7 MB, PLAYER, PARTICLE) adds to it. The stock pool after code and data is the 6.81 MiB block of run 6, 2.0 MB short of what was touched by field 924.
3. **Requirements.**
   - The zero fill runs in the miss handler. It does not block, so it is safe with SR.IMASK set. SR.BL = 1 resets on
     any TLB miss, the same as DIRECT today.
   - DMA engines bypass the MMU. `dc_vm_phys` must back an untouched page before it returns its physical address.
     `dc_dma_phys` callers already split transfers per contiguous run.
   - UTLB reach drops from 1 MiB to 64 KiB pages: 4 MiB of heap per full UTLB. Measure the miss rate. Promote
     densely touched 1 MiB ranges to 1 MiB frames where 16 contiguous frames exist.
   - **Never release a touched page.** 11.1 shows stale data is read after a switch.
4. **Gate.** Before any heap-backing change, a gameplay run must measure the "ever" pages. If the union stays above
   the stock pool, the remaining levers are:
   - the texture payload in TEMP file buffers (section 3, 21-34%), moved to VRAM by a build-time repack;
   - bss_trim (−114 KB, section 10).

## 12. COLD.BIN as DEFLATE pages ('DCC1', 2026-12-08)

The dist image is 2.46 MB over the 700 MB cap (BUILD_PERF.md "After b10" levers). COLD.BIN is the plain .cold
image: 10.4 MB in b10, 11.08 MB in the b5-game + b10-platform test link.

**Format** (`src/mem/tools/coldpack.py`, which also documents it):
- One 2048-byte header sector: `DCC1`, version, page size 64 KiB, page count, image bytes, then a table of
  {offset, length | stored flag} per page.
- Each 64 KiB page is independent raw DEFLATE, in the dialect of `src/platform/dc_inflate.c` (the DCZ1 decoder;
  no new decoder).
- Pages are packed back to back, but a compressed page never spans more than 32 sectors
  (offset % 2048 + length ≤ 64 KiB).
- A page is stored as-is when DEFLATE is not smaller or the bound fails. A stored page starts on a sector and is
  read straight into the frame.
- Encoder: per page, the smaller of zlib -9 and 7-Zip -mx9 DEFLATE. Every page is round-tripped before it is
  written, and the whole file is re-read with the reference reader.

**Size** (the test link's .cold, 169 pages):

| Encoder | COLD.BIN | vs plain |
|---|---|---|
| plain image | 11,075,584 B (5,408 sectors) | – |
| zlib -9 only | 6,502,400 B | −4.57 MB |
| auto (7z won all 169 pages) | **6,414,336 B (3,132 sectors)** | **−4.66 MB (57.9%)**, 0 stored |

- A page-in reads 19.5 sectors on average instead of 32 (−39%).
- Packer time: about 14 s for 169 pages (2 jobs, 7z per page).

**Reader** (v1: `src/mem/cold_deflate.patch`; v2 with the optional chained reads below: `src/mem/cold_dcc1_overlap.patch`, which also carries the Makefile hunk and supersedes both earlier patches):
- `dc_cold_init` reads the header and table. A size mismatch with the linked .cold is an error, which catches a
  stale COLD.BIN. A file without `DCC1` is taken as the plain image, as before.
- A compressed page-in reads its sectors into a 64 KiB bounce buffer and inflates with `dc_inflate_ex` into the
  frame. One bounce buffer and one inflate context are shared, under a mutex.
- The bounce buffer and context (72 KiB) are allocated in `dc_cold_prealloc`, before the PS2 heap is sized. They
  are freed again when the file is a plain image.

**Tests:**
- `tests/mem/test_coldpack.py`: 23/23 on the host.
  - Synthetic images (compressible, incompressible, partial last page, 1 byte, the sector bound) are checked with
    both the Python reader and the port's own decoder (`tests/mem/coldpack_host.c` compiles
    `src/platform/dc_inflate.c`).
  - The real ELF's .cold section equals `sh-elf-objcopy -j .cold`, and all 169 pages inflate identically.
- `coldtest` (plain): 14/14.
- `coldtest_z` (DCC1): 14/14. Its page-ins take 15.7 ms each against 33.7 ms plain, but those test pages are
  mostly zeros (1 sector each).
- `vmtest`: 18/18.
- Emulator inflate of a test page: 2.6 ms.

**A/B game boot** (FULLMMU, RAM32, b5 game + b10 platform + htop_guard.patch, 16 frames):
- Both boots use one ELF; the executable without .cold is byte-identical between them. Only COLD.BIN differs:
  plain in `build-mem/run_cz_raw`, DCC1 in `build-mem/run_cz_dcc1`.
- The disc is 2,276 sectors smaller with DCC1.

Both boots fault at the same point: pc = 0x10, with the same trace and registers. dc_vmem counters at the fault
are identical: 24 thread page-ins, 8 evictions, 60 resident reloads. KOS heap use is +73 KiB (bounce buffer and
context). Page-in costs, emulator numbers:

| COLD.BIN | Sectors per page-in | Read | Inflate | Fill per page-in |
|---|---|---|---|---|
| plain (7 page-ins) | 32 | 36.1 ms | – | **36.1 ms** |
| DCC1 (first 7) | 19.7 | 29.7 ms | 21.4 ms | 51.2 ms |
| DCC1 (all 24) | 19.2 | 27.8 ms | 21.7 ms (about 3 MB/s) | **49.5 ms** |

In the emulator, inflating costs more than the sectors save: 8.3 ms less reading, 21.7 ms more inflating, so a
page-in takes +13.4 ms (+37%). The size saving is unaffected.

- **Sector-aligned pages do not help.** They save at most one sector per page and cost 0.16 MB.
- **A faster DEFLATE level does not help either.** Inflate speed depends on the decoder, not the encoder level.
- **Overlapped read + inflate, measured (reader v2, `src/mem/cold_dcc1_overlap.patch`).**
  - A compressed page is read as a chain of `chunk`-sector requests into the bounce buffer. The first goes to the
    front of the dc_disc queue; each request's `done()` (reader thread) submits the next at the front, so the
    chain has no gap. `dc_inflate_ex` starts with no input, and its refill waits for each request in turn.
  - The chunk is the reader default (`DC_COLD_CHUNK`) or header word 6 (`coldpack.py --chunk N`), so one ELF can
    be measured with several discs.

**Overlap A/B** (2026-12-08, emulator numbers; FULLMMU, RAM32, 16 frames; one ELF `build-mem/cz2/` = b5 game +
the VMU agent's two volatile-stack-arg objects (the set run_vol2 booted) + reader v2; discs differ only in
COLD.BIN; runs `build-mem/run_cz2_<variant>`). Equal set: the first 9 page-ins (the same 9 pages in every run;
raw and chunk 8 stop there, see below):

| COLD.BIN | Requests (9 page-ins) | Fill per page-in | Disc wait | Inflate (not hidden) |
|---|---:|---:|---:|---:|
| plain | 9 | **39.1 ms** | 39.1 ms | – |
| DCC1, chunk 32 (one command, no overlap) | 9 | **49.5 ms** | 28.2 ms | 21.3 ms |
| DCC1, chunk 8 | 26 | 54.1 ms | 33.1 ms | 21.0 ms |
| DCC1, chunk 4 | 45 | 83.3 ms | 62.4 ms | 20.9 ms |
| DCC1, chunk 2 | 88 | 162.2 ms | 141.3 ms | 20.9 ms |

Full 60 s runs (28 page-ins, 12 evictions, 97 resident reloads, 0 corrupt, the same counters in every run):
chunk 32 53.1 ms, chunk 4 84.7 ms, chunk 2 163.8 ms per page-in.

- **The chained overlap loses at every chunk size.** The emulator charges about 12-14 ms per GD-ROM command
  (the fit over the five rows: ~12 ms per command + ~0.85 ms per sector). The inflate it can hide is ~21 ms per
  page, but chunk 8 already adds 1.9 commands per page. Chunk 32 (a single command) stays the best DCC1 variant,
  equal to reader v1 (49.5 ms, earlier table).
- **Default chunk: 32** (one command per page). The chain code stays: a disc packed with `--chunk N` turns it on
  without a rebuild, for a hardware check, where sequential commands hit the drive's read-ahead.
- **Parked (needs hardware, see the list below): a real overlap without extra commands:** one command per page, and the inflate follows the G1 DMA
  progress (SB_GDSTARD 0xA05F74F4 inside the bounce buffer's physical range; invalidate each newly landed span
  before reading it). Expected cost ≈ command latency + max(transfer, inflate) ≈ 12 + 21 ≈ 33-35 ms < plain
  39 ms. It needs flycast to advance the G1 DMA registers during a transfer (unverified) and nothing from
  dc_disc.c beyond "the BUSY request's buffer".
- **The size goal does not need every page compressed.** The dist is 1.77 MB over the cap. Compressing only the
  best-saving pages (stored pages are read straight into the frame, plain speed) saves 2.0 MB with 61 of 169
  pages, 2.5 MB with 80, 3.0 MB with 99 (from the chunk-32 COLD.BIN table). With 61 pages compressed, an average
  page-in costs about +3.8 ms instead of +10.4 ms (if page-ins hit pages evenly); a page-in profile could steer
  the hot pages to the stored set. Needs a `coldpack.py --target-saving` option (not written).
- **New fault, not caused by the reader:** raw and chunk 8 stopped at field ~818 with a paged fault with interrupts
  masked on the main thread. Root cause and fix: section 13 (DI/EI state leaked across threads).

## 13. "Paged fault with interrupts masked": DI/EI state leaked across threads (2026-12-08)

**Symptom** (section 12 A/B, raw and chunk 8 boots, field ~818): `dc_vmem: FATAL paged fault with interrupts masked
(SR.IMASK), no sync fill: va 4078dea8 pc 4078dea8 pr 8c08728c sr 400000f0 thread '[kernel]'`. The hot
func_00509280 (unpinned; texture/material compare, 9 game callers, none of them pinned or masked in pinned.py's
analysis) calls the cold func_00509E00 on the main thread with SR.IMASK = 15. It is fatal only when that page is not
resident, so it hits COLD boots at random.

**Root cause: a port path, not a masked section of the original.** `dc_ps2kernel.c` emulated EIE with ONE global
flag and ONE saved SR mask, while on the EE (and for a KOS thread's SR) the interrupt-enable state is per thread:
1. thread M executes DI (global EIE = 0, M's SR masked) and blocks inside it in a kernel service (SignalSema /
   WaitSema reschedule through a KOS semaphore);
2. thread B runs: its DI is a no-op (EIE already 0), so B's "critical section" is not masked at all; its EI sets
   EIE = 1 and restores M's saved mask in B;
3. M resumes with its own saved SR, still masked, while EIE = 1: M's EI is a no-op, and every later DI/EI pair
   saves and restores the masked state. M stays masked for good: no pre-emption, and the next cold page-in on M
   is fatal.

**Fix** (`src/mem/ps2_eie_per_thread.patch`, lead file dc_ps2kernel.c): EIE is read from the current SR.IMASK; DI
masks, EI unmasks (`irq_disable()` / `irq_enable()`); no global state. DI twice + EI once = enabled, as on the EE.

**Test** `tests/mem/eitest.c` (`make -C tests/mem build-mem/eitest.elf build-mem/eitest_old.elf`; no FULLMMU): the
scenario above with the real dc_ps2kernel.c. Tree copy (`eitest_old`): 5 FAIL, among them "M after EI: eie 1
masked 1 (masked for good)" and "B's DI did not mask B". Patched (`eitest`): 11/11 PASS.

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
