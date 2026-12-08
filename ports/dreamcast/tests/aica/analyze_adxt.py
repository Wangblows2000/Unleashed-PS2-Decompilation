#!/usr/bin/env python3
"""Check build-aica/test_adxt.elf (ADXT/AIXP shim, src/aica/cri_adxt_dc.c) from flycast's audio.wav + serial.txt.
usage: analyze_adxt.py RUN_DIR ADX_DIR   (RUN_DIR: audio.wav, serial.txt; ADX_DIR: menu_t.ast menu_n.ast aix_t.ast)
The serial gives every API call and every GetStat / IsReadyPlayStart change with its SH-4 time; the audio is
compared with the AST files decoded exactly as the AICA decodes them (tests/aica/analyze_ast.py helpers):
  A  paused start: silence until Pause(0); output = stream from sample 0; loop seam; Pause/resume (silent while
     paused, resume continues the stream); SetOutVol -200 -> level step; Stop -> silence
  B  non-looping stream: plays to its end, PLAYEND reported when the output ends
  C  AIX (layers 2+1): track 1 muted then unmuted (SetTrVol), loop seam, loop switch off -> plays to the end
  D  original file (fallback): no native output;  E  Destroy while playing -> silence;  F  Stop while opening
  G  AIXP_Finish / ADXT_Finish while playing: native slots released before the original destroys the objects
  H  a name not on the disc: AICA MISS "not on disc", original start; every native start logs one request line"""
import sys, os, re
import numpy as np
src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'analyze_ast.py')).read().split('\nLOCK =')[0]
exec(compile(src, 'analyze_ast', 'exec'))

run, adx = sys.argv[1], sys.argv[2]
out, orate = readwav(os.path.join(run, 'audio.wav'))
ser = open(os.path.join(run, 'serial.txt'), errors='replace').read()
ev = [(int(m.group(1)), m.group(2).strip()) for m in re.finditer(r'ADXT-T: t=(\d+) (.*)', ser)]
go = [int(m.group(1)) for m in re.finditer(r'AICA-ADXT: (?:ADXT|AIXP) .*? go t=(\d+) ms', ser)]      # A, B, C, E key-on (SH-4 ms)
endlog = [int(m.group(1)) for m in re.finditer(r'AICA-ADXT: (?:ADXT|AIXP) .*? end t=(\d+) ms', ser)]  # B, C end reported
def t_of(prefix, n=0):
    k = [t for t, s in ev if s.startswith(prefix)]
    return k[n]
fails = []
def check(ok, what):
    print('  %s %s' % ('ok  ' if ok else 'FAIL', what))
    if not ok: fails.append(what)

def expected(name, nsmp):
    d = open(os.path.join(adx, name), 'rb').read()
    codes, h = ast_codes(d, nsmp)
    return [aica_decode(c) for c in codes], h
rate = aica_rate(pitch_reg(48000))                       # flycast: rate lock pinned at the upper register (pitch_sw=0)
def resamp(e, n, pos0=0.0):                              # n output samples of E from stream position pos0
    t = pos0 + np.arange(n) * rate / orate
    return np.interp(t, np.arange(len(e)), e, right=0.0)
def peak(a, b):
    a, b = max(0, int(a)), min(len(out), int(b))
    return float(np.max(np.abs(out[a:b]))) if b > a else 0.0
def fit(x, cols):                                        # least-squares gains, SNR of the fit
    A = np.stack(cols, 1)
    g, *_ = np.linalg.lstsq(A, x, rcond=None)
    return g, snr(A @ g, x)
def best_pos(e, o0, n, lo, hi):                          # stream position (samples) whose E best matches out[o0:o0+n]
    x = out[o0:o0 + n, 0]
    best = (-2, lo)
    for p in list(range(int(lo), int(hi))):
        y = resamp(e, n, p)
        c = np.dot(x, y) / np.sqrt(np.dot(x, x) * np.dot(y, y) + 1e-9)
        if c > best[0]: best = (c, p)
    for p in np.arange(best[1] - 1, best[1] + 1, 0.05):    # fractional (the parked channel stops between samples)
        y = resamp(e, n, p)
        c = np.dot(x, y) / np.sqrt(np.dot(x, x) * np.dot(y, y) + 1e-9)
        if c > best[0]: best = (c, p)
    return best
def keyon(e, s0, n=22050, pred=None):                    # output sample where stream e starts: after s0, or near pred
    o = out[:, 0]
    on = int(pred) if pred is not None else int(np.argmax(np.abs(o[int(s0):]) > 64)) + int(s0)
    w = 4410 if pred is not None else 600
    y = resamp(e, n, 4410 * rate / orate)
    best = (-2, on)
    for l in range(on - w, on + w):
        x = o[l + 4410:l + 4410 + n]
        c = np.dot(x, y) / np.sqrt(np.dot(x, x) * np.dot(y, y) + 1e-9)
        if c > best[0]: best = (c, l)
    return best

S = lambda ms: ms * orate / 1000.0
# ---------------- A ----------------
print('A: ADXT paused start, loop, pause, volume, stop (MENU, loop 96000..288000)')
EA, hA = expected('menu_t.ast', 48000 * 16)
tplay = t_of('A Pause 0 (play)')
o = out[:, 0]
best = keyon(EA[0], S(t_of('A StartFname')) * 0.99)
lag = best[1]
EC, hC = expected('aix_t.ast', 48000 * 12)
lagC = keyon(EC[0], S(t_of('C StartFname')) * 0.99)[1]
# SH-4 ms -> output sample: the emulated AICA clock runs slower than the SH-4 TMU (also seen by the rate lock),
# so the map is fitted on two key-ons (A, C; times from the shim's "go" log)
k = (lagC - lag) / (S(go[2]) - S(go[0])); b = lag - k * S(go[0])
M = lambda t: k * S(t) + b
print('  key-on at output %.3f s (corr %.5f); Pause(0) call %d ms, key-on %d ms (SH-4); audio/SH-4 clock %.5f' % (lag / orate, best[0], tplay, go[0], k))
tready = [t for t, s in ev if s.startswith('A stat 3 ready 1')][0]
check(peak(M(t_of('A StartFname')), lag - 20) < 64 and go[0] - tplay < 10, 'silent while ready+paused (%d..%d ms): peak %.0f; key-on %d ms after Pause(0)' % (tready, tplay, peak(M(t_of('A StartFname')), lag - 20), go[0] - tplay))
tp1, tr1, tv1, tv0, tst = t_of('A Pause 1', 1), t_of('A Pause 0', 1), t_of('A SetOutVol -200'), t_of('A SetOutVol 0', 1), t_of('A Stop')
tm1, tm0 = t_of('A Mono 1'), t_of('A Mono 0')
n1 = int(M(tp1) - lag - S(20))
y = [resamp(EA[c], n1) for c in range(2)]
for c in range(2):
    x = out[lag:lag + n1, c]; g = np.dot(x, y[c]) / np.dot(y[c], y[c])
    win = int(0.05 * orate)
    ws = [snr(g * y[c][i:i + win], x[i:i + win]) for i in range(0, n1 - win, win) if np.dot(y[c][i:i + win], y[c][i:i + win]) > 1e3 * win]
    so = int(288000 * orate / rate)
    check(snr(g * y[c], x) > 50, 'ch%d play 1 (%.2f s) vs AICA decode: SNR %.2f dB, 50 ms windows min %.2f median %.2f' % (c, n1 / orate, snr(g * y[c], x), min(ws), float(np.median(ws))))
    check(snr(g * y[c][so - win:so + win], x[so - win:so + win]) > 50, 'ch%d loop seam (stream 288000, out %.3f s): SNR %.2f dB in +-50 ms' % (c, (lag + so) / orate, snr(g * y[c][so - win:so + win], x[so - win:so + win])))
gA = np.dot(out[lag:lag + n1, 0], y[0]) / np.dot(y[0], y[0])
check(peak(M(tp1) + S(25), M(tr1) - S(5)) < 64, 'silent while paused (%d..%d ms): peak %.0f' % (tp1, tr1, peak(M(tp1) + S(25), M(tr1) - S(5))))
pos_p = (M(tp1) - lag) * rate / orate                    # stream position at the pause
o2 = int(M(tr1) + S(40)); n2 = int(M(tv1) - M(tr1) - S(80))
c2, p2 = best_pos(EA[0], o2, n2, pos_p - 2400 + S(40) * rate / orate, pos_p + 2400 + 400 + S(40) * rate / orate)
resume_pos = p2 - (o2 - M(tr1)) * rate / orate
print('  pause at stream %.0f, resumed at stream %.0f: %+.0f samples (parked 172 smp/s x %.1f s ~ %.0f, +- call/poll latency)' %
      (pos_p, resume_pos, resume_pos - pos_p, (tr1 - tp1) / 1000, 172 * (tr1 - tp1) / 1000))
yr = resamp(EA[0], n2, p2); xr = out[o2:o2 + n2, 0]
gr = np.dot(xr, yr) / np.dot(yr, yr)
check(snr(gr * yr, xr) > 45, 'play 2 after resume: SNR %.2f dB vs AICA decode (gain %.4f, play 1 %.4f)' % (snr(gr * yr, xr), gr, gA))
o3 = int(M(tv1) + S(40)); n3 = int(M(tv0) - M(tv1) - S(80))
p3 = p2 + (o3 - o2) * rate / orate
y3 = resamp(EA[0], n3, p3); x3 = out[o3:o3 + n3, 0]
g3 = np.dot(x3, y3) / np.dot(y3, y3)
db = 20 * np.log10(abs(g3 / gr))
check(abs(db - (-53 * 0.375)) < 0.3 and snr(g3 * y3, x3) > 35, 'SetOutVol -200: level %.2f dB (AICA TL 53 = -19.875 dB), SNR %.2f dB' % (db, snr(g3 * y3, x3)))
a4, n4 = int(M(tm1) + S(40)), int(M(tm0) - M(tm1) - S(80))
p4 = p2 + (a4 - o2) * rate / orate
cols = [resamp(EA[c], n4, p4) for c in range(2)]
gl, ql = fit(out[a4:a4 + n4, 0], cols); gr2, qr = fit(out[a4:a4 + n4, 1], cols)
check(abs(gl[0] - gl[1]) < 0.02 and abs(gr2[0] - gr2[1]) < 0.02 and min(ql, qr) > 35,
      'SetOutputMono(1): L = %.3f*ch0 %+.3f*ch1, R = %.3f*ch0 %+.3f*ch1 (fit SNR %.1f / %.1f dB)' % (gl[0], gl[1], gr2[0], gr2[1], ql, qr))
tB = t_of('B StartFname')
check(peak(M(tst) + S(25), M(tB)) < 64, 'silent after Stop (%d..%d ms): peak %.0f' % (tst, tB, peak(M(tst) + S(25), M(tB))))

# ---------------- B ----------------
print('B: ADXT non-looping stream (120000 samples)')
EB, hB = expected('menu_n.ast', 120000)
cB, lagB = keyon(EB[0], M(tB))
print('  key-on at output %.3f s, predicted from the go log %.3f s (map check %+.1f ms)' % (lagB / orate, M(go[1]) / orate, (lagB - M(go[1])) / orate * 1000))
nB = int(120000 * orate / rate)
yB = resamp(EB[0], nB); xB = out[lagB:lagB + nB, 0]; gB = np.dot(xB, yB) / np.dot(yB, yB)
t_end = go[1] + nB / orate / k * 1000                   # output end in SH-4 ms
t5 = [t for t, s in ev if s.startswith('A stat 5')][0]; t4 = [t for t, s in ev if s.startswith('A stat 4')][0]
check(snr(gB * yB, xB) > 50, 'whole stream vs AICA decode: SNR %.2f dB (corr %.5f)' % (snr(gB * yB, xB), cB))
check(peak(lagB + nB + S(30), M(t_of('B Stop'))) < 64, 'silent after the end: peak %.0f' % peak(lagB + nB + S(30), M(t_of('B Stop'))))
check(0 <= endlog[0] - t_end < 40 and 0 <= t5 - endlog[0] < 20, 'PLAYEND: output ended %.0f ms, shim end %d ms, GetStat 5 at %d ms (DECEND at %d ms)' % (t_end, endlog[0], t5, t4))

# ---------------- C ----------------
print('C: AIXP 3 ch (layers 2+1), track 1 muted -> unmuted, loop, loop switch off')
tC = t_of('C StartFname'); tT = t_of('C SetTrVol 1:0'); tL = t_of('C SetLpSw 0'); tX3 = [t for t, s in ev if s.startswith('X stat 3')][0]
def seg(t_a, t_b):
    a = int(M(t_a) + S(40)); b = int(M(t_b) - S(40))
    return a, b - a, (a - lagC) * rate / orate
a, n, p = seg(tC, tT)
cols = [resamp(EC[k], n, p) for k in range(3)]
for side, name in ((0, 'L'), (1, 'R')):
    g, q = fit(out[a:a + n, side], cols)
    check(abs(g[2]) < 0.01 * abs(g[side]) and q > 45, 'track 1 muted, out %s = %.3f*ch0 %+.3f*ch1 %+.4f*ch2 (fit SNR %.2f dB)' % (name, g[0], g[1], g[2], q))
a, n, p = seg(tT, tL)
cols = [resamp(EC[k], n, p) for k in range(3)]
for side, name in ((0, 'L'), (1, 'R')):
    g, q = fit(out[a:a + n, side], cols)
    check(abs(g[2]) > 0.3 * abs(g[side]) and q > 45, 'track 1 at 0 dB, out %s = %.3f*ch0 %+.3f*ch1 %+.3f*ch2 (fit SNR %.2f dB)' % (name, g[0], g[1], g[2], q))
# loop seam: stream 288000
so = lagC + int(288000 * orate / rate); win = int(0.05 * orate)
cols = [resamp(EC[k], 2 * win, (so - win - lagC) * rate / orate) for k in range(3)]
g, q = fit(out[so - win:so + win, 0], cols)
check(q > 45, 'loop seam (stream 288000, out %.3f s): fit SNR %.2f dB in +-50 ms' % (so / orate, q))
# loop off: plays to the loop end of the current pass, then PLAYEND
pos_L = (M(tL) - lagC) * rate / orate
npass = int((pos_L - 288000) // 192000) + 1 if pos_L >= 288000 else 0
end_stream = 288000 + npass * 192000
t_endC = go[2] + end_stream / rate / k * 1000
check(peak(lagC + end_stream * orate / rate + S(30), M(t_of('C Stop'))) < 64, 'loop off at stream %.0f: silent after stream %d (out %.0f ms): peak %.0f' %
      (pos_L, end_stream, t_endC, peak(lagC + end_stream * orate / rate + S(30), M(t_of('C Stop')))))
check(peak(lagC + end_stream * orate / rate - S(300), lagC + end_stream * orate / rate - S(50)) > 256, 'still playing just before that end')
check(0 <= endlog[1] - t_endC < 40 and 0 <= tX3 - endlog[1] < 20, 'AIXP PLAYEND: output ended %.0f ms, shim end %d ms, GetStat 3 at %d ms' % (t_endC, endlog[1], tX3))

# ---------------- D E F ----------------
print('D/E/F: fallback, Destroy, Stop while opening')
tD, tDs = t_of('D StartFname'), t_of('D Stop')
check('AICA MISS stream ADXT ADX\\RAW.ADX' in ser and 'real ADXT_StartFname(ADX\\RAW.ADX)' in ser, 'original file: AICA MISS logged, original start issued from the game thread')
check(peak(M(tD), M(tDs)) < 64, 'no native output for the original file: peak %.0f' % peak(M(tD), M(tDs)))
tE, tEd = t_of('E StartAfs'), t_of('E Destroy')
cE, lagE = keyon(EA[0], M(tE), pred=M(go[3]))
check(cE > 0.999, 'AFS start plays the stream from sample 0 (corr %.5f, map check %+.1f ms)' % (cE, (lagE - M(go[3])) / orate * 1000))
check(peak(M(tEd) + S(25), M(t_of('F StartFname'))) < 64, 'silent after Destroy: peak %.0f' % peak(M(tEd) + S(25), M(t_of('F StartFname'))))
check('real ADXT_Destroy: native slot -1' in ser, 'native slot released before the original Destroy ran')
tF = t_of('F StartFname')
goF = [g for g in go if g < t_of('F slot')]
check(peak(M(tF), M(t_of('F slot'))) < 64 and len(goF) == 4, 'Stop while opening: nothing played (peak %.0f, %d key-ons before)' % (peak(M(tF), M(t_of('F slot'))), len(goF)))

# ---------------- G ----------------
print('G: ADXT_Finish / AIXP_Finish while playing')
gx = re.search(r'G after AIXP_Finish slot X (-?\d+) A (-?\d+)', ser); ga = re.search(r'G after ADXT_Finish slot A (-?\d+)', ser)
check(gx and gx.group(1) == '-1' and int(gx.group(2)) >= 0 and 'real AIXP_Finish destroys all: native slot X -1' in ser,
      'AIXP_Finish (last): AIXP slot released before the original destroyed it; ADXT still playing (ADXT init count 2 -> 1)')
check(ga and ga.group(1) == '-1' and 'real ADXT_Finish destroys all: native slots A -1 B -1' in ser, 'ADXT_Finish (last): ADXT slot released before the original destroyed it')
tGa, tGe = t_of('G ADXT_Finish'), t_of('G end')
check(len(go) == 6 and peak(M(go[4]) + S(500), M(t_of('G AIXP_Finish'))) > 256, 'G: both streams started (%d key-ons in the run)' % len(go))
check(peak(M(tGa) + S(25), M(tGe)) < 64, 'silent after the last Finish: peak %.0f' % peak(M(tGa) + S(25), M(tGe)))

# ---------------- H + request log ----------------
print('H: name not on the disc; one request line per native start')
hr = re.search(r'H real starts (\d+) slot (-?\d+)', ser)
check('AICA MISS stream ADXT ADX\\SYS/TITLE.ADX: not on disc, original start' in ser and 'real ADXT_StartFname(ADX\\SYS/TITLE.ADX)' in ser
      and hr and hr.group(1) == '1' and hr.group(2) == '-1', 'missing file: AICA MISS "not on disc", original start issued, no native slot')
req = re.findall(r'AICA-ADXT: (ADXT|AIXP) (.*?) request t=(\d+) ms( paused)?', ser)
check(len(req) == 8 and req[0][1] == 'ADX\\SYS/MENU.ADX' and req[0][3] == ' paused' and req[1][3] == '',
      'request lines: %d (A..G native starts = 8), A "ADX\\SYS/MENU.ADX" (game path form) paused, B unpaused' % len(req))
st = re.search(r'AICA-ADXT end: starts (\d+) native (\d+) miss (\d+) nofile (\d+) .* playing (\d+)', ser)
check(st and st.group(4) == '1' and st.group(5) == '0', 'stats: nofile 1, nothing playing at the end (%s)' % (st.group(0) if st else 'missing'))
print('%d checks failed' % len(fails) if fails else 'all checks passed')
sys.exit(1 if fails else 0)
