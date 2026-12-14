# Fitting the game into the stock 16 MiB Dreamcast

Owner: memory-fit workstream (src/mem/**, tests/mem/**, build-mem/). The heap config tables are in docs/MEMORY_HEAPS.md
(lead). **Status 2026-12-10:** stock 16 MiB only. Sections 1-15 are historical evidence, measured in the since-removed
RAM32 dev mode (the RAM32 commands in them no longer work: `RAM32=1` / `--ram32` are hard errors). The current design and
state are sections 16-19 (ANON paging: 19.3) and docs/ROADMAP_30FPS.md. All timings are **emulator numbers** (flycast, framebuffer emulation on); see the hardware list at the end.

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
     - The pre-patch guard reproduced the b10 numbers exactly: bottom intrusion 196600, untouched 4. (The patch is
       integrated; since 2026-12-13 `make -C tests/mem build-mem/htoptest.elf` tests the tree's guard.)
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

**b18 refresh (2026-12-08): the tree's list is stale.** src/mem/pinned.txt is still the b5 output (05:13), and
the lead's b18 cold.ld uses it.
- pinned.py on the b18 ELF: 14 roots (11 linked), 796 linked functions, 419,244 B.
- Of the 1,200 b5 names, only 762 are b18 functions; the other 438 are gone or renamed, so they pin nothing.
- **53 functions pinned by the b18 analysis are missing from the tree list** (5 intc, 48 literal; 8,250 B).
  30 of them are cold in the lead's b18 link. One of the 30 is the intc-reachable func_0067B548 (at 0x40058340):
  it is a real miss, because a page-in from an interrupt handler is fatal. The other 29 are "literal".
- **The literal supplement was link-dependent (root cause of most "literal" pins with COLD=1).** It took every
  aligned word in a pinned function that equals some game function's entry. .cold starts at 0x40000000 = 2.0f,
  so float constants (2.0-4.0) and instruction pairs (high halfword 0x40xx = shll/shlr/lds...) match whatever
  cold function sits at that address in this link. Example: _NNMotionObject_vfunc03 at 0x40000000 is "pinned".
  Run on my b18 link with the union list, it flagged 12 different cold functions (26,788 B) at 0x40000000+.
  - Consequences: spurious pins, which only cost RAM. But also a gate that cannot converge: each relink moves
    other functions under the float constants.
  - Fix: with relocations in the ELF (`-Wl,--emit-relocs`), the supplement follows only the R_SH_DIR32 targets
    that are function starts (game entries or .cold functions, so a wrapper's `__real_X` is covered as well).
    Without relocations it falls back to the old scan and prints a warning.
- **--wrap gap, fixed in pinned.py.** game_funcs maps a wrapped function's PS2 address to the platform's
  `__wrap_X`, which calls the translated original `X` through `__real_X`. `X` is not a game_funcs entry, so
  neither the mapping nor the literal supplement reached it. pinned.py now pins `X` with its pinned wrapper
  (`wrapped`): 4 functions (ADXT_Stop 0x6AB8B8, 0x6AB9A8, 0x6AC710, 0x6AD750; 916 B). These are cold in b18
  builds that use a fresh list without the fix.
- 19 b5-pinned functions are still linked but no longer reached (15 were intc in b5; most are CRI 0x6A-0x6C).
  They are kept until that is explained; they cost 3.8 KB.
- **Candidate list `build-mem/pinned_b18.txt`, 815 functions**: the b18 analysis with the wrap fix, plus those
  19. It is the set the b18 cold-game boots in section 12 ran with (`build-mem/pinned_union.txt`, the same
  functions).

**Root fix: the build checks every link against its own analysis** (`src/mem/pinned_gate.patch`, 21 Makefile lines
on top of the applied cold_build.patch; regenerate against the tree with `sh build-mem/mk_cold_patch.sh`).
- `pinned.py --cache FILE` stores the link-independent PS2 closure. The key is pinned.py itself, the inventory,
  the original binary and the set of linked PS2 functions. On a key hit, the link mapping alone takes 1 s; a miss
  costs 26 s unloaded (77-91 s under a lead build).
- `pinned.py --verify`: every function the link's own analysis pins must lie outside .cold.
  - On a miss it rewrites the list the link used with the link's set and exits 3.
  - The recipe then regenerates cold.ld and relinks once. The set depends only on the objects, so this converges.
  - A second miss fails the build and removes the ELF.
  - build/pinned.txt is seeded from src/mem/pinned.txt; the link's analysis owns it from then on.
- The COLD=1 link keeps its relocations (`-Wl,--emit-relocs`). They are non-alloc sections, so they are not in
  1ST_READ.BIN or COLD.BIN. This makes the literal supplement a function of the objects alone.
- Checked on the real links:
  - the lead's b18 ELF with the b5 list, word scan: exit 3, 30 functions / 4,758 B in .cold (29 of them are
    "literal" matches, see above);
  - the snapshot ELF, analysis with and without the cache: the same list and report, byte for byte.
- The recipe logic (consistent, stale once, stale twice, tool error) was tested with stub commands:
  rc 0 / relink + rc 0 / rc 2 with no ELF / rc 2 with no ELF.
- Real link with the recipe (`build-mem/gate_run.sh`, b18 snapshot objects, `--emit-relocs`, seed = tree
  src/mem/pinned.txt with the interim func_0067B548, 2026-12-08 17:09): check 1 "verify OK: all 746 functions
  resident", exit 0. That is convergence on the first link. On success the check leaves the list untouched, so
  it stays the 1,201-entry seed: the 746 functions the link needs, plus 455 that stay resident without being
  needed. A stale check rewrites the list with exactly the needed set. The check takes 60 s on a cache miss and
  8.1 s on a hit (mostly reading the relocations of the 41 MB ELF).
- Stale seed on the real link (same set; seed = the b18 pinned.txt, 1,200 entries without func_0067B548;
  2026-12-08 19:30, emulator machine under load):
  - check 1: STALE, 1 function in .cold (`_func_0067B548`, intc, 76 B), exit 3;
  - coldsplit + link 2 with the derived 746-function list (resident hot 1,485,796 -> 1,483,832 B);
  - check 2: "verify OK: all 746 functions resident", exit 0;
  - 1,293 s in total: link 1 529 s, check 7 s, link 2 + check 754 s.
- **Seed trim, measured (b19 report link, 2026-12-08): no gain, not adopted for margin.**
  - The 1,201-name seed has 742 names in the link's needed set; 746 needed = those 742 + 4 platform
    `___wrap_` names, which are resident anyway. That leaves 459 extras.
  - 438 extras are not symbols of the b19 link (b5-era names): they pin nothing (0 B).
  - 21 are linked (4,552 B). 9 of them are in hot.txt, so the most a trim could save is 12 functions, 2,040 B.
  - Interrupt-root check (`build-mem/pintrim/pintrim.py`, table `build-mem/pintrim/extra21.tsv`). It uses a graph
    more conservative than pinned.py's:
    - every struct-field and vtable-slot call resolves against all modules;
    - functions stored near the unresolved registration loads are roots;
    - address-taken ancestors are listed per function.
  - Result: 19 of the 21 are reachable from an interrupt root. Example: 0x65B7B0 (sc+0x12) -> 0x583380 ->
    0x6474C0 -> vslot +4C -> CRI 0x6A2E88.
  - func_00557330 runs (it is in hot.txt) but has no caller visible in the MIPS code. func_00840000 lies outside
    the analysed text. Neither can be cleared.
  - So all 21 stay pinned. A hygiene patch dropping only the 438 unlinked names was declined (0 B gain; the names can
    return once the overlay link pulls in more code, and their interrupt reachability was never re-proven).
    The full seed stays.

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
- **Thread (measured).** COLD=1 build, b5 objects, PS2 layout, RAM32 (a printf `--wrap=func_000FD190` probe, removed
  2026-12-13 with the RAM32 era). Every array release ran on the EE main thread (KOS `[kernel]`); none ran on a loader,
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

## 12. COLD.BIN as DEFLATE pages ('DCC1', 2026-12-08): REMOVED 2026-12-10

DCC1 (deflate pages, partial packing by temperature, overlapped read + inflate, `coldpack.py --target-saving`,
`COLD_SAVING`) was superseded: **COLD.BIN is now the raw .cold image and the inflate path is deleted** (b48). The
1 GiB GDI cap removed the size pressure that motivated it, and the page-in cost mattered more. Evidence kept from the
2026-12-08 emulator A/B (FULLMMU, RAM32 dev mode then, 16 frames): a plain 64 KiB page-in took 33.7 ms, DCC1 15.7 ms in
the isolated test but 49.5 ms in the game boot (chunk 32, one command; smaller chunks were worse: chunk 8 54.1 ms,
chunk 2 162.2 ms) because inflate (about 21 ms per page) is not hidden by the 12-14 ms GD-ROM command cost in flycast.
Partial packing (3.5 MB budget) cost +13.9 ms (+37 %) per boot page-in. The related fault found by those runs
(paged fault with interrupts masked) is section 13.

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

**Test** `tests/mem/eitest.c` (`make -C tests/mem build-mem/eitest_old.elf`, the tree's dc_ps2kernel.c; no FULLMMU):
the scenario above with the real dc_ps2kernel.c. Pre-patch tree: 5 FAIL, among them "M after EI: eie 1 masked 1
(masked for good)" and "B's DI did not mask B". Patched: 11/11 PASS. The patch is integrated; eitest_old does not
link until eitest.c stubs dc_ee_run_k, dc_ee_run_di, dc_ps2k_pending, dc_ps2k_thread_poll.

**In-game evidence** (cz4, 2026-12-08: the b15 cold-game link with the OLD global-EIE dc_ps2kernel.c plus a
logger, `build-mem/cz4/dc_ps2kernel_diag.c`; plain COLD.BIN, FULLMMU, RAM32; emulator numbers). Boot 1 stopped at
field 592 with the same FATAL (`va 4004ec24`, a cold destructor, called from the hot stub func_000EA070,
thread '[kernel]'). Just before it the logger printed 3 × "EI is a no-op but this thread IS masked", all on
'[kernel]': the first right after "libpad: pad port is already open" (caller func_006624F0), then twice from
func_006989F8. There were 0 "DI is a no-op on an unmasked thread" events, so the leak is the B-side EI clearing
the global flag while M was blocked inside its DI section (step 2 above), not a nested DI. The b18 boots below
(the fix in the tree) are the check that it is gone.

## 14. What still needs RAM32: census at the farthest boot point (2026-12-08, b18 objects; emulator)

**Run.** `sh build-mem/mc_run.sh`: one diagnostic link (`build-mem/mc.mk`) and one RAM32 FULLMMU boot of 3600 fields
(60 s, pre-title config 1; b18 does not get past attract without movies). The link is the gate_run.sh set: b18
snapshot game objects, platform objects from the tree, plain COLD.BIN, 16 frames. It adds two probes:
- `build-mem/mc/dc_mcensus.c`: `--wrap` of malloc / free / calloc / realloc / memalign / aligned_alloc. It tracks
  live KOS blocks by caller and scans which pages of the PS2 window and heap are non-zero, at 4 KiB and 64 KiB
  (`build-mem/mc/mreport.py` resolves callers).
- `tests/mem/cov.c` with `COV_REARM_MS=40000`: covpatch arms the 3,207 resident non-pinned hot game functions
  (src/mem/hot.txt minus the pinned list, 1,034,124 B). At 43.1 s every hit function is re-armed, so the hits after
  that are the functions the later loop still executes (`build-mem/mc/covphase.py`).
- Correction applied below: aligned_alloc tail-calls memalign, so the first run counted its blocks twice; the
  duplicate line, 417,560 B, is dropped. dc_mcensus.c is fixed for the next run.

**Physical RAM at that point, stock 16 MiB = 16,384 KiB.**

| item | KiB | source |
|---|---:|---|
| system area + KOS main stack | 128 | |
| ELF image to `_end` | 3,774 | .text 2,127: platform + KOS + libs 676, game resident 1,451 (boot-coverage hot 1,138, pinned-only 271, other 42); .rodata/.eh_frame 424; .data 146 (`sndfi_img` 130); .bss 1,070 |
| cold frames | 1,024 | 16 x 64 KiB |
| KOS heap, platform | 1,346 | census, table below |
| PS2 window data + bss | 1,856 | 64 KiB pages 0x700000-0x8D0000. data: 354 of 371 4 KiB pages non-zero. bss: 52 of 93 |
| PS2 window overlay regions | 0 | 0x8CEA00-0x9A6980 (872 KiB): **0 of 218 pages touched** |
| PS2 heap, pages touched | 11,136 | 174 of 345 64 KiB pages at 60 s. At 4 KiB granularity: 9,804 KiB at 20 s, against 10,816 at 64 KiB |
| **total with a demand-backed heap and window** | **19,264** | **2,880 KiB over stock** |
| today's design (physical PS2 block, 1 MiB aligned) | 31,040 | heap block alone 21,696 KiB |

**KOS heap by caller** (1,378,524 B live at 20 s; the later WD lines show no growth up to 60 s):

| caller | KiB | what |
|---|---:|---|
| dc_ps2k_thread (StartThread) | 320 | 5 EE thread stacks: 4 x the PS2 size, clamped to [64 KiB, 512 KiB] |
| KOS thd_create_ex | 328 | 13 thread stacks 304, plus 21 kthread_t 24 |
| sndf.c heap_ptr | 256 | IOP-heap staging windows for SE bank wave data (sceSifAllocIopHeap range) |
| iop_env.c IMP_sysmem_4 | 200 | SNDFI IRX AllocSysMemory |
| dc_mips_rt mips_resolve | 96 | MIPS -> SH-4 address table |
| fs_iso9660_init | 64 | KOS ISO9660 cache |
| cri_adxf_dc | 37 | AFS sector table (sized by the real table) |
| maple, eh_alloc pool, IOP threads, sndfi, pty, stdio | 45 | |

Transient peaks, all before the PS2 heap is sized: main.c 400 KiB (dev self-test, not in RELEASE),
dc_disc_read_file_z 136 KiB, dc_cold_prealloc 72 KiB.

**VRAM/AICA staging in main RAM** (static, b18 `nm -S`):
- PVR: `ta_pool` 176 KiB, `views` 28.5 KiB, `upl` 24.8 KiB.
- ADX: dc_adx.c rings 256 KiB (`g_ring` 144, `g_pcm` 64, `g_rd` 32, `g_ring_idx` 16). **Only src/showcase.c calls
  dc_adx**, and that is the dev path.
- File streaming: cri_adxf rings 224 KiB.
- AICA: aica_sd `wv` 64 KiB.
- IOP image: `sndfi_img` 130 KiB (.data).
- Plus the 456 KiB of IOP heap above.
- Total about 1.4 MiB.

**Code phases (coverage re-arm).**
- Before 43 s: 3,120 of the 3,207 armed functions ran (1,026,712 B).
- After 43 s: 420 ran (112,460 B).
- 914,252 B of resident non-pinned hot code ran only during the boot.
- 87 functions (7 KB) never ran.
- Cold paging in the same run: 39 page-ins, 26 distinct pages, in 60 s.

**Plan, with numbers per item.** Heap config itself has no lever. Heaps 0-10 keep their PS2 bases and sizes
(section 11), and TEMP keeps its PS2 size virtually.

| # | measure | saves (KiB) | status / gate |
|---|---|---:|---|
| 1 | **Demand-backed PS2 heap and window** (dc_vmem region kind ANON, section 11.5; the psmem block becomes virtual) | 10,560 vs today's heap block; overlay regions 872 while no overlay is loaded | **prerequisite for everything else; works the same on RAM32**. Design in 11.5. The window data stays file-backed |
| 2 | **Resident code = pinned + measured steady-state set**: boot-only hot code to .cold (coldsplit input = re-arm hits from title + gameplay, not boot coverage) | up to 893 (b18 boot); the real value is 1,010 minus the title/gameplay set | b19 title + gameplay re-arm run. Boot cost about 15-30 extra page-ins (~37 ms each) |
| 3 | Leave dc_adx.c + showcase.c out of the game link (dev only) | 256 .bss + code | lead (Makefile SRCS) |
| 4 | IOP emulation buffers: release the SE staging windows after rSdVoiceTrans, and size the SNDFI AllocSysMemory | up to 456 (+130 .data image) | AICA owner: which of the 456 KiB stay live after bank upload |
| 5 | Thread stacks sized by measured high water (canaries in dc_stackguard) | ~200 of 648 | measure first |
| 6 | Cold frames 16 -> 8 | 512 | FRAMES=8 boot plus gameplay page-in rate (26 distinct pages in 60 s here) |
| 7 | Small: fs_iso9660 cache 64 -> 16, cri_adxf NZSLOT 4 -> 2 (section 10 #6), TA pool sized to measured peak | 48 + 64 + up to 100 | owners: platform / PVR |
| 8 | 4 KiB ANON pages only for sparse ranges (window bss) | ~160 | 64 KiB everywhere else (UTLB reach) |
| 9 | Native texture data held in RAM by the loaded leaves (PVN1) while VRAM holds the upload | earlier estimate 21-34 % of TEMP file buffers, i.e. 1,000-1,600 of the 77 touched TEMP pages | b19 ADXFTRACE run resolves the loaded ids. The design change belongs to PVR: VRAM residency for the asset lifetime |

Items 2-8 at their maximum give 2,689 KiB. Even then the b18 60 s point stays **about 190 KiB over stock before
gameplay**, and item 2's maximum will shrink once the title/gameplay code is counted. Gameplay has not run yet (config 6 alone fixes 15.4 MiB of heaps; their touched part is unknown). So stock
16 MiB needs a heap-content lever as well: item 9, or heap pages backed outside main RAM (VRAM, depending on the
PVR budget). The code and platform levers are not enough on their own.

**Next measurement (b19, once it reaches the title).** One diagnostic link serves all of these:
- the census;
- the coverage re-arm at the title and again in gameplay;
- the cold temperature report (cold_temp.txt refresh);
- heapscan;
- ADXFTRACE.

Run `sh build-mem/mc_run.sh` on a b19 snapshot (FIELDS and COV_REARM_MS set to the title / gameplay points). It
yields items 2, 6 and 9 and the gameplay heap pages. The same link also measures:
- item 5: `kstk` lines, the high water of the KOS thread stacks;
- item 7: fs_iso9660 skipped (`MC_NOISO=1`), plus the `ADXF mcensus` stats; `NZ2=1` adds a second boot with a
  2-slot cri_adxf ring.

## 15. ANON: demand-backed PS2 memory (item 1; src/mem/psmem_anon.patch)

**What the patch does.**
- **dc_psmem.c.**
  - [0x800000, EndOfHeap 0x1F30000) becomes one dc_vmem ANON region in each of the 3 EE views; the views 1 and 2
    are aliases and share one page table.
  - The window page [0x700000,0x800000) and the 4 KiB text data page stay DIRECT. The game's sbrk and EndOfHeap
    are unchanged (0x1F30000), so every heap keeps its PS2 base and size.
  - **Pool.** The KOS heap left after a 1.5 MiB reserve. Grain 1 MiB when the pool covers the 24 MiB range
    (RAM32: 1 MiB UTLB entries, as DIRECT had), else 64 KiB.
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
  - dc_stackguard.c: the htop line peeks the last heap page. Before, `dc_vm_phys` backed it: +64 KiB, or a whole
    1 MiB group on RAM32.

**Unit tests** (`tests/mem/anontest.c`, `make -C tests/mem anon`, FULLMMU; emulator numbers).

| build | checks | zero fill | refill of a backed page |
|---|---|---|---|
| 64 KiB grain | 20/20 | 270 µs per 64 KiB | 4.1 µs incl. a UTLB flush |
| 1 MiB grain | 17/17 | 365 µs per 64 KiB = 5.8 ms per 1 MiB group | 4.3 µs incl. a UTLB flush |

The checks cover: zero on first read; aliases share pages; data reaches memory; persistence across a UTLB flush;
DMA backing and the purge; physical runs; touch order; 1 MiB groups, including a partial end group; 4 KiB colour and
refill; peek; and the out-of-frames FATAL.

On hardware, the 1 MiB zero fill runs in the miss exception with interrupts masked (a few ms per group). That is
acceptable for the RAM32 dev path only; the stock path uses 64 KiB.

**Game boots** (b19 report link, build-mem/anon_run.sh, title_bgm.pad to SELECT FILE, FULLMMU, RAM32, plain
COLD.BIN, dummy movies; emulator numbers). The wall time depends on the machine load: two emulators plus a lead
build were running.

| build | input | fields | fault | heapscan non-zero | backed | zero fill | anon misses | cold page-ins | GS-PVR frames | wall |
|---|---|---:|---|---:|---:|---:|---:|---:|---:|---:|
| base (physical 21 MiB block) | 183/183 PASS | 11,057 | none | 193/345 pages = 12,352 KiB | 21 MiB up front | - | - | 231 (56 pages) | 4,680 | 399 s |
| anon (1 MiB grain) | 183/183 PASS | 11,059 | none | 193/345 = 12,352 KiB | 307 pages = 19,648 KiB | 85.3 ms (277 µs per 64 KiB) | 1,348 | 231 (56 pages) | 4,680 | 533 s |
| a64 (64 KiB grain), map lines in the report | 183/183 PASS | 11,211 | none | 193/345 = 12,352 KiB | 206 pages = 13,184 KiB | 55.0 ms (267 µs per 64 KiB) | 4,052 | 233 (56 pages) | 4,471 | 704 s |

- **Cost per touched page (1 MiB grain).** Zero fill is 277 µs per 64 KiB, about 4.4 ms per 1 MiB group.
  - 1,348 anon misses: 307 backings and about 1,040 UTLB refills of backed groups, at about 4.3 µs each (unit
    test), so about 4.5 ms.
  - In total, about 90 ms over 184.5 emulated seconds.
- Same end state as base: SELECT FILE, the same heap content, and the same cold page-ins.
- The 1 MiB grain backs 7.1 MiB more than the non-zero pages, because whole groups get backed.
- The 64 KiB grain backs 13.2 MiB for the same 12.35 MiB of non-zero heap. That is 6.4 MiB less than the 1 MiB grain.

**The 64 KiB "hang" was a harness read, not the port (2026-12-09).** Every 64 KiB boot timed out at step 11
(`wait_mode attract`). The game kept rendering the title and never got the input that would move it on.
- **Isolating it.** These variants (b19 objects) all failed:
  - a64g: 64 KiB grain backing whole 1 MiB groups.
  - a64r: a 4 MiB KOS reserve.
  - a1m64: the passing 1 MiB layout and pool, with only the UTLB entries 64 KiB.
  - Bisection over 1 MiB VA groups: every failing mask included group 0x800000.
  - The 1 MiB control from the same link passed.
- **Ruled out by the reload-miss ring** (510 sampled misses on backed pages, with pc/sr/r15/pr): 0 with SR.BL=1,
  0 inside gUSA sequences, all ordinary thread-context instructions.
- **Cause.** tools/input/input_engine.c reads PS2 addresses through two sources:
  - The one-time UTLB dump. At 1 MiB grain, entry 0 happened to map 0x800000-0x8FFFFF. At 64 KiB it maps only
    0x800000-0x80FFFF.
  - The line "psmem: mapped 4096 KiB at 0x600000 (phys pool)", which is wrong under ANON.

  So the mode word 0x0087099C read the wrong RAM. With correct map lines, a64 passes 183/183 (row above).
- **Fix.**
  - psmem_anon.patch prints "vmem: anon table va V size S shift K apt A" for each ANON region. In ANON mode it
    prints only the true DIRECT "psmem: mapped" lines (0x6FF000 4 KiB, 0x700000 1 MiB).
  - src/mem/harness_anon_table.patch (tools/input/input_engine.c, in_anon_pa) reads the live page table from the
    RAM snapshot at each lookup. An unbacked page reads as unmapped.
  - Without the harness patch, any ANON build's wait_mem on PS2 data is right only by luck. That includes the
    1 MiB grain: heap addresses above 0xA00000 had no mapping at all.
  - Self-test: tests/input/title_state.pad reads the MTitle object on the heap through D_00872CAC
    (+0x84 == 60.0f, +0x80 idle counter >= 600) and expects "vmem: anon table va 00800000" (it replaced
    tests/mem/anon_heap_selftest.pad, 2026-12-13).

**Integration suite** (2026-12-09; b19 objects + the patch sources; FULLMMU, RAM32; private harness copy with
harness_anon_table.patch; build-mem/anon_suite.sh; emulator numbers).

| build | pad | result |
|---|---|---|
| anon 1 MiB | anon_heap_selftest | PASS: MTitle at 0x00B0E580 on the heap, +0x84 == 60.0f, counter >= 600 at field 5020 |
| anon 1 MiB, stock harness | anon_heap_selftest | FAIL as expected at the first heap read ("last unmapped 0x00b0e580") |
| a64 (64 KiB) | anon_heap_selftest | PASS |
| a64 (64 KiB) | title_bgm (map lines, earlier link) | PASS 183/183 |
| anon 1 MiB | title_idle | PASS |
| anon 1 MiB | title_bgm | PASS |
| anon 1 MiB | b19_save | FAIL at step 21: the create-system-data dialog never draws. **Not ANON:** the non-ANON base from the same objects fails identically. The pad came with the b20-b22 VMU fixes, which these b19 objects lack. |
| anon 1 MiB | b19_reload | not meaningful without a save |

**RAM vs the physical layout** (same objects, title_bgm, RAM32):
- **PS2 memory taken from KOS.**
  - Base: window 4 MiB + heap 21 MiB + 3 x 64 KiB.
  - ANON 1 MiB: data page 1 MiB + pool 23,552 KiB.
  - About the same total. The pool covers all of [0x800000, EndOfHeap) up front, so RAM32 gains no free KOS heap
    from the grain alone.
- **KOS headroom.**
  - Lowest "arena free" at thread start: base 93 KiB, ANON 1 MiB 1,115 KiB, a64 79 KiB.
  - Peak "kos heap used": base 27,160 KiB, ANON 1 MiB 26,969 KiB.
- **Pool use at the end of the flow.**
  - 1 MiB grain: 320 of 368 frames (3 MiB never touched).
  - 64 KiB grain: 206 of 371 frames (10.3 MiB never touched).
- **The real gain.** The 64 KiB grain needs about 13.2 MiB of frames where the PS2 layout reserves 24 MiB. That
  saving is only realised by a pool sized below the full range, which is the stock 16 MiB path. Since b29
  (section 16.1) RAM32 also runs at 64 KiB grain, because the pool now includes the overlay room.

## 16. Stock 16 MiB: where b25/b28 + ANON stops, the budget, and ranked savings (2026-12-09; emulator)

### 16.1 Overlay images come out of the ANON pool (b26 regression, fixed for b29)

- **The b26 failure.** With ANON, the pool takes all of the KOS heap except PSHEAP_RESERVE_ANON (1.5 MiB).
  dc_overlay.c allocated each SH-4 overlay image from the KOS heap: ENM_DAY 1,022,240 B, ENM_NIGH 1,401,632 B,
  bosses up to 283,232 B (MORAY). Every stage with enemies halted ("OVL: BIN/ENM_DAY.SH4: no memory for 1022240 B",
  then "GAME: MISSING overlay image"). The title and VMU pads load no overlay, so the section 15 suite did not see it.
- **Fix** (psmem_anon.patch, b29):
  - dc_vmem: `dc_vm_anon_carve` / `dc_vm_anon_uncarve`. Platform blocks (64 KiB aligned, P1) are taken from the
    top of the pool, in the part ANON's bump pointer has not reached. Allocation is first fit; free blocks merge;
    a free lowest block goes back to ANON in whole grains. ANON's limit (`abytes`, the "of N frames" figure)
    drops while blocks are out. So overlays and PS2 pages share one budget, and there is no reserve to guess.
  - dc_overlay.c: images are carved first, and fall back to KOS memalign (non-ANON builds are unchanged).
  - dc_psmem.c: the pool is sized for the range plus PSMEM_OVL_ROOM (2 MiB; the largest pair resident at once is
    ENM_NIGH + MORAY = 27 frames). Grain 1 MiB is picked only when the pool covers both. RAM32 (26.2 MiB free)
    therefore runs at 64 KiB grain; section 15 measured that grain through SELECT FILE.
- **Tests.**
  - `make -C tests/mem anon`: 64 KiB grain 23/23, 1 MiB grain 20/20 (adds carve, carve_too_big, uncarve).
  - Host stress of the carve list: 200,000 random carve/uncarve pairs per grain, sized like ENM and boss
    images, with ANON growing underneath. The zone stays contiguous and is fully returned at the end.
- **Gate** (build-mem/suite2.sh, FULLMMU, RAM32, private harness; stage pads from
  `tests/stage/stage_pad.py ID --load-only`; pass = ms_state 7 and no FAULT line):

| objects | pad | result |
|---|---|---|
| b28 + ANON | stage_0x3C (ENM_NIGH) | image carved at 0x8ddf0000; **ms_state 7 at field 6568, 0 FAULT**. Then halts on `GAME: computed call to overlay code 008e6690, not resident`, which the non-ANON b28 run (build-stage/run_b28_0x3C, state 7 at 6578) shows identically |
| b28 + ANON | stage_0x18 (ENM_DAY) | image carved at 0x8de50000; **ms_state 7 at field 6501, 0 FAULT**. Then no stage music within 9,000 fields; the non-ANON b28 Dragon Road run (build-stage/run_b28, state 7 at 6526) stalls the same way |
| b28 + ANON | title_idle, title_bgm, anon_heap_selftest | PASS, PASS, PASS (pool 24,832 KiB at 64 KiB grain) |
| b28 + ANON | b19_save | FAIL at step 54: the OK press on "create game data in this file?" starts no save. **Not ANON:** non-ANON b28 objects (build-mem/snap28) fail identically. b26 passed this pad, so it is a b27/b28 regression |
| b25 + ANON | stage_0x18, stage_0x3C | ms_state 7 at 6469 / 6536, images carved. Their FAULTs (pc 003fd670, pc 00255a30) match the non-ANON b25 runs exactly |

### 16.2 Where it stops at 16 MiB (no --ram32; title_bgm.pad)

| build | result |
|---|---|
| b25, physical PS2 block (tree) | `psmem: heap 6 MiB` (free before 11,070 KiB), then **HEAP EXHAUSTED: STATIC cannot satisfy 0x2FF00** in config 0 (boot). Never reaches the title |
| b25 + ANON (64 KiB grain) | Boots, config 0 complete, **config 1 (MTitle) load**: `dc_vmem: FATAL out of ANON frames` at va 0x01650000 (TEMP), field ~490. Pool 8,448 KiB = 132 frames (free before 10,036 KiB, reserve 1,536) |
| b25 + ANON + heap-free release (16.4 item 1 prototype) | Same point (va 0x016C02D0): 10 frames released, high water 81 before config 1, then 132 used during the MTitle load |

### 16.3 Budget at 16 MiB (b25 + ANON, measured)

| item | KiB | source |
|---|---:|---|
| system area + KOS main stack | 128 | |
| ELF image to `_end` | 4,001 | .text 2,183 (hot game functions 1,171; KOS, libs, platform 1,003), .rodata 420, .data 146 (`sndfi_img` 130), .bss 1,233 |
| cold frames (DC_COLD_FRAMES 16) | 1,024 | |
| PS2 window data page [0x700000,0x800000) DIRECT | 1,024 | data, 354 of 371 4 KiB pages non-zero (section 14) |
| platform KOS heap at SELECT FILE | ~1,050 | census below, production only |
| PSHEAP_RESERVE_ANON headroom left | ~540 | 1,536 reserved; arena free fell to 126 KiB after the 5 EE threads |
| **ANON pool** | **8,448** | **132 frames of 64 KiB**: PS2 window bss/data above 0x800000, the PS2 heap, and the overlay images (16.1) |

**What the pool must hold** (census link of b25 + ANON at 64 KiB grain, RAM32, title_bgm.pad to SELECT FILE: PASS):
- At SELECT FILE: **184 frames (11,776 KiB)**. That is 16 image/bss pages above 0x800000 + 168 heap pages.
  The 16 MiB pool is **52 frames (3,328 KiB) short** for the title alone.
- Live PS2 heap at SELECT FILE (walk of the game's free lists): STATIC 4,078 KiB of 4,400, TEMP 4,082 of
  11,389, TEMP_SMALL 216. About 8.4 MB live, so even perfect packing needs about 147 frames with the image pages.
- Pages wholly inside free blocks but still backed (`freescan`): 47 frames (3,008 KiB) at SELECT FILE, and 71
  (4,544 KiB) at the MTitle peak. These are frames ANON keeps after the game freed the data.
- Stage (no ANON stage run without faults before b28; lower bound from HEAP_ALLOC lines of the b24 0x3C run):
  config 2 adds 50 heap pages over the title's union. Add the overlay images (ENM_NIGH + boss: up to 27 frames).
  So the stage needs roughly 260 frames against 132.

**Platform KOS heap by caller at SELECT FILE** (census, live bytes):
- EE thread stacks (dc_ps2k_thread, 5 x 64 KiB): 327,680.
- KOS thread stacks (thd_create_ex): 262,144. That includes 2 diagnostic threads of the census build.
- IOP_sysmem_4 (SNDFI AllocSysMemory): 204,800.
- dc_mips_rt resolve_slow table: 99,328.
- fs_iso9660 cache: 65,536.
- cri_adxf sector table: 38,264.
- cri_adxt worker: 32,768.
- aica_ast: 34,312.
- kthread structs: 23,040.
- maple: 16,384.
- Smaller items: ~25,000.
- The SE staging (sndf heap_ptr) is already released after upload: live 4,096, peak 200,704.

**Stack high water** (painted stacks, stage 0x3C run):
- EE threads 2-5: 188 / 3,192 / 2,932 / 772 B of 64 KiB each.
- KOS threads: adxf 1,120 of 16 KiB, aica-adxt 808 of 16 KiB, gdrom 328 of 8 KiB, iop 316 / 316 / 760 of 16 KiB,
  iop-timer 212 of 8 KiB, the 32 KiB default-stack threads at most 1,276.

### 16.4 Ranked savings (exact sizes; frames = KiB / 64)

| # | measure | saves | owner / gate |
|---|---|---:|---|
| 1 | **Give ANON frames back when the game frees heap data.** Wrap the two block-heap frees (func_000D57A0, func_000D56E0) and release the 64 KiB pages wholly inside the freed payload (`dc_vm_anon_release`, frame free list). Prototype: build-mem/wip2 (dc_heaprel.c). Guard: only blocks inside their descriptor's current region, which skips the section 11.1 post-switch frees. | up to 47-71 frames (3.0-4.5 MiB) at the title; more across stage loads | memory (me). The prototype alone released only 10 frames before the 16 MiB title FATAL: config 0 -> 1 leaves its data in pages the new layout calls free without any free call. Next step: at func_000D61D0, release the free-interior pages of heaps 2-11 while pinning pages that hold a block still allocated before the switch (the 11.1 holders) |
| 2 | Boot-only hot code to .cold (coldsplit input = title + gameplay re-arm hits) | up to 893 KiB (b18 boot figure; resident game .text is 1,171 KiB) | memory + lead link; needs one b28 re-arm run |
| 3 | DC_COLD_FRAMES 16 -> 8 | 512 KiB | memory; page-in rate in gameplay |
| 4 | EE thread stacks: clamp 4 x PS2 size to [8 KiB, 512 KiB] instead of [64 KiB, ...] (threads 2-6: 8, 16, 16, 32, 8 KiB) | 240 KiB | platform (dc_ps2k_thread.c); high water <= 3.2 KiB measured |
| 5 | RELEASE=1 drops dc_adx.o (264,372 B .bss + 2,184 B) and showcase.o (3,557 B) | 264 KiB | lead (already in `make dist`) |
| 6 | KOS thread stacks sized to high water + margin (8 KiB default for the 32 KiB threads, 4 KiB for iop/adxf/aica-adxt/gdrom/iop-timer) | ~150 KiB | platform/AICA owners |
| 7 | IOP emulation: SNDFI AllocSysMemory 204,800 B, `sndfi_img` 133,360 B .data | up to 330 KiB | AICA |
| 8 | PVR `ta_pool` 262,144 B .bss sized to the measured peak | up to 200 KiB | PVR |
| 9 | Overlay MIPS text not loaded into ANON (dc_overlay_load reads header + data only; the text is never executed or read) | ENM_DAY 6 frames (384 KiB), ENM_NIGH 10 (640 KiB); stages only | memory/overlays |
| 10 | Overlay SH-4 images paged from disc through dc_vmem like .cold (fixed link address, cold frame pool) instead of resident | up to 1,369 KiB (ENM_NIGH) + 277 (boss), minus page frames; stages only | overlays + memory |
| 11 | cri_adxf ring NZSLOT 4 -> 2 (`g_ring` 131,072 B) | 64 KiB | platform; ADXF wait under load |
| 12 | fs_iso9660 init skipped (nothing opens /cd) | 64 KiB | platform (main.c KOS_INIT_FLAGS) |
| 13 | dc_mips_rt resolve table 99,328 B as build-time .rodata or a smaller hash | up to ~50 KiB | platform |
| 14 | GS-PVR `upl` 69,632 B + `views` 35,328 B, AICA `wv` 65,536 B sized to peaks | up to ~100 KiB | PVR / AICA |
| 15 | One shared dcache_purge_all buffer (`buffer.5`, `buffer.8`: 2 x 16,384 B) | 16 KiB | bss_trim.patch item 1 |
| 16 | PSHEAP_RESERVE_ANON 1,536 -> 1,152 KiB (production growth ~1,050 KiB at SELECT FILE) | 384 KiB | memory; only with stage-run headroom data |

- **For the title (deficit 52 frames, 3,328 KiB):** items 2-8 and 11-15 total about 2,900 KiB (45 frames). Item 1 at
  its title figure (47+ frames) closes the gap with margin.
- **For stages (roughly 128 frames short):** item 1 must work across mode switches (switch-time release), and
  items 9-10 together cover up to 2.3 MiB.
- **Without items 1 and 10, stock 16 MiB cannot run a stage.**

## 17. 16 MiB architecture (2026-12-09; stock 16 MiB only; no new RAM32 run)

Status of the measurements: title/SELECT FILE numbers are from 16 MiB runs of b37/b38/b39 objects (release profile, `build-mem/m37`,
`m38`, `m39`). The stage numbers (state 7, gameplay) are the last RAM32 reports (b35 + ANON + heap release, `build-mem/suite2_cov35*`)
taken before RAM32 was banned. Nothing at 16 MiB reaches state 7 yet, so no 16 MiB stage figure exists; the 16 MiB stage runs end in
`dc_vmem: FATAL out of ANON frames` and give lower bounds only.

### 17.1 Budget (KiB; 1 frame = 64 KiB)

| consumer | title / SELECT FILE | stage load peak (state 7) | gameplay steady (DR, to timeout) | source |
|---|---:|---:|---:|---|
| total RAM | 16,384 | 16,384 | 16,384 | |
| system area + KOS main stack | 128 | 128 | 128 | |
| ELF image, release, tree hot set minus demote list (`.text` 1,731 + `.rodata` 433 + `.data` 145 + `.bss` 959) | 3,268 | 3,268 | 3,268 | m39 trd.elf, `size -A` |
| same, dev profile, tree hot set (`.text` 2,193, `.bss` 1,224) | 3,995 | 3,995 | 3,995 | b39 lead.elf; dev-only extra 727 |
| resident game `.text` (hot set 1.50 MB tree; 1.01 MB minus demote list; 2.33 MB SH-4 set h; about 2.6 MB set k) | 1,465 / 988 | same | same | coldsplit |
| cold frames (DC_COLD_FRAMES 16) | 1,024 | 1,024 | 1,024 | stage code working set 95 distinct pages (SH-4) |
| PS2 window data page [0x700000,0x800000) DIRECT | 1,024 | 1,024 | 1,024 | PSDATA.BIN |
| KOS heap, platform live at SELECT FILE (EE stacks, KOS stacks, IOP, ADXF, aica, maple, kthreads) | about 1,050 | +130 | | section 16.3 (b25) + b34 note |
| PSHEAP_RESERVE_ANON (KOS growth headroom; low water 153 free at SELECT FILE, tree) | 896 | 896 | 896 | m37 run |
| **ANON pool** (what is left: free before - reserve) | **9,408 (147 frames) tree; 9,856 (154) tree minus demote list** | same | same | `psmem: ANON` line |
| ANON frames used (high water), RELEASE=1 | **145** | **230 (14,720 KiB)** | 230 | title 16 MiB runs; stage RAM32 b35 |
| of which overlay image carve (ENM_DAY 1,023,680 B; ENM_NIGH 1,401,632 B + boss up to 283,232 B) | 0 | 16 (ENM_DAY) to 27 | same | `carved` in the vmem line |
| of which PS2 heaps (non-zero 64 KiB pages: STATIC / TEMP_SMALL / TEMP / PLAYER / PARTICLE / AREA1 / AREA2 / other) | 37 / 14 / 79 / 5 / 6 / 14 / 3 / 8 | 37 / 17 / 123 / 4-9 / 4-6 / 11-14 / 12-14 / 8 | same | `heapscan` pages, now/high water |
| of which image/bss pages above 0x800000 | 16 | 16 | 16 | section 16.3 |
| deficit at the stage: demand 230 vs pool 154 | | **76 frames (4.9 MiB)**, 99 with a 10% margin | | |

Heap size against peak (PS2 size, section 3): STATIC 4,400 KiB, peak 37 pages (2,368 KiB, 54%); TEMP about 14.2 MB in cfg 1, peak 123 pages
(7,872 KiB, 55%), 179 pages ever touched; TEMP_SMALL 1.8-2.0 MB, peak 17-21 pages; AREA1/AREA2 14 pages each at DR/0x12. TEMP is half of
the stage demand. Its biggest allocations (stage 0x3C, `HEAP_ALLOC`): 2.9 MB, 2.0 MB, 1.8 MB, 1.5 MB, 1.2 MB, 1.1 MB, 1.0 MB single
requests from the file loaders (callers 0x8c09fdb6: 9.1 MB in total, 0x8c09da98: 5.1 MB); 24 MB of TEMP requests churn through the heap
during one load.

Platform consumers (static, from `nm -S`): `ta_pool` 256, `sndfi_img` 130, `g_ring` 128, `upl` 68, `wv` 64, `g_pf` 64, `views` 34, `g_hdr` 32.
KOS heap: EE stacks 5 x 8-32 KiB (after the 8 KiB floor), KOS thread stacks 262, IOP SNDFI AllocSysMemory 200, `resolve_slow` table 97,
fs_iso9660 cache 64, adxf sector table 37, adxt worker 32, aica_ast 34. SDR VoiceTrans staging 192 KiB is transient: it now comes from
the ANON pool (`iop_stage_carve.patch`; the 896 KiB reserve could not hold it: "Out of memory ... diff 196608", "is not IOP memory").
Dev-only: `dc_adx` 264 KiB bss + 2 KiB, showcase 3.5 KiB, self-tests and boot diagnostics, profiler, the 1,536 KiB dev reserve.

### 17.2 Where the 76 frames can come from

| # | item | frames | status / confidence |
|---|---|---:|---|
| 1 | demote list (boot-only game code, 1,380 functions, 478,870 B) from the tree hot set | +7.3 | **measured**: pool 147 -> 154; title_bgm PASS, 0 FAULT; coverage over title, VMU save/reload, DR, 0x12, 0x3C |
| 2 | IOP staging window and IOP heap blocks from the ANON pool, not the KOS heap | 0 net (fixes "not IOP memory") | **measured**: 0 `is not IOP memory`, 0 `Out of memory` in the title run |
| 3 | overlay image carve from free frames when the zone above the bump pointer is gone (`carve_loose.patch`) | 0 net (fixes "OVL: ENM_DAY.SH4: no memory") | **measured**: ENM_DAY carved at 0x8cb80000 at 16 MiB |
| 4 | overlay SH-4 images demand-paged from disc like `.cold` (no resident image; 1 MiB virtual window, shared frames) | +12 (ENM_DAY), +17 (ENM_NIGH) | designed (section 16.4 item 10); cost: page-ins per enemy-code first use |
| 5 | platform `.bss`/stack trims (ta_pool to peak 200, sndfi/IOP 330, g_ring 64, stacks 150, iso9660 64, upl/wv/views 100, resolve table 50, buffers 16) | +15 (960 KiB) | estimates from section 16.4; owners: PVR, AICA, platform |
| 6 | **file-backed clean-page eviction (page cache)**: a TEMP page that was filled only by a file read and never written since is dropped under frame pressure and refilled from disc on the next touch | up to 40-60 | **not measured**; needs the census below |
| 7 | resident code vs cold frames (SH-4 sets): each 64 KiB of resident hot code costs one frame | -6 (set k over the demoted tree set) | SH-4 stage thrash data decides |
| | sum of 1-5 | +34 | gap left 42, with margin 65 |

Items 1-5 do not close the gap. Without item 6 (or an equivalent data-level cut of about 45-65 frames), stock 16 MiB cannot hold the stage
at state 7. This is the central finding.

### 17.3 Chosen design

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

### 17.4 What is measured before building item 6 (first implementation step, no new design needed)

- A census at the FATAL point and at each mode switch: ANON frames by class (clean file-backed, dirty, unknown, DMA, overlay, other),
  per heap. Printed by `dc_vm_anon_report`; one line per class. It runs at 16 MiB up to the FATAL, and needs no stage to finish.
- Decision rule: if clean frames at the FATAL point are under 40 frames, item 6 cannot close the gap and the data side needs build-time
  slimming (native texture leaves out of the .one files, separate pack streamed at upload; asset/GS owners) before more code.

### 17.5 Savings versus need, margin

- Need at stage: 230 frames (b35 hot set, ENM_DAY carved). Pool after items 1-5: 154 + 34 = 188. Remaining 42; target margin 10% = 23.
- Required from item 6 (and any data-level cut): 65 frames. Target total pool-equivalent 253 against demand 230.

### 17.6 Regression safeguards (every pad)

- `expect_absent "HEAP EXHAUSTED"`, `"FATAL out of ANON frames"`, `"Out of memory"`, `"is not IOP memory"`, `"no memory for"`, `/^FAULT:/`.
- Peak/low-water lines kept in the release build: `psmem: ANON` (pool), `heaprel: kos free ... (low N)`, `vmem: anon ... frames high water`,
  the new census line; a pad step `expect_present` on the margin line and a threshold in the gate script (pool high water <= pool - 10%).
- `tests/mem` host test for the loose carve and the clean-page list (random read/write/evict sequences with a model).
- Every gate (title_idle, title_bgm, options, b19_save/reload, DR to CHN.AIX plus 30 s, 0x12/0x3C) runs at stock 16 MiB with the report
  build; the release profile keeps the same counters, the dev profile must fit in the same pool.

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
  - `file_refill` re-reads the page, puts them back (`dc_zr_read`), and checks the whole-page hash.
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
- A page whose wanted lines don't fit the pool ("no room") or that has no want set ("full") pages in on its next read, as before.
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
  - `dc_zr_ptr` returns NULL for them. A whole-page decode gathers into the scratch, and `dc_zr_read` (sub-page
    restores) reads VRAM directly with no bounce.
  - `dc_zr_frames` counts pool zframes only. The `zram: rate` line adds `vram <used> of <total> KiB`.
  - Compaction (19.14) empties pool zframes only, into free blocks of the others, VRAM first. So once VRAM blocks
    free up, anon_evict moves pool-held copies into VRAM in idle time and reaps their frames. `dc_zr_free_blocks`
    counts VRAM blocks too, so ZC_SLACK can be met by VRAM.
    - A handle wholly in the victim zframe moves whole.
    - In a chain that also has blocks elsewhere, only the victim's blocks move, so a source block is always main RAM.
    - Every copy is one `zb_put`.
- Access is CPU only, 64-bit fmov.d with interrupts masked per 256 B, as the L2 slots do. It never uses the store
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
  - Want sets are now up to 12 line ranges (4 KiB for 64 sets). When a set is full, the two closest ranges merge and the gap is captured too.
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
| ELF `.rodata` + `.eh_frame` | 291 | 4.5 | `game_funcs` 203 (PS2 -> SH-4 table, binary search in dc_mips_rt), `dc_entry_amb` 13 |
| ELF `.data` | 146 | 2.3 | `sndfi_img` 130 (SNDFI.IRX image) |
| ELF `.bss` | 942 | 14.7 | `ta_pool` 128 (peak 128 at DR), cri_adxf `g_ring` 128 + `g_pf` 64 + `g_hdr` 32, gs_pvr `upl` 66 + `views` 35, aica_sd `wv` 64, dc_vmem `xln` 48 + `xw` 17 + `sbh` 8, `card0` 22, `rmt` 17, dc_vu1 33, psmem scratchpad 16, dc_disc 32, KOS cache-purge buffer 16 |
| KOS heap used before psmem init | ~139 | 2.2 | KOS init (fs_iso9660 cache 64; i12 removes it), maple, gdrom/zram-rate threads |
| cold frame pool (DC_COLD_FRAMES) | 1,024 | 16 | .cold and overlay code pages: 17.9 page-ins/s at DR (L2 VRAM hits, 0.3 ms each) |
| PS2 window page [0x700000,0x800000) DIRECT | 1,024 | 16 | image .rodata/.data; resident whether used or not (i12 makes it ANON) |
| **ANON pool** | **10,688** | **167** | b53; b54+: +200 KiB (reserve 896 -> 696) |
| KOS heap reserve (free at psmem init) | 919 | 14.4 | b53; b54+: 719 |
| KOS main stack (top) | 64 | 1 | fixed |

**KOS heap after psmem init (from the reserve).**
- Known consumers, KiB:
  - EE thread stacks 80 (8/16/16/32/8);
  - KOS thread stacks: cold rate 32, pad 32, mcserv 32, intc 32, iop 3 x 16, adxf 16, aica-adxt 16, iop-timer 8, anon 2 x 6;
  - mips_rt resolve table 97;
  - adxf sector table 37;
  - aica_ast 34;
  - adxt worker 32;
  - SNDFI AllocSysMemory 200 (b53 only; ANON-backed from b54).
- Free: 278 at the last EE thread start; DR low-water not printed in b53. The reserve is sized so that the stage low-water stays about 90 KiB (dc_psmem.c comment, section 16).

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
  - The read ring (4 x 32 KiB = 2 frames) and g_pf (64 KiB = 1 frame) are carved from the ANON pool.
    - An inflate job carves both (ring_get).
    - The boot read-ahead carves g_pf (ra_kick).
    - The worker hands both back after ADXF_IDLE_MS = 3 s without a job (adxf_bufs_idle). Boot loads leave 0.3-3 s CPU gaps between files.
  - OpenAfs reads the 16-sector prefetch only while g_pf exists (a load is running). Otherwise it reads the header sector alone, as with adxf_dc_prefetch = 0.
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
