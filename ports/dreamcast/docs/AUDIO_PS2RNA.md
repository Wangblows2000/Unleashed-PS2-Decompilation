# CRI PS2RNA / DTX / DTR / SJX / remote-SJ: what the IOP side must do

> Status 2026-12-08: `src/platform/dc_rna.c` implements this IOP side on the AICA (16-bit PCM rings, channels
> 48..63, direct register path when src/aica is linked, uploads via `aica_xfer` = G2 DMA / store queues). It carries
> PCM that the EE-side ADXT decodes at runtime, which the build-time-conversion directive retires: game streams are
> AST1 files played by `src/aica/aica_ast.c` through the ADXT/AIXP shim `src/aica/cri_adxt_dc.c` (docs/AICA.md);
> with the shim linked this path only carries non-AST1 starts (logged AICA MISS). Movie audio is converted at build
> time too (`<NAME>.AST`) and played by `src/aica/aica_movie.c` from the movie player (docs/AICA.md "Movie audio"),
> so no runtime ADX decode remains in the shipped path once the movie player uses it.

Source: EE client code in `orig/SLUS_218.46` (CRI "PS2RNA Ver.1.35", "DTX Ver.1.11", "SJRMT Ver.1.03",
ADXT/PS2EE 10.39, all built Nov 14 2007). Tags: **V** = VERIFIED by disassembly (addresses given),
**H** = HYPOTHESIS, **U** = UNKNOWN (the code does not say).

## 1. Big picture (V)

```
ADX file -> ADXT ibuf SJ -> ADXB decoder (EE) -> per-channel obuf SJRBF (s16 PCM, EE RAM)
   -> DTR (EE: sceSifSetDma, 64-byte units) -> IOP ring 16 KiB per channel (IOP heap)
   -> SJX (EE<->IOP chunk bookkeeping over DTX ch 0) -> IOP remote SJUNI line 1 -> IOP PS2RNA mixer
   <- IOP returns consumed chunks over DTX ch 0 -> EE SJUNI line 0 (free) -> DTR can refill
PS2RNA parameter commands (play/vol/pan/sfreq...) go EE->IOP over DTX ch 1.
```

* ADX is decoded **on the EE**. ADXT_Create 0x6AAF00..0x6AB038: ibuf = SJRBF (0x6C20E0); per channel an
  obuf SJRBF at work+ch*0x40C0, size 0x4000 bytes (+0xC0 extra); ADXB decoder 0x6A7298(ibuf, nch, obufs);
  then ADXRNA/PS2RNA_Create(obufs, nch) (0x6AB028 -> 0x6A6E68 -> 0x6C0430). (V)
* Only PCM goes to the IOP. **16-bit signed PCM, one mono stream per channel (no interleave)**: each channel
  has its own EE SJ, its own DTR, its own 16 KiB IOP ring. PS2RNA_SetBitPerSmpl 0x6C10E8 accepts only 16;
  sample counts are bytes/2 (0x6C0C08, 0x6C0C70). Endianness: EE native little-endian. (V)
* Base rate 48000 Hz (`BASE_SFREQ` env string 0x835B40 overrides, 0x6BFF3C); PS2RNA_SetSfreq 0x6C0FB0 warns if
  48000 % sfreq != 0. (V)
* The EE learns playback progress **only** through freed chunks returned by the IOP via SJX (section 3).
  PS2RNA's own DTX receive callback 0x6BF858 ignores the payload (reads count, spins). There is no position/
  status reply for streams. (V)

## 2. Init sequence and IOP heap allocations (V)

| Step | Code | IOP call | Meaning |
|---|---|---|---|
| SJRMT_Init | 0x6C2E10 | none | local pool 0x7A09C8 |
| SJX_Init | 0x6C44A8 | AllocIopHeap(0x8D0); fno 2 DTX_Create(id 0, eewk 0x7A1A48 aligned 64, iopwk aligned 64, 0x880); fno 0x403 (no args) | SJX server on DTX ch 0 |
| DTX_Init | 0x6B9108 | sceSifBindRpc(0x790ED0, 0x90000200) | refcounted |
| ps2rna init | 0x6BFF08 | fno 0x40C {sfreq, u16[0x79893C]=0xFFFF, u16[0x79893E]=0xFFFF} -> 3 words | see op table |
| ps2rna_init_psj | 0x6BF400 | AllocIopHeap(16*0x4100+0x40 = 266304) | 16 PSJ slots |
| per PSJ i (x16) | 0x6BF578.. | fno 0x422 SJUNI_CreateRmt(1, iop+i*0x4100, 0x100) -> rmt handle; EE SJUNI_Create(1, 0x798C40+i*0x100, 0x100); EE PutChunk(line 0, {iop+i*0x4100+0x100, 0x4000}); fno 0x400 SJX_Create | ring = 16 KiB of IOP heap |
| PS2RNA_Init | 0x6BFBE0 | AllocIopHeap(0x8D0=2256); fno 2 DTX_Create(id 1, eewk 0x79B388 aligned, iopwk, 0x880) | PS2RNA command DTX ch 1 |
| | 0x6BFDCC | AllocIopHeap(16<<10 + 0x40 = 16448); fno 0x40A {16, iop aligned 64, 0x4040} | purpose U (1 KiB per slot, IOP-side work) |

PSJ slot struct @0x798940 stride 0x18: +0 used, +4 IOP rmt SJUNI handle, +8 EE SJUNI (manages IOP
addresses), +0xC SJX, +0x10 IOP ring addr, +0x14 0x4000. (V 0x6BF534..0x6BF680)

All IOP addresses are opaque numbers to the EE except: DTR requires `ckd.data & 0x3F == 0` and
`cks.len`, `cks.data` 64-aligned, else it prints and hangs (0x6B85D8..0x6B86C8). The EE itself aligns heap
returns up by 64 (+0x40 &~0x3F). (V)

## 3. DTX transport (V)

RPC id 0x90000200 (word 0x790634). All calls **synchronous** (sceSifCallRpc mode 0, no end func; 0x6B8C38,
0x6B9310). Send buffer 0x8BA200, recv 0x8BA300 (static).

| fno | send | recv | EE uses |
|---|---|---|---|
| 2 DTX_Create | {id, eewk, iopwk, wklen} 16 B | 4 B | r0 -> DTX+4, must be non-zero (0x6B8E38) |
| 3 DTX_Destroy | {handle} | none | |
| 0x400+op | nsend words | nrecv words | wrapper 0x6B9270(op, send*, nsend, recv*, nrecv) returns r0 |

DTX object @0x790650 + id*0x44: +0 used, +1 busy (DMA sent, waiting reply), +2 enable, +4 IOP handle, +8 seq,
+0xC eewk, +0x10 datalen = wklen-0x40, +0x14 trailer ptr = (eewk+wklen-0x40)|0x20000000 (uncached),
+0x18 iopwk, +0x1C wklen, +0x20/+0x24 recv cb/arg, +0x28/+0x2C send cb/arg, +0x30 SifDmaData, +0x40 dma id.

DTX_ExecServer 0x6B8F98 (all ids, from 0x6B9378):
1. If busy: if `seq < trailer[0x3C]` (signed): invalidate eewk, call recv_cb(arg, eewk, datalen), busy=0,
   seq = trailer[0x3C]. Else still waiting.
2. If not busy, enable==1 and global 0x79063C==1 (init 1, cleared by ADXT_Finish 0x6A41C8): call
   send_cb(arg, eewk, datalen), `seq++`, `trailer[0x3C]=seq`, writeback, SifDmaData {src=eewk&0x0FFFFFFF,
   dest=iopwk, size=wklen, attr=0}, sceSifSetDma(&d, **1**) (0x6B90DC), loop until id != 0, busy=1.

**IOP contract:** after receiving the wklen-byte packet at iopwk: run its recv handler on bytes
[0,wklen-0x40), build its reply in the same layout, set reply trailer word +0x3C = received seq + 1, DMA
wklen bytes to **eewk** (EE address from fno 2 word 1). Without this reply the channel stays busy forever and
no further SJX/PS2RNA traffic is sent. (V for EE side; the "+1" is the minimum that satisfies `seq < t`.)

Packet payload layout used by both clients: word0 = entry count, entries at +0x10, 16 bytes each,
max 0x80 entries (0x10+0x800 <= 0x840). (V 0x6C4380, 0x6BF8B8)

## 4. SJX (DTX ch 0): moving chunks between EE SJ and IOP remote SJ (V)

SJX object @0x7A17C0 stride 0x14 (32): +0 used, +2 u16 seq, +4 EE sj, +8 IOP rmt sj, +0xC line, +0x10 IOP SJX handle.

| op (fno) | send | recv |
|---|---|---|
| 0x00 SJX_Create (0x6C46B8) | {ee_sj, rmt_sj, line, ee_sjx_ptr} | r0 = IOP SJX handle (non-zero required) |
| 0x01 SJX_Destroy (0x6C47B0) | {iop_sjx} | - |
| 0x03 SJX server init (0x6C4604) | - | - |

EE->IOP packet (send cb 0x6C4380): for each active SJX: loop `GetChunk(ee_sj, line, 0x7FFFFFFF)` until len 0:
entry `{u8 0, u8 line, u16 sjx.seq, u32 iop_sjx_handle, u32 ck.data, u32 ck.len}`. For PS2RNA line = 1
(0x6BF67C), so ck = IOP-ring bytes already filled by DTR. IOP must `PutChunk(rmt_sj, line, ck)`. (V)

IOP->EE reply (recv cb 0x6C42E0): entry `{u8 skip, u8 line, u16 -, u32 ee_sjx_ptr, u32 data, u32 len}`;
if skip==0 the EE does `ee_sjx->ee_sj->PutChunk(line, {data,len})`. IOP must return **consumed** ring
chunks with **line 0** so the EE SJUNI sees free space. (V for EE behaviour; line 0 = free is the CRI SJ
convention also used by DTR, see below.)
The line is the entry's byte +1 (0x6C4358 `lb a1, 0x11(a1)`), so an entry with line 1 puts a chunk back on the filled line
and the EE sends it again: `dc_rna.c` answers so if its queue (64 chunks per ring) has no room. Chunks that continue the
last one extend it from entry 63 on, so in-order traffic never gets there (tests/aica/host_rna_full.sh).

## 5. DTR (EE, no IOP RPC): PCM copy EE -> IOP ring via sceSifSetDma (V)

DTR object @0x78FE30 stride 0x40 (32): +1 active, +2 dma in flight, +4 src SJ (ADXT obuf), +8 dst SJ (PSJ EE
SJUNI), +0xC cks, +0x14 ckd, +0x1C SifDmaData, +0x2C dma id, +0x38 unit 0x40, +0x3C total.

DTR_ExecServer 0x6B87A0 (from PS2RNA_ExecServer 0x6C0E90): for every object with a DMA in flight call
sceSifDmaStat(id) (syscall 0x76, 0x658600); **if any returns >= 0, return immediately** (DTX exec is skipped
too). Then per object 0x6B8430:
* In flight -> complete: `src.PutChunk(line 0, cks)` (EE PCM space freed), `dst.PutChunk(line 1, ckd)` (IOP
  ring bytes now hold data).
* Else: `cks = src.GetChunk(line 1, max)`, `ckd = dst.GetChunk(line 0, max)`, len = min, rounded down to 64;
  split (0x6C3BA8) and UngetChunk the remainders; if len>0: writeback, SifDmaData {src = cks.data&0x0FFFFFFF,
  dest = ckd.data (IOP ring addr), size = len, attr 0}, sceSifSetDma(&d, **1**) (0x6B8704). id 0 -> unget both.

So DMA completion = sceSifDmaStat < 0. No IOP acknowledgement word. The IOP ring is filled strictly in
address order and wraps at 16 KiB (initial free chunk is exactly the 16 KiB ring; remainders are ungot to the
head). (V for the first lap; wrap order relies on SJUNI line FIFO order = H.)

PS2RNA "data in IOP" = (0x4000 - EE SJUNI line-0 bytes)/2 samples (0x6C0C08); ADXT uses it (via 0x6A6F30,
callers 0x6ABC34, 0x6AF8A8, 0x6AFBA4, 0x6AFCFC) to detect drain/end. (V)

## 6. PS2RNA ops (DTX RPC, fno = 0x400+op) (V unless noted)

| op | caller | send | recv -> EE use |
|---|---|---|---|
| 0x08 Create | 0x6C05F8 | {nch, mode, rmt_sj[0], rmt_sj[1]} (mode = 1 if init r0==2 or 0x798910==1, else init r0) | r0 -> obj+0x20 IOP handle, must be non-zero |
| 0x09 Destroy | 0x6C088C | {iop_handle} | - |
| 0x0A | 0x6BFE68 | {16, iop_work, 0x4040} | - (U purpose) |
| 0x0B | 0x6BFEF0 | {a0} | - (U) |
| 0x0C Init | 0x6BFF8C | {sfreq 48000, 0xFFFF, 0xFFFF} | r0 -> 0x798928 (mode 0/1/2, U), r1/r2 -> 0x798920/0x798924 |
| 0x0D Finish | 0x6C0008 | - | r0/r1 -> 0x798920/24 |
| 0x0E | 0x6C0160 | - | r0/r1 -> 0x798920/24; sets 0x798910=1 (H: global pause) |
| 0x0F | 0x6C01E4 | - | same; clears 0x798910 |
| 0x10 | 0x6C028C | {idx<2} (skipped if 0x798914==1 or 0x798920[idx]==1) | r0 -> 0x798920[idx] (H: 1=on) |
| 0x11 | 0x6C0310 | {idx<2} (only if 0x798920[idx]!=0) | r0 -> 0x798920[idx] (H: 0=off) |
| 0x12 | 0x6C0A9C | {v} | r0/r1 -> 0x798920/24; 0x798914=v |
| 0x20 | 0x6C3EF0 | 3 words | r0 handle (H: remote SJRBF_Create; no EE caller) |
| 0x21 | 0x6C3F44 | 2 words | r0 handle (H: remote SJMEM_Create; no EE caller) |
| 0x22 SJUNI_CreateRmt | 0x6C3F98 | {mode=1, iop_work, 0x100} | r0 handle, non-zero required (0x6BF5A8) |
| 0x23 Destroy | 0x6C3FB8 | {sj} | - |
| 0x24 GetUuid | 0x6C4014 | {sj} | 4 words (copied to 0x8BC400) |
| 0x25 Reset | 0x6C4058 | {sj} | - |
| 0x26 GetChunk | 0x6C40C8 | {sj, line, nbyte} | {data, len} |
| 0x27 UngetChunk | 0x6C40F8 | {sj, line, data, len} | - |
| 0x28 PutChunk | 0x6C4148 | {sj, line, data, len} | - |
| 0x29 GetNumData | 0x6C41CC | {sj, line} | r0 |
| 0x2A IsGetChunk | 0x6C4228 | {sj, line, nbyte} | r0 = ret, r1 = rbyte |

0x23..0x2A match the SJ vtable order at 0x7A0990 (Destroy 0x6C3050 .. EntryErrFunc 0x6C3198); the EE-side
SJRMT proxies use them. PS2RNA itself only uses 0x22 plus SJX/DTR.

## 7. PS2RNA per-object parameters (DTX ch 1 send cb 0x6BF8B8) (V)

Object @0x79AD40 stride 0x64 (16): +4 nch, +8 PSJ[ch], +0x10 DTR[ch], +0x18 EE obuf SJ[ch], +0x20 IOP handle,
+0x28 EE obuf total, +0x2C 0x4000, +0x30/+0x34 sfreq new/sent, +0x38/+0x3C vol new/sent,
+0x40[ch]/+0x48[ch] pan new/sent, +0x50/+0x51 playsw new/sent, +0x52/+0x53 nch new/sent, +0x54/+0x55,
+0x56/+0x57, +0x58 transsw req, +0x59, +0x5A/+0x5B flag sent/new, +0x5C/+0x60.

Each changed field emits a 16-byte entry `{u16 cmd, u16 (stale), u32 iop_handle, u32 v, u32 v2}`, in this
order per object (max 0x80 entries per packet):

| cmd | field / setter | v | v2 |
|---|---|---|---|
| 8 | +0x5B (0x6C0B10; set 1 by ADXT stop 0x6AB848, 0 when transfer restarts 0x6C0E4C) | flag | - | H: flush/discard ring |
| 2 (stop) | playsw 0 requested while sent=1 | 0 | - |
| 0xA | +0x54 (0x6C0038) | byte | - | U |
| 0xC | +0x56 (0x6C0088, 0/1; init = Create mode) | byte | - | U (output mode) |
| 3 | nch (0x6C0F80) | nch | - |
| 4 | sfreq (0x6C0FB0) | Hz | - |
| 5 | vol (0x6C1028: 0.1 dB, clamp -999..0) | 0 | linear = table[0x797940 + 4*(-vol)]: 256 at 0 dB, 128 at -6.0 dB, 0 at -99.9 dB |
| 9 | pan per ch (0x6C1068: clamp -15..15) | ch | pan |
| 0xD | +0x5C (0x6C10B8 via 0x6A7028; ADXT value clamped -15..15, or 0 if 0x784030!=0) | value | - | H: balance |
| 2 (start) | playsw 1 requested while sent=0 (0x6C0A28) | 1 | - |

Play/stop from ADXT: 0x6A6EE8 -> 0x6C0990 SetTransSw(0) stops DTRs (DTR_Stop 0x6B8A08 waits DMA, returns
chunks); 0x6A6F00 -> 0x6C0A28 SetPlaySw. Transfer (re)start 0x6C0CD0: when transsw=1 and every channel's
EE SJUNI has all 0x4000 bytes free (IOP ring fully returned) it clears +0x5B and DTR_Start (0x6B89F8).
**So a stop/flush only completes when the IOP has returned every ring chunk.** (V)

No pitch command other than sfreq; no IOP position report. (V)

## 8. sceSifSetDma users (V)

| Site | descriptor | count |
|---|---|---|
| DTX 0x6B90DC | static 0x790650+id*0x44+0x30 | 1 |
| DTR 0x6B8704 | static DTR+0x1C | 1 |
| SNDF bank 0x6973F4, SNDF stream 0x698BC8 | stack | 1, then spins on DmaStat |
| sceSdRemote 0x66F470 | static 0x8AD940 | 1 |
| pad 0x66E054 | stack | 1 |
| sceSifSendCmd 0x65B704/0x65B6F4, RPC reply 0x65C9C0 | stack | 1 + (extra data ? 1 : 0) |

The boot-log "SetDma(stack ptr, count 2)" is therefore **not** DTX/DTR; only sceSifSendCmd (cmd packet +
extra data, callers include 0x66BEE8..0x66C6B4 using cmds 0x80000001/0x19/0x1A/0x1D) or the EE RPC reply path
match. Exact caller U: log $ra on the first SetDma. 0x6B8B68 (EE copy of the DTX *server*) is dead code.

## 9. SNDF / SFSV (sound effects), brief

* SE engine = Sega "SNDF" driver (SNDFI.IRX, RPC 0x534E4446) + per-frame batch "SFSV" (0x53465356); see
  `src/platform/dc_rpc_sound.c` header for the RPC framing (V there).
* Init 0x696BB8 prints "EE Work Size 0xA40" / "IOP Work Size 0x3080"; fno 0x100 reply r1 = IOP base, stored
  ctx+0xB0. EE mirror 0x8B4F00 is 0x3080 bytes = the IOP work area; it is cleared at init (0x696CDC) and
  dcache-invalidated every frame in 0x698D90 before reading, so the IOP is expected to DMA its state block
  into it. Known fields: +0 u8 status, +1 u8 busy (EE skips processing if non-zero), +2 u16 bitmask (busy
  bits, 0x697918), +9 u8, +0x16/+0x17 u8, +0xC+0x300+i*8 u16 index, +0xC+0x1B00+4*n bytes. Rest U. (V/U)
* Bank load 0x6972D8(bank<0x30, data, ..., size multiple of 0x800): header words +0x0C total, +0x10 IOP part
  size, +0x18 SPU part size, +0x1C offset of SPU data. IOP part is SetDma'd to IOP base + sum of earlier
  banks' sizes (0x6976C8); SPU (wave) data goes to **SPU2 RAM 0x20000 + sum of earlier SPU sizes**
  (0x69775C), streamed via IOP in chunks (0x698BC8). So SEs are SPU2 voices from IOP/SPU-resident banks
  (VAG-style ADPCM = H; file format/magic and which AFS entries are banks: U; loader called from game code
  0x2C4C60 -> 0x6971E8).

## 10. Recommended DC mapping

1. **Fake IOP heap = AICA RAM allocator** (64-byte aligned, IOP address = fixed base + AICA offset). The 16
   PSJ rings (16 x 0x4000 at heap+0x100+i*0x4100) become AICA PCM ring buffers. DTX iopwk blocks may live in a
   host shadow buffer instead (keep an IOP-address -> backing map).
2. **sceSifSetDma (syscall 0x77)**: walk the descriptors; dest in a ring -> copy EE src to AICA RAM (G2
   DMA/spu_memload, s16 LE needs no conversion); dest == a DTX iopwk -> run the native DTX server synchronously
   and write the reply into eewk with trailer+0x3C = seq+1. Return non-zero id; **DmaStat must return < 0 once
   the copy is done** (current -1 is correct only if the copy is synchronous).
3. **Native DTX ch 0 (SJX)**: keep IOP-side SJ objects (op 0x22 handles, chunk lists per line); apply EE
   PutChunk entries; reply with consumed chunks `{0, line 0, ee_sjx_ptr, data, len}` (ee_sjx_ptr from op 0
   word 3). **Native DTX ch 1 (PS2RNA)**: parse commands (section 7), reply count 0.
4. **Playback**: per PS2RNA channel one AICA channel, 16-bit PCM, loop 0..8191 samples over its ring,
   pitch from sfreq (AICA FNS/OCT relative to 44100), level from cmd 5 linear/256, pan from cmd 9
   (-15..15 -> DIPAN), start all channels of an object together on cmd 2=1, key off on cmd 2=0. Poll the AICA
   play position each server tick and return line-1 chunks the cursor has passed; on cmd 8=1 or stop return
   all held chunks (otherwise the EE never restarts). Mute on underrun (cursor reaching unfilled data, H).
5. Replies: fno 2 / op 0x00 / 0x08 / 0x22 non-zero handles; op 0x0C r0 = 0 (mode, U), r1 = r2 = 0;
   op 0x10 -> 1, op 0x11 -> 0 (H).
6. SE path (SNDF/SFSV/sdr) is separate: needs SPU2-voice -> AICA-channel emulation and the 0x8B4F00 state
   mirror; formats still U.

## 11. Server ticks only with work (2026-12-24)
`src/platform/dc_critick.c`: a vblank wakes the CRI server threads only if the state they act on (ADXT, SJD, PS2RNA, DTR, DTX, SJX, AIXP / AIXT, files, the sound side) has something to do; conditions, limits and test in docs/PERF_STUDIES.md, hw-critick. Any new server, callback or hand-off to the original decoder must show in `cri_quiet()`.
