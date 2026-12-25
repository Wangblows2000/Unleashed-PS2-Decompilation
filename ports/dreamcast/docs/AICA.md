# AICA audio (workstream: src/aica, tests/aica, build-aica)

The game's sound calls are unchanged: the EE side (game code + CRI libraries) still issues SNDF / SFSV / libsd-remote /
DTX RPCs and opens ADX/AIX files by name. The IOP side is replaced: the original sound driver SNDFI.IRX (Sega SNDF
v2.28) is AOT-translated to C (`src/aica/tools/irx2c.py`) and runs on the SH-4 against a libsd implemented on the
AICA registers. **No runtime audio conversion**: SE banks and ADX/AIX streams are converted at build time
(`src/aica/tools/aica_convert.py`); at runtime the SH-4 only moves data into sound RAM and programs voices. A
runtime miss logs `AICA MISS ...`, plays silence, and is a build-coverage bug.
Numbers marked (emu) are flycast measurements (`reicast_emulate_framebuffer=enabled`), not hardware.

## Op -> replacement

| Original (EE call -> IOP) | Replacement | Status | Differences | Evidence |
|---|---|---|---|---|
| SNDF RPC 0x534E4446 (init 0x1300/0x100/0x1600, bank load 0x700/0x300/0xA00, SE/MIDI ops) | SNDFI.IRX translated (`sndfi_gen.c`, irx2c), `iop_env.c` threads/timer 200 Hz/IOP heap, `sndf.c` dispatch | V (emu) | none in driver logic | test_sndf: 3 banks load + validate "ps2_DTPK"; 20 SEs play |
| SFSV RPC 0x53465356 (0xA40-byte packet: 128 x 20-byte cmds; SE start/pitch/vol/stop, bank reset) | same translated driver | V (emu) | - | test_sndf: SE ids (index<<16 \| bank id) start/stop, volume -> gain |
| libsd remote 0x80000701 (`sceSdRemote`: Init, Set/GetParam, Set/GetSwitch, SetAddr, VoiceTrans, status) | `sndf.c dc_sdr_rpc` -> `aica_sd.c` | V (emu) | VoiceTrans read-back unsupported (unused); transfers synchronous (status = done) | test_sndf verify: AICA RAM read-back = expected, 0 mismatches |
| libsd imports of the IOP module (sceSdInit/SetParam/GetParam/SetSwitch/GetSwitch/SetAddr/VoiceTrans/SetEffectAttr) | `iop_libsd.c` -> `aica_sd.c` | V (emu) | **SPU2 reverb not reproduced** (no AICA DSP program yet; logged once) | |
| SPU2 voices 2 x 24 | AICA channels 0..47 (core c voice v -> 24c+v); pitch = SPU2 pitch x 48000/4096 -> AICA OCT/FNS; ADSR from SPU2 ADSR1/2; ENVX via EG + one-shot end (SGC) | V (emu) | AICA EG/pan law differ from SPU2 in detail; pitch quantised to the AICA FNS step (<= 0.05 %) | analyze_se.py: corr 0.997 mean / 0.992 min over 20 SEs vs exact SPU2 decode, same dominant frequencies |
| SPU2 ADPCM waves (VAG blocks in SPU RAM) | build-time: `vag2aica -k 16` re-encodes every block to AICA ADPCM inside the bank file (same size/layout, block = {0xF0, flag, 14 bytes}); runtime: block-linear copy (16 -> 14 bytes, SPU addr x 7/8) into a 1680 KiB sound-RAM mirror | V (emu) | 4-bit AICA ADPCM has no filter/shift per block: conversion SNR ~18-20 dB vs the SPU2 decode (beam search, +0.7..1.1 dB over greedy) | test_sndf_conv: preconv 46468 blocks, miss 0 |
| DTX RPC 0x90000200 (SJX, PS2RNA, remote SJ, DTR rings) | `src/platform/dc_rna.c` (16-bit PCM rings on AICA channels 48..63) | V (emu), **interim** | carries EE-decoded PCM (runtime ADX decode on SH-4); with the shim linked only for non-AST1 starts (AICA MISS) and Sofdec movie audio | docs/AUDIO_PS2RNA.md |
| ADX/AIX streams (EE ADXT/AIXP decode -> PS2RNA) | build-time: vgmstream decode -> `adx2aica` -> AST1 (AICA ADPCM, block-interleaved, converged loop transition); runtime: `aica_ast.c` ring of 6 x 8192 samples per channel, PCMS 3 (long stream), refill by G2 DMA | V (emu) player + shim | 48 kHz music resampled to 32 kHz at build time (disc-budget policy, as convert_audio.py); AICA rate quantisation compensated by a rate lock; AICA ADPCM vs (resampled) original: music median 30.0 dB, voice 24.1 dB | test_ast: output = AICA decode of the file (corr 1.000000, 70 dB), seams clean, no drift; 32 kHz seams = continuous resample (33-35 dB in +-50 ms, same as elsewhere) |
| ADXT/AIXP API (game -> CRI library) | `cri_adxt_dc.c`: 18 `--wrap` entry points -> aica_ast; everything else falls through to the translated CRI code | V (emu); game link pending (integration.patch) | pause = park (mute + 172 smp/s: resumes 3.6 ms of audio per paused second later at 48 kHz; the AICA ADPCM state cannot be saved, see Movie audio); loop-off takes effect at the next loop end not yet buffered (<= 1 ring ahead, CRI also decides at read time) | test_adxt + analyze_adxt.py: 31 checks pass (below) |
| Sofdec movie audio (SFD stream 0xC0, ADX 48 kHz stereo; DC: `<NAME>.ADX` 22,050 Hz decoded at runtime) | build-time: `aica_convert.py --only mov` -> one-shot AST1 `<NAME>.AST` (22,050 Hz); runtime: `aica_movie.c` (API for src/movie, A/V master clock) | V (emu) API + test; used by the movie player (src/movie: M3_04 600/600 frames, video trails audio 11-17 ms, emu) | pause skips 172 samples per paused second (7.8 ms/s, park); AICA ADPCM vs the 22,050 Hz ADX: -2.0 .. +1.5 dB | test_movie + analyze_movie.py (below) |

## Formats
* **Pre-converted SE bank**: original ps2_DTPK file, same size; every 16-byte SPU2 ADPCM block of the SPU part becomes
  `{0xF0, original flag byte, 14 bytes AICA ADPCM}` (0xF0 cannot occur: VAG filter nibble 0xF is invalid). Waves start
  from the AICA key-on state; loop/end flags keep driving wave records. IOP-side data untouched.
* **AST1 stream** (`src/aica/aica_ast.h`): 2048-byte header; main stream `[0, end)` in blocks of 8192 samples,
  channel-interleaved per block, one continuous ADPCM state per channel; loop transition = `[P, loop_end) ++
  [loop_start, Q)` encoded from the main state at P (P = block boundary <= loop_end; Q = first block boundary where the
  re-encoded state equals the main state). After the transition the main blocks decode bit-exactly as on the first
  pass, so loops are sample-exact; odd loop lengths continue at a nibble offset (tested). Channels identical to the
  first channel of their layer are dropped; AIX layers kept as separate channels (`layers`, `pans`, `chmap` fields) so
  per-layer volume stays controllable.

## Measurements (emu)
| What | Before | After |
|---|---|---|
| SE bank load (obj_cmn / obj_cmn_sonic / system_menu) | 159 / 421 / 635 ms (runtime VAG->AICA conversion) | 6 / 16 / 24 ms (copy only) |
| SE driver: IOP busy (200 Hz tick + SFSV) | - | 3.29 % SH-4 |
| Music stream, stereo 48 kHz (MENU.ADX) | 2.43 % ADX decode (dc_adx.c, native C) + 0.42..0.50 % PCM upload = ~2.9 % (the in-game path decodes with translated ADXT code: higher) | **0.08 %** (refill 135 us per 8 KiB, G2 DMA); 0.22 % with odd loop length |
| SE VoiceTrans upload (3 banks, 743 KB) | 40.5 ms CPU copy | 39.0 ms with `aica_xfer` (645 KB by G2 DMA): dominated by the 16->14 block re-layout, not the copy; SE output unchanged (corr 0.997 / min 0.992) |
| Stream data volume | 192000 B/s PCM | 48000 B/s ADPCM |
| Sound RAM per stream | 2 x 16 KiB PCM rings (dc_rna), 0.17 s buffer | 24 KiB per stored channel (stereo 48 KiB, AIX 3 ch 72 KiB), 1.0 s (48 kHz) / 1.5 s (32 kHz) buffer |
| Shim test (test_adxt, 32.4 s, 4 native streams incl. 3 ch AIX, in-memory disc) | - | worker 0.75 % SH-4 (includes the memcpy of the in-memory disc reads; GD-ROM reads are DMA), 58 reads of 16 sectors |
| Movie audio, stereo 22,050 Hz (test_movie, M1_01 108 s, 60 Hz polls) | ADX decode in the movie player (dc_adx.c): ~1.3 % (MENU.ADX figure scaled to 22,050 Hz, not measured) | **0.143 % SH-4** (poll avg 28 us incl. the source memcpy, clock read 1.2 us); sound RAM 48 KiB (2.2 s), RAM 40 KiB (24 KiB staging + DMA/cache blocks) |
| Sound RAM, SE | 1680 KiB mirror of SPU 0x20000..0x200000 (x 7/8) | same |
| Rate | AICA FNS step: 48000 Hz -> 48019 (FNS 91) / 47976 (FNS 90) | rate lock alternates the two against the SH-4 timer (+-2 ms); flycast's AICA runs 0.25 % slow vs its TMU so the lock pins at FNS 91 there |

## Batch conversion (`aica_convert.py ... --rate 32000`, 2026-12-08, 11 min with 2 jobs)
| Class | Found | Converted | Fail | Bytes | Quality (AICA decode vs source) |
|---|---|---|---|---|---|
| SE banks (ps2_DTPK in ONEPS2.AFS containers) | 521 instances, 60 unique | 60 | 0 | 12.1 MB SPU parts (10.6 MB in sound RAM terms); file sizes unchanged | 14.8 min / 18.6 median dB vs exact SPU2 decode (beam K=16) |
| Music ADX/AIX (62: 53 ADX stereo, 9 AIX 2 layers = 3 ch) | 62 | 62 | 0 | 519 MB original -> 311 MB AST (48 kHz -> 32 kHz) | 23.2 min / 30.0 median dB vs the resampled PCM |
| Voice ADX (196, 24 kHz mono + some 48 kHz) | 196 | 196 | 0 | 10.8 MB -> 10.3 MB | 18.8 min / 24.1 median dB |
| Total streams | 258 | 258 | 0 | 529.7 MB -> 321.5 MB (current disc audio from convert_audio.py ~357 MB) | all 41 loops converged (exact) |
| Movie audio (`--only mov`, 58 SFD audio tracks, 48 kHz stereo -> 22,050 Hz one-shot) | 58 | 58 | 0 | 92.86 MB AST vs 104.05 MB 22,050 Hz ADX (-10.8 %); start offset 0 and exact sample count for all 58 | 17.7 min / 24.7 median dB vs the resampled PCM |
At 48 kHz (no resampling) the streams are 474.7 MB (0.896 of ADX), music median 36 dB: does not fit the 1 GiB GDI next to
the rest (docs/BUILD_PERF.md: 949 MB with 32 kHz music). AICA ADPCM is 4.0 bits/sample (ADX 4.5) but has no per-frame
scale/predictor: dense material loses ~3-6 dB vs ADX at the same rate. Option not taken yet: beam-search encoding of
streams (+0.7..1.1 dB measured on SE banks), needs a transition search that tolerates non-greedy codes.
Outputs: build-aica/aconv/{se,disc/ADX}/, aica_manifest.csv (one row per original instance, conversion metadata).

## Hardware checks (not verifiable in flycast)
1. PCMS 3 (ADPCM long stream) keeps the decoder state across the LEA -> LSA wrap; PCMS 2 restores it at LSA (SE loops).
2. KYONEX keys on all KYONB channels on the same sample (stereo/AIX phase).
3. Pitch: flycast truncates `(1024|FNS) >> -OCT`; real AICA may interpolate the phase: FNS choice minimises the worse of both models.
4. AICA ADPCM magnitude clamp 0x7FFF and step limits (127..24576) as in vag_adpcm.c.
5. G2 DMA timing vs PIO (G2 FIFO), and AICA/SH-4 clock ratio for the rate lock.
6. SGC/EG one-shot end behaviour used for ENVX (key-off detection by the driver).
7. Shim: stream refill under real GD-ROM seek latency while the game loads (ring 1.5 s at 32 kHz, 0.77 s prefilled
   before PLAYING, 32 KiB reads); G2 register writes from the worker and game threads (mute on Stop) with G2 DMA active.

## Console stream faults and guards (hw-audio, 2026-12-21)
Console report on the fd3671da release (Flycast fine): title / file-select BGM (SYS/TITLE.ADX) and the Chip-talk BGM
(TWN/MYK_DAY.ADX) played their first seconds, then repeated them for the rest of the screen; skips, spikes, loud
level pumping; stage AIX music and movie audio fine.
* **Prime hypothesis rejected**: every AICA register / sound RAM write already goes through KOS `g2_write_32` (IRQs
  off, G2 DMA suspended, FIFO drained), `spu_memload` (FIFO wait per 8 words) or KOS G2 DMA (`src/dma`); no raw G2
  store exists in src/ (audited: aica_sd.c, aica_ast.c, sndf.c / sebank.c via aica_sd, dc_rna.c, aica_movie.c).
  No ARM driver runs (KOS idle loop), no snd_stream (dc_adx.c is not linked).
* **Cause (stream player, aica_ast.c)**: `written - played` was unsigned. Once the cursor passed the written data the
  difference wrapped, the refill condition was false forever and the AICA looped one 1.5 s ring with its ADPCM state
  running on (garbled repeats, loud bursts). Two console-only ways in: (1) one CA reading behind the last (the slot
  monitor still showing the previously selected channel: TITLE_FX's ring next to TITLE's, the Chip-talk voice, an SE
  voice polled for ENVX; the port settles 2 us after MSLC, the AICA may latch the new slot only when it next processes
  it, up to 22.7 us) counted as a ring wrap, i.e. almost a whole ring; (2) a refill read queued behind a load burst
  for longer than the buffer (paused ADXT starts key on with 3 blocks = 0.77 s; GD-ROM seeks 0.1-0.3 s per queued
  command; stream reads were FIFO behind game reads). Flycast: exact monitor, no seek time.
* **Fix (every stream: shim, movie, voice)**: signed accounting; a CA read right after the monitor showed another
  channel waits a whole sample period (25 us) after the MSLC select (`aica_chan_pos`); a position reading faster than
  the file rate (+10 %) is re-read with that settle (`aica_chan_pos_settled`), and if still impossible the elapsed time
  at the stream rate is counted instead (a count of 0 let the cursor estimate fall behind: refills overwrote unplayed
  ring audio, hw_mon_lag.pad median SNR 3 dB before, 44 dB after); starvation guard: below 1 block of written data ahead of the cursor the stream is parked (muted,
  172 samples/s, decoder stays on valid data) until 2 blocks are back, checked after every refill and at every vblank
  (IRQ, so also while the worker waits on the disc; the movie player's own park logic moved here); a cursor past the
  written data anyway is resynced (fresh key-on at the current source position) and logged `AST-GUARD:` (22 pads
  carry `expect_absent "AST-GUARD:"`). Stream reads (ADXF_DcReadSync) go to the front of the disc queue; a start kept
  paused tops its ring up to 6 blocks before key-on. ENVX "ended" (latched, frees the voice) is confirmed by a settled
  read. aica_sd_init clears the DSP program and the 16 DSP effect returns (boot-ROM state; the port uses no DSP).
* **When a position is read** (`pos_due`, aica_ast.c): only where the fastest cursor accepted could be within one block of the end of the written
  data, has freed a block of the ring or reached the end of the stream, and every 100 ms for the rate lock; not at every vblank and twice a
  poll. 160 -> 14-25 reads a second per stream, same end times and refill lead (`tests/aica/host_ast_pos.sh`: drive stalls, late polls, pauses).
* **Flycast models**: `poke &aica_sd_sim_mon_lag 1` (monitor shows the previous channel for 23 us after a change:
  tests/aica/hw_mon_lag.pad); `poke &dc_disc_sim_seek_us / &dc_disc_sim_kbps` (GD-ROM seek + rate:
  tests/aica/hw_disc_bgm.pad). The `AICA-AST: close` line counts parks, overruns, rereads, readings behind the last.

## ADXT/AIXP shim (`src/aica/cri_adxt_dc.c`)
Game ADX/AIX streams play from the build-time AST1 file at the original disc path; the SH-4 only refills the ring.
**Linking**: `-Wl,--wrap=func_<addr>` (src/aica/integration.patch), not sdk_map aliases: the same functions are called
by CRI-internal code (ADXT_Stop from 13 CRI sites, ADXT_GetStat from AIXP 0x6B2B28 / Sofdec 0x6E070C.., ADXT_Destroy
from AIXP 0x6B30BC / Sofdec 0x6E11B0, ADXT_Pause/SetOutVol from AIXP tracks), which must keep the original code.
Every wrapper falls through to `__real_` unless the handle has a native slot (lock-free pre-check for those callers).
Not native (original path, exactly as before): NULL args, file does not open, file not AST1 (`AICA MISS stream`,
original start reissued from the game thread at its next call on the handle), no free slot (6).
**Game -> ADXT/AIXP calls** (complete: every jal from outside 0x69E000..0x700000 into 0x6AA800..0x6B4000):
ADXT 6AA810 cvFsAddDev, 6AA910, 6AADE0 Create, 6AB278 Destroy, 6AB8B8 Stop, 6AB9A8 GetStat, 6AC710 SetOutVol,
6AC7C0 GetOutVol, 6AD360 GetErrCode, 6AD3C8 ClearErrCode, 6AD6E8 IsReadyPlayStart, 6AD750 Pause, 6AE3B8 SetOutputMono,
6AE668 StartAfs, 6AE8C8 StartFname; AIXP 6B0910 Init, 6B09C0 Finish, 6B0AB0 Create, 6B0F48 Destroy, 6B1360 StartFname,
6B13D0 StartAfs, 6B16B8 Stop, 6B17A0 GetStat, 6B1B40 SetLpSw, 6B1CF8 SetLpRange, 6B1E90 Pause, 6B2C58 GetOutVol,
6B2CD0 SetOutVol, 6B2DC0 GetTrVol, 6B2E70 SetTrVol, 6B3548 SetStartPh. **No time query** (GetTime/GetNumSmpl..) is
called, so none is wrapped. Callers: ADXPlayer 0x2C27D0.. (vtable 0x852CF0), AIXPlayer 0x31CB30.. (vtable 0x853F60).
**Entry points (disassembly of SLUS_218.46)**. Upper-case API = lock + inner function; NULL handle -> error callback
(0x69FCA0 ADXT / 0x6B0828 AIXP) and return (-1 for getters).
| Entry | Args -> return | Original behaviour (inner) | Shim |
|---|---|---|---|
| ADXT_StartFname 0x6AE8C8 | (adxt, fname) | 0x6AE908 -> 0x6AE810(adxt, fname, 0, 0x7FFFFFFF): NULL fname -> error; ADXT_Stop; copy name (256); +0xAC=1, stat(+1)=1, +2=0; 0x6ADDF8 | ADXF_Open; original Stop; slot stat 1 |
| ADXT_StartAfs 0x6AE668 | (adxt, ptid, fid) | 0x6AE6B8: Stop; 0x6A2E88 file range (nonzero -> return); no stream (+8) -> errcode(+0x60)=-1, stat 6; else stat 1 | ADXF_OpenAfs; as above |
| ADXT_Stop 0x6AB8B8 | (adxt) | 0x6AB8E8: stops stream/RNA, 0x6AB818 reset: stat 0, ready(+0x71)=0; pause(+0x72) kept | slot stat 0 at once, channels muted at once, freed by the worker; original Stop |
| ADXT_GetStat 0x6AB9A8 | (adxt) -> stat | byte +1 | native stat |
| ADXT_IsReadyPlayStart 0x6AD6E8 | (adxt) -> 0/1 | byte +0x71 | native ready |
| ADXT_Pause 0x6AD750 | (adxt, sw) | 0x6AD790: sw==+0x72 -> nothing; +0x72=sw; stat 3/4 -> RNA switch (0x6A6F00) + time base | original (keeps +0x72), worker follows +0x72 |
| ADXT_SetOutVol 0x6AC710 | (adxt, vol 0.1 dB) | int16 +0x40, applied to RNA | original, worker follows +0x40 |
| ADXT_Destroy 0x6AB278 | (adxt) | frees the object | waits until the worker dropped the slot, then original |
| ADXT_SetOutputMono 0x6AE3B8 | (sw) | global int 0x784030, re-pans all 16 ADXT objects | not wrapped: worker follows 0x784030 |
| AIXP_StartFname 0x6B1360 | (aixp, fname, atr) | 0x6B13B0 -> 0x6B1210(.., 0, 0x7FFFFFFF): checks; 0x6B16E8 Stop; strcpy +0x1D0; stat 1 | as ADXT |
| AIXP_StartAfs 0x6B13D0 | (aixp, ptid, fid) | 0x6B1420: Stop; 0x6A2E88 (nonzero -> return); stat 1, +0x1E4=1 | as ADXT |
| AIXP_Stop 0x6B16B8 | (aixp) | 0x6B16E8: stops tracks/stream, stat 0 | as ADXT |
| AIXP_GetStat 0x6B17A0 | (aixp) -> stat | 0x6B17D8: byte +1 | native stat |
| AIXP_Pause 0x6B1E90 | (aixp, sw) | 0x6B1EE0: +0x1AC=sw; tracks via 0x6B3160 unless stat 1 | original, worker follows +0x1AC |
| AIXP_SetOutVol 0x6B2CD0 | (aixp, vol) | 0x6B2D20: +0x1EC=vol; each track: ADXT_SetOutVol(+0x10+4t, vol + trvol) | original; layer t level = +0x1EC + +0x1F0[t] |
| AIXP_SetTrVol 0x6B2E70 | (aixp, trno<0x21, vol) | 0x6B2ED0: +0x1F0+4*trno = vol, track = master + vol | original, worker follows |
| AIXP_Destroy 0x6B0F48 | (aixp) | 0x6B0F78: Stop, free tracks, memset 0x27C | as ADXT |
| ADXT_Finish 0x6A4168 | () | init count 0x784020 - 1; at 0: 0x6AB480 -> 0x6AB4A8 -> internal destroy 0x6AB2A8 of every used ADXT (16 x 0xC8 at 0x784040), not the wrapped Destroy | count 1: native ADXT slots released (Destroy semantics), then original |
| AIXP_Finish 0x6B09C0 | () | count 0x78E67C - 1; at 0: 0x6B0F78 per used AIXP (4 x 0x27C at 0x78E6A0), then ADXT_Finish (0x6B0A60, also wrapped) | count 1: native AIXP slots released, then original |
| AIXP_SetLpSw 0x6B1B40 / SetLpRange 0x6B1CF8 / SetStartPh 0x6B3548 | (aixp, sw) / (aixp, start, n) / (aixp, n>0) | +0x1B4 byte / +0x1C8=start, +0x1CC=start+n / +0x1BC (phrases merged into the first read) | not wrapped: worker follows +0x1B4; [+0x1C8,+0x1CC) must be [1,2) (= AST loop; else `AICA MISS aixp-loop`); start phrase +0x1C4 stays 0 (setter not called) |
**Status machines the callers poll**: ADXT 0 STOP, 1 DECINFO, 2 PREP, 3 PLAYING, 4 DECEND, 5 PLAYEND, 6 ERROR; the
server enters PLAYING when buffered and sets ready (+0x71) whether paused or not, pause only gates output
(0x6AF904..0x6AF948). AIXP 0 STOP, 1 PREP, 2 PLAYING (buffered, paused or not, 0x6B2A50..0x6B2A70), 3 PLAYEND
(all tracks ended, 0x6B2B48), 4 ERROR. ADXPlayer: SetOutVol; Pause(1); Start; poll IsReadyPlayStart; Pause(0);
Stop + Pause(0); error = stat 6 or GetErrCode. AIXPlayer slot 9 maps 0/3/4 -> finished, slot 28 = stat 4.
Shim: Start -> 1 at once; worker: header read -> 2 (ADXT); 3 blocks in sound RAM -> PLAYING + ready; key-on when not
paused (Pause(0) on a ready stream starts it sample-exactly); non-loop: source written -> DECEND, output ended ->
PLAYEND (channels freed); no AICA channel / sound RAM -> ERROR (+0x60 = -1 for ADXT).
**Threads**: wrappers run in game (PS2) threads, one KOS worker (prio PRIO_DEFAULT-1, 20 ms or woken by a call) does
all reads (ADXF_DcReadSync, 32 KiB cache) and AICA work; ADXF handles are opened by the wrapper (handle allocation
stays serialised by the EE token) and read/closed by the worker; no I/O and no `__real_` call under the shim mutex.
**Test** (`tests/aica/test_adxt.c`, stand-ins for the originals at the disassembled offsets + in-memory ADXF;
`analyze_adxt.py build-aica/run_adxt3 build-aica/adx`, EMULATOR, 31 checks; worker 0.53 % SH-4 over 35 s): paused start silent until Pause(0), key-on 3 ms
after it; play vs AICA decode 69-71 dB, loop seam 71-72 dB; silent while paused, resume +171 samples (park);
SetOutVol -200 -> -19.94 dB (TL 53); SetOutputMono -> L = R = ch0 + ch1; Stop silent at once; non-loop 1->2->3->4->5,
PLAYEND 5 ms after the output ended; AIX track 1 muted (gain 0.0000) / unmuted (0.500 = master -6 dB), pan L/R/centre,
seam 66 dB, loop off -> ends at the loop end, PLAYEND 17 ms after; original ADX -> MISS + original start once; AFS
start; Destroy while playing (slot released before the original Destroy); Stop while opening plays nothing;
AIXP_Finish (last) while AIX + ADX play: AIXP slot released before the original destroys it, ADX keeps playing (ADXT
count 2 -> 1), ADXT_Finish (last): ADXT slot released, silent 25 ms later.

## Movie audio (`src/aica/aica_movie.{h,c}`, for the movie player in src/movie)
**Build time** (`aica_convert.py GAME ASSETS OUT --only mov --disc DISC`, 2 min 40 s with 2 jobs): the audio stream
(0xC0) of each of the 58 SFDs (all ADX 48 kHz stereo) is demultiplexed in memory (PES rules of assets/tools/sfd_demux.py),
decoded by vgmstream, shifted by the start offset (first audio PTS - first video PTS: 0 in all 58), resampled to
22,050 Hz and cut to round(n x 22050 / 48000) samples (exact for all 58; sample k plays k / 22050 s after video frame
0), then encoded as a one-shot AST1 (src_rate 48000) to `DISC/PS2_MOV/<dir>/<NAME>.AST`, next to `<NAME>.M1V`.
Table `OUT/aica_movies.csv` (offsets, sample counts, sizes, SNR); manifest rows `format=sofdec_sfd_audio`.
4194.3 s of audio: **92.86 MB vs 104.05 MB** for the 22,050 Hz ADX of convert_movies.py (**-10.8 %**; ADX pads
to 32-sample frames, AST to 8192-sample blocks + 2 KiB header). SNR vs the resampled PCM: min 17.7, median 24.7 dB;
against the 22,050 Hz ADX on the same reference: M8_11_1 17.5-18.1 vs 19.5-20.3 dB, M1_01 24.1-24.3 vs 25.6 dB,
M8_12 29.5-29.9 vs 27.9-28.0 dB. 22,050 Hz = AICA OCT -1 FNS 0, an exact pitch (no rate-lock switching).
**Runtime**: the movie player hands a sequential, non-blocking byte source (dcmv_src contract) over the .AST file;
`aica_mv_poll` (once per displayed frame, same thread as every other call) pulls into a 24 KiB RAM staging FIFO and
refills the aica_ast ring (6 x 8192 samples per channel, 48 KiB sound RAM stereo, at most 2 blocks per poll) only
from data already staged (`aica_ast_set_avail`): it never blocks on the disc. Key-on after 2 blocks (0.74 s) are in
sound RAM. Underrun (< 1 block buffered, source late): parked until 2 blocks are buffered, never replays stale ring
data; the clock crawls at 172 samples/s meanwhile, so video waits. End: clock = total, state END, channels freed.
**Clock** = samples played: CA of channel 0 read at the call, unwrapped modulo the ring (`aica_ast_clock`),
clamped to the stream length; frozen before key-on and while paused; on resume it continues at pause + skip.
**Pause** = park (mute, OCT -8): the AICA consumes 172.3 samples per paused second, so resume continues 7.8 ms of
audio per paused second later (clock and audio skip together: A/V stays locked). Original: mwPlyPause stops the
SPU2 output exactly. Not fixable cheaply: the AICA ADPCM decoder state cannot be saved/restored and has no leak, so
restarting mid-stream would keep a DC error.
**Who calls what**: movie player = file I/O (both streams), aica_mv_open/poll/start/pause/set_db/close, clock as
A/V master (frame n due at n x period), SH-4 timer after END; no snd_stream / KOS ARM driver (aica_sd programs the
AICA from the SH-4 and owns sound RAM). Agreed with the movie workstream and integrated (dc_movie.c: ADXF async reader, 32 KiB
audio reads; missing .AST -> video on the timer clock; src/movie/integration.patch applies after this one). AICA workstream = .AST format, conversion stage (integration.patch item 7),
this API and its test.
**Test** (`tests/aica/test_movie.c`, `analyze_movie.py build-aica/run_movie4 build-aica/disc/PS2_MOV/MOVIE1/M1_01.AST`,
EMULATOR): M1_01 (108.13 s, 2,384,178 samples) from a source delivering 32 KiB bursts once per second, polled at 60 Hz.
A muted PCM8 reference channel at OCT 0 FNS 0 (one sample per AICA output sample) keyed on by the same KYONEX.
All 20 checks pass. P1 whole movie: output = stream decode, SNR 73.5 dB per channel (worst 50 ms window 50.9 dB,
no glitch), 0 output samples drift at the end; **clock vs AICA reference: 2 x clock - ref in [-2, 0] output samples
over 5407 frames** (within one stream sample for the whole 108 s; ref and clock read back to back); end: clock =
2,384,178 = total, detected 12.4 ms after the last sample (one 60 Hz poll); AICA/SH-4 clock ratio 0.99754 (flycast);
no underrun; SH-4 0.110 % (poll avg 21 us, max 574 us). P2: pause 3.6 s silent, clock frozen, resume skip 621
samples = park advance 620.7 (28.2 ms of audio); at three check points the audio heard is the stream sample the clock
reported (+0.05..+0.60 samples, corr 0.99997-1.00000); source stall 4 s: one underrun park 3.11 s in, silent while
parked (clock crawl 172 samples/s), resumes on data; close while playing silent 50 ms later, channels returned.
P3: non-AST1 file -> ERROR + `AICA MISS movie`.

## In-game audio check (b12 b6719391, 2026-12-08, EMULATOR)
**Runs.** (1) Lead boot, no input: `build-snap/b12_audio.wav` + `serial_b12_cold_mmu.txt` (ADXFTRACE=1, 3600 fields).
(2) `tests/aica/title_bgm.pad` (input harness: boot_to_title + 20 s on the title) on a copy of the same image
(`build-aica/gdi_b12`, fresh VMU), stopped at field 3505: the game never left AUTO_LOAD. Analysis:
`python3 tests/aica/analyze_game_audio.py RUN_DIR` (events, L/R correlation, silences, mode marks from input.log).
(3) Verification boot of b14 (private copy `build-aica/gdi`, `FLYCAST_FULLMMU=1`, RAM32 dev mode then (removed), 3600 fields, 283 s wall,
`build-aica/run_b14`): same requests, SEs at 8.87, 10.26, 11.66 (x3, 1 s apart), 14.70 s (loud, peak 20267), tail to
15.16 s, then silent to 60.1 s; last frame = CAUTION "Checking memory card (PS2) in MEMORY CARD slot 1" (the dialog
whose 0.5 s timer never runs out, VMU workstream). Audio requests stop exactly where that dialog starts.
**Game phase.** Mode word 0x0087099C: 12 MAttract at field 532 (8.9 s), 18 AUTO_LOAD (MAutoSave, factory
func_000D8640 case 18) at field 595 (9.9 s), still 18 at field 3505 with Cross tapped every 30 fields. MAutoSave
state machine (func_00482370): state 1 loads sound archive 0x1273 (AFS 4723 se_system_menu.dat), state 2 waits for it
(func_000FD610), sets the output mode (func_00482AC0 -> func_002C2780), state 3 polls the save manager
(func_00364F90 / func_00365270 states 5, 6) = memory-card dialog. No BGM call anywhere in MAutoSave.
**Requested.** 14 AFS opens: ui_loading (0, 4198), adventure.nut (1842 x2), static_se (3), sonic_icon (1, 4199),
se_system_menu.dat (4723), ui_file_select (4217), SaveMain .fco (4229), ui_caution_window (12), CautionMessage .fco
(4218), ui_usual (4781), ui_mainframe (4712). No named ADXF_Open (no ADX/AIX file), no ADXT/AIXP start, PS2RNA
objects 1-5 created and idle, DTX 42 calls (setup only, unchanged between dumps). SE side: SNDF 41 -> 78 calls
(bank loads f1 2 -> 6), SFSV batches 24 -> 381 (run 1) / 438 (run 2), sdr VoiceTrans 7 -> 12.
**Played.** Run 1: three SEs, mono-centred (L/R corr 1.000): 9.156 s (0.81 s, peak 2103), 11.524 s (same SE),
13.321 s (0.46 s, peak 20267); silence 13.8 .. 60.1 s. Run 2: the same plus one at 13.27 s (first Cross).
**Verdict.** The silence is correct PS2 behaviour for this phase: the game waits in the AUTO_LOAD memory-card dialog,
which plays SEs only. Not a stream / loop / key-on / volume / channel problem: no stream was requested. The open port
issue is outside audio: AUTO_LOAD does not advance on Cross (fresh VMU; the VMU workstream's run build-vmu/run_g1 on
its own VMU image waited at the same step), so b12 never reaches MTitle and the title BGM is not exercised yet.
**Title BGM path (PS2 code, for the next check).** MTitle state 0 (func_00216440): func_002C0BE0(mgr, 0x3F) SYS/TITLE.ADX
and (mgr, 0x40) SYS/TITLE_FX.ADX (table D_00762310, 0x2C-byte entries, type 0 -> player func_002C0890(o, 0)); gate
func_002C0B10 = option byte 0x12; func_002C38C0 skips a name already playing (strcmp at +0x194); ADXPlayer slot 15
(0x2C2E70): SetOutVol, Pause(1), sprintf("%s%s", "ADX\\", name) -> ADXT_StartFname("ADX\SYS/TITLE.ADX"); slot 6
IsReadyPlayStart, slot 20 Pause(0), slot 18 Stop + Pause(0). On the b12 GDI, /ADX/SYS/TITLE.ADX is AST1 (2 ch, loop,
32000 Hz, 3,067,400 B), TITLE_FX.ADX 190,464 B; dc_disc_open maps '\' and '/'.
**Diagnostics gap fixed** (`build-aica/ingame_audio.patch`): a named start whose file did not open fell through to
the original start with no log, and nothing was logged before key-on, so "stream never started" and "never
requested" looked the same. Now: `AICA-ADXT: <ADXT|AIXP> <name> request t=.. ms [paused]` per start,
`AICA MISS stream <kind> <name>: not on disc, original start` (AFS: `no AFS entry`), and the watchdog dumps
(dc_rna_stats) add `AICA-ADXT wd: starts .. native .. miss .. nofile .. playing ..` and `AICA-SE wd: keyon ..
keyoff .. waves .. voice-trans .. miss-blocks ..`. test_adxt phase A now starts the exact string the game builds
("ADX\SYS/MENU.ADX", in-memory ADXF compares paths like open_path), phase H (name not on the disc) + request-line
and stats checks: `analyze_adxt.py build-aica/run_adxt4 build-aica/adx`, 34/34 checks pass (EMULATOR; 8 request
lines, A paused / B unpaused, `starts 8 native 6 miss 1 nofile 1 fallback 1 error 0 ended 2 playing 0`, worker 861 ms
in 35.5 s; all A-G numbers as before: play 69.3-70.6 dB, seams 71.0-72.4 dB, SetOutVol -200 -> -19.94 dB).
Shared channel pool note: AST streams and PS2RNA objects both allocate AICA channels 48..63 (16); RNA takes its
channels on first play and keeps them until Destroy. In b12 no RNA object ever played (Sofdec uses aica_movie, every
ADX/AIX is AST1), so all 16 are free for streams.

## Title check attempt (b15 816492b4, 2026-12-08, EMULATOR): title not reached
**Run.** `FLYCAST_FULLMMU=1 python3 tools/input/run_script.py tests/aica/title_bgm.pad build-aica/gdi/disc.gdi [--ram32, 2026-12-08 only; now an error]
--out build-aica/run_title --wall 3000 --png-every 600 --opt reicast_device_port1_slot1=None` (private b15 copy).
Harness notes: COLD builds need `FLYCAST_FULLMMU=1` (without it the PS2 data window reads zeros, `psmem path[0]
(null)`, and boot dies in static init: `GAME: null computed call` after func_0010D210's jump table); the harness
frontend attaches a blank VMU unless `reicast_device_port1_slot1=None`, which gives "no system data, create?" ->
slot-select loop instead of the no-card dialog the lead boot shows.
**Flow.** MAttract (12) field 492 -> AUTO_LOAD (18) field 532 -> "No memory card ... continue without saving?" (left =
Yes, A) -> second confirm "continue without saving? Autosave has been disabled." (A) -> mode 12 at field 3298 (24 A
taps over 708 fields). Then AFS 2265 load_etc/movie_Subtitle_time_ms00.one opened at T 53.2 s and the main thread
never returns to the frame loop: last picture change field 3316 (black from then on), GS-PVR frame counter stops at
840, START tapped every 30 fields to field 9771 with no effect, watchdog samples all in ee-gcc libc (newlib mprec /
strtod 0x67EB10-0x680138, soft-double fp-bit 0x6886C8-0x6891E0), 110 s+ of emulated time.
**Audio.** No `AICA-ADXT: ... request` line (title never reached; `AICA-ADXT wd: starts 0`), `AICA-SE wd: keyon 6`.
SEs: 8.96, 11.72 (logos, mono), 14.38, 24.51, 34.40, 47.27 (dialog, mono, peak ~20k), 42.20 and 49.88 s (1.52 s, stereo,
L/R corr -0.32 / -0.58: dialog accept); silent 51.4 .. 165.6 s = the hang. Title BGM still unverified in-game.

## Dummy movies + title BGM in-game (b17/b18, 2026-12-08, EMULATOR)
**Blocker.** b17 got past the strtod hang and AUTO_LOAD, then MAttract logged `MOVIE MISS PS2_MOV/MOVIE1/SEGALOGO.M1V`
(MOVIES=0 GDIs exclude PS2_MOV/), the shim set DCMV_ERROR and the attract stayed black for 9000 fields.
**Stage** (`build-aica/dummy_movies.patch`: `assets/tools/make_dummy_movies.py`, `tools/make_gdi.py` +
`tools/validate_gdi.py --overlay DIR`, Makefile `$(ST)/movie_dummy`, MOVIES=0 only). For each SFD of
`sfd_inventory.csv`: one video-only `PS2_MOV/{MOVIE1,MOVIE2}/<NAME>.M1V`, MPEG-1 320x176 GOP 30 no B (as
convert_movies.py), rate from the SFD sequence header (29.97 / 30), pictures = max(SFD video pictures, ceil(ADX audio
s x fps)) because the player ends at PLAYEND = video done and audio done. Dark blue-grey picture + an 8-line bottom bar
whose length is the position (a frozen bar = hang). ffmpeg rawvideo pipe, bitexact, single thread: deterministic;
cache = `dummy_movies.csv` (SFD size/mtime, version, output size), cached rerun 0.09 s. 58 files, 4,201.2 s (the
inventory's 4,194.3 s is the video length; 7 s more from audio tails), 6,884,643 B. Output in
`assets/converted/movie_dummy/disc/`, merged by `make_gdi.py --overlay` (a file in both trees is an error), so
`converted/disc/PS2_MOV/` (real M1V + AST for MOVIES=1) is untouched. b18 dev GDI with overlay: 320 files,
1,033,823,904 B, validate OK. No AST: the player logs `MOVIE MISS ....AST` and runs on the SH-4 timer (clock source 2).
**Runs** (`FLYCAST_FULLMMU=1`, no VMU, private GDIs; `tests/aica/title_bgm.pad`, `tests/aica/title_idle.pad`):
run_title_mv1 (b17), run_title_mv (b18), run_title_mv3 (b18, idle path), run_title_mv4 (b18, Start Game, PASS).
- SEGA logo dummy plays its length: `ADXF T 53097 open SEGALOGO.M1V`, bar visible in a2_03..a2_10 (8 PNGs, 30-field
  steps = 3.9-4.0 s; file 117 pictures = 3.90 s), then the game's Sonic Team logo, then M0_01 (opening, 363 s dummy)
  at T 70.3 s. START (every 60 fields) skips it: TITLE request T 72.48 s, mode 9 at field 4435 (b17) / 4438 (b18).
- Title: TITLE.ADX + TITLE_FX.ADX request paused T 72.48/72.55 s, go 76.80/76.86 s (sound archive 0x1273 loaded),
  TITLE_FX end 82.68 s (5.81 s; file 5.75 s). Menu (Start Game / Options) on screen between +15 s and +30 s.
- Idle timeout (run 3): mode 12 at field 8049 (title entry + 3611 fields); TITLE.ADX closed T 130.78 s after a
  1.5 s fade (func_002C1FC0(mgr, 0x3C)); the limit is 34.5 s of game updates, ~56 s emulated at b18's ~39 frames/s.
  Second attract plays the M0_01 dummy (a3_07..a3_12), START skips it after 5.4 s, MTitle again at field 8472 and
  TITLE.ADX restarts (request 139.93 s, go 143.02 s, key-on 144.75 s; 52.6 s until the next timeout fade).
- START at title + 15 s (state 3, menu not drawn yet) does nothing: the trigger MTitle polls (func_00365270(mgr, 0, 1))
  comes from the menu UI. Whether the PS2 intro is skippable there is not verified.
- Start Game (run 4): START at title + ~31 s -> mode 15 (MScenario "SELECT FILE", NO DATA x3, DC A/B prompts) at field
  6442; that branch does not fade the BGM: TITLE.ADX keeps streaming to the end of the run (no ADXF close).
**TITLE.ADX output** (`analyze_game_audio.py --ast .../SYS/TITLE.ADX`): key-on 78.69 s (run 2); stream position
tracked exactly (max residual 0.0 samples) at 32041.4 Hz of audio.wav time = register rate 31998.34 Hz +0.134 %
(the AST player locks to the SH-4 timer, flycast's AICA runs slow against its TMU; 0.134 % = 2.3 cents); gain -4.89 dB
both channels, L/R correlation 0.473 (stereo kept). 1 s windows: median 44.9 dB SNR, 49/55 >= 20 dB; only windows
0-3 are low (TITLE_FX mixed over the start). Title 2 (run 3): median 42.5 dB, same rate/gain. Analyzer fixes in this
pass: reads an unfinalised audio.wav, multi-reference key-on search with a silence mask, coarse rate fit, fractional
position refinement (whole-sample tracking had capped the fit at ~20 dB median, 19.5 dB -> 44.9 dB).
**Loop seam (run 4, Start Game path).** TITLE.ADX streamed from key-on 78.69 s through MTitle and mode 15 to the end
of the run (192.6 s, 113.9 s of output): one straight position line over 110 tracked windows (32041.41 Hz, residual 0.0
samples) across the seam at 95.06 s after key-on (output 173.75 s); 104/113 1 s windows >= 20 dB, median 44.4 dB.
Stream 93.0-95.2 s is the song's near-silent tail (output rms 2-5 LSB, equal to the reference level), so SNR there is
quantization-limited (7-14 dB = ~1 LSB residual, also the +-50 ms seam figure); the first audible output after the
seam matches at 41 dB and the following windows at 43-44 dB: no gap, click or repeat at the loop. The other low
windows are additive SEs over an unchanged BGM gain: 104.2-105.4 s (menu confirm) and 111.9-112.5 s (SELECT FILE).
**Found for other areas.** (1) b18 (run 3): ~20 s into the second attract's M0_01 dummy, `GAME: computed call to PS2
code 00351c90 not linked (caller 0x405b326c` = func_00356A00 CConverse_SqDispatch); the system reset and the reboot
faulted in static init (TLB miss va 0x185345c4, pc 8c215346), "SH4 exception when blocked". The opening movie's
subtitle/converse sequence reaches an unlinked function; real movies will too. Both pads now `expect_absent` it.
(2) Movie quad: the 320x176 picture covers x 0..394, y 60..394 of 640x480 (UVs span the whole 512x256 texture);
real conversions too. (3) `MOVIE MISS <name>.AST` is logged for every intentionally video-only dummy.
(4) Title scene: some texture garbage in the first seconds (field_004800.png). (5) D_00872CAC is a generic global, not
the MTitle object (that is on the PS2 heap, wait_mem cannot read it).

## b19 title BGM + IOP sound buffers (b19 124303b0 + private relink, 2026-12-08, EMULATOR)
**Title BGM seam (lead run build/run_b19_title, Start Game path).** TITLE.ADX key-on at 68.53 s; one straight position
line over 112 windows (2..115 s after key-on, max residual 0.0 samples, 32041.41 Hz = register +0.135 %, as b18)
across the loop seam at 95.06 s (output 163.58 s); 106/116 1 s windows >= 20 dB, median 44.1 dB; seam windows 94 / 95
/ 96 = 8.1 (the song's near-silent tail, ~1 LSB) / 43.5 / 44.1 dB: no gap, click or repeat. Other low windows: TITLE_FX
over the start (0-3), menu SEs (27-28, 34-35). Analysis: `build-aica/b19_title_analysis.txt`.
**IOP buffers (MEMORY_FIT plan item 4; private b19 relink with `iop_sysmem_report`, run build-aica/run_mv19d: boot,
attract with both movies, title, Start Game -> SELECT FILE).**
- `sceSifAllocIopHeap`: 266,304 B at 0x100900, 2,256 B, 16,448 B, then 196,608 B at 0x146280 per SE bank load. On DC
  the IOP heap is bookkeeping only (dc_rpc_iop.c); memory exists only where the EE SetDma's into it (sndf.c staging
  windows). The 0x100900 block is never written: costs nothing.
- SE bank wave data: the EE stages it in the 196,608 B block, rSdVoiceTrans (synchronous here) moves it to sound RAM,
  then the EE frees the block. The window behind it was never freed (65,536 B, later 196,608 B held for the rest of the
  session). Now `sceSifFreeIopHeap` releases the windows of the block (`dc_sndf_heap_free`, called from dc_rpc_iop.c):
  3 releases in the run (65,536 + 196,608 + 196,608 B). Saved: 196,608 B resident after each bank load (the
  peak during a load is unchanged).
- One staging window outside any heap block, IOP 0x180000, receives 32 B; windows are now sized in 4 KiB granules
  instead of a 64 KiB minimum: 61,440 B (size rule change not yet run in game).
- SNDFI's `AllocSysMemory(204800)` (requested by the game's SNDF init, F_0bb80 +1816): fill-pattern high water
  **7,968 B** written (5,472 B of words changed) through SELECT FILE. Left at 204,800 B: stage SE banks are loaded in
  gameplay, which no build reaches yet; `IOP: sysmem ... written up to N` is printed at every IOP heap free, so the
  first gameplay run gives the bound (candidate saving up to ~196 KiB).

## SE bank pack (SEBANK.BIN; 2026-12-09, stock 16 MiB)
SE wave data (each bank's SPU part, pre-converted AICA blocks) no longer passes through EE memory. Build:
`afs_plugin_aica.py` SPLIT moves every distinct SPU part into `$(DISC)/SEBANK.BIN` (60 parts, 2048-aligned, in the
order the stage loads read them, index sorted by SHA-1 prefix). The bank leaf keeps its size, header and IOP part. A 32-byte stub `DCSB` follows the IOP part (in its
>= 128 B zero padding), and `[iop + 32, total)` is a DCZ2 SKIP segment (src 0xFFFFFFFF). `cri_adxf_dc.c` never writes
that segment, so its ANON pages stay unbacked; a partial-read cache gets zeros. Runtime (`sndf.c`): the IOP-part SetDma
of a bank arms it from the stub. SetDma's from the SPU part copy nothing; they record the staging range as pack bytes.
rSdVoiceTrans of such a range reads the pack in 64 KiB pieces into one bounce buffer (64 KiB ANON carve, only while a
bank loads) and uploads each piece. No 192 KiB staging window is created. EE-side proof: the bank is loaded only via
func_002C4C60 -> func_006971E8 (synchronous; 0x697120 async variant has no callers). The loader reads header words
+0xC/+0x10/+0x18/+0x1C, SyncDCache's the bank (KOS purge-all at >= 39,936 B, per-line below: small banks back their
pages) and SetDma's the IOP part; 0x698AC0 moves the SPU part. Nothing else reads it.
Frames saved (64 KiB pages wholly inside skip ranges, 51 bank entries): DR space.bin 11-12, stages 10-20; bank headers
keep the frames of small banks. Logs: `SEBANK: SEBANK.BIN 60 SE bank wave parts`, one `SEBANK: bank <key> wave N B
from the pack, t=..` per bank (VoiceTrans count, reads, disc/sound-RAM us, max VoiceTrans), `skip N KiB` in the ADXF
stats line; `AICA MISS se-bank` = a bank without stub or not in the pack (build bug). Host test: `make test_sebank`.
Disc: +12.1 MB pack, AFS shrinks by the parts' compressed size (ratio 0.8): about +2.4 MB net.

## Sound RAM map and lending (integration13, 2026-12-13; from the code and the g55 serial)
| AICA RAM | Size | Owner |
|---|---|---|
| 0x000000-0x001000 | 4 KiB | KOS ARM7 idle loop (there is no ARM driver; the SH-4 programs the channels) |
| 0x001000-0x1A5000 | 1680 KiB | SPU2 mirror (SPU2 0x20000-0x200000 at 7/8), aica_sd.c. SE banks form a stack from the bottom (bank N at SPU2 0x20000 + earlier banks, AUDIO_PS2RNA.md section 9). g55: title 2 banks, ~435 KB SPU2, so ~380 KiB used; Dragon Road 13 banks, ~1.39 MB SPU2, so ~1.19 MiB used |
| 0x1A5000-0x1E5000 | 256 KiB | 16 PS2RNA remote rings x 16 KiB (dc_rna.c; made at ps2rna init; g55 peak 16 of 32) |
| 0x1E5000-0x1FD000 | 96 KiB | AST stream rings (aica_ast.c), up to 4 channels x 24 KiB |
| 0x1FD000-0x200000 | 12 KiB | free |
No sequence data lives in sound RAM (SNDFI keeps it in IOP memory). Night stages are not in g55; their bank sets are
loaded the same way.
Lending of the SPU2 mirror above the SE banks (integration13: `dc_aica_ram_alloc`, the L3 code-page cache) was
removed in integration18 with its only user (resident integration15 deleted L3); `dc_dma_aica_read` went with it.

## IOP driver translation cost (irx2c gcache, 2026-12-13)
b52 DR profile: sndfi_call 2.9 % of non-idle CPU (iop thread 3.2 %, iop-timer 0.4 %; `IMP_sifman_7` status-block copy
2.2 %, iop_env.c). By PC most sndfi_call samples sit in the tick thread F_0a8c8: the 64 x 30-byte voice parameter
copy into the status block, the 48-voice scans and the clear loops. Each byte store there goes through a heap pointer,
so the compiler reloaded the two .bss pointers it is based on (0x130c0 work area, 0x130c8 voice/status block) after
every store: `MW(B + a)` may alias it. irx2c now keeps such image words in C variables (gcache, src/aica/tools/irx2c.py):
a word qualifies when every access is an exact lw/sw (lui + LO16, no index, no sub-word access), it holds no relocated
pointer, and no image address that may be written through (addiu-formed and stored/passed on, indexed store, data
pointer) lies in its section at or below it. Stores write the variable and the image, so reads through pointers (the
RPC reply buffer 0x130c4) stay exact. SNDFI: 5 words 0x130c0..0x130d0, 1214 loads/stores; the copy loop goes from 8 to
2-3 SH-4 instructions per byte. Same per-tick work, same imports in the same order.
- Exactness: `irx2c.py IN OUT PREFIX --check` compares the variable with the image word at every load and after every
  import call (`IRX2C-GMISS` serial lines). tests/aica `test_sndf_chk.elf`: none (Deck, 4010 ticks, 20 SEs).
- test_sndf_conv (flycast, Deck): IOP busy 3.00 % -> 2.77 % of the SH-4 (577 -> 534 ms in 19.2 s, 4013/4009 ticks),
  keyon 20 / keyoff 15 / AICA writes 488 in both; sampled sndfi_call 33 -> 22 in the bank-load window.
- Timer: SNDFI programs hard-timer compare 720 (F_0bcc0: rate x 720 / 48000), prescale 256, sysclock source: 5 ms.
  iop-timer calls the handler at that period and the handler (F_0a844) wakes the tick thread once per tick, as on the
  IOP: no extra wakes.
- tests/aica Makefile: the generated driver is compiled with -I src/aica, and `anon_none.c` (no ANON pool) is linked,
  so the test ELFs build again after sndf.c / aica_ast.c started carving ANON memory.

### Store log of the status block (2026-12-22)
The sound thread re-derived 512 channel status entries from a 14 KiB table and the status copy compared all 12.4 KiB with
its shadow, 100 times a second, for a handful of changed bytes: about 1100 operand misses each time, evicting the whole
operand cache. irx2c.py (STATUS, tied to the sha256 of SNDFI.IRX) now marks a 32-byte group (`iop_dm`) after every store
that is not proven to miss the block; `iop_mark()` does it for the platform's writes into IOP memory. `n_chan_status`
(loop 0xB61C) visits marked channel entries, `sif_copy` compares marked groups only (group 0 always: the EE writes
there), `n_status_clear` is the three byte-clear loops of 0xA900. The channel loop runs directly before the copy with no
blocking call between them, so no mark is lost. A different SNDFI.IRX stops the build.
Since hw-critick2 (2026-12-24) the marks also cover the 48 voice records, and the thread's loops over notes, voices and flag bytes
visit only records in use (`n_used`, docs/PERF_LEDGER.md).
- Proof: `tests/aica/host_sndf.sh OLD NEW`: the whole driver on a deterministic host IOP with real SE banks: libsd calls
  and the EE mirror after every copy identical; `--check` (`IRX2C-DMISS`: changed without a mark) clean; mutants differ.
- The lock's busy-time counter (two timer reads per lock pair, read by one test) is gone.

## Next (2026-12-10, after the b44 cut)
1. **SNDFI IOP -> EE copies.** `sceSifSetDma` from SNDFI (`IMP(sifman_7)`, src/aica/iop_env.c) is a CPU memcpy into the
   TLB-mapped PS2 window. title_bgm (w1 relink + counters): the IOP hard timer runs at the original 200 Hz
   (compare * prescale / 36.864 MHz) and every second tick copies the 12416 B status block to EE 0x8b4f00 (100/s,
   1.24 MB/s); RPCs 20-45/s, about 0.1 MB/s sent. In the w1 DR stage after state 7, memcpy is 14% of the CPU, 76% of it
   from `IMP_sifman_7`. DR measurement (w2-order relink, `build-sh4/load/run_ie2_dr`): the only SetDma source during the
   load and after state 7 is the same timer-context 12416 B copy to 0x8b4f00 (about 100/s, 1.24 MB/s). The only RPC is
   sid 0x53465356 fno 0x8000 (2624 B send, 448 B recv each), 28/s during the load and none from state 7 on. Timer
   ticks drop to 343-374 per 2 s after state 7 (the iop-timer thread is CPU-starved). So the 14% is one 12 KiB copy
   100 times a second into TLB-mapped ANON memory, which costs about 1 ms per copy. Measure the cost per copy (TLB
   refills, cache misses) first. Do not alias the status block (the EE would see a half-updated
   block, not the original snapshot) or throttle (the rate is original). Candidates: SH-4 DMAC for large copies (needs
   the physical address of the destination ANON frame: dc_vmem pin and translate), or a changed-bytes shadow copy
   (only if the EE never writes the destination). Prove with identical audio.wav and SE uploads and a lower memcpy
   share in the DR profile. Counter build: `build-sh4/load/ie/iop_env.c` (`[sifm]` every 2 s: SetDma calls, bytes,
   top dst/size/fno, RPC sid/fno counts); relink: `build-sh4/load/mkw.sh X OVDIR` (`COLD=cold_w2` for the w2 order).
2. **EE scheduler switch overhead.** `dc_ps2k_thread` is 14% self in the same window (src/platform/dc_ps2k_thread.c);
   the CRI/sound EE threads 16/17 preempt main (62% of main's blocked samples are token waits after async preemption).
   Measure switches per second per thread pair and the cost per switch before changing anything; the eesched model
   test (tests/audit/eesched) must stay at 0 failures.
3. **SE gameplay verification.** Still open: w1 DR never reaches player control (no CHN.AIX), so in-stage sound effects
   could not be checked against the key-on log and audio.wav. During the DR load, 13/13 SE banks uploaded in full from
   SEBANK.BIN. Repeat once a stage reaches control.
Loading-screen freeze (for reference, not an AICA item): main stalls on cold page-ins (70% of its blocked samples in
the b42 DR load, `build-sh4/load/dc_prof_blk4.c` blocked-stack profiler); the overlay and FILEIO reads are sequential and
blocking on the PS2 too.

## Ticks left out while nothing changes (hw-iopq, 2026-12-25)
After three ticks of the sound thread that ended idle (`sndfi_idle`, generated by irx2c.py: no request, queue, key mask, volume countdown, note
or new voice) the thread sleeps over the next ones, at most 20, up to the first at which a voice can have ended (`aica_sd_left`: held envelope,
wave and D2R bounds). `settle()` in iop_env.c adds the counters of the ticks whose time has passed; the status copy they would have made (group 0) is
made up when the EE looks (`__wrap_func_00698D90`). Every RPC and IOP write calls `iop_event()` first: the ticks go on from the next deadline of the
same 5 ms grid. An SFSV batch without requests is answered without a call and does not end the quiet. Host test: tests/aica/host_sndidle.sh.
