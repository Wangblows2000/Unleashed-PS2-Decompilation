# Progress

| Date | Milestone |
|---|---|
| 2026-12-06 | Toolchain; ELF and GDI boot in the emulator; game archive catalogued |
| 2026-12-06 to 08 | All game code translated and linked; platform layer (PVR, AICA, movies, VMU, pad, disc) |
| 2026-12-09 to 10 | Fits stock 16 MiB (code and data paging); boots on real hardware |
| 2026-12-13 to 14 | Native VIF to PVR render path; release build, disc builder (its frame skip option was removed on 28 Dec) |
| 2026-12-20 to 27 | Native replacements of the hot game functions; code order for the 16 KB caches; console benchmark disc |
| 28 Dec 2026 | Releases `863070b27` (10:00), `52676467f` (batches A and B; crashed in the menu on the console) and `26a47a108` (crash repaired, counter line off; emulator only), stock 16 MiB; 40 ms: not reached in every stage and boss. Optimisation halted by the user |

Current state: `HANDOFF.md`.
