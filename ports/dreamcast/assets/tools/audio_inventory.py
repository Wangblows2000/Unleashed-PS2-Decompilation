#!/usr/bin/env python3
"""Per-file ADX/AIX metadata (rate, channels, samples, loop points, layout) via vgmstream-cli -m -I.
Usage: audio_inventory.py GAME_ROOT OUT.csv [VGMSTREAM_CLI]
"""
import csv, json, os, subprocess, sys

def main(game, out, cli=os.path.expanduser('~/src/vgmstream/build/cli/vgmstream-cli')):
    root = os.path.join(game, 'PS2ROOT', 'ADX')
    rows = []
    for dp, dn, fn in sorted(os.walk(root)):
        dn.sort()
        for n in sorted(fn):
            p = os.path.join(dp, n)
            r = subprocess.run([cli, '-m', '-I', p], capture_output=True, text=True)
            js = [l for l in r.stdout.splitlines() if l.startswith('{')]
            if not js:
                rows.append([os.path.relpath(p, game), 'ERROR', '', '', '', '', '', '', '']); continue
            m = json.loads(js[-1]); li = m.get('loopingInfo') or {}
            rows.append([os.path.relpath(p, game), m['sampleRate'], m['channels'], m['numberOfSamples'],
                         round(m['numberOfSamples'] / m['sampleRate'], 3), li.get('start', ''), li.get('end', ''),
                         m['encoding'], m['layout']])
    with open(out, 'w', newline='') as g:
        w = csv.writer(g)
        w.writerow(['path', 'rate', 'channels', 'samples', 'seconds', 'loop_start', 'loop_end', 'encoding', 'layout'])
        w.writerows(rows)
    print(f'{len(rows)} files, errors {sum(1 for r in rows if r[1] == "ERROR")}')

if __name__ == '__main__':
    main(*sys.argv[1:4])
