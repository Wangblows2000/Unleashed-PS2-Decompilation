#!/usr/bin/env python3
"""Does the game survive a GD-ROM drive that is late, fails, fills half a buffer or never answers?  Apotos day, first pass over the jump stand
and the dash ring (x 692-723): there a code page comes from the disc in play.  Console crash of disc c21cgame, 2026-12-27.

usage (from ports/dreamcast, after env.sh): gdfault.py DISC.gdi [--short [SEED] | CASE...]     output: $OUT (default /dev/shm/gdfault)/<case>/, base/ first
--short: one run from the title with a fault in one read of 50, from 60 s on (each batch's disc; about 6 minutes).
A full run without a fault makes a save state before the pass and shows the disc addresses of the first code page (C) and the next music read
(M); every case starts from it (about 1.5 minutes).  Verdict: a case that must recover still makes game updates at the end, with no HANG,
FATAL or FAULT line and no misaligned access (core with 0009); one whose fault stays has reported it (DISC: read ...) and halted on the FATAL screen.  Exit status: number of wrong cases.
Core: FLYCAST_DIR = flycast-keep2 + tools/flycast/0013-drive-faults.patch (rules: its comment).  Not covered: errors of a real drive's other
commands, the DMA end interrupt (the HLE BIOS raises none: every end is seen at a vblank)."""
import os, re, subprocess, sys
CASES = {   # rule, does it recover
    'code_fail': ('fail@{C}', 1), 'code_fail2': ('fail@{C}*2', 1), 'code_half': ('half@{C}', 1), 'code_halfgood': ('halfok@{C}', 1),
    'code_hang': ('hang@{C}', 1), 'code_dead': ('dead@{C}', 1), 'code_2s': ('slow=2000@{C}', 1), 'code_10s': ('slow=10000@{C}', 1), 'code_16s': ('slow=16000@{C}', 1),
    'code_lost': ('lost@{C}', 1), 'code_losthalf': ('losthalf@{C}', 1), 'code_recovered': ('full=1@{C}', 1), 'code_fail7': ('fail@{C}*7', 1), 'music_losthalf': ('losthalf@{M}', 1),
    'code_always': ('fail@{C}*99', 0), 'music_fail': ('fail@{M}', 1), 'music_halfgood': ('halfok@{M}', 1), 'music_hang': ('hang@{M}', 1),
    'music_dead': ('dead@{M}', 1), 'music_10s': ('slow=10000@{M}', 1), 'music_always': ('fail@{M}*99', 1), 'six': ('fail@{lo}-{hi}*6', 1)}
PAD = 'tests/input/game/gd_fault.pad'; BAD = re.compile(r'^(HANG#1 .*|FAULT.*|.*FATAL.*|.*exit -> halted.*)', re.M)

def run(gdi, out, rule, *opts):
    r = subprocess.run([sys.executable, 'tools/input/run_script.py', PAD, gdi, '--out', out, '--wall', '14000', *opts], env=dict(os.environ, FLYCAST_GDFAULT=rule),
                       stdout=open(out + '.log', 'w'), stderr=subprocess.STDOUT)
    t = lambda f: open(os.path.join(out, f), errors='replace').read()
    up = [int(l.split(',')[0]) for l in t('memtrace.csv').splitlines() if ',updates,' in l]; end = int(re.findall(r'^field (\d+)', t('input.log'), re.M)[-1])
    return r.returncode, t('serial.txt'), t('stderr.txt'), t('input.log'), bool(up) and end - up[-1] < 300     # the pad's own waits are soft: its PASS says nothing

def places(rd):
    chains = []
    for f, n in rd:
        c = next((c for c in chains if c[-1] == f), None)
        if c is None: c = [f]; chains.append(c)
        c.append(f + n)
    music = set(max(chains, key=len)); k = next(i for i, (f, n) in enumerate(rd) if f not in music)
    return rd[k][0], next(f for f, n in rd[k:] if f in music), [f for f, n in rd[k:k + 12] if f not in music]

def main(argv):
    if not argv: print(__doc__); return 2
    gdi, want = argv[0], argv[1:] or list(CASES); top = os.path.abspath(os.environ.get('OUT', '/dev/shm/gdfault')); os.makedirs(top, exist_ok=True)
    if b'GDFAULT' not in open(os.path.join(os.environ['FLYCAST_DIR'], 'flycast_libretro.so'), 'rb').read(): print('gdfault: the core has no drive faults'); return 2
    if want[0] == '--short':
        rc, ser, err, inp, plays = run(gdi, top + '/short', 'rnd=%s%%50@0-999999~60000' % (want[1] if len(want) > 1 else '1'))
        bad = BAD.search(ser); n = len(re.findall(r'^GDFAULT .* mode [1-9]', err, re.M)); mis = len(re.findall('^MISALIGN', err, re.M)); ok = rc == 0 and plays and n and not mis and not bad
        print('short: %s  faults %d, reads repeated %d, misaligned %d  %s' % ('ok' if ok else 'WRONG', n, len(re.findall(r'^DISC: read .*', ser, re.M)), mis, bad.group(1)[:120] if bad else '')); return 0 if ok else 1
    state = top + '/before.state'
    rc, ser, err, inp, plays = run(gdi, top + '/base', 'log', '--save-state', state + '@lap J')
    hop = int(re.search(r'field (\d+) mark hop J0', inp).group(1)) * 1001 / 60
    # after the hop: the music is the longest chain of reads that go on where the one before ended, a code page the first read outside it
    rd = [(int(f), int(n)) for ms, f, n in re.findall(r'GDFAULT (\d+) ms read fad (\d+) x(\d+)', err) if int(ms) > hop]; C, M, code = places(rd)
    v = dict(C=C, M=M, lo=min(code), hi=max(code))
    print('base: %s; code page at FAD %d, music at %d' % (BAD.search(ser).group(1) if BAD.search(ser) else 'clean', C, M), flush=True); wrong = int(rc != 0 or not plays)
    for c in want:
        rule, ok = CASES[c]; rc, ser, err, inp, plays = run(gdi, top + '/' + c, rule.format(**v), '--load-state', state)
        bad = BAD.search(ser); mis = len(re.findall('^MISALIGN', err, re.M)); seen = len(re.findall(r'^GDFAULT .* mode [1-9]', err, re.M)) ; note = re.findall(r'^DISC: read .*', ser, re.M)
        good = seen and not mis and (rc == 0 and plays and not bad if ok else bool(not plays and note and bad and 'halted' in bad.group(1)))
        wrong += not good; print('%-14s %s  faults %d, reads repeated %d, misaligned %d%s' % (c, 'ok   ' if good else 'WRONG', seen, len(note), mis, '  ' + bad.group(1)[:100] if bad else ''), flush=True)
    return wrong

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
