"""STRESS log -> per-phase table (ms, counts), one row per phase.

usage: python3 -B tests/stress/table.py OUT/serial.txt [...]   (tests/stress/run.sh output; op/pt/tr: TA bytes per list
with TA_STATS_LISTS backends, else 32 B x entries)"""
import re, sys
for path in sys.argv[1:]:
    print('==', path)
    print('ph|name|frame ms|gs ms|verts|strips|TA B|op|pt|tr|scene peak|flushes|scenes|vram tex|free|pal full|ovf')
    for l in open(path, errors='replace'):
        if not l.startswith('STRESS: phase'): continue
        g = lambda p, d='-': (re.search(p, l).group(1) if re.search(p, l) else d)
        ph = g(r'phase (\d+)'); name = g(r'^STRESS: phase \d+ (.*?) +frame ')
        row = [ph, name, '%.0f' % (int(g(r'frame +(\d+) us')) / 1000), '%.0f' % (int(g(r'gs backend +(\d+)')) / 1000),
               g(r'verts +(\d+)'), g(r'strips +(\d+)'), g(r'TA (\d+) B/frame'), g(r'\(op (\d+)'), g(r' pt (\d+)'), g(r' tr (\d+)\)'),
               g(r'scene peak (\d+)'), g(r'flushes ([\d.]+)'), g(r'scenes ([\d.]+)'), g(r'vram tex (\d+)'), g(r'free (\d+)'),
               g(r'pal full (\d+)'), g(r'ovf (\d+)')]
        print('|'.join(row))
