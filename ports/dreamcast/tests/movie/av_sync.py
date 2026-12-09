#!/usr/bin/env python3
"""End-to-end A/V sync of a movie played in game, from a run_script.py capture (tests/movie/attract_movies.pad,
tests/movie/opening_full.pad).

usage: av_sync.py RUN_DIR MOVIE.M1V [MOVIE.AST] [--prefix m_] [--quad X0 Y0 X1 Y1] [--fps N] [--frames N]
Without MOVIE.AST (video-only dummies): the shown picture time against emulated time (the player's timer clock).
--frames N: match against the first N pictures only.
Run it through tools/memguard.sh (e.g. 600 MiB): everything is streamed, RSS stays under 300 MB for the 6 min opening
movie (760 PNGs, 10,893 pictures, 450 s of audio.wav).

Video: every PNG named PREFIX* is cropped to the movie quad (default 0 60 640 420: the game's 640x360 letterbox on DC),
scaled to the M1V size and matched (normalised luma correlation) against the decoded pictures of the M1V (ffmpeg luma
streamed from a pipe: a 1/4-size pass over every picture, then full size among the best 8 per PNG in a second pass);
the best match gives the picture shown at that field. Field -> audio.wav time from frames.csv (cumulative audio
samples per field), PNG -> field from input.steps / input.log.
Audio: the AST (AICA ADPCM, decoded by the player's own rules: tests/aica/analyze_ast.py ast_codes + a chunked copy of
its decoder) is located in audio.wav (read in slices) by FFT cross-correlation, 0.5 s of stream every second, and its
playback rate fitted; stream position(t) is that line.
A/V offset per PNG = picture time (index / fps) - audio stream time at the PNG's field (positive: picture ahead of
the sound). A picture stays on screen for one period, so a single capture reads up to one period late; the mean of
many captures carries +period/2 of that, the slope over the movie is the drift.
Also checks the geometry: the matched picture's PSNR inside the quad (a mis-scaled picture does not match well)."""
import os, re, subprocess, sys
import numpy as np

FF = os.path.expanduser('~/src/ffmpeg/inst/bin/ffmpeg')
HERE = os.path.dirname(os.path.abspath(__file__))
ORATE = 44100

def png_luma(path, quad, w, h):
    from PIL import Image
    im = Image.open(path).convert('RGB').crop(quad).resize((w, h), Image.BOX)
    a = np.asarray(im, dtype=np.float32)
    return np.clip(0.299 * a[:, :, 0] + 0.587 * a[:, :, 1] + 0.114 * a[:, :, 2] + 0.5, 0, 255).astype(np.uint8)

def m1v_info(path):
    d = open(path, 'rb').read(64)
    i = d.find(b'\0\0\1\xb3')
    w = (d[i + 4] << 4) | (d[i + 5] >> 4); h = ((d[i + 5] & 15) << 8) | d[i + 6]; rc = d[i + 7] & 15
    return w, h, {1: 24000 / 1001, 2: 24.0, 3: 25.0, 4: 30000 / 1001, 5: 30.0}[rc]

def m1v_chunks(path, w, h, nmax=0, chunk=256):
    """yields (first index, uint8 array (k, h*w)) of decoded luma, streamed from ffmpeg"""
    cmd = [FF, '-loglevel', 'error', '-f', 'mpegvideo', '-i', path] + (['-frames:v', str(nmax)] if nmax else []) + \
          ['-f', 'rawvideo', '-pix_fmt', 'gray', 'pipe:1']
    p = subprocess.Popen(cmd, stdout=subprocess.PIPE)
    fs, k0 = w * h, 0
    while True:
        b = p.stdout.read(fs * chunk)
        n = len(b) // fs
        if not n: break
        yield k0, np.frombuffer(b, np.uint8, n * fs).reshape(n, fs)
        k0 += n
    p.stdout.close(); p.wait()

def small(a, w, h, f=4):
    """f x f box average (rows of flattened h x w pictures), float32"""
    a = np.asarray(a, np.float32).reshape(-1, h // f, f, w // f, f)
    return a.mean((2, 4)).reshape(len(a), -1)

def zrows(a):
    a = np.asarray(a, np.float32)
    a = a - a.mean(1, keepdims=True)
    return a / np.maximum(np.linalg.norm(a, axis=1, keepdims=True), 1e-6)

def png_fields(run, prefix):
    steps = open(os.path.join(run, 'input.steps')).read().split('\n')
    out = {}
    for ln in open(os.path.join(run, 'input.log')):
        m = re.match(r'field (\d+) step (\d+) P done', ln)
        if m:
            s = steps[int(m.group(2)) - 1]
            name = s.split(None, 1)[1] if s.startswith('P ') else None
            if name and name.startswith(prefix): out[name] = int(m.group(1))
    return out

def field_time(run):
    import csv
    af = np.array([int(r['audio_frames']) for r in csv.DictReader(open(os.path.join(run, 'frames.csv')))], np.int64)
    return np.cumsum(af)          # audio.wav samples at the end of each field

class Wav:
    """audio.wav (16-bit stereo, possibly unfinalised) read in slices: L+R as float32"""
    def __init__(self, run):
        self.f = open(os.path.join(run, 'audio.wav'), 'rb')
        head = self.f.read(4096); self.off = head.find(b'data') + 8
        self.n = (os.path.getsize(self.f.name) - self.off) // 4
    def mono(self, a, n):
        a = max(0, a); n = max(0, min(n, self.n - a))
        self.f.seek(self.off + 4 * a)
        x = np.frombuffer(self.f.read(4 * n), '<i2').reshape(-1, 2).astype(np.float32)
        return x[:, 0] + x[:, 1]

def ast_mono(ast):
    """the AST's channels decoded and summed (float32), chunked: no per-sample Python list of the whole stream"""
    src = open(os.environ.get('ANALYZE_AST', os.path.join(HERE, '..', 'aica', 'analyze_ast.py'))).read().split('\nLOCK =')[0]
    g = {}; exec(compile(src, 'analyze_ast', 'exec'), g)
    QS = g['QS']
    d = open(ast, 'rb').read()
    rate = int.from_bytes(d[12:16], 'little'); rate0 = g['aica_rate'](g['pitch_reg'](rate))
    end = int.from_bytes(d[16:20], 'little')
    codes, h = g['ast_codes'](d, end)
    del d
    mono = np.zeros(len(codes[0]), np.float32)
    for c in (codes[0], codes[-1]) if len(codes) > 1 else (codes[0], codes[0]):
        pred, step = 0, 127
        for a in range(0, len(c), 65536):
            blk = c[a:a + 65536].tolist(); out = np.empty(len(blk), np.float32)
            for i, v in enumerate(blk):
                q = v & 7
                mag = min(0x7FFF, (step * (q * 2 + 1)) >> 3)
                pred = max(-32768, min(32767, pred - mag if v & 8 else pred + mag))
                step = max(127, min(24576, (step * QS[q]) >> 8))
                out[i] = pred
            mono[a:a + len(blk)] += out
    return mono, rate, rate0

def interp(e, pos):
    """e at fractional positions pos (0 outside)"""
    i = np.floor(pos).astype(np.int64); f = (pos - i).astype(np.float32)
    ok = (i >= 0) & (i + 1 < len(e)); i = np.where(ok, i, 0)
    return np.where(ok, e[i] * (1 - f) + e[i + 1] * f, 0.0).astype(np.float32)

def audio_line(wv, ast, t_from):
    """key-on + rate fit of the AST in audio.wav (after t_from s) -> (rate in audio.wav time, stream pos at sample 0)"""
    mono, rate, rate0 = ast_mono(ast)
    def rs(n, p0, rt):
        return interp(mono, p0 + np.arange(n) * (rt / ORATE))
    s0 = int(t_from * ORATE)
    pts = []
    dur = len(mono) / rate
    for r in np.arange(0.5, dur - 0.5, 1.0 if dur > 20 else 0.25):  # 0.5 s of stream every second (short: 0.25 s)
        ref = rs(ORATE // 2, r * rate, rate0)
        if np.dot(ref, ref) < 1e4 * len(ref): continue
        if pts:                                                   # search +-0.3 s around the predicted position
            pr = int(pts[-1][0] + (r * rate - pts[-1][1]) / rate0 * ORATE); a = max(0, pr - int(0.3 * ORATE))
            x = wv.mono(a, int(0.6 * ORATE) + len(ref))
        else:
            a = s0; x = wv.mono(a, 30 * ORATE)
        if len(x) < len(ref) + 10: break
        nf = 1 << int(np.ceil(np.log2(len(x) + len(ref))))
        xc = np.fft.irfft(np.fft.rfft(x, nf) * np.conj(np.fft.rfft(ref, nf)), nf)[:len(x) - len(ref)]
        cs = np.concatenate(([0.0], np.cumsum(x.astype(np.float64) ** 2)))   # sliding energy of x over len(ref)
        e2 = (cs[len(ref):] - cs[:-len(ref)])[:len(xc)]
        c = np.where(e2 > 1e3 * len(ref), xc / np.sqrt(np.maximum(e2, 1.0) * np.dot(ref, ref)), -1.0)
        k = int(np.argmax(c))
        if c[k] > 0.6: pts.append((a + k, r * rate, float(c[k])))
    if len(pts) < 2: sys.exit('av_sync: movie audio not found in audio.wav')
    S = np.array([p[0] for p in pts], float); P = np.array([p[1] for p in pts], float)
    rt, b = np.polyfit(S / ORATE, P, 1)
    res = P - (rt * S / ORATE + b)
    print('audio: %s %d Hz (AICA %.2f): %d windows matched (corr min %.2f), %.2f .. %.2f s of stream; rate %.2f Hz in '
          'audio.wav time (%+.3f %% vs register), residual max %.1f samples; key-on at audio.wav %.3f s' % (
          os.path.basename(ast), rate, rate0, len(pts), min(p[2] for p in pts), P[0] / rate, P[-1] / rate, rt,
          (rt / rate0 - 1) * 100, np.abs(res).max(), -b / rt))
    return rt, b, rate, P[0] / rate, P[-1] / rate

def main(a):
    run, m1v = a[0], a[1]
    ast = a[2] if len(a) > 2 and not a[2].startswith('--') else None
    prefix = a[a.index('--prefix') + 1] if '--prefix' in a else 'm_'
    quad = tuple(int(x) for x in a[a.index('--quad') + 1:a.index('--quad') + 5]) if '--quad' in a else (0, 60, 640, 420)
    nmax = int(a[a.index('--frames') + 1]) if '--frames' in a else 0
    w, h, fps = m1v_info(m1v)
    if '--fps' in a: fps = float(a[a.index('--fps') + 1])
    pf = png_fields(run, prefix)
    names = sorted(pf, key=lambda n: pf[n])
    if not names: sys.exit('av_sync: no PNGs with prefix ' + prefix)
    L = np.stack([png_luma(os.path.join(run, n + '.png'), quad, w, h).ravel() for n in names])   # uint8
    Ls = zrows(small(L, w, h))
    # pass 1: 1/4 size, every picture -> best 8 candidates per PNG
    best = np.full((len(L), 8), -2.0, np.float32); bidx = np.zeros((len(L), 8), np.int64); npic = 0
    for k0, Y in m1v_chunks(m1v, w, h, nmax):
        C = Ls @ zrows(small(Y, w, h)).T
        allc = np.concatenate([best, C], 1); alli = np.concatenate([bidx, np.broadcast_to(np.arange(k0, k0 + len(Y)), C.shape)], 1)
        o = np.argsort(allc, 1)[:, -8:]
        best = np.take_along_axis(allc, o, 1); bidx = np.take_along_axis(alli, o, 1)
        npic = k0 + len(Y)
    # pass 2: full size among the candidates (streamed again: nothing but the per-PNG best is kept)
    users = {}
    for i in range(len(L)):
        for k in bidx[i].tolist(): users.setdefault(k, []).append(i)
    fb = np.full((len(L), 2), -2.0); fk = np.zeros(len(L), np.int64); fpsnr = np.zeros(len(L))
    for k0, Y in m1v_chunks(m1v, w, h, nmax):
        for k in range(k0, k0 + len(Y)):
            if k not in users: continue
            y = Y[k - k0].astype(np.float32); yz = zrows(y[None])[0]
            for i in users[k]:                                       # PNG normalised on use (no 170 MB cache)
                c = float(yz @ zrows(L[i][None])[0])
                if c > fb[i, 0]:
                    fb[i, 1] = fb[i, 0]; fb[i, 0] = c; fk[i] = k
                    mse = float(np.mean((L[i].astype(np.float32) - y) ** 2)); fpsnr[i] = 10 * np.log10(255.0 ** 2 / max(mse, 1e-6))
                elif c > fb[i, 1]: fb[i, 1] = c
    ft = field_time(run)
    rows = []
    for i, n in enumerate(names):
        li = L[i].astype(np.float32)
        if np.linalg.norm(li - li.mean()) < 1e3: continue                # flat picture (black, logo card)
        rows.append((n, pf[n], int(fk[i]), float(fb[i, 0]), float(fb[i, 1]), float(fpsnr[i])))
    del L, Ls                                                        # video done: free before the audio FFTs
    print('video: %s %dx%d %.3f fps, %d pictures; %d PNGs, %d matched (corr >= 0.9)' % (
        os.path.basename(m1v), w, h, fps, npic, len(names), sum(r[3] >= 0.9 for r in rows)))
    good = [r for r in rows if r[3] >= 0.9]
    if good:
        ps = np.array([r[5] for r in good])
        print('geometry: quad %s, matched-picture luma PSNR median %.1f dB (min %.1f)' % (quad, np.median(ps), ps.min()))
    if not good: return 0
    if not ast:                                   # video only (dummy movie / no AST): pictures vs emulated time
        if len(good) < 2: return 0
        t = np.array([ft[r[1]] / float(ORATE) for r in good]); k = np.array([r[2] / fps for r in good])
        sl, ic = np.polyfit(t - t[0], k, 1)
        res = (k - (ic + sl * (t - t[0]))) * 1000
        print('video clock (no audio): %d captures over %.1f s: picture time advances %.5f s per emulated s (%+.2f ms/min '
              'drift), residual min %.1f max %.1f ms (one picture period %.1f ms)' % (len(good), t[-1] - t[0], sl,
              (sl - 1) * 60000, res.min(), res.max(), 1000 / fps))
        return 0
    wv = Wav(run)
    t_first = ft[good[0][1]] / ORATE - 3.0
    rt, b, rate, a0, a1 = audio_line(wv, ast, max(0.0, t_first))
    off, tt = [], []
    for n, f, k, c, sec, psnr in good:
        t = ft[f] / ORATE
        apos = (rt * t + b) / rate                                   # audio stream seconds at the capture
        if apos < a0 - 0.5 or apos > a1 + 0.5: continue              # outside the matched audio
        off.append(k / fps - apos); tt.append(t)
    if len(off) < 2: print('av_sync: too few captures inside the audio'); return 0
    off = np.array(off) * 1000; tt = np.array(tt)
    sl, ic = np.polyfit(tt - tt[0], off, 1)
    q = np.percentile(off, [5, 50, 95])
    print('A/V offset (picture time - audio time at the capture, + = picture ahead): %d captures over %.1f s: mean %.1f ms, '
          'median %.1f, 5/95 %% %.1f / %.1f, min %.1f, max %.1f; drift %.2f ms/min (fit %.1f ms at the first capture, %.1f '
          'at the last); one picture period = %.1f ms (a capture reads 0..1 period late: true offset ~ mean + %.1f ms)' % (
          len(off), tt[-1] - tt[0], off.mean(), q[1], q[0], q[2], off.min(), off.max(), sl * 60, ic,
          ic + sl * (tt[-1] - tt[0]), 1000 / fps, 500 / fps))
    if tt[-1] - tt[0] >= 120:                     # robust drift: per-minute medians (mismatched captures do not pull it)
        mi = ((tt - tt[0]) // 60).astype(int)
        med = [(m, np.median(off[mi == m]), int((mi == m).sum())) for m in range(mi.max() + 1) if (mi == m).sum() >= 10]
        ms, mm = np.array([m[0] for m in med], float), np.array([m[1] for m in med])
        print('per-minute median offset (ms): %s; drift of the medians %.2f ms/min' % (
              ', '.join('%d: %.1f (%d)' % m for m in med), np.polyfit(ms, mm, 1)[0] if len(med) > 1 else 0.0))
    return 0

if __name__ == '__main__':
    if len(sys.argv) < 3: sys.exit(__doc__)
    sys.exit(main(sys.argv[1:]))
