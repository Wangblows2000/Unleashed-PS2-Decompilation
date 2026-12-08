#!/usr/bin/env python3
"""Check flycast's audio.wav of build-aica/test_ast.elf (AST1 stream played natively by the AICA) against
  E: the AST file decoded exactly as the AICA decodes it (main stream, loop transition, resume), and
  R: the original PCM (vgmstream decode of the ADX) with its loop: [0, loop_end) ++ [loop_start, loop_end) ...
usage: analyze_ast.py [--lock] audio.wav stream.ast original.wav   (--lock: player locks the rate to the SH-4 clock)
Reports: AST-vs-original SNR (conversion quality, including every loop seam), emulator-vs-E alignment, correlation,
per-window SNR (minimum, and in windows centred on every loop seam: a glitch at a seam shows up as a dip), and the
measured playback rate vs the AICA register rate."""
import sys, struct, wave, array
import numpy as np

QS = [0xE6, 0xE6, 0xE6, 0xE6, 0x133, 0x199, 0x200, 0x266]


def aica_decode(codes):
    """AICA ADPCM decoder (flycast sgc_if.cpp / src/aica/vag_adpcm.c): continuous state, pred 0 step 127 at key-on"""
    pred, step, out = 0, 127, np.empty(len(codes))
    for i, c in enumerate(codes.tolist()):
        q = c & 7
        mag = min(0x7FFF, (step * (q * 2 + 1)) >> 3)
        pred = max(-32768, min(32767, pred - mag if c & 8 else pred + mag))
        step = max(127, min(24576, (step * QS[q]) >> 8))
        out[i] = pred
    return out


def nibbles(b):
    a = np.frombuffer(b, np.uint8)
    return np.stack([a & 15, a >> 4], 1).reshape(-1)


def ast_codes(d, nsmp):
    """code sequence of each stored channel for nsmp samples, following the player's rules (aica_ast.c produce())"""
    f = struct.unpack_from('<4sHH13I', d, 0)
    (mag, ch, flags, och, rate, end, ls, le, blk, moff, nblk, toff, tstart, tsmp, resume, tstride) = f
    assert mag == b'AST1'
    bb = blk // 2
    out = []
    for c in range(ch):
        main = np.concatenate([nibbles(d[moff + (b * ch + c) * bb: moff + (b * ch + c + 1) * bb]) for b in range(nblk)])
        trans = nibbles(d[toff + c * tstride: toff + (c + 1) * tstride])[:tsmp]
        seq = [main[:tstart if flags & 1 else end]]
        n = len(seq[0])
        while flags & 1 and n < nsmp:
            seq.append(trans); seq.append(main[resume:tstart]); n += len(trans) + tstart - resume
        out.append(np.concatenate(seq)[:nsmp])
    return out, dict(channels=ch, flags=flags, orig=och, rate=rate, end=end, ls=ls, le=le, tstart=tstart, tsmp=tsmp, resume=resume)


def pitch_reg(hz):
    """same FNS rule as aica_ast.c pitch_hz()"""
    octv, r = 0, hz / 44100.0
    while r >= 2.0 and octv < 7: r /= 2; octv += 1
    while r < 1.0 and octv > -8: r *= 2; octv -= 1
    f0 = int((r - 1.0) * 1024.0 + 0.5); sh = -octv if octv < 0 else 0; best, fns = 1e9, f0
    for f in range(f0 - (1 << sh), f0 + (1 << sh) + 1):
        if f < 0 or f > 1023: continue
        ex = (1024 + f) / 1024.0; tr = ((1024 + f) >> sh) / 1024.0 * (1 << sh)
        e = max(abs(ex / r - 1), abs(tr / r - 1))
        if e < best: best, fns = e, f
    return (octv & 15) << 11 | fns


def aica_rate(reg):
    octv, fns = (reg >> 11) & 15, reg & 1023
    u = (1024 | fns) >> (16 - octv) if octv & 8 else (1024 | fns) << octv
    return 44100.0 * u / 1024.0


def readwav(fn):
    w = wave.open(fn, 'rb')
    a = np.array(array.array('h', w.readframes(w.getnframes())), float).reshape(-1, w.getnchannels())
    return a, w.getframerate()


def snr(ref, x):
    e = ref - x
    return 10 * np.log10(max(1e-9, np.dot(ref, ref)) / max(1e-9, np.dot(e, e)))


LOCK = '--lock' in sys.argv
if LOCK: sys.argv.remove('--lock')


def main():
    out, orate = readwav(sys.argv[1])
    d = open(sys.argv[2], 'rb').read()
    orig, srate = readwav(sys.argv[3])
    nsmp = int(len(out) / orate * 48000) + 48000
    codes, h = ast_codes(d, nsmp)
    # guard: the .ast given must be the one the test ELF played (serial.txt next to audio.wav)
    import os, re
    ser = os.path.join(os.path.dirname(os.path.abspath(sys.argv[1])), 'serial.txt')
    if os.path.exists(ser):
        m = re.search(r'AICA-AST: open (\d+) ch \(orig \d+\) (\d+) Hz loop=(\d) end=(\d+) ls=(\d+) le=(\d+) trans=(\d+)', open(ser, errors='replace').read())
        if not m:
            sys.exit('analyze_ast: %s has no "AICA-AST: open ... end= ls= le= trans=" line (old test build?): cannot check that %s is the played file' % (ser, sys.argv[2]))
        got = tuple(int(v) for v in m.groups())
        want = (h['channels'], h['rate'], h['flags'] & 1, h['end'], h['ls'], h['le'], h['tsmp'])
        if got != want:
            sys.exit('analyze_ast: %s is not the stream the test played: serial ch/rate/loop/end/ls/le/trans = %s, file = %s' % (sys.argv[2], got, want))
        print('played stream matches %s (serial check)' % sys.argv[2])
    E = [aica_decode(c) for c in codes]
    ls, le = h['ls'], h['le']
    # reference with loop
    def looped(x):
        if not h['flags'] & 1: return np.concatenate([x[:h['end']], np.zeros(max(0, nsmp - h['end']))])[:nsmp]
        reps = [x[:le]] + [x[ls:le]] * (nsmp // (le - ls) + 1)
        return np.concatenate(reps)[:nsmp]
    stored = h['channels']
    R = [looped(orig[:, c]) for c in range(orig.shape[1])]
    seams = [le + k * (le - ls) for k in range(nsmp // (le - ls) + 1)] if h['flags'] & 1 else []
    print('AST: %d stored ch (orig %d), %d Hz, loop %d..%d, transition %d smp at %d, resume %d' %
          (stored, h['orig'], h['rate'], ls, le, h['tsmp'], h['tstart'], h['resume']))
    for c in range(stored):
        n = min(len(E[c]), len(R[c]))
        print('  ch%d conversion SNR (AICA decode of AST vs original, looped, %.1f s): %.2f dB' % (c, n / h['rate'], snr(R[c][:n], E[c][:n])))
        for s in seams[:3]:
            a, b = s - 2400, s + 2400
            if b <= n:
                print('    seam %d: SNR %.2f dB in +-50 ms; max |err| %d' % (s, snr(R[c][a:b], E[c][a:b]), np.max(np.abs(R[c][a:b] - E[c][a:b]))))
    reg = pitch_reg(h['rate'])
    rate = aica_rate(reg) if not LOCK else float(h['rate'])
    print('pitch reg %#x: AICA rate %.3f Hz (file %d Hz, %+.4f %%)' % (reg, rate, h['rate'], (rate / h['rate'] - 1) * 100))
    # resample E to the output rate as flycast plays it (linear interpolation at the register rate)
    n_out = len(out)
    t = np.arange(n_out) * rate / orate
    Eo = [np.interp(t, np.arange(len(e)), e) for e in E]
    # alignment: first non-silent output sample vs E start, refined by cross-correlation of 1 s
    o0 = out[:, 0]
    start = int(np.argmax(np.abs(o0) > 64))
    seg = slice(start + 4410, start + 4410 + 44100)
    best = (-2, 0)
    for lag in range(start - 2000, start + 2000):
        if lag < 0: continue
        x = o0[seg]; y = Eo[0][seg.start - lag: seg.stop - lag]
        if len(y) != len(x): continue
        c = np.dot(x, y) / np.sqrt(np.dot(x, x) * np.dot(y, y) + 1e-9)
        if c > best[0]: best = (c, lag)
    lag = best[1]
    print('output %d Hz %.2f s; stream starts at output sample %d (corr %.5f)' % (orate, n_out / orate, lag, best[0]))
    # per-channel comparison over the whole output
    outch = [0, 1] if stored == 2 else [0]
    for c, oc in enumerate(outch):
        x = out[lag:, oc]
        y = Eo[c][:len(x)]
        m = min(len(x), len(y))
        # stop where the output ends (emulator stopped) - trim trailing 0.2 s
        m -= int(0.2 * orate)
        x, y = x[:m], y[:m]
        g = np.dot(x, y) / np.dot(y, y)
        win = int(0.05 * orate)
        wi = [(snr(g * y[i:i + win], x[i:i + win]), i) for i in range(0, m - win, win) if np.dot(y[i:i + win], y[i:i + win]) > 1e3 * win]
        ws = [w for w, i in wi]
        wmin = min(wi)
        print('  out ch%d vs E ch%d: gain %.4f corr %.6f SNR %.2f dB; 50 ms windows: min %.2f (at %.3f s, rms %.0f) median %.2f dB (%d windows)' %
              (oc, c, g, np.dot(x, y) / np.sqrt(np.dot(x, x) * np.dot(y, y)), snr(g * y, x), wmin[0], (lag + wmin[1]) / orate,
               np.std(y[wmin[1]:wmin[1] + win]), float(np.median(ws)), len(ws)))
        for s in seams:
            so = int(s * orate / rate)              # seam position in the output
            a, b = so - win, so + win
            if b > m: break
            print('    seam at stream %d (out %.3f s): SNR %.2f dB in +-50 ms' % (s, (lag + so) / orate, snr(g * y[a:b], x[a:b])))
        # drift check: alignment at the end
        tail = slice(m - 44100, m - 4410)
        lags = [(np.dot(x[tail], g * Eo[c][tail.start + k: tail.stop + k]), k) for k in range(-40, 41)]
        print('    alignment drift at %.1f s: %+d output samples' % (m / orate, max(lags)[1]))
        if LOCK:                                    # rate lock: local fractional alignment per 20 ms window
            w2 = int(0.02 * orate); res = []; lagv = []
            for i in range(w2 * 10, m - w2 * 10, w2):
                xs = x[i:i + w2]
                if np.dot(xs, xs) < 1e3 * w2: continue
                best = (-1e9, 0)
                for fl in np.arange(-12, 12.01, 0.25):
                    ys = np.interp(np.arange(i, i + w2) + fl, np.arange(m), y)
                    v = snr(g * ys, xs)
                    if v > best[0]: best = (v, fl)
                res.append(best[0]); lagv.append(best[1])
            print('    rate-lock windows (20 ms, local lag): min SNR %.2f median %.2f dB; local lag %.2f..%.2f output samples (%d windows)' %
                  (min(res), float(np.median(res)), min(lagv), max(lagv), len(res)))
        # original (not AICA-coded) reference vs output
        Ro = np.interp(t, np.arange(len(R[c])), R[c])[:m]
        print('    out vs original PCM (looped, resampled): SNR %.2f dB' % snr(g * Ro, x))


main()
