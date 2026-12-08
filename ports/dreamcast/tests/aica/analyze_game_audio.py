#!/usr/bin/env python3
"""In-game audio timeline: emulator audio.wav (+ optional input.log field marks) -> RMS per window, events.

usage: analyze_game_audio.py RUN_DIR [--win 0.5]
  RUN_DIR holds audio.wav (flycast-headless 44.1 kHz stereo); input.log (tools/input/run_script.py) adds mode marks.
Prints: RMS / peak / stereo difference per window with sound, contiguous sound events (start, end, peak, L-R
correlation: 1.0 = mono source panned centre, as the SNDF SEs; < 1 = stereo stream), and silent stretches > 2 s."""
import re, sys, wave
import numpy as np

def main(argv):
    if not argv: print(__doc__); return 2
    run, win = argv[0], 0.5
    if '--win' in argv: win = float(argv[argv.index('--win') + 1])
    w = wave.open(run + '/audio.wav')
    r, n = w.getframerate(), w.getnframes()
    a = np.frombuffer(w.readframes(n), dtype='<i2').reshape(-1, 2).astype(np.float64)
    print('audio: %d Hz, %.2f s, total RMS %.1f' % (r, n / r, np.sqrt((a ** 2).mean())))
    marks = []
    try:
        for l in open(run + '/input.log'):
            m = re.match(r'field (\d+) (memory|serial match|mark) (.*)', l)
            if m and ('memory' in m.group(2) or 'boot:' in l or 'title:' in l): marks.append((int(m.group(1)) / 59.94, l.strip()))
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
    return 0

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
