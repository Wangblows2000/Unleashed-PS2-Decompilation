# AICA audio (src/aica, tests/aica)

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

## Checking the sound of a run
`python3 tests/aica/analyze_game_audio.py RUN_DIR [--ast FILE --mark "title: entered" --to end]`: key-ons, silences, left / right correlation; with `--ast` it follows a
stream through the recording (rate, signal to noise per second, loop seam). The gate runs it on the title music and in Dragon Road (docs/TESTING.md).
TITLE.ADX passed its loop seam without gap, click or repeat (b18, b19, emulator).
MOVIES=0 discs carry dummy movies without sound (`assets/tools/make_dummy_movies.py`); each logs `MOVIE MISS ... .AST`, as intended.
SE bank staging: the EE's IOP blocks are bookkeeping only; `sceSifFreeIopHeap` gives their RAM windows back (`dc_sndf_heap_free`).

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
visit only records in use (`n_used`, docs/PERF_STUDIES.md).
- Proof: `tests/aica/host_sndf.sh OLD NEW`: the whole driver on a deterministic host IOP with real SE banks: libsd calls
  and the EE mirror after every copy identical; `--check` (`IRX2C-DMISS`: changed without a mark) clean; mutants differ.
- The lock's busy-time counter (two timer reads per lock pair, read by one test) is gone.

## Ticks left out while nothing changes (hw-iopq, 2026-12-25)
After three ticks of the sound thread that ended idle (`sndfi_idle`, generated by irx2c.py: no request, queue, key mask, volume countdown, note
or new voice) the thread sleeps over the next ones, at most 20, up to the first at which a voice can have ended (`aica_sd_left`: held envelope,
wave and D2R bounds). `settle()` in iop_env.c adds the counters of the ticks whose time has passed; the status copy they would have made (group 0) is
made up when the EE looks (`__wrap_func_00698D90`). Every RPC and IOP write calls `iop_event()` first: the ticks go on from the next deadline of the
same 5 ms grid. An SFSV batch without requests is answered without a call and does not end the quiet. Host test: tests/aica/host_sndidle.sh.
