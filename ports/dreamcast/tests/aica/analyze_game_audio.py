#!/usr/bin/env python3
"""In-game audio timeline: emulator audio.wav (+ optional input.log field marks) -> RMS per window, events.

usage: analyze_game_audio.py RUN_DIR [--win 0.5] [--ast FILE.AST --after SEC]
  RUN_DIR holds audio.wav (flycast-headless 44.1 kHz stereo); input.log (tools/input/run_script.py) adds mode marks.
Prints: RMS / peak / stereo difference per window with sound, contiguous sound events (start, end, peak, L-R
correlation: 1.0 = mono source panned centre, as the SNDF SEs; < 1 = stereo stream), and silent stretches > 2 s.
--ast: locate that AST1 stream (decoded exactly as the AICA decodes it, loop included; tests/aica/analyze_ast.py)
in the output after SEC: key-on time, playback rate (stream position fitted at 10 s steps), per-second gain + SNR
of a least-squares fit (other sounds -- SEs, a second stream -- lower the SNR of their windows), the windows around
every loop seam, and where the stream stops matching."""
import re, sys, wave
import numpy as np

def main(argv):
    if not argv: print(__doc__); return 2
    run, win = argv[0], 0.5
    if '--win' in argv: win = float(argv[argv.index('--win') + 1])
    w = wave.open(run + '/audio.wav')
    r, n = w.getframerate(), w.getnframes()
    raw = w.readframes(n)
    if n == 0:   # emulator stopped before it finalised the header (killed / wall limit): data runs to end of file
        hdr = open(run + '/audio.wav', 'rb').read()
        k = hdr.find(b'data') + 8
        raw = hdr[k:len(hdr) - (len(hdr) - k) % 4]; n = len(raw) // 4
        print('audio.wav header has 0 frames (unfinalised): using the %d frames in the file' % n)
    a = np.frombuffer(raw, dtype='<i2').reshape(-1, 2).astype(np.float64)
    print('audio: %d Hz, %.2f s, total RMS %.1f' % (r, n / r, np.sqrt((a ** 2).mean()) if n else 0.0))
    marks = []
    try:
        for l in open(run + '/input.log'):
            m = re.match(r'field (\d+) (memory|serial match|mark) (.*)', l)
            if m and (m.group(2) != 'mark' or not re.match(r'\S+\.pad:\d+$', m.group(3))): marks.append((int(m.group(1)) / 59.94, l.strip()))
    except OSError: pass
    for t, l in marks: print('  %7.2f s  %s' % (t, l))
    s = int(r * win)
    act = np.abs(a).sum(1) > 0
    # events: runs of sound with gaps < 0.25 s
    idx = np.nonzero(act)[0]
    ev = []
    if len(idx):
        st = pv = idx[0]
        for i in idx[1:]:
            if i - pv > r // 4: ev.append((st, pv)); st = i
            pv = i
        ev.append((st, pv))
    print('events (%d):' % len(ev))
    for b, e in ev:
        seg = a[b:e + 1]
        l, rr = seg[:, 0], seg[:, 1]
        c = float(np.corrcoef(l, rr)[0, 1]) if l.std() > 0 and rr.std() > 0 else 1.0
        print('  %7.3f .. %7.3f s (%6.3f s) rms %7.1f peak %6d L/R corr %.3f' % (b / r, e / r, (e - b) / r,
              np.sqrt((seg ** 2).mean()), int(np.abs(seg).max()), c))
    last = 0
    for b, e in ev + [(n, n)]:
        if (b - last) / r > 2: print('  silence %7.2f .. %7.2f s (%.1f s)' % (last / r, b / r, (b - last) / r))
        last = e
    print('windows with sound (%.1f s):' % win)
    for i in range(n // s):
        seg = a[i * s:(i + 1) * s]
        rms = np.sqrt((seg ** 2).mean())
        if rms > 0:
            print('  %7.1f s rms %7.1f L %7.1f R %7.1f peak %6d' % (i * win, rms, np.sqrt((seg[:, 0] ** 2).mean()),
                  np.sqrt((seg[:, 1] ** 2).mean()), int(np.abs(seg).max())))
    if '--ast' in argv: stream(a, r, argv[argv.index('--ast') + 1], float(argv[argv.index('--after') + 1]) if '--after' in argv else 0.0)
    return 0

def stream(out, orate, fn, after):
    import os
    src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'analyze_ast.py')).read().split('\nLOCK =')[0]
    g = {}; exec(compile(src, 'analyze_ast', 'exec'), g)
    d = open(fn, 'rb').read()
    n_out = len(out) - int(after * orate)
    rate0 = g['aica_rate'](g['pitch_reg'](struct_rate(d)))
    nsmp = int(n_out / orate * rate0) + 4096
    codes, h = g['ast_codes'](d, nsmp)
    E = [g['aica_decode'](c) for c in codes]
    print('stream %s: %d ch, rate %d (AICA %.2f), loop %s [%d, %d) = %.2f .. %.2f s, end %.2f s; decoded %.1f s' % (
        os.path.basename(fn), h['channels'], h['rate'], rate0, bool(h['flags'] & 1), h['ls'], h['le'], h['ls'] / h['rate'],
        h['le'] / h['rate'], h['end'] / h['rate'], nsmp / h['rate']))
    def rs(e, n, pos0, rt):                       # n output samples of e from stream position pos0 at rate rt
        t = pos0 + np.arange(n) * rt / orate
        return np.interp(t, np.arange(len(e)), e, right=0.0)
    # key-on: FFT cross-correlation of 1 s of the stream (mono sum) with 30 s of output after `after`; the reference
    # second is taken at stream time 0, 3, 6, 10 s and the best match wins (another sound over the stream start --
    # TITLE_FX over TITLE, an SE -- or a quiet intro defeats a start-only match)
    o = out[:, 0] + out[:, 1]
    s0 = int(after * orate); seg = o[s0:s0 + 30 * orate]
    e2c = {}
    best = (-2.0, 0, 0)
    for r in (0, 3, 6, 10):
        if (r + 1) * h['rate'] > len(E[0]): break
        ref = rs(E[0] + E[-1], orate, r * h['rate'], rate0)
        if np.dot(ref, ref) < 1e3 * len(ref): continue
        nf = 1 << int(np.ceil(np.log2(len(seg) + len(ref))))
        xc = np.fft.irfft(np.fft.rfft(seg, nf) * np.conj(np.fft.rfft(ref, nf)), nf)[:len(seg) - len(ref)]
        if len(ref) not in e2c: e2c[len(ref)] = np.convolve(seg ** 2, np.ones(len(ref)), 'valid')
        e2 = e2c[len(ref)][:len(xc)]
        c = np.where(e2 > 1e3 * len(ref), xc / np.sqrt(np.maximum(e2, 1.0) * np.dot(ref, ref)), -1.0)   # near-silent output: no match
        k = int(np.argmax(c))
        if c[k] > best[0]: best = (float(c[k]), k - int(round(r * orate * h['rate'] / rate0)), r)
    on = s0 + best[1]
    print('  key-on at output %.3f s (corr %.4f, reference second at stream %d s)' % (on / orate, best[0], best[2]))
    # track the stream position per 1 s window (refined +-150 samples on 0.25 s; follows rate error and seams),
    # then a least-squares fit of the stream channels per output channel: gain + SNR
    mono = E[0] + E[-1]
    nwin = int((len(out) - on) / orate)
    rt, b, pts, rows = rate0, 0.0, [], []
    # coarse rate/offset: 0.5 s of stream every 2 s located by FFT cross-correlation within +-1 s of its predicted
    # output position, then a line fit. The player locks the AST rate to the SH-4 timer (aica_ast.c), so the rate in
    # audio.wav time is not the register rate (flycast's AICA runs slow vs its TMU) and a register-rate model drifts
    # out of phase within a second.
    cpts = []
    hr = h['rate']
    for r in range(2, int(len(E[0]) / hr) - 1, 2):
        ref = rs(mono, orate // 2, r * hr, rate0)
        if np.dot(ref, ref) < 1e3 * len(ref): continue
        p0 = on + int(r * hr / rate0 * orate) - orate
        x = o[max(0, p0):p0 + 2 * orate + len(ref)]
        if len(x) < len(ref) + orate: break
        nf = 1 << int(np.ceil(np.log2(len(x) + len(ref))))
        xc = np.fft.irfft(np.fft.rfft(x, nf) * np.conj(np.fft.rfft(ref, nf)), nf)[:len(x) - len(ref)]
        e2 = np.convolve(x ** 2, np.ones(len(ref)), 'valid')[:len(xc)]
        cc = np.where(e2 > 1e3 * len(ref), xc / np.sqrt(np.maximum(e2, 1.0) * np.dot(ref, ref)), -1.0)
        k = int(np.argmax(cc))
        if cc[k] > 0.5: cpts.append(((max(0, p0) + k - on) / orate, r * hr))
    if len(cpts) >= 3:
        tt = np.array([t for t, _ in cpts]); pp = np.array([v for _, v in cpts])
        rt, b = np.polyfit(tt, pp, 1)
        print('  coarse fit over %d points: rate %.2f Hz in audio.wav time (register %.2f, %+.3f %%), stream position %+.1f at key-on' % (
            len(cpts), rt, rate0, (rt / rate0 - 1) * 100, b))
    q = orate // 4
    for w in range(nwin):
        a0 = on + w * orate
        pred = b + w * rt
        x = o[a0:a0 + q]
        best = (-2, pred)
        if np.dot(x, x) > 1e3:
            for p in np.arange(pred - 150, pred + 150, 1.0):
                y = rs(mono, q, p, rt)
                cc = np.dot(x, y) / np.sqrt(np.dot(x, x) * np.dot(y, y) + 1e-9)
                if cc > best[0]: best = (cc, p)
            # fractional refinement (+-1 sample, 0.05 steps): a whole-sample position error caps the fit at ~20 dB
            # for 1-4 kHz content (TITLE.ADX: 19.5 dB median whole-sample, 49 dB fractional, b18 run)
            for p in np.arange(best[1] - 1.0, best[1] + 1.0001, 0.05):
                y = rs(mono, q, p, rt)
                cc = np.dot(x, y) / np.sqrt(np.dot(x, x) * np.dot(y, y) + 1e-9)
                if cc > best[0]: best = (cc, p)
        pos = best[1] if best[0] > 0.8 else pred
        if best[0] > 0.8:
            pts.append((w, pos))
            if len(pts) >= 2:
                tt = np.array([t for t, _ in pts], float); pp = np.array([v for _, v in pts], float)
                rt, b = np.polyfit(tt, pp, 1) if len(pts) > 2 else ((pp[-1] - pp[0]) / (tt[-1] - tt[0]), pp[0] - tt[0] * (pp[-1] - pp[0]) / (tt[-1] - tt[0]))
        A = np.stack([rs(e, orate, pos, rt) for e in E], 1)
        res = []
        for ch in range(2):
            xx = out[a0:a0 + orate, ch]
            if len(xx) < orate: break
            gch, *_ = np.linalg.lstsq(A, xx, rcond=None)
            res.append((gch, g['snr'](xx, A @ gch) if np.dot(xx, xx) > 0 else -99.0))
        if len(res) < 2: break
        rows.append((w, res))
    if len(pts) >= 2:
        tt = np.array([t for t, _ in pts], float); pp = np.array([v for _, v in pts], float)
        print('  stream position tracked in %d windows (%d..%d s): rate %.2f Hz (AICA register %.2f), offset %+.1f samples, max resid %.1f' % (
            len(pts), tt[0], tt[-1], rt, rate0, b, float(np.max(np.abs(pp - (rt * tt + b))))))
    if not rows: print('  no windows'); return
    sn = np.array([min(r[1][0][1], r[1][1][1]) for r in rows])
    gl = np.array([r[1][0][0][0] for r in rows])
    good = sn > 20
    last = max([r[0] for r, ok in zip(rows, good) if ok], default=-1)
    print('  1 s windows: %d, SNR >= 20 dB in %d; median %.1f dB, min %.1f dB; matches up to window %d (%.1f s after key-on)' % (
        len(rows), int(good.sum()), float(np.median(sn)), float(sn.min()), last, last + 1))
    print('  gain L<-ch0 median %.4f (%.2f dB), R<-ch1 median %.4f' % (np.median(gl), 20 * np.log10(max(1e-6, abs(np.median(gl)))),
          np.median([r[1][1][0][-1] for r in rows])))
    low = [(r[0], round(float(v), 1)) for r, v in zip(rows, sn) if v < 20 and r[0] <= last]
    if low: print('  windows below 20 dB (other sounds mixed in): %s' % low[:40])
    if h['flags'] & 1:
        L = h['le'] - h['ls']; k = 0
        while True:
            pos = h['le'] + k * L                      # stream position of the k-th seam (output: (pos - b) / rt)
            ts = (pos - b) / rt
            if ts > len(rows) - 1: break
            w = int(ts)
            near = [(r[0], round(float(v), 1)) for r, v in zip(rows, sn) if abs(r[0] - ts) <= 1.5]
            # +-50 ms around the seam, fitted with the global gains
            a0 = on + int(round((ts - 0.05) * orate))          # integer output sample first: the fit is sample-exact
            cols = np.stack([rs(e, int(0.1 * orate), b + (a0 - on) / orate * rt, rt) for e in E], 1)
            sn2 = []
            for ch in range(2):
                x = out[a0:a0 + int(0.1 * orate), ch]
                gch, *_ = np.linalg.lstsq(cols, x, rcond=None)
                sn2.append(g['snr'](x, cols @ gch))
            print('  loop seam %d at %.2f s after key-on (output %.2f s): +-50 ms SNR L %.1f R %.1f dB; 1 s windows %s' % (
                k + 1, ts, (on + ts * orate) / orate, sn2[0], sn2[1], near))
            k += 1
    seg = out[on:on + last * orate]
    print('  stereo: L/R correlation over the matched part %.3f' % float(np.corrcoef(seg[:, 0], seg[:, 1])[0, 1]))

def struct_rate(d):
    import struct
    return struct.unpack_from('<I', d, 12)[0]

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
