#!/usr/bin/env python3
"""Compare a converted disc audio file with its original: structure and signal-to-noise ratio.

usage: audio_quality.py ORIGINAL CONVERTED | audio_quality.py ORIGINAL RATE --codec aica [SECONDS]
Both files are decoded with vgmstream-cli (-i: no loop repetition). The original is resampled to the converted
rate with ffmpeg (the resampler the converters use), so the SNR measures only the re-encoding error at the new
rate (ADPCM noise, mux errors, misaligned segments), not the intended band limit. Prints rate, channels, total
and loop samples of both, and SNR per channel and overall in dB.
--codec aica RATE [SECONDS]: instead of comparing two files, take the first SECONDS (default 30) of the original
resampled to RATE and report the SNR of (a) AICA 4-bit ADPCM (Yamaha scheme: the format the AICA decodes in
hardware, 4.0 bits/sample; codec implemented below, same tables as ffmpeg adpcm_yamaha / KOS) and (b) CRI ADX
(ffmpeg adpcm_adx, 4.5 bits/sample), on the same excerpt.
"""
import os, re, subprocess, sys, tempfile, wave
import numpy as np

DIFF = [1, 3, 5, 7, 9, 11, 13, 15, -1, -3, -5, -7, -9, -11, -13, -15]
SCALE = [230, 230, 230, 230, 307, 409, 512, 614] * 2

def aica_roundtrip(x):
    """Encode one channel (int16 array) to AICA ADPCM nibbles and decode it; returns the decoded signal."""
    out = np.empty(len(x)); pred, step = 0, 127
    for i, s in enumerate(x.astype(int).tolist()):
        d = s - pred
        n = min(7, abs(d) * 4 // step) + (8 if d < 0 else 0)
        pred += int(step * DIFF[n] / 8)            # C division truncates toward zero
        pred = -32768 if pred < -32768 else 32767 if pred > 32767 else pred
        step = (step * SCALE[n]) >> 8
        step = 127 if step < 127 else 24576 if step > 24576 else step
        out[i] = pred
    return out

V = os.path.expanduser('~/src/vgmstream/build/cli/vgmstream-cli')
FF = os.path.expanduser('~/src/ffmpeg/inst/bin/ffmpeg')

def meta(p):
    m = subprocess.run([V, '-m', p], capture_output=True, text=True).stdout
    g = lambda k: (re.search(k + r': (\d+)', m) or [None, ''])[1]
    return {'rate': g('sample rate'), 'ch': g('channels'), 'total': g('stream total samples'), 'loop_start': g('loop start'), 'loop_end': g('loop end')}

def wav(p):
    with wave.open(p) as f:
        return np.frombuffer(f.readframes(f.getnframes()), '<i2').reshape(-1, f.getnchannels()).astype(np.float64), f.getframerate()

def snr(ref, x):
    n = min(len(ref), len(x)); e = np.sum((ref[:n] - x[:n]) ** 2, axis=0); s = np.sum(ref[:n] ** 2, axis=0)
    per = [10 * np.log10(si / max(ei, 1e-9)) for si, ei in zip(s, e)]
    return per, 10 * np.log10(s.sum() / max(e.sum(), 1e-9)), n

def main(a):
    orig, conv = a[0], a[1]
    with tempfile.TemporaryDirectory() as t:
        wo, wc, wr = (os.path.join(t, n) for n in ('o.wav', 'c.wav', 'r.wav'))
        subprocess.run([V, '-i', '-o', wo, orig], check=True, capture_output=True)
        if '--codec' in a:
            rate = int(conv); secs = float(a[a.index('--codec') + 2]) if len(a) > a.index('--codec') + 2 else 30.0
            subprocess.run([FF, '-loglevel', 'error', '-y', '-i', wo, '-ar', str(rate), '-t', str(secs), '-c:a', 'pcm_s16le', '-f', 'wav', wr], check=True)
            r, _ = wav(wr)
            y = np.stack([aica_roundtrip(r[:, c]) for c in range(r.shape[1])], 1)
            pa, ta, _ = snr(r, y)
            xa = os.path.join(t, 'x.adx')
            subprocess.run([FF, '-loglevel', 'error', '-y', '-i', wr, '-c:a', 'adpcm_adx', '-f', 'adx', xa], check=True)
            subprocess.run([V, '-i', '-o', wc, xa], check=True, capture_output=True)
            px, tx, _ = snr(r, wav(wc)[0])
            print(f'{os.path.basename(orig)} first {secs:.0f} s @ {rate} Hz: AICA ADPCM SNR {ta:.1f} dB ({" ".join("%.1f" % p for p in pa)}), '
                  f'ADX SNR {tx:.1f} dB ({" ".join("%.1f" % p for p in px)}); bytes/s AICA {rate * r.shape[1] // 2}, ADX {rate * r.shape[1] * 18 // 32}')
            return
        subprocess.run([V, '-i', '-o', wc, conv], check=True, capture_output=True)
        c, rate = wav(wc)
        subprocess.run([FF, '-loglevel', 'error', '-y', '-i', wo, '-ar', str(rate), '-c:a', 'pcm_s16le', '-f', 'wav', wr], check=True)
        r, _ = wav(wr)
        per, tot, n = snr(r, c)
    mo, mc = meta(orig), meta(conv)
    print(f'{os.path.basename(orig)}: orig {mo} -> conv {mc}; compared {n} samples (orig resampled {len(r)}, conv {len(c)}); '
          f'SNR {tot:.1f} dB per channel {" ".join("%.1f" % p for p in per)}')

if __name__ == '__main__':
    main(sys.argv[1:])
