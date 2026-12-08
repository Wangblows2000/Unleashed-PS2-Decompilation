#!/usr/bin/env python3
"""Measure what disc audio really contains, to pick size reductions that do not lose audible content.

usage: audio_probe.py OUT.csv FILE...   (ADX/AIX originals; decoded with vgmstream-cli to 16-bit PCM)
Per file: rate, channels, seconds; side/mid energy ratio in dB per stereo pair (-inf = identical channels, i.e.
dual mono that can be stored as mono without loss); band energy above 11, 14, 16 and 20 kHz relative to the
total (Welch-averaged spectrum, Hann window, 4096 points), i.e. whether a lower sample rate drops content.
"""
import csv, os, subprocess, sys, tempfile, wave
import numpy as np

V = os.path.expanduser('~/src/vgmstream/build/cli/vgmstream-cli')

def probe(path, tmp):
    w = os.path.join(tmp, 'o.wav')
    subprocess.run([V, '-o', w, '-i', path], check=True, capture_output=True)   # -i: no loop repetition
    with wave.open(w) as f:
        ch, rate, n = f.getnchannels(), f.getframerate(), f.getnframes()
        x = np.frombuffer(f.readframes(n), '<i2').reshape(-1, ch).astype(np.float64)
    os.unlink(w)
    sides = []
    for c in range(0, ch - 1, 2):
        l, r = x[:, c], x[:, c + 1]
        es, em = np.sum((l - r) ** 2), np.sum((l + r) ** 2)
        sides.append('-inf' if es == 0 else '%.1f' % (10 * np.log10(es / max(em, 1e-9))))
    mono = x.mean(axis=1)
    N = 4096; win = np.hanning(N)
    k = (len(mono) - N) // (N // 2)
    psd = np.zeros(N // 2 + 1)
    step = max(1, k // 2000)                 # at most ~2000 frames per file
    for i in range(0, max(k, 0), step):
        psd += np.abs(np.fft.rfft(mono[i * N // 2:i * N // 2 + N] * win)) ** 2
    f = np.fft.rfftfreq(N, 1 / rate); tot = psd.sum() or 1
    band = lambda hz: '%.1f' % (10 * np.log10(max(psd[f >= hz].sum(), 1e-30) / tot)) if hz < rate / 2 else ''
    return [rate, ch, '%.2f' % (n / rate), ' '.join(sides), band(11025), band(14000), band(16000), band(20000)]

def main(a):
    out, files = a[0], a[1:]
    with tempfile.TemporaryDirectory() as tmp, open(out, 'w', newline='') as g:
        w = csv.writer(g)
        w.writerow(['path', 'bytes', 'rate', 'channels', 'seconds', 'side_mid_db', 'above11k_db', 'above14k_db', 'above16k_db', 'above20k_db'])
        for p in files:
            try: row = probe(p, tmp)
            except Exception as e: row = ['error', repr(e)]
            w.writerow([p, os.path.getsize(p)] + row); g.flush()
            print(p, row, flush=True)

if __name__ == '__main__':
    main(sys.argv[1:])
