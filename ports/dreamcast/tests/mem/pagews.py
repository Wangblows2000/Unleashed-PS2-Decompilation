#!/usr/bin/env python3
"""pagews.py SERIAL.txt ELF [--windows A-B]: paged-code working set per PROF window (PROF=1 builds, src/prof/dc_prof.c).
Every sampled PC and every sampled return address (PROF R: the caller must be resident to return into) inside .cold
(0x40000000..__cold_end) or the overlay windows (dc_overlay.h DC_OVL_VA, 16 MiB) names a 64 KiB page that window used.
Prints per window: time, .cold pages, overlay pages, their sum (the frames that window needs), the pinned core pages
([__cold_tier_play, __cold_tier_play2)) it touched; then the union over the selected windows.
Question it answers: do DC_COLD_FRAMES frames hold the steady gameplay set (frames >= pages per window, with slack)?"""
import sys, os, subprocess
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'tools', 'prof'))
from symbolize import parse_serial

OVL_VA, OVL_SZ, COLD = 0x60000000, 0x01000000, 0x40000000

def main():
    a = sys.argv[1:]
    win = None
    if '--windows' in a:
        i = a.index('--windows'); lo, hi = a[i + 1].split('-'); win = (int(lo), int(hi)); del a[i:i + 2]
    serial, elf = a
    sym = {}
    for l in subprocess.run(['sh-elf-nm', elf], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) == 3 and p[2] in ('__cold_end', '__cold_tier_play', '__cold_tier_play2'): sym[p[2]] = int(p[0], 16)
    end = sym['__cold_end']
    core = set(range((sym.get('__cold_tier_play', COLD) - COLD) >> 16, ((sym.get('__cold_tier_play2', COLD) - 1 - COLD) >> 16) + 1)) \
        if '__cold_tier_play2' in sym else set()
    wins, bad = parse_serial(serial)
    ucold, uovl = set(), set()
    print('win  t_ms     samples  cold ovl sum core | .cold pages')
    for w in wins:
        if win and not (win[0] <= w['seq'] <= win[1]): continue
        addrs = list(w['pc']) + [x for pr in w['pr'] for x in pr]
        cold = {(x - COLD) >> 16 for x in addrs if COLD <= x < end}
        ovl = {(x - OVL_VA) >> 16 for x in addrs if OVL_VA <= x < OVL_VA + OVL_SZ}
        ucold |= cold; uovl |= ovl
        print('%3d %8d %8d  %4d %3d %3d %4d | %s' % (w['seq'], w['t_ms'], w['samples'], len(cold), len(ovl), len(cold) + len(ovl),
              len(cold & core), ' '.join(map(str, sorted(cold)))))
    print('union: .cold %d pages, overlay %d pages, sum %d (core pages %s)' % (len(ucold), len(uovl), len(ucold) + len(uovl), sorted(core)))

if __name__ == '__main__':
    main()
