#!/usr/bin/env python3
"""Check build-aica/test_movie.elf (movie audio, src/aica/aica_movie.c) from flycast's audio.wav + serial.txt.
usage: analyze_movie.py RUN_DIR MOVIE.AST
The test's AICA reference channel counts output samples (44,100 Hz) from the P1 key-on, so every serial event
(ref=) maps to an exact output sample: keyon + ref. The output is compared with the AST decoded exactly as the AICA
decodes it (tests/aica/analyze_ast.py helpers), interpolated at the stream rate (22,050 Hz: OCT -1, FNS 0).
  P1  whole movie: output = stream (SNR, 50 ms windows), no drift to the end, clock-vs-AICA drift from the serial,
      end of stream (clock = total, detection latency)
  P2  pause: silent and clock frozen; resume skip = park rate x pause time; check points after the pause and after
      a source underrun: the audio heard at an event is the stream sample the clock reported; close -> silence
  P3  non-AST1 file -> ERROR"""
import sys, os, re
import numpy as np
src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'analyze_ast.py')).read().split('\nLOCK =')[0]
exec(compile(src, 'analyze_ast', 'exec'))

run, astf = sys.argv[1], sys.argv[2]
out, orate = readwav(os.path.join(run, 'audio.wav'))
ser = open(os.path.join(run, 'serial.txt'), errors='replace').read()
EV = [(m.group(1), int(m.group(2)), int(m.group(3)), int(m.group(4)), m.group(5)) for m in
      re.finditer(r'MV-T: (.+?) t=(\d+) ref=(\d+) clk=(\d+) ?(.*)', ser)]
def ev(tag, n=0):
    k = [e for e in EV if e[0] == tag]
    return k[n] if len(k) > n else None
fails = []
def check(ok, what):
    print('  %s %s' % ('ok  ' if ok else 'FAIL', what))
    if not ok: fails.append(what)
def num(s, k):
    m = re.search(r'\b%s (-?\d+)' % k, s)
    return int(m.group(1)) if m else None

d = open(astf, 'rb').read()
total = struct.unpack_from('<I', d, 16)[0]
codes, h = ast_codes(d, total)
rd_ = ev('P1 ready')
check(rd_ is not None and num(rd_[4], 'total') == total and num(rd_[4], 'rate') == h['rate'], 'serial: played file is %s (total %d, %d Hz)' % (os.path.basename(astf), total, h['rate']))
E = [aica_decode(c) for c in codes]
step = aica_rate(pitch_reg(h['rate'])) / orate          # stream samples per output sample (0.5 at 22,050 Hz)
print('AST %d stored ch, %d Hz (AICA %.3f Hz), %d samples (%.2f s); output %d Hz %.1f s' %
      (h['channels'], h['rate'], step * orate, total, total / h['rate'], orate, len(out) / orate))
def Eo(c, o_start, n, pos0):                              # n output samples of E[c] from stream position pos0
    t = pos0 + np.arange(n) * step
    return np.interp(t, np.arange(len(E[c])), E[c], left=0.0, right=0.0)
def peak(a, b):
    a, b = max(0, int(a)), min(len(out), int(b))
    return float(np.max(np.abs(out[a:b]))) if b > a else 0.0

# ---- P1 key-on: FFT cross-correlation of the first 12 s of output with the first 8 s of the stream ----
n1 = int(12 * orate); y = Eo(0, 0, int(8 * orate), 0.0); x = out[:n1, 0]
N = 1 << int(np.ceil(np.log2(n1 + len(y))))
cc = np.fft.irfft(np.fft.rfft(x, N) * np.conj(np.fft.rfft(y, N)), N)[:n1]
k1 = int(np.argmax(cc))
print('P1 key-on at output sample %d (%.3f s)' % (k1, k1 / orate))
print('P1 whole movie:')
m = 2 * total if step == 0.5 else int(total / step)
m = min(m, len(out) - k1)
for oc in range(2):
    c = min(oc, h['channels'] - 1)
    xx = out[k1:k1 + m, oc]; yy = Eo(c, 0, m, 0.0)
    g = np.dot(xx, yy) / max(1e-9, np.dot(yy, yy))
    s = snr(g * yy, xx)
    win = int(0.05 * orate)
    ws = [snr(g * yy[i:i + win], xx[i:i + win]) for i in range(0, m - win, win) if np.dot(yy[i:i + win], yy[i:i + win]) > 1e4 * win]
    print('  out ch%d vs stream ch%d: gain %.4f SNR %.2f dB; 50 ms windows with signal: %d, min %.2f median %.2f dB' %
          (oc, c, g, s, len(ws), min(ws), float(np.median(ws))))
    check(s > 40 and min(ws) > 20, 'P1 ch%d: output is the stream over the whole movie (SNR %.2f dB, worst 50 ms window %.2f dB)' % (oc, s, min(ws)))
    tail = slice(m - int(1.2 * orate), m - int(0.2 * orate))
    lags = [(np.dot(xx[tail], np.roll(yy, k)[tail]), k) for k in range(-20, 21)]
    lag = max(lags)[1]
    check(lag == 0, 'P1 ch%d: no drift against the stream at %.1f s (%+d output samples)' % (oc, m / orate, lag))
e1 = ev('P1 end')
dmin, dmax = num(e1[4], 'drift_min'), num(e1[4], 'drift_max')
lat = num(e1[4], 'end_latency_out')
check(dmin >= -2 and dmax <= 1, 'P1 clock vs AICA reference over %d frames: 2*clock - ref in [%d, %d] output samples' % (num(e1[4], 'n'), dmin, dmax))
check(e1[3] == total, 'P1 end: clock = total (%d)' % e1[3])
check(0 <= lat <= int(orate * 0.05), 'P1 end detected %d output samples (%.1f ms) after the last stream sample' % (lat, lat * 1000.0 / orate))
sh4 = num(e1[4], 'sh4_us'); aica = num(e1[4], 'aica_s_x1e6')
print('  SH-4 timer %.3f s vs AICA reference %.3f s over P1 (AICA/SH-4 %.5f)' % (sh4 / 1e6, aica / 1e6, aica / sh4))
cost = re.search(r'MV-T: P1 cost (.*)', ser).group(1)
print('  cost: ' + cost)
check(num(cost, 'underruns') == 0, 'P1 no underrun with a 32 KiB/s bursty source')

# ---- P2 ----
print('P2 pause / underrun / close:')
on2 = ev('P2 on'); k2 = k1 + on2[2] - 2 * on2[3]          # output sample of the P2 key-on
pz, rs, rsd = ev('P2 pause'), ev('P2 resume'), ev('P2 resumed')
m_ = re.search(r'paused clock (\d+)\.\.(\d+)', rs[4])
cfz = int(m_.group(1))
check(m_.group(1) == m_.group(2) and 0 <= cfz - pz[3] < h['rate'] // 50, 'pause: clock frozen at %d for %.2f s (event line read %d)' % (cfz, (rs[2] - pz[2]) / orate, pz[3]))
pk = peak(k1 + pz[2] + 441, k1 + rs[2] - 441)
check(pk < 64, 'pause: output silent (peak %.0f)' % pk)
skip = num(rsd[4], 'pause_skip'); want = (rs[2] - pz[2]) / 256.0   # park: OCT -8 FNS 0 = 1/256 stream sample per output sample
check(abs(skip - want) <= 2, 'resume: skip %d samples = park advance %.1f (%.2f ms of audio for a %.2f s pause)' %
      (skip, want, skip * 1000.0 / h['rate'], (rs[2] - pz[2]) / orate))
check(0 <= rsd[3] - (cfz + skip) <= 2, 'resume: clock continues at pause + skip (%d = %d + %d)' % (rsd[3], cfz, skip))
for tag in ('P2 check1', 'P2 check2', 'P2 check3'):
    e = ev(tag); o0 = k1 + e[2]; nn = int(0.1 * orate)
    xx = out[o0:o0 + nn, 0]
    best = (-2, 0)
    for p in np.arange(e[3] - 200, e[3] + 200, 1.0):
        yy = Eo(0, 0, nn, p)
        c = np.dot(xx, yy) / np.sqrt(np.dot(xx, xx) * np.dot(yy, yy) + 1e-9)
        if c > best[0]: best = (c, p)
    for p in np.arange(best[1] - 1, best[1] + 1, 0.05):
        yy = Eo(0, 0, nn, p)
        c = np.dot(xx, yy) / np.sqrt(np.dot(xx, xx) * np.dot(yy, yy) + 1e-9)
        if c > best[0]: best = (c, p)
    err = best[1] - e[3]
    check(abs(err) <= 2 and best[0] > 0.99, '%s: audio at the event is stream sample %.2f, clock said %d (%+.2f, corr %.5f)' % (tag, best[1], e[3], err, best[0]))
st = [e for e in EV if e[0] == 'P2 stalled']
un = ev('P2 unstall')
first = next((e for e in st if num(e[4], 'underruns') == 1), None)
check(first is not None and num(un[4], 'underruns') == 1, 'underrun: one park during the 4 s source stall (after %.2f s)' %
      (((first[2] - ev('P2 stall')[2]) / orate) if first else -1))
if first:
    pk = peak(k1 + first[2] + 441, k1 + un[2])
    check(pk < 64, 'underrun: parked output silent (peak %.0f), clock %d -> %d (crawl %.0f samples/s)' %
          (pk, first[3], un[3], (un[3] - first[3]) / max(1e-9, (un[2] - first[2]) / orate)))
cl = ev('P2 close')
pk = peak(k1 + cl[2] + 2205, k1 + cl[2] + orate)
check(pk < 64, 'close while playing: silent 50 ms later (peak %.0f)' % pk)
print('  ' + ev('P2 closed')[4])
p3 = ev('P3')
check(num(p3[4], 'state') == 4 and 'AICA MISS movie' in ser, 'P3: non-AST1 file -> state ERROR, "AICA MISS movie" logged')
print('%d checks failed' % len(fails) if fails else 'all checks passed')
sys.exit(1 if fails else 0)
