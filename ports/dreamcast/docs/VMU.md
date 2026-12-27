# VMU saves and Maple peripherals (workstream doc)

The game's libmc + CMemoryCard code (save, overwrite, load, delete, format, and check state machines) stays unchanged.
`src/platform/dc_rpc_mc.c` serves its mcserv RPCs (0x80000400) on the VMU. The libmc structure layouts were
verified by disassembly and are listed in that file's header. `src/vmu/` holds the portable, host-tested layers.

## What the game stores (sizing)
| PS2 directory | files (size) | game checksum |
|---|---|---|
| `BASLUS-21846SYS` | data file of the same name (0x10 B), `vew.ico` (61,888 B), `icon.sys` (964 B) | over 0xC B |
| `BASLUS-21846DAT0..5` | data file (0x5490 = 21,648 B), `vew.ico`, `icon.sys` | over 0x5488 B |

- The game never reads `*.ico` back. The load path (0x4F7DC0) reads only the data file.
- The check path (0x4F8D90) needs `icon.sys` to exist with a size of exactly 0x3C4, otherwise it reports "damaged".
- **Space check.** 0x4F7960 sizes one directory as its files' 1 KiB clusters + (entries+1)/2 + 2:
  SYS = 1 + 61 + 1 + 2 + 2 = 67, one DAT slot = 1 + 61 + 22 + 2 + 2 = 88. 0x4FC2A0 precomputes that per (port, dir)
  (record + dir * 0x28 + 0x20, dir 6 = SYS); 0x4FD6D0 stores GetInfo's free clusters at record + 0x118.
  - Before a save, 0x4F8D90 state 5 -> 0x4F9100 compares free clusters with the ONE directory about to be written.
  - At boot, the AUTO_LOAD decision 0x50BE30 compares per card: no SYS and no DAT -> DAT0 + SYS (155); DAT slots but
    no SYS -> SYS (67); SYS but no DAT -> DAT0 (88); both present -> no check. Too little -> the "doesn't have enough
    free space ... Continue to launch the game?" dialog (SaveQuestionPS2_38/39).
- **Save icon.** MAutoSave init (0x4FC2A0 -> 0x4FD250) loads `ICONS/ICON.ICO` (61,888 B) from the disc through the
  game's file driver (ADXF_Open, ADXF_GetFsizeByte 0x6A2AC0 via driver op 0x502170) and keeps it resident; every save
  writes it as `vew.ico`. The Makefile copies it unchanged to the DC disc. Without it every save fails before any card
  access (0x4F9040 -> status -20, "Save failed") and 0x4FC2A0 sizes SYS as 6 clusters.
- **Real payload.** 123,776 of those 155 KiB are the two `vew.ico` 3D icons, which the VMU stores virtually (size
  only). What is stored per directory: SYS 16 B data + 964 B `icon.sys`; DAT 21,648 B data + 964 B `icon.sys`.
- **DAT data file.** u32 checksum (0x4F7630 over the next 0x5488 B), u32, then the slot record (0x34DD50 before
  every save): u8 slot, date/time at +8, u64 at +0x10, and at +0x18 a copy of the progress object P (0x546C B,
  func_00420340). File offset = P offset + 0x20. In P only these regions are ever written after the init memset
  (decomp audit): 8 areas x 30 stage records of 0x30 B at P+4 (only 109 records are real stages: 26/1/13/12/13/14/15/15
  per area), the {96,48,36,36} tables at P+0x2D50 (values 0..3), bit arrays at P+0x30B0, sub-object A at P+0x30CC
  (flags, small tables) and B at P+0x369C (selections, 0..3 tables, 8 x 30 stage-state records of 20 B). The other
  ~11 KB stay zero; an early save has 438 nonzero bytes. The stage-record words have no writer in the decomp (scores /
  times assumed).
- **icon.sys** is the same 964 bytes for every save of a directory: fixed colours/lights, the title
  "SONIC UNLEASHED SYSTEM DATA" / "...GAME DATA<n>" in full-width Shift-JIS, `vew.ico` x3 (`mcc_isys_template`,
  equal to the bytes the game wrote, host_test test_real). The game reads only its size.

## Storage format
- **Files.** Each PS2 top-level directory is stored as one VMU file, `SONICUL` + 4-char code + copy letter.
  - Examples: `SONICULDAT0A`, `SONICULSYS_B`, `SONICULROOTA`.
  - Other directory names use code `h` + 3 hex digits of the name's CRC.
- **File contents.** Each file is a standard VMS data file: description, app id `SONICUNLEASHED`, CRC-16, and one
  32x32 16-colour icon frame made at build time from the game's own save icon (see "VMS icon and LCD emblem").
- **Payload.** The payload is container `SUVM` v2. The layout is documented in `src/vmu/vmu_card.h`:
  - header: generation number, body CRC-32, header CRC-32
  - body: LZSS-compressed file table and file data. v2 LZ stream: extension byte 255 + u16 = matches up to 65,808 B
    (`src/vmu/vmu_util.h`), so P's zero regions cost a few bytes.
  - `icon.sys` (964 B) is stored XOR the directory's template: all zero for the game's own bytes, exact for any bytes.
  - Copies of earlier builds (v1: 273-byte matches, `icon.sys` as is, incompressible ones up to 46 blocks) are read
    unchanged; the game's next overwrite of that directory replaces them with a v2 copy (host_test test_oldformat,
    test_real; in game: old-format reload run below).
- **Size per copy** (VMS header 128 B + icon 512 B + container): SYS 2 blocks; DAT real early save 3 blocks (v1: 4);
  synthesized complete save 10 blocks (every stage record with scores up to 999,999, times, rings, ranks and counters,
  every table and flag of P filled); every stage-record byte random 16 blocks; incompressible 21,648 B 46 blocks.
- **Virtual `.ico` files.** These keep their size but not their bytes, and they read back as zeros.
- **Atomic update.**
  1. Write the other copy letter with generation+1.
  2. Read it back and compare.
  3. Delete the old copy.
- **Load.** Load uses the valid copy with the highest generation. A copy that fails CRC is ignored. A directory with no valid copy shows no files, so the game reports damaged data.
- **Write order (`src/vmu/vmu_fs.c`).** Data blocks, then FAT, then the single directory block. The directory block is the commit point.
  - The fs layer replaces KOS `vmufs_write`. KOS `vmufs_write` frees the old blocks first and rewrites all 13 directory blocks, which is not crash-safe.
  - A failed write after FAT and before the directory leaves leaked blocks. These are counted as free and reclaimed at the next save.
- **When data reaches the VMU.**
  - close of a written `icon.sys` (the game writes it last)
  - Flush or rmdir
  - an operation on another directory
  - GetInfo or Format
  - 3 s with no activity
- **GetInfo free clusters** (`mcc_free_clusters`, `src/vmu/vmu_card.h`). Budgets per VMU copy, VMS header and
  icon included: SYS 2 blocks (`MCC_SYS_BLOCKS`), DAT 11 blocks (`MCC_SLOT_BLOCKS`: the synthesized complete save's
  10 + 1 block margin). One budget DAT copy stays reserved for the atomic rewrite. With avail = free blocks - 11,
  the reported count is the PS2 size of the largest SYS + n DAT combination whose budget copies fit:
  `avail / 11 * 88 + (avail % 11 >= 2 ? 67 : 0)` (0 below 2).

  | free blocks | avail | reported | game check passes for |
  |---|---|---|---|
  | < 13 | < 2 | 0 | nothing |
  | 13..21 | 2..10 | 67 | SYS (67) |
  | 22..23 | 11..12 | 88 | SYS or DAT (88) |
  | 24..32 | 13..21 | 155 | SYS + DAT (155), the boot check of a card with neither |
  | 200 (empty) | 189 | 1563 | SYS + 17 DAT |

  Cluster order and block order of these combinations agree (SYS < DAT < SYS+DAT < 2 DAT ...), so every check
  against such a sum passes exactly when those copies fit (host_test: every block count 0..255 x SYS 0/1 x 0-4 DAT).
  A save larger than its budget (no real save: the 10-block complete save is the largest content found) is still
  written when the card has room; when it has not, the commit returns -3 with the old copy kept and the game reports
  the save as failed (host_test test_real: random stage records, 16 blocks, at exactly 22 free: saved, the next
  overwrite -3, previous save intact). The same holds when other games' files changed the card. Earlier mappings:
  worst-case (incompressible) budgets SYS 4 / DAT 46 = 50 / 92 / 96 free blocks (b18-b77); before that SYS 82.
- **Files not merged.** SYS and each DAT slot stay separate VMU files: the game commits one PS2 directory at a time,
  so a merged file would rewrite every slot on each save and need a rewrite reserve of the whole file. Separate files
  cost one 640-byte header + icon per directory (SYS 2 blocks in total).
- **Ports.** PS2 port n = the memory card in Controller A, Expansion Socket n+1 (A1, A2), fixed.
  - libmc ports are physical slots: a card keeps its port when another card is inserted or removed, and the game's
    messages name the slot ("MEMORY CARD slot 1", reworded to "Controller A, Expansion Socket 1"). The old
    "p-th card in A1, A2, B1, ... order" moved a card to another port when a card in front of it was plugged or
    pulled, and named the wrong socket.
  - PS2 pad 0 = Maple port A, so the save VMU sits in the player's controller (the usual Dreamcast layout).
  - A VMU only in B1 (or C/D) is not used: both ports report -10 and the game asks for a VMU in A1 (run_dc.sh b1only).
  - The first GetInfo after boot or insertion returns -1 (card changed), as libmc expects.
  - When no card is present, every call returns -10 (libmc ENODEV, game -120), which the game shows as "no memory
    card". A vibration pack in A2 is not a card (port 1: -10).
- **Memory.** dc_rpc_mc.c .bss is 25,272 B (was 80,620 B, docs/MEMORY_FIT.md #7, #8).
  - Per-call temporaries (commit: body + image + LZ match tables 32 KiB + read-back; load: image + LZ body; host-test
    peak 79,040 B for a DAT slot) come from one 128 KiB block carved out of the ANON pool for that call only
    (`mcc_t.work_get`, `dc_vm_anon_carve`; released after the call). In game the KOS heap has no 24 KiB hole left:
    with malloc the b19 DAT save failed ("Out of memory ... diff 24576", close -> -3 = libmc ENOSPC, nothing written,
    the RAM copy rolled back). No pool / no room: malloc (LZ tables missing -> body stored raw).
  - The two ports' `mcc_t` (22.6 KiB each) share a pageable 64 KiB page of their own (dc_vmem ANON, 0x52000000): it takes a frame at a
    memory card call and leaves it like any unused page. The worker's 500 ms check looks at it only after a call, until nothing is left
    to write (`busy[]`). Thread context only. Without an ANON pool (test ELFs) they come from malloc. Host test: tests/vmu/cardpage.sh.

## Ledger (PS2 operation -> DC replacement -> status -> evidence)
| PS2 op | DC replacement | status | evidence |
|---|---|---|---|
| mcserv GetInfo (type/free/format; -1 after a card change) | `mcc_getinfo` + Maple attach/detach generations | done | dc_test all phases, hotplug run, two-VMU run |
| Open/Close/Read/Write/Seek/Flush (head/tail split, scratch clear) | `mcc_*` in RAM; commit at `icon.sys` close/Flush | done | dc_test round trips (unaligned dst), host tests |
| Mkdir (Open 0x40), Chdir (old dir), GetDir (count only, then 10 per call), Delete/rmdir | `mcc_open/chdir/getdir/delete` | done | dc_test delete DAT3 (the game's 0x4F83D0 sequence), root listing 4+3 |
| SetFileInfo rename | `mcc_rename` (files only) | done (host) | host tests; not exercised by the game paths seen |
| Format / Unformat | removes only this game's files; an unformatted VMU gets a real format | done | phase 5: 0 game files, 200 free blocks |
| Save atomicity | A/B generations, read-back verify | done | flycast kill at writes 1,20,46,47 -> old save; 48,49,50 -> new save; host power-loss sweep: 41 old / 15 new / 0 lost |
| Corrupted save | CRC-32 / length / flag failure -> no files -> game "damaged" (-60 path) | done | phase 4: 1 bit flipped in DAT2 -> load reports damaged, other slots intact; host: copy truncated by one block, one-block garbage file under a game name -> damaged, other slots intact |
| Save size (v2 container) | icon.sys XOR template, long LZ matches, budgets SYS 2 / DAT 11 blocks | done | host test_real: real save SYS 2 + DAT0 3 blocks (v1 2 + 4), complete 10, old v1 saves load and are rewritten as v2; game runs below |
| Save icon `ICONS/ICON.ICO` (vew.ico source) | copied to the DC disc; ADXF_GetFsizeByte mapped (sdk_map) | done | b15 + icon: "Save failed" (-20, no card access) -> SYS created in game |
| Space checks (0x4F9100 per directory, boot 0x50BE30 SYS + DAT0) | `mcc_free_clusters` combination mapping over the save budgets (SYS 2, DAT 11 blocks) | done | host: thresholds 12/13, 21/22, 23/24 blocks, every SYS + n DAT sum 0..255 blocks, monotonic, VMU at exactly 13 free -> SYS saves, DAT refused, reload OK; real + synthesized complete saves within budget (test_real); game (Deck): full VMU at 12 free -> "24 free blocks" dialog, no save; save + reload, v1-card reload PASS (Tests) |
| Full VMU | free count per directory; commit failure -> -3, rollback | done | phase 4: other files fill VMU to 21 free blocks (40 before the budgets) -> new save refused (-90), overwrite -3, old save intact; host: over-budget save at 22 free, next overwrite -3 |
| No VMU / pulled mid-write | -10 (game: no card); rollback | done | no-VMU run (ports 0 and 1); hotplug: pulled at write 10 -> close -10, previous save loads after re-insert |
| Multiple VMUs | port n = A(n+1) | done | two-VMU run (A1 + A2): separate saves, both persist across restart; b1only run: B1 VMU -> -10 on both ports |
| Memory-card messages | build-time Dreamcast wording (`assets/tools/vmutext`) | done (asset checks) | `tests/vmu/text/check_vmutext.py`; in-game look needs a build with the plugin |
| Persistence across restarts | real VMU image (flycast `vmu_save_A1.bin`) | done | phases 2-5 read phase 1-4 data after emulator restarts |
| Non-blocking saves | weak `dc_sifrpc_defer/complete` + worker thread | done in adapter (the former tests/vmu/integration.patch is applied) | vmutest.elf: game thread free for 8,714 of 8,728 ms I/O; vmutest_sync.elf: blocking fallback, same results |
| PS2 browser save icon (vew.ico 3D model) | VMS header icon + VMU LCD emblem rendered at build time from that model (`assets/tools/vmuicon`) | done (host + test ELF) | `tests/vmu/check_icon.py` ALL PASS; `run_dc.sh lcd`: LCD overlay, icons in the saved VMU image; BIOS file manager not reachable here (HLE BIOS only) |
| padman actuators -> vibration pack | `dc_rpc_pad.c`: state kept only once the command is queued (EAGAIN retried each vblank), pack in either slot, stopped on port close/end | compile-checked | needs a run with the game (no pad test ELF) |
| DS2 pressure for triggers (L1/R1) | 0 below the digital threshold, then 1..255 | compile-checked | consistent with DS2 semantics (released = 0) |

## Measurements (flycast v2.7-93 headless, HLE BIOS, framebuffer emulation on, KOS 2.3; EMULATOR numbers)
Conditions: VMU in A1, synthetic save data (21,648 B with a semi-compressible head; "incompressible" = random).
Without the deferral patch every figure below is time the calling (game) thread is blocked. With the patch the game thread is free for the whole time.

| operation | time | VMU blocks r/w |
|---|---|---|
| mount (first GetInfo after boot or insert) | 249-279 ms | 15 / 0 |
| new SYS save | 377 ms | 2 / 4 |
| new DAT save | 1,104-1,224 ms | ~10 / 11-12 |
| overwrite DAT | 1,423-1,433 ms | ~10 / 13 |
| overwrite DAT, incompressible data | 4,966-5,171 ms | ~46 / 50 |
| cold load of one slot (first access) | 155-223 ms (SYS 76 ms) | ~10 / 0 |
| delete slot | 350-363 ms | 0 / 2 |
| format (game files only) | 1,162-1,167 ms | - |
| refused overwrite on a full VMU | 17 ms | 0 / 0 |
| in game: create SYS (AUTO_LOAD, b15 + icon) | 376 ms | 2 / 4; SYS = 2 VMU blocks (272-273 B compressed payload) |
| in game, v2 container (b77 + save budgets, Deck): create SYS / new DAT0 / SYS overwrite (Options) | 386 / 494 / 558 ms | 2 / 4, 3 / 5, 2 / 6; SYS 2 blocks (121 B payload), DAT0 3 blocks (750 B payload) |
| VMU pull seen / insert seen | 180 ms / 419-469 ms (includes mount) | - |
| VMU LCD emblem draw (`vmu_draw_lcd_rotated`, caller's time) | 35-36 us | one 200-byte Maple frame, answered 5.9 ms later (next vblank) |

- **Per-block cost.** A write is ~83 ms (5 Maple vblanks: 4 phases plus sync). A read is ~17 ms. KOS queues Maple frames only at vblank.
- **LCD cost.** Drawn at the first card access of a session and after each committed save: 8 draws over phase 1's
  7 saves + flush, 35-36 us each on the calling thread (the mcserv worker); save times unchanged (SYS 385 ms, DAT
  1,103-1,224 ms). The frame shares the vblank Maple DMA with pad polling; the next block I/O waits for it at most.
- **Space used.** 7 slots of the synthetic data used 59 of 200 blocks. PS2 free clusters went from 294 to 181
  under the old linear mapping (331 to 176 under the combination mapping, 1563 to 1035 under the save budgets).
  The game's own SYS + DAT0 (early story): 6 blocks (v1), 5 blocks (v2).
- **Baseline before this workstream.**
  - The old `dc_rpc_mc.c` kept one 100 KiB non-atomic `vmufs` file.
  - GetInfo/Format used the wrong port/slot offsets, GetDir put the size at the wrong offset, and Read did not clear head/tail.
  - Persistence was never tested, and the old code was not timed.

## Known differences from PS2
- `.ico` contents are not stored, so a PS2 3D-icon viewer would read zeros. The DC BIOS shows the VMS icon.
- A PS2 overwrite never needs more space. On the VMU, an overwrite can fail with -3 if other games' files have used up the shadow-copy reserve, and the previous save is kept.
- Format keeps other games' VMU files.
- Changes reach the VMU at the commit points listed above, not at every Write.
- Renaming top-level directories is not supported (the game never does it).
- Capacity:
  - A VMU has 200 blocks (100 KiB); the PS2 layout of SYS + one DAT is 155 KiB, of which 123,776 B are 3D icons.
  - The game asks for 24 free blocks for system data + one game slot (13 for system data, 22 for a slot): budgets
    for real saves (SYS 2, DAT 11 incl. the rewrite reserve logic above), not incompressible data (46 per slot).
  - A slot whose content would exceed its 11-block budget is still saved when the card has room, otherwise the
    commit fails with -3 and the previous save stays (the PS2 check would have passed).
  - The reported free space makes the game itself refuse the save gracefully, with Dreamcast wording.
- Fixed controller ports: PS2 pad 0 = Maple port A, memory-card port n = A(n+1); a VMU in B1-D2 is not used.

## VMS icon and LCD emblem (build time)
The PS2 browser shows each save with the game's 3D icon `ICONS/ICON.ICO` (Chip holding a chocolate bar; one shape,
520 triangles, 128x128 RLE texture). `assets/tools/vmuicon/vmuicon.py` renders that model once (front view, bust: the
top 80 %, z-buffered, 4x4 supersampled) and writes `build/vmu/vmuicon_gen.c` (Makefile rule; never tracked):
- `dc_vmu_icon_pal/bmp`: the VMS file icon of every save (SYS and DAT0-5), 32x32, 4 bpp, ARGB4444 palette: entry 0
  transparent, a dark outline ring, 14 colours (deterministic median cut + k-means in 4-bit space). One frame, no
  eyecatch (a VMS icon frame is always 4 bpp: a mono icon would not be smaller): header + icon = 640 B per file.
- `dc_vmu_lcd_bmp`: 48x32 mono emblem (silhouette outline + dark areas), drawn by `dc_rpc_mc.c` on the LCD of the VMU
  in use at the first card access of a session (boot check, card inserted) and again after each committed save.
  `vmu_draw_lcd` only queues one Maple frame (sent at the next vblank), so the caller is not held.
Deterministic (same input, same bytes); `tests/vmu/check_icon.py` checks the palette rules, the colour error against the
render, the LCD layout, and a SYS + DAT0 save through `src/vmu` with the generated arrays, parsed back by
`tests/vmu/vmu_ls.py` (VMS CRC, icon pixels).

## Dreamcast wording (build time)
`assets/tools/vmutext/vmutext.py` rewrites the memory-card messages in copies of the original message tables
(`converted/vmutext/<orig sha1>.<ext>`, `map.csv`, `report.tsv`); `afs_plugin.py` substitutes them into the AFS by
original sha1. Same AFS ids, file names, groups, cell names and calls; only cell text, appended glyph-table entries
and glyph pixels in empty atlas rows change.
- Tables: `4218_CautionMessage_ps2_Caution`, `4229_SaveMain_ps2_Save`, `4233_telop_text` (73 cells: 14 + 58 + 1).
  English only: the DC disc stores only the English tables, every language id aliases them (build_dc_afs.py).
- Rules (`wording.csv`): "memory card (PS2)" -> "VMU"; "MEMORY CARD slot N" -> "Controller A, Expansion Socket N";
  "at least N KB" -> VMU blocks under the same capacity mapping (system data 13, game data 22 blocks). The four
  messages naming both sizes (no VMU, SaveQuestionPS2_00/01; boot space check, _38/39) state the combined count
  instead ("At least 24 free blocks are needed to save system data and game data"): the PS2 sizes add up
  (67 + 88 = 155 KiB) but the DC counts share one rewrite reserve (13 + 22 would overstate it by 11).
- Glyphs a table lacks (V, x, 9, 0) are copied from a same-font table, fitted to the target font's metrics
  (or a 6 turned half a turn) into free atlas rows.
- Fit: text re-wrapped to the cell's widest original line (group window width at most); no cell gets more lines.

## Tests
```
. ./env.sh && make -f tests/vmu/Makefile host           # host: ASan/UBSan, power-loss injection at every write;
                                                        # VMU_REAL_IMAGE=<game-written vmu_save_A1.bin> (default
                                                        # build-vmu/real/vmu_save_A1.bin): real + complete saves
make -f tests/vmu/Makefile -j2 elfs                     # build-vmu/vmutest{,_sync,_novmu,_hotplug}.elf
sh tests/vmu/run_dc.sh                                  # phases 1-5 (async + sync), kill at write 20, no-VMU
KILLS="1 20 46 47 48 49 50" sh tests/vmu/run_dc.sh kills
sh tests/vmu/run_dc.sh hotplug ; sh tests/vmu/run_dc.sh two ; sh tests/vmu/run_dc.sh b1only
python3 assets/tools/vmutext/vmutext.py assets && python3 tests/vmu/text/check_vmutext.py   # wording + capacity mirror
make -f tests/vmu/Makefile icon                         # build-time VMS icon / LCD emblem (tests/vmu/check_icon.py)
sh tests/vmu/run_dc.sh lcd                              # LCD overlay on screen + draw cost + saved icons as PNGs
# in game (scripted input, tests/vmu/game/*.pad; VMU image kept in SYS between boots):
rm -rf build-vmu/sys_g; FLYCAST_FULLMMU=1 python3 tools/input/run_script.py tests/vmu/game/sys_create.pad GDI --system build-vmu/sys_g --out build-vmu/run_g1   # creates SYS
FLYCAST_FULLMMU=1 python3 tools/input/run_script.py tests/vmu/game/sys_reload.pad GDI --system build-vmu/sys_g --out build-vmu/run_g2   # reloads it (SYS-only card)
python3 tests/vmu/vmu_fill.py build-vmu/sys_f/dc/vmu_save_A1.bin 12   # full VMU: 12 free -> "not enough space"
OUT=build/run_vmu sh tools/run_game_vmu.sh GDI 3600                    # lead boot: VMU in A1, PNGs, fresh system dir
```
- Save budgets in game (b77 + v2 container, PROF=1 GDI on the Deck, 2026-12-14): b19_save.pad PASS (SYS 2 + DAT0 3
  blocks), b19_reload.pad on that card PASS (SYS overwritten in Options, DATA:1 loaded, story resumed), b19_reload.pad
  on a v1 card written by an earlier build (SYS 2 + DAT0 4 blocks) PASS (SYS rewritten as v2, the v1 DAT0 loaded),
  full_vmu.pad at 12 free PASS (no commit; dialog "At least 24 free blocks are needed to save system data and game
  data"); b19_bound.pad at 22 free with SYS on the card PASS (boot check and pre-save check pass, DAT0 saved, 19
  free after); `check_vmutext.py` ALL PASS (system 13, game 22, both 24).
- `run_dc.sh` builds a private copy of the headless frontend, `tests/vmu/mkfrontend.py` → `build-vmu/flycast-headless-vmu`.
  - The stock frontend sets only controller port 0, so flycast never configures expansion slots and no VMU is ever attached.
  - The copy also adds `--opt-at` and `--opt-on-serial`, which pull or insert devices at an exact point, and
    `FC_JOYPADS=N` (controllers in the first N ports, for the b1only case).
  - PNGs: write_png is replaced by a zlib writer (no libpng headers here); --png-every/--png-at/last.png are stock.
- The `--system` directory is kept between runs, so the VMU image persists.

## Needs physical hardware
- Real VMU write and read timing. Real flash may be slower than flycast's instant phases; check against the 83 ms per block figure.
- Behaviour when the VMU is pulled during a 4-phase block write: a torn block must be caught by CRC (host-tested only).
- Third-party memory cards with more than 200 blocks or non-standard root layouts. `vfs_mount` rejects bad geometry with "unformatted".
- Vibration pack strength mapping (fpow 1-7, freq 20) compared with the DS2 large/small motor.
- How the VMS icon and description look in the BIOS file manager (flycast here runs the HLE BIOS only: no file
  manager). How the LCD emblem looks on a real VMU (contrast, the 180-degree turn of a VMU seated in a controller).
