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
- The PS2 space check (0x4F7960) needs 88 clusters for one DAT directory and 67 for SYS.

## Storage format
- **Files.** Each PS2 top-level directory is stored as one VMU file, `SONICUL` + 4-char code + copy letter.
  - Examples: `SONICULDAT0A`, `SONICULSYS_B`, `SONICULROOTA`.
  - Other directory names use code `h` + 3 hex digits of the name's CRC.
- **File contents.** Each file is a standard VMS data file: description, app id `SONICUNLEASHED`, CRC-16, and a 32x32 icon. The icon is an original ring emblem; no game art is used.
- **Payload.** The payload is container `SUVM` v1. The layout is documented in `src/vmu/vmu_card.h`:
  - header: generation number, body CRC-32, header CRC-32
  - body: LZSS-compressed file table and file data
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
- **GetInfo free clusters.** Reported as `max(0, free blocks - 46) * 88 / 46`. This is the worst case for an incompressible slot plus the shadow copy, so the game's own space check refuses a save before the VMU really runs out.
- **Ports.** PS2 port p is the p-th memory card in A1, A2, B1, … order.
  - The first GetInfo after boot or insertion returns -1 (card changed), as libmc expects.
  - When no card is present, every call returns -10, which the game shows as "no memory card".
- **Memory.** dc_rpc_mc.c .bss is 25,204 B (was 80,620 B, docs/MEMORY_FIT.md #7, #8).
  - The LZ match tables (32 KiB) are malloc'd for each `vmu_lz_compress` call. Without memory, compress returns 0
    and the body is stored raw (an unchanged path, also taken when compression does not pay).
  - Port 0's `mcc_t` is static. Port 1's (22.6 KiB) is malloc'd when its first card is seen and then kept. Without
    memory, port 1 reports "no card".

## Ledger (PS2 operation -> DC replacement -> status -> evidence)
| PS2 op | DC replacement | status | evidence |
|---|---|---|---|
| mcserv GetInfo (type/free/format; -1 after a card change) | `mcc_getinfo` + Maple attach/detach generations | done | dc_test all phases, hotplug run, two-VMU run |
| Open/Close/Read/Write/Seek/Flush (head/tail split, scratch clear) | `mcc_*` in RAM; commit at `icon.sys` close/Flush | done | dc_test round trips (unaligned dst), host tests |
| Mkdir (Open 0x40), Chdir (old dir), GetDir (count only, then 10 per call), Delete/rmdir | `mcc_open/chdir/getdir/delete` | done | dc_test delete DAT3 (the game's 0x4F83D0 sequence), root listing 4+3 |
| SetFileInfo rename | `mcc_rename` (files only) | done (host) | host tests; not exercised by the game paths seen |
| Format / Unformat | removes only this game's files; an unformatted VMU gets a real format | done | phase 5: 0 game files, 200 free blocks |
| Save atomicity | A/B generations, read-back verify | done | flycast kill at writes 1,20,46,47 -> old save; 48,49,50 -> new save; host power-loss sweep: 41 old / 15 new / 0 lost |
| Corrupted save | CRC-32 failure -> no files -> game "damaged" (-60 path) | done | phase 4: 1 bit flipped in DAT2 -> load reports damaged, other slots intact |
| Full VMU | conservative free count; commit failure -> -3, rollback | done | phase 4: other files fill VMU to 40 free blocks -> free 0, new save refused (-90), overwrite -3, old save intact |
| No VMU / pulled mid-write | -10 (game: no card); rollback | done | no-VMU run; hotplug: pulled at write 10 -> close -10, previous save loads after re-insert |
| Multiple VMUs | port 1 = second card | done | two-VMU run: separate saves, both persist across restart |
| Persistence across restarts | real VMU image (flycast `vmu_save_A1.bin`) | done | phases 2-5 read phase 1-4 data after emulator restarts |
| Non-blocking saves | weak `dc_sifrpc_defer/complete` + worker thread | done in adapter; needs lead patch `tests/vmu/integration.patch` | vmutest.elf: game thread free for 8,714 of 8,728 ms I/O; vmutest_sync.elf: blocking fallback, same results |
| VMU LCD / BIOS icon | original ring emblem (LCD on insert, VMS header icon) | implemented, not visually verified | VMS CRC-16 checked by host tests; no BIOS screenshot taken |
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
| VMU pull seen / insert seen | 180 ms / 419-469 ms (includes mount) | - |

- **Per-block cost.** A write is ~83 ms (5 Maple vblanks: 4 phases plus sync). A read is ~17 ms. KOS queues Maple frames only at vblank.
- **Space used.** 7 slots of the synthetic data used 59 of 200 blocks. PS2 free clusters went from 294 to 181.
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
  - Worst case, all 7 slots incompressible: 2 + 6 × 46 blocks, which is more than 200.
  - Real save data is expected to compress well, but this is unmeasured until the game saves.
  - The reported free space makes the game itself refuse the save gracefully.
- Fixed controller ports: PS2 pad 0 = Maple port A, as is usual on Dreamcast.

## Tests
```
. ./env.sh && make -f tests/vmu/Makefile host           # host: ASan/UBSan, power-loss injection at every write
make -f tests/vmu/Makefile -j2 elfs                     # build-vmu/vmutest{,_sync,_novmu,_hotplug}.elf
sh tests/vmu/run_dc.sh                                  # phases 1-5 (async + sync), kill at write 20, no-VMU
KILLS="1 20 46 47 48 49 50" sh tests/vmu/run_dc.sh kills
sh tests/vmu/run_dc.sh hotplug ; sh tests/vmu/run_dc.sh two
```
- `run_dc.sh` builds a private copy of the headless frontend, `tests/vmu/mkfrontend.py` → `build-vmu/flycast-headless-vmu`.
  - The stock frontend sets only controller port 0, so flycast never configures expansion slots and no VMU is ever attached.
  - The copy also adds `--opt-at` and `--opt-on-serial`, which pull or insert devices at an exact point.
- The `--system` directory is kept between runs, so the VMU image persists.

## Needs physical hardware
- Real VMU write and read timing. Real flash may be slower than flycast's instant phases; check against the 83 ms per block figure.
- Behaviour when the VMU is pulled during a 4-phase block write: a torn block must be caught by CRC (host-tested only).
- Third-party memory cards with more than 200 blocks or non-standard root layouts. `vfs_mount` rejects bad geometry with "unformatted".
- Vibration pack strength mapping (fpow 1-7, freq 20) compared with the DS2 large/small motor.
- How the VMS icon and description look in the BIOS file manager. How the LCD emblem looks on a real VMU.
