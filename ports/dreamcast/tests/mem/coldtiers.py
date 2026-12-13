#!/usr/bin/env python3
"""coldtiers.py OUT TIER1 [TIER2 ...] [--hot H ...] [--defs PKL] [--tail ORDER]: concatenate phase files (tracehot/
phasefaults rows or names; a tier = comma-separated files, merged, by weight) into a cold order; prints tier sizes.
FILE@N keeps rows of weight >= N. --defs: coldorder.py report --cache pickle (function sizes; names without a size are
dropped). --tail: an existing order appended after the tiers (names not yet placed). src/mem/cold_order.txt (b49, sprint
2026-12-13: gameplay folded in; static pages DR 52 -> 7, stage 0x12 59 -> 7, cal 88 -> 16, title 2, SELECT FILE 2):
  T=src/mem/cold_phases; B=$T/b44; G=$T/g1210
  tests/mem/coldtiers.py src/mem/cold_order.txt $B/w1_title.tsv,$B/w1_attract.tsv,$B/w1_title2.tsv,$B/selfile.tsv,$B/title.tsv,$B/attract3.tsv,$B/attract.tsv \
    $G/dr_g2.tsv,$G/s12_g2.tsv,$G/dr_g1.tsv $G/cal_g2.tsv,$G/cal_g2s.tsv,$G/cal_g1.tsv \
    $B/w1_dr7.tsv,$B/dr7.tsv,$T/dr_seen.tsv@4,$T/a_dr_seen.tsv@4 $B/w1_boot.tsv,$B/sysdlg.tsv,$B/autoload.tsv,$B/boot.tsv \
    $B/w1_drload.tsv,$B/drload.tsv,$T/dr_seen.tsv,$T/a_dr_seen.tsv,$T/faults_dr.tsv,$T/faults_idr.tsv,$T/add_dr.txt,$G/dr_f1.tsv,$G/cal_f1.tsv \
    --hot <build/hot_eff.txt + build/pinned.txt> --defs DEFS.pkl --tail <b45 src/mem/cold_order.txt>
  DEFS.pkl: tests/mem/coldorder.py report build/game/objs.list build/hot_eff.txt build/pinned.txt PHASES.tsv --cache DEFS.pkl
Tiers 1-4 land in .cold pages 0-15 (w1_*: exact 'cold: pi' lists of the first L2 build), inside the dc_cold L2 head (docs/MEMORY_FIT.md section 18)."""
import sys, os, pickle, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from coldorder import read_phase
a = sys.argv[1:]; hot = set(); defs = None; tail = []
while '--hot' in a: i = a.index('--hot'); hot |= {l.strip() for l in open(a[i+1]) if l.strip()}; del a[i:i+2]
if '--defs' in a: i = a.index('--defs'); defs = pickle.load(open(a[i+1], 'rb')); del a[i:i+2]
if '--tail' in a: i = a.index('--tail'); tail = [l.strip() for l in open(a[i+1]) if l.strip()]; del a[i:i+2]
size = {n: s for f, l in (defs or {}).items() for n, s in l}
out, tiers = a[0], a[1:]; order, seen = [], set()
for t in tiers + ['tail']:
    w = collections.Counter()
    if t == 'tail': names = tail
    else:
        for f in t.split(','):
            f, _, mn = f.partition('@')
            for n, x in read_phase(f).items():
                if x >= int(mn or 0): w[n] = max(w[n], x)
        names = sorted(w, key=lambda n: (-w[n], n))
    new = [n for n in names if n not in seen and n not in hot and n in size]
    seen.update(new); order += new
    print('tier %-40s %5d names %7d B (cumulative %7d B = %.1f pages nm-size)' % (t[-40:], len(new), sum(size[n] for n in new), sum(size[n] for n in order), sum(size[n] for n in order) / 65536))
open(out, 'w').write(''.join(n + '\n' for n in order))
