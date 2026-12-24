# Progress

## Milestones
- M1-M2 (2026-12-06): KOS toolchain, ELF + GDI boot in Flycast; ONEPS2.AFS extracted and catalogued (4,783 entries, 240,883 nested files).
- Asset conversion, all deterministic build-time scripts: textures VQ/PVN1 native leaves, DC AFS (DCZ2 chunked), audio to AICA streams/banks, movies 320x176. Disc fits the 1 GiB GDI cap; the release CDI (real movies) is 684 MB.
- AOT game pipeline (sessions 4-5, 2026-12-06/08): original code translated on the host (mwabi C++ ABI rewrite, mips2c incl. VU0, bin2asm, vtable closure, VU1 translator, per-unit gamelink cache). About 8,100 units linked.
- Platform layer: PS2 kernel/threads/SIF RPC replaced; GS -> PVR2 backend (src/pvr); AICA audio; Sofdec movies; VMU saves; Maple input; GD-ROM DMA; DC button prompts.
- Stock 16 MiB (sessions 6, 2026-12-09/10): code paging (COLD.BIN, VRAM L2), ANON/zram data paging, SE bank bypass, texture diet. Real hardware boots (user, b43).
- Sprint (session 7, 2026-12-13/14, b57-b150): direct VIF -> native kernel -> TA render path, about 60 exact game natives, translator 64-bit fixes, VMU save fix, newgame crash fix. DR 5.43 -> 7.33 updates/s (136.5 ms/update).
- Release (session 8, 2026-12-14, b151-b169): frame skip with options-menu row, draw distance x0.75, heaviest textures 1/8, GIF parse speedup, Havok broadphase native, release builds without stats/profiler, easy builder GUI. DR 134.7 -> 82.05 ms/update (g151). Release = `make dist` GDI + `make dist-cdi` CDI, both with real movies (HANDOFF.md).

## Known issues (as of 2026-12-14; current state: HANDOFF.md)
- 30 fps (33 ms an update) is not reached; plan docs/HW_33MS_PLAN.md.
- Frame Skip menu row: pad PASS, screenshot black (not visually confirmed).
- SE during gameplay unverified; reverb not reproduced; ARAM full (SPU2 mirror).
- User-reported 2026-12-10 and not re-verified: freeze after the opening Werehog movie; movie frame flicker.
- Non-English languages are not on disc (ids alias to English). Unknown formats: som, fco/fte, nep, mop, set, dat, spac.
- Git: Dreamcast work lives on `dreamcast-port` only; `main` is the PS2 baseline.

## Old handoff notes (moved from HANDOFF.md on 2026-12-24; history, not the current state)
Statements here (branches, next actions, speed, open items) describe their own date.

### 2026-12-22 06:10: console build 13 (hw-int 623e9018, merged into tex-b57)
- Deck Desktop: `SonicUnleashedDC-0730-623e9018` (main), `SonicUnleashedDC-0730-backup-201d12f4` (build 9, no new paging / layout). Each has a README with what to photograph.
- Emulator only: vis_chip_tut, dragon_road_a1, night 0x3C, hang_report, fatal_{fault,trap,abort,unhandled} PASS, 0 guard / fault lines, UI texture check PASS. Nothing here is proven on a console; the hang after GO! has no proven cause.
- Speed (Flycast): Dragon Road ~135-157 ms per update with frame skip off; tutorial and night ~95 ms per drawn frame, ~4 pictures/s with frame skip Auto. The perf line's U and /s flatter this; use F.
- Known faults: dark triangle spikes at the Dragon Road start, black radar bar at the start of night stages.
- Not merged (running streams): hw-shards, hw-upload (texture uploads, radar bar), hw-native, hw-fill (PVR render time estimate), hw-bench2 (self-playing bench disc).
- Plan: docs/HW_33MS_PLAN.md. Screens and perf line: docs/HW_DIAG.md.

### Release b169
- Branch tex-b57 at 3e9bd93c; pushed to `dreamcast-port` only. `main` is the PS2 baseline: Dreamcast work is never pushed or merged there (main was restored to the baseline tree on 2026-12-14 after an accidental merge).
- `make dist` -> GDI, `make dist-cdi` -> CDI (700 MB CD-R, 684 MB). Both carry the real movies and no developer tools: DIST_VARS forces NOSTATS=1, PROF=0 and every debug switch off (Makefile `DIST_VARS`).
- Easy builder: `easybuild/` (GUI; release profile unless "Include developer debug tools" is ticked; self-contained zips via `easybuild/package.sh`; README-EASYBUILD.md).
- Since b150: frame skip (b151; Auto default / Off / 2..16; options-menu row), draw distance x0.75 (b156), heaviest non-UI textures 1/8 per side (b158), Havok broadphase native 636AB0 (b155), SD i13/i20, GIF parse speedup (b163), release stat strip (b154/b161), easy builder (b152/b162).
- Measured (g151, b151, frame skip Auto, dev PROF build, Flycast, stock 16 MiB): Dragon Road 82.05 ms per update (12.19 updates/s) vs 134.7 on b150. 33 ms is not reached. b156-b169 gains (draw distance, textures, i20, GIF) are not measured in DR.
- Frame skip: `src/pvr/dc_gfx_policy.c` (dc_fskip_mode, dc_fskip_flip: a skipped frame runs the update, skips all DisplayerBase_vfunc01 draws and drops the frame's scenes). Menu: `src/platform/dc_fskip_menu.c` + `assets/tools/vmutext/fskip_menu.py` (Rumble row repurposed; value in the vibration save byte).
- Frame Skip menu: `tests/input/game/fskip_option.pad` PASSes and finds 64 records, but its screenshot was black, so the menu is not visually confirmed.

### Next actions
1. Visual check of the Frame Skip menu (fskip_option.pad screenshot black).
2. Measure b169 with a dev PROF build: DR and night (`tests/stage/dragon_road_a1.pad`, `tools/gates.sh N`).
3. AFS inflate during DR: `dc_inflate_fast_sh4` 4.6 ms/picture late in DR (streamed AFS entries are zlib; faster codec or raw storage for streamed entries).
4. L2 code-page copies: `vram_copy` 3.2 ms/picture (elastic code pool B in the resident worktree conflicts with b154+).
5. Open: render-helper #8 pviews, ANON working-set study (HEAPLOG), stage 0x0D needs a Holoska-progress save, the stage sweep never completed all 49 scenes, real-hardware checks (VRAM L2 `fmov.d`, PREF on P0, `movca.l` in vram_copy).

### Hard rules
- Stock 16 MiB only: `RAM32=1` / `--ram32` / 32 MiB options are hard errors.
- No new build switches; proven optimisations become defaults, superseded paths are deleted. All translation and conversion at build time.
- Stability (crashes, load times, loading screens, transitions) before perf; then optimise around real DC hardware.
- Pad wait steps are capped at 2 emulated minutes (`SEG_MAX`, tools/input/run_script.py). Caps: 4 emulators, 4 game links (`MEMGUARD_SLOTS`), dcport.slice 7 GiB (`tools/memguard.sh`).
- Git: Dreamcast work goes to `dreamcast-port` only.

### Build / test
```
. ./env.sh && tools/memguard.sh 4200 env MEMGUARD_EXCL=gamelink make -j6 gdi   # dev GDI (MOVIES=0, dummy movies) -> build/gdi/disc.gdi
make dist / make dist-cdi                                                       # release GDI / CDI, real movies
tools/gates.sh N                                                                # per-build gate (docs/TESTING.md); results in build/run_bN/
```
Game data: `~/Desktop/game` (complete, read-only). Toolchain: KOS `/opt/toolchains` (`. env.sh`). Emulator: Flycast 2.7 (`tools/run_flycast.sh`). Steam Deck second host: `tools/deck/deck.sh`.

### Open risks
- Real hardware: boots (user-tested b43); later builds unverified there. The VRAM L2 reads 64-bit VRAM with `fmov.d` (works in Flycast, unverified on a console).
- SE playback during gameplay and reverb (no AICA DSP program) are unverified; ARAM is full (SPU2 mirror 1680 KiB).
- User-reported 2026-12-10, not re-verified since: freeze after the opening Werehog movie into the first talk scene; movie frames flickering upward (gs_pvr.c movie sprite offset).
- Fixed and gated: newgame CSoundSq crash (b147), VMU save needs 24 free blocks, ANON/zram/L2 paging, stock-Flycast title hang (cold-code preemption).
- Dropped (measured, no gain): nncull flag-0x10 cull, disc read-ahead, sound-RAM zram tier.

History: `git log`.

### User-reported issues on the b168 release (2026-12-14, not yet investigated)
- Chip talk cutscenes run at ~7 fps.
- Stage starts: the screen can flash pink. Tutorial pop-ups: textures can vanish. Typical 12 fps, 30 fps only when nothing is happening.
- First suspects: frame skip (b151) drops whole frames' scenes, including render-to-texture captures that later frames sample, so try dropping only the to-FB scenes. Texture parking / VRAM ageing across skipped frames. Heaviest-texture 1/8 diet (b158). Check with FLYCAST runs of a stage start and a tutorial pop-up at `dc_fskip_mode = 0` against Auto.
- b170 raises the UI VQ gate to 40 dB (unreadable text); its UI RAM growth is unmeasured.

### Release CDI
- `make dist-cdi` builds the CDI with dummy movies again (b172): the real-movie CDI (785 MB) failed burned. The GDI keeps the real movies.

### Real hardware boot (2026-12-14 night)
- GDI layout: `make dist` uses `--layout end` (the real BIOS rejects `--layout compact`); the dist image is validated against the 1 GiB GDI cap.
- Hardware freezes/black screens after boot (b174-b180, read off the console with on-screen reports): corrupt VRAM. A .cold L2 code page read back from VRAM failed its checksum 17 times (breadcrumb row F), then the game deadlocked at the Sega intro (every EE thread in sem_wait).
- Root cause (b181): KOS sq_lock() retargets the store queues with the MMU on by writing UTLB data entries 62-63 from P1 code (mmu_set_sq_addr). The SH-4 guarantees memory-mapped TLB writes only from P2, followed by a pipeline sync. Otherwise a store-queue flush can still use the previous destination: TA data lands in texture VRAM (L2 code slots, the VRAM compressed store, textures) and texture data reaches the TA. Flycast applies the write at once, so it never shows this. Fix: `src/platform/dc_sqmmu.c` (`--wrap=mmu_set_sq_addr`): IRQs masked, written from P2, read back, 8 nops.
- b181 alone did not fix it on hardware (same hang, Sega logo audio cut at "S-"; the last disc read was SEGALOGO.AST).
- b182 (user: "make it go through the PVR"): no store queues anywhere at run time. TA lists (data, blank headers, end-of-list markers) go by PVR DMA with the list bookkeeping done in pvr_ta.c (pvr_state). Texture uploads use dc_vram_put (VRAM64 DMA, else 32-bit CPU stores to the uncached 64-bit area). Movie YUV rows go by DMA only; the movie texture clear is a CPU fill. Sound RAM small copies use spu_memload.
- b182 AICA: the channel monitor (MSLC) is selected by a 32-bit write of 0x280C followed by a 30 us settle before reading CA (0x2814) or EG (0x2810). Before, it was an 8-bit write to 0x280D read back at once: on hardware that can return the previously selected channel's position, so the AST stream player sees no progress and the game waits on the Sega logo audio. Flycast takes byte writes and updates the monitor at once. Sound RAM 16-bit edges are now 32-bit read-modify-writes.
- Kept as safety nets and diagnostics: COLDSUM.BIN page checksums (every page-in verified, a bad page is re-read from the disc); dc_crumb.c breadcrumb rows drawn into the scanned-out framebuffer (0/1 disc, 2-4 DMA, 5 movie, 6 TA, 7 flip, 8 audio, 9 tick, A TLB miss, B/C page-in/resume, D abort, E/F VRAM/page checksum); dc_hwwatch.c hang report (thread list); PVR render-timeout report.
- Gates should include a real-BIOS boot (system/dc/dc_boot.bin, reicast_hle_bios=disabled); Flycast does not model the caches, TLB write timing or VRAM corruption, so hardware remains the final check.

### Experimental disc I/O (ports/dreamcast/experimental_disc, started 2026-12-14)
- Goal: cut CPU spent on disc waits by replacing the PS2-shaped async path (gdrom reader thread + queue, adxf inflate
  worker, GetStat polling) with synchronous minimum-command reads on the caller's thread. Longer loads are accepted.
- Status (b188): ADXF synchronous, with no inflate worker, read-ahead or busy boost; 2 MiB commands; 32-sector
  streams. dc_disc keeps its `gdrom` thread: b186's threadless version hung on hardware before the first frame.
  Build: `make dist EXPDISC=1`.
- Previous status: first cut implemented (b186). Build with `make dist EXPDISC=1`; Deck: `tools/deck/deck.sh build TAG dist
  EXPDISC=1`. The default build is unchanged. Details and next steps: experimental_disc/README.md.
- b185 reverted b182's everything-through-PVR-DMA change: it caused unbearable flicker on hardware. The AICA 32-bit
  monitor fix stays.
- Next build:
  1. Copy src/platform/dc_disc.c and cri_adxf_dc.c into experimental_disc/ and slim them as the README says.
  2. Add the Makefile EXPDISC=1 switch.
  3. Build `make dist EXPDISC=1` on the Deck.
  4. Run the real-BIOS Flycast boot to the opening movie, then Dragon Road.
- Hardware state to carry into that build:
  - b182/b183 (no store queues, AICA 32-bit MSLC monitor) are pushed but not yet tested on the console.
  - b183 has a Flycast movie frame-drop regression versus b179 (b179 ~4%, b183 ~76%), parked by the user.

### b189 performance pass (untested, user request: no testing)
- Draw distance x0.6 (DC_GFX_FAR_SCALE, was 0.75).
- Auto frame skip aims at 33 ms per update, max 8 (FS_AUTO_TARGET_US / FS_AUTO_MAX in dc_gfx_policy.c, was 70 ms / 6).
- .cold L2 slot writes no longer read the 64 KiB VRAM copy back; one checksum per page-in (L2 hits are verified in
  l2_get only).
- Published as gdi_b189_expdisc (EXPDISC=1). If it crashes, revert ecd2081b and the following b189 commit first.
- Next perf work (user: no profiling run needed; do these directly):
  1. AFS entry codec: replace DCZ1 raw-deflate with the CLZ1/LZ4-style codec COLD.BIN already uses (src/mem/dc_lzp.c
     decoder, src/mem/tools/coldlz.c packer). Packer: assets/tools/build_dc_afs.py. Reader: cri_adxf_dc.c run_z.
     Deflate was 4.6 ms per picture late in Dragon Road. Caution: under EXPDISC the inflate now runs on the game
     thread (no idle-priority worker), so a faster codec matters more there.
  2. L2 code-page copies (vram_copy 3.2 ms per picture): grow the main-RAM frame pool for hot .cold pages, or pin the
     stage-play pages (cold_order.txt) so fewer pages cycle through VRAM.
  3. Translated-code quality (tools/mips2c.py, gamelink): drop the universal 8+8 argument spills for leaf calls;
     inline hot getters.
  4. Direct render kernels (VIF -> native kernel -> compact TA records) for the remaining VU1 programs.

### Perf rescue state (2026-12-20; directive docs/PERF_RESCUE.md)
- Integration branch tex-b57 (this worktree). Workstreams: worktrees `.claude/worktrees/ws-{render,disc,mem,xlate}` on
  branches ws-*. The lead merges with --no-ff. Next batch: branch batch2 (worktree ws-batch2) = tex-b57 + gamelink
  strided-holes fix (links ENM_KILLERBEE / ENM_EGG_TYPHOON_NIGHT / BOSS_EGGBEETLE, see docs/COMPLETENESS.md) + fused-join
  NLOOP guard; ws-xlate E1/E2 merges into it after review. Build it as b192p (full relink, OBJ_RECIPE bump).
- Merged into tex-b57, untested in game:
  - LZ AFS codec DCZ3/DCZ4 (byte-exact, 0.41x inflate time) and a 4-5x faster encoder;
  - lazy VU1 tail, fused join, fused 6acba9e3 kernel, all-behind kick skip (about 2% in sdviewta);
  - play-pin trade with lent slots, one hash per page-in, 32-bit now_ms;
  - division-free PS2 kernel time, bounded INTC alarm scan;
  - ENVX poll latch and memoised AICA conversions;
  - PROF builds force frame skip off (superseded by fix-fskip 2026-12-21: every build boots Auto, bench pads poke `&dc_fskip_mode 0`); tools/trapgate.py.
- Measurement: b190p (pre-merge) and b191p (merged tip) DR PROF runs on the Deck; results go to docs/PERF_LEDGER.md.
- Deck: sshd locked us out with "Not allowed at this time" (OpenSSH per-source penalty) after retry storms from
  several agents. Fix: the user restarted sshd. Rule: one Deck user at a time, ConnectTimeout >= 120, poll >= 3 min.
- Open: mesh-level cull in the game draw dispatch (ws-render round 4); per-mesh gs_pvr state/upload caching (needs a
  profile); hot translated gameplay natives (docs/HOT_GAME_FUNCS.md); overlay closure audit (ws-mem).
- CSD/HUD native render path (ws-xlate investigation, not built). The CSD 2.3 ms/frame is mostly the scene walk; the
  packet path already takes packed_fast. A direct emitter must keep chain order (525A30 writes into the DMA chain, which
  is parsed at the ch1 kick), the shared depth fit (textured CSD verts Q=1, depth on), c8lut RGB doubling, list choice
  and SCISSOR clip. Minimal hook: gs_pvr_vu_begin accepts a CSD tag without EOP plus an NREG 2 variant, and 525A30
  emits an in-chain record expanded at parse time. Probe the kick order and measure the packet share before building.
