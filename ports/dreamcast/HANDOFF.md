# Handoff (2026-12-14, release b169)

## Release b169
- Branch tex-b57 at 3e9bd93c; pushed to `dreamcast-port` only. `main` is the PS2 baseline: Dreamcast work is never pushed or merged there (main was restored to the baseline tree on 2026-12-14 after an accidental merge).
- `make dist` -> GDI, `make dist-cdi` -> CDI (700 MB CD-R, 684 MB). Both carry the real movies and no developer tools: DIST_VARS forces NOSTATS=1, PROF=0 and every debug switch off (Makefile `DIST_VARS`).
- Easy builder: `easybuild/` (GUI; release profile unless "Include developer debug tools" is ticked; self-contained zips via `easybuild/package.sh`; README-EASYBUILD.md).
- Since b150: frame skip (b151; Auto default / Off / 2..16; options-menu row), draw distance x0.75 (b156), heaviest non-UI textures 1/8 per side (b158), Havok broadphase native 636AB0 (b155), SD i13/i20, GIF parse speedup (b163), release stat strip (b154/b161), easy builder (b152/b162).
- Measured (g151, b151, frame skip Auto, dev PROF build, Flycast, stock 16 MiB): Dragon Road 82.05 ms per update (12.19 updates/s) vs 134.7 on b150. 33 ms is not reached. b156-b169 gains (draw distance, textures, i20, GIF) are not measured in DR.
- Frame skip: `src/pvr/dc_gfx_policy.c` (dc_fskip_mode, dc_fskip_flip: a skipped frame runs the update, skips all DisplayerBase_vfunc01 draws and drops the frame's scenes). Menu: `src/platform/dc_fskip_menu.c` + `assets/tools/vmutext/fskip_menu.py` (Rumble row repurposed; value in the vibration save byte).
- Frame Skip menu: `tests/input/game/fskip_option.pad` PASSes and finds 64 records, but its screenshot was black, so the menu is not visually confirmed.

## Next actions
1. Visual check of the Frame Skip menu (fskip_option.pad screenshot black).
2. Measure b169 with a dev PROF build: DR and night (`tests/stage/dragon_road_a1.pad`, `tools/gates.sh N`).
3. AFS inflate during DR: `dc_inflate_fast_sh4` 4.6 ms/picture late in DR (streamed AFS entries are zlib; faster codec or raw storage for streamed entries).
4. L2 code-page copies: `vram_copy` 3.2 ms/picture (elastic code pool B in the resident worktree conflicts with b154+).
5. Open: render-helper #8 pviews, ANON working-set study (HEAPLOG), stage 0x0D needs a Holoska-progress save, the stage sweep never completed all 49 scenes, real-hardware checks (VRAM L2 `fmov.d`, PREF on P0, `movca.l` in vram_copy).

## Hard rules
- Stock 16 MiB only: `RAM32=1` / `--ram32` / 32 MiB options are hard errors.
- No new build switches; proven optimisations become defaults, superseded paths are deleted. All translation and conversion at build time.
- Stability (crashes, load times, loading screens, transitions) before perf; then optimise around real DC hardware.
- Pad wait steps are capped at 2 emulated minutes (`SEG_MAX`, tools/input/run_script.py). Caps: 4 emulators, 4 game links (`MEMGUARD_SLOTS`), dcport.slice 7 GiB (`tools/memguard.sh`).
- Git: Dreamcast work goes to `dreamcast-port` only.

## Build / test
```
. ./env.sh && tools/memguard.sh 4200 env MEMGUARD_EXCL=gamelink make -j6 gdi   # dev GDI (MOVIES=0, dummy movies) -> build/gdi/disc.gdi
make dist / make dist-cdi                                                       # release GDI / CDI, real movies
tools/gates.sh N                                                                # per-build gate (docs/TESTING.md); results in build/run_bN/
```
Game data: `~/Desktop/game` (complete, read-only). Toolchain: KOS `/opt/toolchains` (`. env.sh`). Emulator: Flycast 2.7 (`tools/run_flycast.sh`). Steam Deck second host: `tools/deck/deck.sh`.

## Open risks
- Real hardware: boots (user-tested b43); later builds unverified there. The VRAM L2 reads 64-bit VRAM with `fmov.d` (works in Flycast, unverified on a console).
- SE playback during gameplay and reverb (no AICA DSP program) are unverified; ARAM is full (SPU2 mirror 1680 KiB).
- User-reported 2026-12-10, not re-verified since: freeze after the opening Werehog movie into the first talk scene; movie frames flickering upward (gs_pvr.c movie sprite offset).
- Fixed and gated: newgame CSoundSq crash (b147), VMU save needs 24 free blocks, ANON/zram/L2 paging, stock-Flycast title hang (cold-code preemption).
- Dropped (measured, no gain): nncull flag-0x10 cull, disc read-ahead, sound-RAM zram tier.

History: `git log`; PROGRESS.md for milestones; docs/ROADMAP_30FPS.md for the 30 fps plan.

## User-reported issues on the b168 release (2026-12-14, not yet investigated)
- Chip talk cutscenes run at ~7 fps.
- Stage starts: the screen can flash pink. Tutorial pop-ups: textures can vanish. Typical 12 fps, 30 fps only when nothing is happening.
- First suspects: frame skip (b151) drops whole frames' scenes, including render-to-texture captures that later frames sample, so try dropping only the to-FB scenes. Texture parking / VRAM ageing across skipped frames. Heaviest-texture 1/8 diet (b158). Check with FLYCAST runs of a stage start and a tutorial pop-up at `dc_fskip_mode = 0` against Auto.
- b170 raises the UI VQ gate to 40 dB (unreadable text); its UI RAM growth is unmeasured.

## Release CDI
- `make dist-cdi` builds the CDI with dummy movies again (b172): the real-movie CDI (785 MB) failed burned. The GDI keeps the real movies.

## Real hardware boot (2026-12-14 night)
- Cause found: the release GDI used `make_gdi.py --layout compact`, which the real BIOS rejects (it drops to the BIOS menu). b173 makes `make dist` use `--layout end` (1ST_READ.BIN at the end of the HD area, sparse 1 GB track03). In Flycast with a real BIOS (Deck ~/dc_bios.bin, reicast_hle_bios=disabled) it boots to the caution screen. Not yet confirmed on the console.
- The CDI (b172, dummy movies) also boots to the caution screen in Flycast with the real BIOS, but on hardware it showed a black screen with the VMU active. Once the GDI is tested on hardware, compare: if the GDI renders, the CDI issue is specific to CD (read speed, timeouts).
- Gates should add a real-BIOS boot run (copy dc_bios.bin to system/dc/dc_boot.bin, hle off); every earlier test used the HLE BIOS.
- UI text on the caution screen is still blurry with b170 assets: the RAM plan (ram_plan.py FLOOR ui=26) still forces VQ on UI textures.
