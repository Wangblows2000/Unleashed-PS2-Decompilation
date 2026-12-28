# Game heap configuration (PS2 SLUS_218.46) and Dreamcast memory plan

All addresses are PS2 VAs. Decoded from the MIPS binary (disassembly), not from the decomp C++ (the
`src/gameplay/Heap_Alloc_000D6550.cpp` etc. match the binary; symbol names in `symbols.txt` near 0xD46D0 are wrong
(`FileIoSyncManager_CreateInstance` covers 0xD46D0-0xD6BD0, which is really the heap manager)). Sizes marked
"UNMEASURED" are estimates until `dc_heap_report` (below) is run on device.

## 1. Boot chain: who creates the main block

| Step | Code | Effect |
|---|---|---|
| 1 | `func_004FE6E0` (PS2Skeleton init) @0x4FE70C | `skeleton+0x18 = 0x1800000` (24 MiB) |
| 2 | vtbl slot 6 (+0x20) -> arena init callback `0x5017F0` (installed by registrar `0x4FF4B4` -> `func_000E4220`, which copies a 13-word callback table to 0x87C4F0..0x87C520) | `func_00501260` returns `skeleton+0x18`; loop `memalign(0x40,sz)` (`0x67DDF8`), `sz -= 0x8000` until non-NULL. Base `gp-0x4390`, free-list head `gp-0x4398`, size at `-0x4390` |
| 3 | `func_000D6080` @0x4FE75C (**MemInit**) | `func_000E4450`/`E4400` (callbacks +0x30/+0x2C = `0x501AA0`, free-list walk) give out-params (total/largest free). `size = out - 0x80`. `func_000E43D0` (+0x20) and `func_000E43A0` (+0x00) both = `0x5018E0` (align 0x80 -> `0x501AF0` best-fit). Block A -> `gp-0x52F4` (base) / `gp-0x52F0` (size). Block B -> `gp-0x52EC/-0x52E8`: second alloc, returns NULL on PS2 (arena exhausted), **never read anywhere** |
| 4 | MemInit continues | `func_000D6450` HeapStackInit; loop i=0..11: zero descriptor (`D5270`), set name (`D5300` stub) ; `func_000D61D0(0)` = apply **config 0**; `gp-0x52D0 = 1`, `gp-0x52D4 |= 1` (enables small-temp pool path in Heap_Alloc) |

## 2. Heap table (12 descriptors at `D_00877280`, 0x30 bytes each; `func_000D64E0(i)` = &desc[i])

Names are in rodata 0x7A6550 (pointer table 0x753F60): HSM, STATIC, MESSAGE, PLAYER, CSD, PARTICLE,
GAME_AREA1..4, TEMP_SMALL, TEMP.

| id | name | role (from push sites) | allocator | align | persists across mode switch |
|---|---|---|---|---|---|
| 0 | HSM | state machine objs (cfg0 = 0x400 only) | block (`D5F50` init) | 0x40 | yes (never re-init) |
| 1 | STATIC | pushed by DisplayerListArray_Create (0xD3048), ADXPlayer/AIXPlayer (0x2C294C, 0x31CA04), CsdNowLoading, StartupDump, SystemConfig (0x4FD294), CGameSetting; permanent resources | block | 0x40 | yes (4.3 MiB, fixed at boot) |
| 2 | MESSAGE | 186 `Message_Msg*_MakeSharedPtr` sites push id 2 around `new` (message objects, small, churn) | block | 0x40 | re-init per mode |
| 3 | PLAYER | MActionSonic init (0xE8230/E82B4/E8350 build Sonic/CSuperSonic objs), CD_CSonic dtor | block | 0x40 | re-init |
| 4 | CSD | UI scene (CSD/CSDLIB nodes, CAnim2dObject at 0x218EC4/0x21DAEC use id from variable) | block | 0x40 | re-init |
| 5 | PARTICLE | NepsTask (0x242F9C), CD_CVector (0x2AF5BC); effects | block | 0x40 | re-init |
| 6..9 | GAME_AREA1..4 | stage/area resource heaps; id 6 pushed by UI/world-map (UiKeyNavi, WorldControlUi, TSoundGallery, CSwapTexList, CSonicEffectWalk); ids 7-9 reach loaders through the file-request id field (`FileIo` push at 0xD4914 reads id from request+0xA0) | block | 0x40 | re-init |
| 10 | TEMP_SMALL | pool: last 1/3 of region (`D55A0`, objs <= 0x34 bytes, 32-byte blocks, 0xFEFEFEFE tag at ptr-4) + 2/3 block heap | block, **32-byte** align (`D5E20` init) | 0x20 | re-init |
| 11 | TEMP | **default heap** (stack initial id = 0xB, `D6450`), everything un-pushed (`new` -> `0xD6BD0` -> `Heap_Alloc(size,0,0,0)`); gets the **remainder** | block | 0x40 | re-init |

Heap-id stack: bytes `D_00872C90[8]`, top index `D_00872C98`, `D_00872C9C` flag (bit0 = small-temp redirect). `HeapStack_Push` 0xD6480,
`Pop` 0xD64A0. Heap_Alloc (0xD6550): if top==11 and flag&1 and size<=0x400 -> temporarily push 10 and allocate from the
pool; on failure retry in heap 11. If top==5 size rounded up to 0x100. Then `D53D0(desc,size,x)` (block) or `D5460` (pool path):
size<0x35 and `D5570(desc+0x18)` (pool has free) -> `D5630` pool alloc, else `D5BE0` (best-fit over 8 free blocks, size rounded `(n+0x7F)&~0x3F`, split if remainder >= 0x40). `operator delete` = `D54F0`: tag at ptr-4 == 0xFEFEFEFE -> pool free (`D5680`), else backptr (ptr-4 -> desc) == heap 10 -> `D56E0` else `D57A0`.

### Descriptor layout (0x30)
| off | meaning |
|---|---|
| +0x00 | base address of region |
| +0x04 | region size (aligned down to 0x20 / 0x40) |
| +0x08 | block-heap usable size (region minus tail pool) |
| +0x0C | allocated-list head (0 after init) |
| +0x10 | free-list tail |
| +0x14 | free-list head (sorted, best-fit) |
| +0x18..0x2F | small-object pool state (`D55A0(base,size,desc+0x18)`; +0x24/+0x28 used by `D5570`) |
Block header: 0x40 bytes (heap 10: 0x20), +0x08 prev, +0x0C next, +0x10 = (size<<1)|used, +0x3C (heap10: +0x1C) = descriptor backpointer.
Stats helpers: `D63B0` size(i)=desc+4, `D63D8` largest free(i) (`D5310`), `D6428` total free(i) (`D5360`).

### Mode change and open files (2026-12-28)
`func_000D8640(id)` destroys the old mode, empties heaps 2-11 (`func_000D6500(2..11)`), then builds the new mode, whose
vfunc00 lays them out (`func_000D61D0`). So "0 allocated blocks" in the heaprel line of a mode change is normal.
The game does not wait for open files here. What waits is each way out: the title menu runs on only when its file is
loaded (0x3DF790), a movie waits for its subtitle file, the soft reset (`func_000D06B0`) for open-request count 0
(`*(0x872C6C)+0x30`). These are translated code; native loading does not shorten them. A write to the request word
0x87F874 (test scripts, the bench disc) goes past all of them, and loads during play have no such wait.
The loader's cancel (`func_000D4F80`) does nothing in request states 2 and 3. On the PS2 the file object's bytes stayed
and the read ended; here its page is given back and reads as zero: 151 polls, then a fault in `func_000D57A0`.
`dc_heaprel_empty` therefore finishes the file being read before the heap that holds its object or buffer is emptied
(serial: "heaprel: heap N emptied with a file open"). Test: `make -C tests/mem heaprel_host` (empty_with_file_state1-4).

## 3. Configuration source: table in .rodata (no file/INI)

`func_000D61D0(cfg)` (called by each mode's init) selects `cfgptr = [0x753F90 + cfg*4]` (12 entries; arrays of 12 s32 at 0x7A65E0 + 0x30*cfg).
Per heap i (s0 = running base starting at block A base, s1 = bytes left, both from `gp-0x52F4/-0x52F0`):
* i>=2 are zeroed first (`D52A0`), i.e. all contents of heaps 2..11 are discarded on every mode switch.
* value v>0: `init(desc, s0, v)`; `s0+=v; s1-=v`.
* v==-1 ("F" below): i<2 keep existing descriptor (size `desc+4`); i>=2 use **config 0's value for that heap** (`init(desc,s0,cfg0[i])`); `s0+=size`.
* v==-2 ("R", heap 11 only): `init(desc,s0,s1)` - takes the whole remainder.
* heap 10 uses init `D5E20` (via `D5290`), others `D5F50` (via `D5280`). `gp-0x52E4 = cfg` stored last.
**There is no bounds check anywhere** (s1 may go negative).

Sizes in hex bytes; F = same as cfg0; R = remainder. Fixed = sum of fixed (cfg0-substituted for F excluded) in MiB.
Columns: HSM, STATIC, MESSAGE, PLAYER, CSD, PARTICLE, AREA1, AREA2, AREA3, AREA4, TEMP_SMALL, TEMP.

| cfg | HSM | STATIC | MESSAGE | PLAYER | CSD | PART | AREA1 | AREA2 | AREA3 | AREA4 | TSMALL | TEMP | fixed MiB | users |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 0 | 400 | 44C000 | 10000 | 400 | 4B000 | 400 | 400 | 400 | 400 | 400 | 1F4000 | R | 6.61 | boot (MemInit) |
| 1 | F | F | 10000 | AF000 | 32000 | FA000 | CD000 | CD000 | CD000 | 400 | 1C2000 | R | 6.08 | MTitle, MLoad, MSaveMain, MAutoSave, MTestHavok, MotionViewer, MActionSonic default |
| 2 | F | F | 10000 | 4B000 | 4B000 | FA000 | AC800 | AC800 | AC800 | 400 | 177000 | R | 5.11 | MActionSonic (branch via `E7D50`) |
| 3 | F | F | F | AF000 | F | 190000 | 258000 | 113000 | 2800 | 400 | 177000 | R | 7.14 | MActionSonic stages 0xA/0x16/0x28 |
| 4 | F | F | F | 32000 | F | 23F000 | 145000 | CF800 | 2800 | 400 | 12C000 | R | 5.70 | MActionSonic other (branch `10D300 && !10D470`) |
| 5 | F | F | F | FA000 | F | FA000 | 226000 | 400 | 400 | 400 | 1A9000 | R | 5.76 | MActionSonic (branch `10D330`) |
| 6 | F | F | F | 80 | F | 4B000 | 4B0000 | 80 | 80 | 2EE000 | 2D5000 | R | 10.74 | MAdventure (town) |
| 7 | F | F | F | 80 | F | 80 | 4B000 | 80 | 80 | 400 | F | R | 0.29 | MMovie, MCredit (almost all remainder) |
| 8 | F | F | 80 | 80 | 8000 | 80 | 400 | 73000 | 40000 | 400 | C8000 | R | 1.51 | MClearResult (call arg inferred) |
| 9 | F | F | C800 | AF000 | 32000 | 113000 | CA800 | CA800 | CA800 | 400 | 1F4000 | R | 6.33 | MActionSonic stage 0x2A |
| 10 | F | F | 10000 | AF000 | 32000 | 12C000 | CD000 | CD000 | CD000 | 20D000 | 12C000 | R | 7.74 | MActionSonic stage 0x2E |
| 11 | F | F | F | A2800 | F | 177000 | 1A9000 | 177000 | 2800 | 400 | 177000 | R | 6.70 | MActionSonic stage 0x58 |

(cfg 3..5, 11 MESSAGE/CSD are F -> cfg0 values 64 KiB / 300 KiB.) Stage-id to cfg decoded from `MActionSonic_vfunc00` @0xE7AA0 (selectors `D8FB0`, `10D330/10D470/10D300`, `E7490` = stage id).

PS2 expected block A: `24 MiB - 0x80` (arena ~23-24 MiB after 0x8000-step retry). Heap 11 TEMP therefore = ~17.4 MiB at boot
(cfg0), ~15.9 MiB in stage cfg3, ~13.3 MiB in town (cfg6): TEMP is where the bulk (stage geometry/scripts, Havok, loaded files via
default `new`) lives. Stage-resource heaps proper (PS2): AREA1..4 (cfg3: 2.4 MiB + 1.1 MiB + 10 KiB + 1 KiB; town: 4.7 MiB + 3 MiB) + PLAYER (0.68 MiB) + PARTICLE (1.6 MiB) + TEMP_SMALL (1.5 MiB).

## 4. Failure with a small block (measured symptom: block 1.3-2.4 MiB, `new` returns 1)

1. MemInit sets block A = arena largest-free - 0x80 (~2.3 MiB on DC). No comparison with the config total.
2. cfg0 needs 6.61 MiB fixed (STATIC alone 4.3 MiB). `D61D0` lays out heaps sequentially from the block base: STATIC (heap 1) region
   already extends past the block end, and every following heap descriptor (+0/+4) points beyond the block into other DC memory.
3. `s1` goes negative; heap 11 (`-2`) calls `D5F50(desc, s0, s1)` with `size = s1 & ~0x3F` (negative/huge u32) and writes
   its first block header at `(s0+0x3F)&~0x3F` (beyond the block) = silent memory corruption of whatever follows.
   Heap 10: `size/3` pool carve + header init write into foreign memory also.
4. `new`: `Heap_Alloc` goes `D53D0`/`D5460`. For size<0x35 `D5570`/`D5630` read pool fields in the garbage descriptor; `D5BE0` walks a free list
   whose head/headers were overwritten by other data. A result of `1` is a corrupt pool/free-list value (not a real pointer; Heap_Alloc returns `r` unchecked,
   `operator new` has no OOM handler in this path). `D5BE0` returns 0 only if the list is empty.
5. Also `Heap_Alloc` byte stack `D_00872C90` lives in the PSDATA window; a stray write into that window corrupts the heap id (not observed, noted).
Conclusion: not a bug in the allocator; the configuration (sum of fixed heaps) must fit the block. No code checks it.

## 5. DC memory plan (historical, 2026-12-07: an early plan with 2.4 MiB arena targets; superseded by MEMORY_FIT.md §11 and §16-19, stock 16 MiB with code + ANON paging)

### Current RAM budget (measured: `build/unleashed.elf`)
| item | MiB |
|---|---|
| .text (translated MIPS->SH-4, u64 GPR model) | 6.68 |
| .data+.bss | 0.75 |
| PSDATA window (SLUS [0x600000,0x9A6980), 4 TLB pages) | ~4.0 (3.65 data+bss image rounded to 1 MiB pages) |
| scratchpad/vu mem/KOS/stack | ~0.5 |
| **free for the arena** | **~2.4** (matches measured) |

Moving content out of main RAM:
* Sound banks / ADX: on PS2 they sit in IOP/SPU2 memory, **not in EE heaps** -> no main-heap saving; AICA RAM (2 MiB) is for the port's own audio buffers only.
* Textures: on PS2 the CPU-side copies are loaded by the area/PLAYER/CSD loaders into heaps and uploaded to GS by DMA. The port's converted `.DT` (pvrtex VQ) go straight to VRAM (8 MiB, `dc_tex.c`); frees the texture share of CSD (UI), PLAYER, AREA1..4 and PARTICLE after upload. UNMEASURED; textures are the largest share of AREA heaps (estimate 50-70 percent).
* Main-RAM blockers: .text 6.7 MiB (u64 registers double SH-4 code; `-Os`/32-bit register model/overlay of cold code could free 2-3 MiB) and PSDATA 4 MiB (data/bss image; the zero-fill bss part need not be backed twice).

### Which heaps must stay in main RAM
All (descriptors, block headers, objects hold pointers/vtables). Only the **bulk payload** of textures (-> VRAM) and streamable stage data can leave; stage geometry (VU1 data in the port goes through `dc_ps2hw`), Havok and scripts stay in TEMP/AREA.

### Proposed DC configuration (main-RAM bytes, targets until measured). Tier A = current 2.4 MiB arena, Tier B = after .text/PSDATA reduction frees ~3 MiB (arena ~5.5 MiB)
| heap | PS2 cfg1 title | DC title A | DC title B | PS2 stage cfg3 | DC stage B (min viable, UNMEASURED) |
|---|---|---|---|---|---|
| HSM | 0.4 KiB | 1 KiB | 1 KiB | same | 1 KiB |
| STATIC | 4.3 MiB | 0.55 MiB | 1.2 MiB | same | 1.2 MiB (persistent) |
| MESSAGE | 64 KiB | 48 KiB | 64 KiB | 64 KiB | 64 KiB |
| PLAYER | 700 KiB | 64 KiB | 128 KiB | 700 KiB | 350 KiB |
| CSD | 200 KiB | 200 KiB | 200 KiB | 300 KiB | 128 KiB |
| PARTICLE | 1000 KiB | 32 KiB | 64 KiB | 1.6 MiB | 400 KiB |
| AREA1 | 820 KiB | 160 KiB | 256 KiB | 2.4 MiB | 1.0 MiB |
| AREA2 | 820 KiB | 64 KiB | 128 KiB | 1.1 MiB | 0.5 MiB |
| AREA3 | 820 KiB | 32 KiB | 64 KiB | 10 KiB | 10 KiB |
| AREA4 | 1 KiB | 1 KiB | 1 KiB | 1 KiB | 1 KiB |
| TEMP_SMALL | 1.8 MiB | 128 KiB | 256 KiB | 1.5 MiB | 384 KiB |
| TEMP (remainder) | ~17 MiB | ~0.5 MiB | ~1.5 MiB | ~16 MiB | ~1.5 MiB |
| total | ~24 MiB | ~2.3 MiB | ~5.3 MiB | ~24 MiB | ~5.5 MiB |

Stage minimum depends on actual usage; stage heaps cannot be validated at <= 5.5 MiB without streaming. Treat these as the starting point and tune from measured high-water marks.

### Patch points (no game-logic change; platform data/hook only)
1. **Arena size**: replace `lui v0,0x180` at **0x4FE70C** (`skeleton+0x18 = 0x1800000`) by a DC budget (build-time constant, e.g. 0x520000), or better leave the code and make the `func_00501260`-based callback `0x5017F0` (+0x10 in table copied by `E4220`; registered at **0x4FF4B4**) clamp to DC size. This removes the 64 KiB retry loop.
2. **Per-mode sizes (main fix)**: overwrite the **config arrays at 0x7A65E0..0x7A6750 (12 x 0x30 bytes)** inside the PSDATA window before MemInit runs (i.e. in `dc_psmem` data setup, or a hook in front of `D6080` at the call site **0x4FE75C**). Same layout (12 s32 per cfg, -1/-2 sentinels), so `D61D0` is unchanged. Keep cfg0 (boot) and the F/R sentinels semantics; table 0x753F90 stays.
3. **Safety check** (new platform code, not in the game): after MemInit, assert `sum(fixed(cfg_k) w/ F substituted by cfg0) < block A size` for all k; log and halt otherwise (the original never checks). The check must also verify heap 11 `size > 0`.
4. **Measurement hook** in the DC platform (`dc_heap_report`): after each `D61D0` return (call sites 0xE7B... in modes) and at stage loaded, call `D63B0/D63D8/D6428` for i=0..11 (size, largest free, total free); log high-water to size the table in step 2.
5. **Texture upload free**: intercept in the DC texture path (the loader that fills area/PLAYER/CSD heaps) to free the CPU texture buffer after VRAM upload (`dc_tex.c`), never altering pointer lifetime assumptions of the original (verify the original does not re-read texture bytes; most GS-uploaded textures are freed by their loaders after DMA).
6. **Block B** (`gp-0x52EC`) is unused: ignore (hook +0x20 can return NULL).
7. Do not re-patch `Heap_Alloc`/`D61D0`; keep descriptor semantics (STATIC persists, heaps 2..11 are wiped at each mode switch = zero objects may survive a switch, so lifetime of nothing outside STATIC changes).

## 6. Open items (cheap to verify next)
* Run measurement hook with a minimal config (title = cfg1 at Tier A sizes) to confirm title fits and fix high-water marks.
* Identify the file-request heap-id field (+0xA0) setters per resource type to map loaders to AREA1..4 (only 6 direct pushes identified; the dynamic pushes at 0xD4914, 0xFD3A4, 0x218EC4, 0x21DAEC, 0x2407F4, 0x4FE7B4 take the id from objects).
* Confirm MClearResult uses cfg 8 (inferred from instruction before the `D61D0` call at 0x4ADFD8) and the exact stage-id to cfg mapping of Message_/MActionSonic selectors.
