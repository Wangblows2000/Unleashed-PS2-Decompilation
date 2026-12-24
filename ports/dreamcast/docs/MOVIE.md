# Movies: native Dreamcast player behind the game's CRI Sofdec (MWSFD) API

Owner: movie workstream (`src/movie/**`, `tests/movie/**`, this file, `build-movie/`). Integration: `src/movie/integration.patch`. The lead applies it.

## Status (2026-12-08; updated 2026-12-10: dev GDIs use stub movies (MOVIES=0 default), the final GDI is `make MOVIES=1 gdi`; real movies play in the master GDI)
- MPEG-1 decoder, player, and MWSFD shim are linked into the game (b19). Dev GDIs (MOVIES=0) carry the video-only dummies; a private MOVIES=1 GDI plays SEGALOGO and the full opening M0_01 in game to `MOVIE END ... (end)` (measurements below).
- The game code above the CRI library is kept unchanged: MovieManager, the movie wrapper class, and the scripts. The CRI library (0x6D3D70..0x6DF170) is replaced at its API. One game function is also replaced: the wrapper's frame push 0x00240E10, which drives the PS2 IPU.
- Movie data is converted at build time only. Video: `assets/tools/convert_movies.py`, SFD -> `<NAME>.M1V` (MPEG-1, I/P only, 320x176). Audio: the AICA workstream's `src/aica/tools/aica_convert.py --only mov`, SFD -> `<NAME>.AST` (one-shot AST1, AICA ADPCM, 22,050 Hz, sample 0 = video frame 0; 92.86 MB for 58 movies). No runtime conversion. Dev GDIs omit movies (MOVIES=0).
- One movie-audio path (2026-12-08): the player plays the AST through `src/aica/aica_movie.h`, whose clock is the A/V master. The runtime ADX decode and KOS `snd_stream` are gone, and the KOS ARM driver is never loaded (it would clash with the game's direct AICA driving).

## Game-facing interface
Only one game caller uses Sofdec: the movie wrapper class at 0x00240650..0x00240E10 (object size 0x90). MovieManager uses it.

| Wrapper function (decomp) | Sofdec call | CRI address | Shim (`src/movie/dc_mwsfd.c`) |
|---|---|---|---|
| create 0x00240650 | mwPlySetCbFunc(0x00240590, 0) | 0x006A59A8 | `dc_mwPlySetCbFunc` (no-op) |
| create | mwPlyInitSfdFx(&{float vhz 59.94/50/60, ...}) | 0x006D7B58 | `dc_mwPlyInitSfdFx` |
| create | mwPlyCalcWorkCprmSfd(cprm) -> size; Heap_Alloc -> +0x04 | 0x006D3F08 | `dc_mwPlyCalcWorkCprmSfd` (326,112 B) |
| create | mwPlyCreateSofdec(cprm) -> handle at +0x00 | 0x006D4F08 | `dc_mwPlyCreateSofdec` |
| destroy 0x00240990 | mwPlyDestroy(h), then work freed by wrapper | 0x006D5510 | `dc_mwPlyDestroy` (unbinds texture) |
| destroy | mwPlyFinishSfdFx() | 0x006D7F08 | `dc_mwPlyFinishSfdFx` |
| status 0x00240AE0 | mwPlyGetStat(h) | 0x006DA170 | `dc_mwPlyGetStat` (runs `dcmv_update`) |
| update 0x00240A30 | mwPlyGetCurFrm(h, frm[0x28]) | 0x006D61B0 | `dc_mwPlyGetCurFrm` |
| update | mwPlyRelCurFrm(h) after the push | 0x006D6B50 | `dc_mwPlyRelCurFrm` |
| start 0x00240B80 | mwPlyStartFname(h, "PS2_MOV/MOVIEn/NAME.sfd") | 0x006D88A8 | `dc_mwPlyStartFname` |
| stop 0x00240BD0 | mwPlyStop(h) | 0x006D8D20 | `dc_mwPlyStop` |
| pause 0x00240C00 | mwPlyPause(h, sw) | 0x006D8E08 | `dc_mwPlyPause` |
| ispause 0x00240C30 | mwPlyIsPause(h) | 0x006D8690 | `dc_mwPlyIsPause` |
| time 0x00240C70 / CD0 / D20 | mwPlyGetTime(h, &count, &scale) | 0x006DA728 | `dc_mwPlyGetTime` |
| 0x00240D80 / 0x00240DB0 | mwPlySetAudioCh / GetAudioCh | 0x006D9C68 / 0x006D9CF0 | stored, one track only |
| 0x00240DE0 | mwPlySetOutVol(h, 0.1 dB) | 0x006DA858 | `dc_mwPlySetOutVol` (255 * 10^(v/200)) |
| frame push 0x00240E10 (game code) | FlushCache + IPU CSC copy 0x00240410 | - | `dc_mwsfd_frame_push` (replaced) |

The names come from CRI error strings in the function bodies and callees (`build-movie/probe/sfdx.py`). Argument use comes from the wrapper decomp. Patch hunk 2 adds each `sdk_map.txt` alias with its evidence line.

### Wrapper object (0x90 bytes)
- `+0x00` handle
- `+0x04` work buffer
- `+0x10` texture object (TEX0 at obj+0x38, upload packet pointer at obj+0x58)
- `+0x5C` TBP
- `+0x70` flags: 1 prep/playing, 2 playing, 4 new frame, 8 end, 0x80000000 error
- `+0x74` / `+0x78` two RGBA buffers, w*h*4 (not used on DC)
- `+0x7C` size
- `+0x80` buffer index

### Create parameter (0x3C bytes)
- `[0]` ftype: 1 SFD, 2 MPV video-only
- `[1]` max_bps (mbps << 20)
- `[2]` w, `[3]` h
- `[4]` frame pool
- `[5]` max_stm
- `[6]` work, `[7]` work size
- `[8]` composition mode

### MovieManager
- Functions: Init 0x0023B9F0, Exec 0x0023BC90, Play 0x0023BD30.
- Play formats the file name with `"%s/%s"`, using path `PS2_MOV` and the script name, e.g. `PS2_MOV/MOVIE1/M0_01.sfd`.
- Play calls Pause(0), then StartFname.
- Exec pauses the movie while game state func_00502480() >= 5.
- Scripts use `MovieManager_MOVIE_VIDEO_AUDIO` (ftype 1).

### Contract kept by the shim
- **Handle:** lives inside the wrapper's work buffer (magic 0x4D575344). The handle is valid from Create until Destroy. The wrapper frees the work after Destroy.
- **GetStat:** 0 stop, 1 prep, 2 playing, 3 end, 4 error. A missing converted file gives status 4 and the dev log line `MOVIE MISS <path>`.
  A missing `.AST` logs `MOVIE MISS <path>.AST` once the first picture is decoded (or at Stop/Destroy), unless the M1V
  carries the dummy marker (user data `DCMV:video-only` after the sequence header, `assets/tools/make_dummy_movies.py`;
  `m1v_dec.video_only`): development dummies are video-only by design.
- **Log lines (development):** `MOVIE: texture ...` once per handle (TEX0 size, create size, UV scale); `MOVIE SYNC <path>`
  every 10 s of movie time (shown frame time, master clock, A/V offset statistics, drops, underruns); `MOVIE END <path>
  (end|stopped|destroyed|restarted)` with the totals (frames decoded/shown/dropped, offset min/max/mean, late max).
- **GetCurFrm:** `frm[0]` is non-zero only when a new frame is ready. The caller zeroes the buffer. `frm[1]` is the frame id, `frm[2..3]` are w and h.
- **GetTime:** gives the shown frame's time. 29.97 fps returns count = frame*100, scale 2997. 30 fps returns count = frame, scale 30. When not playing it returns 0/1. Time is monotonic and stops during pause.
- **File names:** `.sfd` resolves to `.M1V` + `.AST` in the same directory, through the CRI ADXF layer (`cri_adxf_dc.c`, asynchronous ReadNw + GetStat; video 32 KiB and audio 32 KiB per read, to limit GD-ROM seeks between the files). ftype 2 means no audio. A missing `.AST` plays the video on the timer clock.
- **Volume:** SetOutVol's CRI 0.1 dB value goes straight to `aica_mv_set_db`.
- **Frame push:** flips +0x80 and clears the upload packet pointer obj+0x58, so no GS upload happens. It binds the front PVR texture to the texture object's `TEX0.TBP0` with `dc_gs_pvr_bind_dt_uv`. The game's draw code is unchanged and samples it. The fDtHeader is YUV422, non-twiddled, 512x256.
- **Display rectangle and UVs (decomp, followed as is).** MovieManager Init 0x0023B9F0 stores the ST corners
  (1/W2, 1/H2) .. ((w-1)/W2, (h-1)/H2), W2/H2 = power of two >= the script's w/h (MovieInitializeParameter; default
  320x240); func_0023C1C0 draws them on the quad it requests (flags 0x30000110), which on DC is the 640x360 letterbox
  at y 60..419 (16:9 in 640x480). The SFD picture is 512x360 in a GS texture of TW/TH 512x512 (all 58 movies); the DC
  picture is 320x176 in a 512x256 YUV texture. The binding scales the game's TEX0-normalized coordinates by
  us = 2^TW x 320 / (512 x 512) = 0.6250, vs = 2^TH x 176 / (360 x 256) = 0.9778 (read from TEX0 at every push), so the
  quad shows exactly the picture. Before (b18/b19): UVs normalized to the whole DC texture, the picture covered
  x 0..394, y 60..394 and the black padding the rest.

## Architecture
- **Decoder** (`m1v_dec.c`):
  - Own implementation of ISO 11172-2 I/P pictures. B/D pictures are skipped; the converter emits none.
  - Bit reader: 32-bit MSB cache.
  - VLC decoding: direct lookup tables.
  - IDCT: IJG-style islow integer, with DC-only and zero-AC shortcuts.
  - Motion compensation: 4-pixel SWAR.
  - Rows are emitted as soon as all their macroblocks are done.
  - Memory: 2 x mbs x 384 B reference frames.
- **Video output** (`dc_movie.c`):
  - Each macroblock row is packed into the PVR YUV converter's 4:2:0 layout (U 64, V 64, Y0..Y3).
  - Rows go to the TA YUV FIFO (0x10800000) through `dc_dma_pvr(..., DC_DMA_YUV)`, queued behind TA DMAs. `DCMV_F_SQ` selects store queues instead.
  - Rows are 512 wide (20 movie MBs + 12 black padding MBs). PVR_YUV_CFG = ((mbh-1)<<8)|(512/16-1).
  - The PowerVR2 writes a linear YUV422 texture, so the CPU does no colour conversion.
  - Double buffer: front/back flips when PVR_YUV_STAT confirms the last row.
  - VRAM: 2 x 512 x 192 x 2 = 384 KiB.
- **Audio** (`src/aica/aica_movie.c`, AICA-owned, used read-only):
  - The player owns the file reads. `aica_mv_poll` runs in every `dcmv_update` (also while paused) and copies 4 KiB blocks into a 2.2 s sound-RAM ring. The AICA decodes the ADPCM itself.
  - PREP ends when the first picture is decoded and `aica_mv_ready` (0.74 s prefilled). Frame 0 is converted, then `aica_mv_start` keys on: clock 0 = frame 0.
- **A/V sync:**
  - Master clock is `aica_mv_time_us` (samples played, from the AICA channel position). After the audio end the SH-4 timer continues from the total; without audio the SH-4 timer is the clock.
  - An underrun parks the audio and its clock crawls (172 samples/s), so video waits; stale audio is never played.
  - Frame n is due at n * period, with half a period of lead.
  - Late frames are decoded without conversion, at most 8 per update. These are the drops.
  - Pause parks the stream (the AICA cannot hold a channel). The clock freezes; on resume audio and clock continue 172 samples per paused second later (7.8 ms per second), so A/V stays locked.
- **Colour:**
  - The PVR YUV422 conversion is full-range: R = Y + 11/8 V'.
  - The converter maps BT.601 limited range at build time: Y' = (Y-16)*255/219, U'/V' gains 1.1735/1.161 (patch hunk 3).
  - Without this mapping, black shows as grey 16.
- **Threading:** none. Everything runs in the caller's thread, once per displayed frame, from the wrapper's status/update calls. Create and Destroy are on
  the thread that draws too, and have to be (they free through the PVR backend's queue, `gs_pvr_vfree` / `gs_pvr_vdrain`): of the game's
  threads one is the sound library's RPC server (created in 0x0068D110, entry 0x0068D0A8) and three are CRI's (0x006A5710 / 5798 / 5820,
  set up in 0x006A59C0); none reaches the wrapper, whose create 0x00240650 is called by 0x0023B9F0 alone and destroy 0x00240990 by it and
  0x0023BC40, both from game modules (tasks, their destructors, script calls) on the main thread. Dev builds report a call from another
  thread (`PVR-GUARD`).

## Licence
- The decoder, player, and shim are original code written for this port. No third-party decoder code is used.
- The VLC tables, zigzag order, and default intra matrix are transcribed from ISO/IEC 11172-2 (normative data) and cross-checked against FFmpeg's decoded output, not its source.
- pl_mpeg was considered but was not available offline, and downloads are not allowed.
- The repository has no LICENSE file yet. The code falls under whatever licence the project adopts, with no third-party obligations.

## Measurements (flycast emulator numbers, not hardware)
Test movie: MOVIE1/M3_04, 320x176, 30 fps, 600 frames (I 20, P 580), AST stereo 22,050 Hz (444,416 B), 20.02 s, 1 s pause at 12 s. Run with `--opt reicast_emulate_framebuffer=enabled`.

| Metric | Value |
|---|---|
| Frames decoded / shown / dropped | 600 / 600 / **0**; late_max 0; audio underruns 0; decode errors 0 |
| Decode + YUV submit ms/frame (in playback) | avg **7.424** (I 13.563, P 7.212), max 21.750 |
| Decode-only bench ms/frame | avg 6.564 (I 12.966, P 6.343), max 20.881 |
| Decode + YUV bench ms/frame, DMA | 7.426 |
| Store queues vs DMA, decode + YUV bench (pre-SWAR build) | 7.741 vs 7.527 ms: DMA saves 0.21 ms/frame |
| Row packing ms/frame | 0.70 (422 ms total); FIFO wait total 5 ms |
| `dcmv_update` per call | avg 4.288 ms (ADX path: 4.697), max 21.9 ms |
| Sync drift (pts - AICA clock at decode) | min 0, max 16.644, mean 7.395, last 15.102 ms; no accumulation (bounded by the half-frame lead) |
| Audio clock end / total / last pts | 20018 / 20020 / 19966 ms |
| Pause 1 s (60 vblanks) | video holds (frame 359), audio silent, pause_skip 172 samples = 7.8 ms |
| End-to-end, emulator capture (frames.csv vs audio.wav) | frame 0 5.6 ms before its audio; frames 1-200 video 11-17 ms after audio (mean 13.3 ms), i.e. within one field |
| Work / VRAM | dcmv 259,392 B (ADX path 361,792); shim work 326,112 B (412,224); aica_movie +40 KiB malloc; sound RAM 48 KiB; VRAM 393,216 B |
| ADX path for comparison (same movie, before 2026-12-08) | drift -3.673..16.055 ms mean 9.196; end-to-end video 8-25 ms early |

Microbench (ns, emulator): idct+put 11193, dc_put 335, mc16 full 3435 / h 17739 / hv 24235, idct 8978. MC and IDCT are the hot paths, about 2.3 and 2.6 ms/frame. SWAR MC is bit-exact with the scalar version. It gives -1.4 % decode in flycast; flycast's cycle model is coarse, so measure SWAR on hardware.

Decoder accuracy (host, every frame vs FFmpeg):

| Movie | Frames | Luma PSNR min (dB) | Max abs error |
|---|---|---|---|
| M3_04 | 600 | 58.31 | 4 |
| SEGALOGO | 117 | 61.22 | 3 |
| M8_11_1 | 255 | 57.74 | 5 |
| M0_06 | 5441 | 55.09 | 5 |

Integer IDCT differences only.

Shim contract test (flycast, AST audio): **PASS**. 600 frames pushed, 600 binds, tbp 2a40, end time 19966 ms, time never backwards, 60-vblank pause (audio RMS 0 during the pause, 2863 before, 6512 after), 2 opens, 33 asynchronous reads (32 KiB audio reads; ADX path: 50).

### In game (b19 + display/sync patch, private MOVIES=1 GDI `build-aica/gdi19r`, `tests/movie/opening_full.pad`, run `build-aica/run_open19`)
| Metric | SEGALOGO | M0_01 (opening, full) |
|---|---|---|
| Frames decoded / shown / dropped | 117 / 102 / 15 | 10,893 / 8,290 / 2,603; late max 23; underruns 0 |
| Player A/V offset (frame time - AICA clock at decode) | mean +7.0 ms, max +16.5 | mean -0.59 ms, max +16.6, min -525.6 (stall caught up by drops) |
| Accumulated drift (`MOVIE SYNC`) | - | frame 360,000 ms vs clock 360,002 ms (+2 ms after 6 min) |
| End-to-end (`av_sync.py`: captured PNG vs audio.wav) | picture 120.6 ms behind audio (8 captures) | 697 captures over 358 s: median -105.2 ms (picture behind audio), 5/95 % -681.9 / -52.8; per-minute medians -97.5..-115.2; drift of the medians **-0.27 ms/min**; audio rate 22,050.00 Hz exact, 361/361 windows matched |
| Display | x 0..639, y 59..419 (16:9 letterbox, MovieManager rectangle) | same |

- End-to-end vs player: the player's own offset (at decode) is -0.6 ms mean, the screen is ~105 ms behind (about 20 ms of it is capture granularity). The rest is display latency after decode: the picture is chosen at the game update, drawn by the game, then rendered and flipped by the PVR path, at ~25 game frames/s in flycast. Constant, no drift. Not compensated: PS2 has its own (shorter, 60 Hz GS) latency; measure on hardware before adding a display lead.
- Drops: the game presents 25.2 picture changes/s during M0_01 (frames.csv), so the game loop plus decode runs below 30 Hz in flycast. Standalone M0_06 drops 0. Measure on hardware before tuning.
- Dummy movies (b19, `build-aica/gdi19d`): SEGALOGO 117 decoded / 106 shown, mean +6.6 ms; M0_01 dummy `MOVIE SYNC` 10,000/9,992 and 20,000/20,008 ms (frame/clock); no `MOVIE MISS`.

### Snapshots (git-ignored, regenerate with the commands below)
- Current converter data (limited range): `build-movie/run/field_000300.png`, `field_000600.png`, `field_000900.png`.
  - Best-match frames 143 / 293 / 443.
  - RGB PSNR 25.60 / 27.08 / 25.04 dB vs the BT.601 reference. Picture is correct but washed out.
- With the `--pvr-levels` mapping (patch hunk 3): `build-movie/run_full/field_000300.png`, `field_000600.png`, `field_000900.png`. RGB PSNR 41-44 dB.

## Tests
```
. ./env.sh && tools/memguard.sh 1200 make -C tests/movie -j2 [MOVIE=MOVIE1/M3_04]
tools/memguard.sh 1200 make -C tests/movie hostcheck          # host decoder vs FFmpeg, every frame (>= 35 dB)
OUT=build-movie/run WALL=200 TMO=260 tools/run_flycast.sh build-movie/movietest.elf 4000 'MOVIETEST: exit'
OUT=build-movie/run_shim WALL=200 TMO=260 tools/run_flycast.sh build-movie/shimtest.elf 4000 'SHIMTEST: exit'
python3 tests/movie/check_png.py build-movie/host/m3_04_dc.yuv 320 176 build-movie/run/field_000*.png
```
- `movietest_sq.elf` runs the store-queue variant.
- In game (input harness, see docs/INPUT_TEST.md): `tests/movie/attract_movies.pad` (attract cycle, skip, title), `tests/movie/opening_full.pad` (whole M0_01 to `MOVIE END ... (end)`; MOVIES=1 GDI), `tests/movie/movietest_av.pad` (standalone capture).
- A/V offset from a capture: `ANALYZE_AST=$PWD/tests/aica/analyze_ast.py tools/memguard.sh 600 python3 -I tests/movie/av_sync.py <run dir> <M1V> <AST> --prefix m_`. Streams the M1V (ffmpeg pipe) and the wav; peak RSS 67 MB (dummy) / 204 MB (SEGALOGO) / 247 MB (full M0_01, 760 PNGs, 215 s). Video-only dummies: picture time vs emulated time.
- Serial lines are prefixed `MOVIETEST:` / `SHIMTEST:`.
- Test data is embedded from `assets/converted/movie` (M1V) and `build-aica/disc/PS2_MOV` (AST, AICA workstream), both git-ignored. Output goes to `build-movie/` only.

## Integration (`src/movie/integration.patch`; apply `src/aica/integration.patch` first, then `patch -p1 --dry-run` is clean)
1. Makefile: add the three `src/movie` sources to SRCS (hunk based on the AICA-patched Makefile).
2. `sdk_map.txt`: MWSFD block (17 Sofdec aliases + 0x00240E10). The CRI library then drops out of the link closure.
3. `yuv_scale.py --pvr-levels`: build-time level mapping.
4. `convert_movies.py`: video only, with a `converted/movie/LEVELS` marker so existing videos are re-converted once. M1V files are staged into `$(DISC)/PS2_MOV/<dir>/` as hard links; before this, no pipeline stage filled `$(DISC)/PS2_MOV`, whose files were stale copies from 2026-12-06. Stale `<NAME>.ADX` files are deleted. Then `make MOVIES=1 assets` (the AICA `movie_audio` stage writes the AST files).

Then check in game: the SEGALOGO/opening movie trigger, the MovieManager end transition (flag 8), and the skip path (Stop).

## Open
- The wrapper (0x00240650) still allocates its two w*h*4 RGBA buffers, 614 KB at 320x240, unused on DC. Removing them means changing game code; left as is until memory is short.
- The bilinear filter blends the picture's last column/row with the texture padding: x 639 and y 59/419 are one
  pixel darker (picture border only).
- The texture is bound by TBP0 on every new frame. An unrelated IMAGE upload into the same GS region (CTextureSwap shared area) unbinds it until the next frame.
- `SetAudioCh` is ignored: the converted AST has one track.
- Pause resumes 7.8 ms of audio per paused second later than PS2 (AICA park; AICA workstream, docs/AICA.md).
- `assets/tools/disc_budget.py` labels every non-M1V file in PS2_MOV "movie audio (ADX)"; the AST files are counted there under the old label (asset workstream).
- `src/dma/dc_dma.c` (not owned here): the chunk loop advances dst for `kind != DC_DMA_TA`, including YUV. This is harmless because the whole 0x108xxxxx range is the YUV FIFO. Reported to the DMA owner.

## Physical-DC checks needed
- ms/frame for I/P pictures and MC/IDCT. Flycast does not model SH-4 caches and pipeline. P frames need < 33 ms with the game's own frame work.
- YUV converter register order and PVR_YUV_STAT completion while TA DMA is active, and FIFO DMA throughput.
- YUV422 levels: check that the `--pvr-levels` mapping gives BT.601 colours on a real TV/VGA output.
- A/V latency: AICA channel position vs audible output. The emulator shows video 11-17 ms after audio.
- Pause/resume (park) and underrun behaviour on AICA, with real GD-ROM seeks between the M1V and AST reads.
