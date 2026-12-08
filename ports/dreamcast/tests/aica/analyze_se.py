#!/usr/bin/env python3
"""Compare flycast's audio.wav of build-aica/test_sndf.elf against a reference decode of the original SPU2 waves.

usage: analyze_se.py serial.txt audio.wav bank0.dat [bank1.dat ...]   (banks in the test's load order)

For every 'AICA-SD: kon' line (SPU start address, SPU2 pitch, one-shot/loop) the reference is the original VAG
wave decoded from the bank file (exact SPU2 ADPCM), resampled to 44.1 kHz at the voice's pitch. The emulator output
around the SE's timestamp is aligned to the reference by cross-correlation; reported: lag, least-squares gain,
normalised correlation (1.0 = identical waveform), duration of non-silent output vs reference duration, and the
dominant frequency of both."""
import sys, re, struct, wave, array
import numpy as np

WIN = 0.6
ROUNDTRIP = False          # --roundtrip: reference = original wave after the AICA ADPCM round trip (isolates the AICA path)
F0 = [0, 60, 115, 98, 122]
F1 = [0, 0, -52, -55, -60]


def vag_decode(d, off):
    """decode SPU2 ADPCM blocks from d[off:] until the end flag; returns (samples, nblocks, loop_flags)"""
    out, h1, h2, n = [], 0, 0, 0
    while off + 16 <= len(d):
        sh, pf, fl = d[off] & 15, d[off] >> 4, d[off + 1]
        for i in range(28):
            b = d[off + 2 + i // 2]
            nib = (b >> (4 * (i & 1))) & 15
            s = (nib - 16 if nib & 8 else nib) << 12
            s >>= sh
            s += (h1 * F0[pf] + h2 * F1[pf] + 32) >> 6 if pf < 5 else 0
            s = max(-32768, min(32767, s))
            h2, h1 = h1, s
            out.append(s)
        n += 1
        off += 16
        if fl & 1:
            return np.array(out, float), n, fl
    return np.array(out, float), n, 0


QS = [0xE6, 0xE6, 0xE6, 0xE6, 0x133, 0x199, 0x200, 0x266]


def aica_roundtrip(x):
    """src/aica/vag_adpcm.c aadpcm_encode followed by the AICA decoder (flycast sgc_if.cpp DecodeADPCM)"""
    pred, step, out = 0, 127, np.empty(len(x))
    for i, v in enumerate(x.astype(int)):
        diff = v - pred
        sign = 8 if diff < 0 else 0
        diff = abs(diff)
        q = min(7, max(0, ((diff << 3) // step - 1) // 2))
        if q < 7:
            r0, r1 = (step * (q * 2 + 1)) >> 3, (step * (q * 2 + 3)) >> 3
            if diff - r0 > r1 - diff:
                q += 1
        mag = min(0x7FFF, (step * (q * 2 + 1)) >> 3)
        pred = max(-32768, min(32767, pred - mag if sign else pred + mag))
        step = max(127, min(24576, (step * QS[q]) >> 8))
        out[i] = pred
    return out


def aica_rate(reg):
    """flycast's playback rate for AICA OCT/FNS register value reg: (1024|FNS) shifted by OCT, 10-bit fraction"""
    octv, fns = (reg >> 11) & 15, reg & 1023
    u = (1024 | fns) >> (16 - octv) if octv & 8 else (1024 | fns) << octv
    return 44100.0 * u / 1024.0


def snr(ref, x):
    e = ref - x
    return 10 * np.log10(max(1e-9, np.dot(ref, ref)) / max(1e-9, np.dot(e, e)))


def resample(x, rate_in, rate_out=44100):
    t = np.arange(0, len(x) * rate_out / rate_in) * rate_in / rate_out
    return np.interp(t, np.arange(len(x)), x)


def domfreq(x, rate=44100):
    if len(x) < 256:
        return 0.0
    w = np.abs(np.fft.rfft(x * np.hanning(len(x))))
    w[:5] = 0
    return float(np.argmax(w) * rate / len(x))


def main():
    global ROUNDTRIP
    args = [a for a in sys.argv[1:] if a != '--roundtrip']
    ROUNDTRIP = len(args) != len(sys.argv) - 1
    serial, wavf, banks = args[0], args[1], args[2:]
    txt = open(serial, errors='replace').read()
    spu = []                                        # (spu base, spu size, file bytes, spu data offset)
    for line in re.finditer(r'AICA-TEST: bank (\d+) \S+ iop=\S+ spu=(0x[0-9a-f]+)\+(0x[0-9a-f]+)', txt):
        b = int(line.group(1))
        d = open(banks[b], 'rb').read()
        spu.append((int(line.group(2), 16), int(line.group(3), 16), d, struct.unpack_from('<I', d, 0x1C)[0]))
    w = wave.open(wavf, 'rb')
    rate, nch = w.getframerate(), w.getnchannels()
    a = np.array(array.array('h', w.readframes(w.getnframes())), float).reshape(-1, nch)
    mono = a.mean(axis=1)
    ses = re.findall(r'AICA-SD: kon v(\d+) ssa=(0x[0-9a-f]+) pitch=(0x[0-9a-f]+)\(\d+ Hz\) aica=(0x[0-9a-f]+) lea=(\d+) lsa=(\d+) lp=(\d)[^\n]*\nAICA-TEST: se (0x[0-9a-f]+) slot \d+ t=(\d+)', txt)
    print('wav: %d ch, %d Hz, %.2f s' % (nch, rate, len(mono) / rate))
    print('se        ssa      pitch  rate   ref_ms  out_ms  lag_ms  gain   corr   f_ref  f_out  lp conv_snr_db')
    corrs = []
    for v, ssa, pitch, areg, lea, lsa, lp, se, t in ses:
        ssa, pitch, t = int(ssa, 16), int(pitch, 16), int(t)
        bank = [s for s in spu if s[0] <= ssa < s[0] + s[1]]
        if not bank:
            print(se, 'no bank for', hex(ssa)); continue
        base, size, d, doff = bank[0]
        x, nblk, fl = vag_decode(d, doff + ssa - base)
        hz = pitch * 48000 / 4096
        rt = aica_roundtrip(x)
        conv_snr = snr(x, rt)
        ref = resample(rt if ROUNDTRIP else x, aica_rate(int(areg, 16)), rate)
        full_ms = len(ref) * 1000 / rate
        if lp == '1':                               # looping: repeat the loop body
            ref = np.tile(ref, int(np.ceil(WIN * rate / max(1, len(ref)))) + 1)
        ref = ref[:int(WIN * rate)]                 # the test stops each SE after 42 frames (0.7 s)
        s0 = int(t * rate / 1000) - int(0.3 * rate)
        seg = mono[max(0, s0): s0 + int(0.3 * rate) + len(ref) + int(0.1 * rate)]
        if len(seg) < len(ref):
            print(se, 'audio too short'); continue
        c = np.correlate(seg, ref, 'valid')
        k = int(np.argmax(np.abs(c)))
        o = seg[k:k + len(ref)]
        g = float(np.dot(o, ref) / max(1e-9, np.dot(ref, ref)))
        corr = float(np.dot(o, ref) / max(1e-9, np.sqrt(np.dot(o, o) * np.dot(ref, ref))))
        corrs.append(corr)
        env = np.abs(seg[k:])
        thr = max(50.0, 0.01 * env.max())
        nz = np.nonzero(env > thr)[0]
        out_ms = (nz[-1] + 1) * 1000 / rate if len(nz) else 0
        print('%-9s %-8x %-6x %-6d %-7.0f %-7.0f %-7.0f %-6.3f %-6.3f %-6.0f %-6.0f %s  %.1f' % (
            se, ssa, pitch, hz, full_ms, out_ms, (s0 + k) * 1000 / rate - t, g, corr,
            domfreq(ref, rate), domfreq(o, rate), lp, conv_snr))
    if corrs:
        print('mean corr %.3f, min %.3f over %d SEs' % (np.mean(corrs), np.min(corrs), len(corrs)))
    if nch == 2:
        print('L/R rms: %.1f / %.1f' % (np.sqrt((a[:, 0] ** 2).mean()), np.sqrt((a[:, 1] ** 2).mean())))


main()
