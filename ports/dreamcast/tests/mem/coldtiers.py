#!/usr/bin/env python3
"""coldtiers.py OUT TIER1 [TIER2 ...] [--hot H ...] [--defs PKL] [--tail ORDER]: concatenate phase files (tracehot/
phasefaults rows or names; a tier = comma-separated files, merged, by weight; A,B&C,D = the names of A u B that are
also in C u D) into a cold order; prints tier sizes.
FILE@N keeps rows of weight >= N. --defs: coldorder.py report --cache pickle (function sizes; names without a size are
dropped). --tail: an existing order appended after the tiers (names not yet placed). NAME=TIER: a "#tier NAME" line
before the tier (coldsplit.py defines __cold_tier_NAME at its first object; dc_cold.c pins the play core). src/mem/cold_order.txt (item 6,
2026-12-13): resident set = pinned + the functions run in every steady gameplay window (src/mem/hot.txt, tests/mem/
covphase.py --hot --dense 0.9 over 1 s windows) + the objects holding the game's weak operator new/delete; all other
gameplay code is packed first in .cold in co-access order (c1213b/gp_order.tsv: covphase.py --order, steady-play window
count descending, then first window; c1213b/gp_faults.tsv: gameplay page-ins of code outside the armed set), so the
gameplay working set stays in a few dc_cold frames; its core (play: code run in at least half of the steady play
windows, ~3 pages) is paged in at stage start and pinned for the stage (dc_cold.c play_watch). c1213b = coverage of a link whose hot set also held every gameplay
candidate (covpatch.py gametext, cov.c COV_WIN_MS=1000, DC_VM_FAULTLOG) on DR and 0x12 with a 30 s run.
  T=src/mem/cold_phases; B=$T/b44; G=$T/g1210; C=$T/c1213; D=$T/c1213b
  GP=$D/gp_order.tsv,$D/gp_faults.tsv,$D/np_prof.tsv,$D/pf_dr.tsv,$D/nf_play.tsv,$D/pg55.tsv,$D/pg57.tsv,$D/pg62n.tsv,$D/pg67d.tsv,$D/pf67n.tsv,$D/pf67d.tsv,$D/pf75n.tsv,$D/pf75d.tsv,$D/pf84n.tsv,$D/pf84d.tsv,$D/pf88n.tsv,$D/pf88d.tsv
  MENU=$D/tf_title.tsv,$D/ti_cov2.tsv,$B/w1_title.tsv,$B/w1_attract.tsv,$B/w1_title2.tsv,$B/selfile.tsv,$B/title.tsv,$B/attract3.tsv,$B/attract.tsv,$C/loop.tsv
  tests/mem/coldtiers.py src/mem/cold_order.txt play=$D/gp_order.tsv@5000000,$D/pf_dr.tsv@5000000,$D/pg57.tsv@5000000,$D/pg67d.tsv@5000000,$D/pf67d.tsv@2,$D/pf75d.tsv@2,$D/pf84d.tsv@2,$D/pf88d.tsv@2 \
    night=$D/np_prof.tsv@5000000,$D/pg62n.tsv@5000000,$D/pf67n.tsv@2,$D/pf75n.tsv@2,$D/pf84n.tsv@2,$D/pf88n.tsv@2 \
    "pt=$GP&$MENU" play2=$GP menu=$MENU load=$D/ld_dr.tsv,$D/ld_s12.tsv,$D/ld_faults.tsv,$D/nf_load.tsv,$D/nl_prof.tsv@5000000 \
    rare=$G/dr_g2.tsv,$G/s12_g2.tsv,$G/dr_g1.tsv,$C/play.tsv $G/cal_g2.tsv,$G/cal_g2s.tsv,$G/cal_g1.tsv \
    $B/w1_dr7.tsv,$B/dr7.tsv,$T/dr_seen.tsv@4,$T/a_dr_seen.tsv@4 $B/w1_boot.tsv,$B/sysdlg.tsv,$B/autoload.tsv,$B/boot.tsv \
    $B/w1_drload.tsv,$B/drload.tsv,$T/dr_seen.tsv,$T/a_dr_seen.tsv,$T/faults_dr.tsv,$T/faults_idr.tsv,$T/add_dr.txt,$G/dr_f1.tsv,$G/cal_f1.tsv,$C/load.tsv,$D/nl_prof.tsv \
    $C/boot.tsv --hot <hot.txt + build/pinned.txt> --defs DEFS.pkl --tail <previous src/mem/cold_order.txt>
  play..load lie inside the 18-page dc_cold L2 head (VRAM, read at boot): gameplay, menus and stage loads page from VRAM,
  not the disc. pt = gameplay code that the menus run too (title/attract/file select), right after the cores, so the
  menu working set is cores + pt + menu (~7 pages, not spread over the whole gameplay cluster). ld_*: covphase.py load
  phases (bench:poke..bench:loaded) + --load-faults of the c1213b runs; pf_dr / np_prof / nl_prof: tests/mem/profphase.py
  over the PROF windows of a DR run and of a night stage run (0x3C stg131, Werehog; --load for its load);
  ti_cov2: steady menu windows of the c1213b runs; tf_title / nf_load / nf_play: --title-faults / --load-faults /
  --faults of a DC_VM_FAULTLOG run of this order (night stage pad); pg55: profphase.py over the gameplay PROF windows
  of a gate run (dr + n3c; PCs and return addresses, game code and VU1 sections); pg57 the same over g57 (b57a: DR
  fields 6282-8191 + night 0x3C fields 6000-9650, 10 windows, 1865 functions 736 KB): its code in at least half of
  those windows joins the play core (i12), all of it the gameplay cluster. play..load then end near page 19, inside the
  20-page L2 head (dc_cold.c L2_HEAD, i12). pg62n: the same over the 5 night 0x3C gameplay windows of g62 (b62, fields
  6108-12863; i13): 57 of its functions (65 KB) lay outside the head on 24 rare pages, the night disc page-ins.
  pf67n / pf67d: tests/mem/faultphase.py over the gate runs of b67 (i15, gate g67): every gameplay page-in that was not an L2 hit
  ("cold: pi PAGE VA disc|l3", always on since b64; L2 page-ins as "cold: pl PAGE:VA:N" summaries from F1, b108) by
  the function holding the faulting address; n = night 0x3C,
  d = DR + 0x12 + dragoon. Exact where PROF sampling under-counts the code a disc-bound game waits for: functions that
  paged in at least twice join their stage type's core (pinned), all of them the gameplay cluster (L2 head). g67 night:
  578 play page-ins on 39 pages came from 63 functions (22.6 KB). play..load then end near page 20: L2_HEAD 21 (i15).
  --hot = hot.txt + pinned.txt minus the names the faulting build placed in .cold (25 in b67; they are ordered).
  pg67d: profphase.py over the 4 DR stage PROF windows of g67 (1113 functions; in the b71 layout 54 of them, 42 KB, lay
  outside the cluster on load / rare / tail pages, plus 7 VU1 programs past the game code: coldsplit.py now pins those
  as [__cold_vu1_play, __cold_vu1_play_end)). pf75n / pf75d: faultphase.py over the g75 gate (b75) as pf67 above,
  L2 victim hits included (logged since i15): night 5999 play page-ins (5959 L2 hits, 40 disc) on 37 pages from 122
  functions (70 KB) that b67's disc-only log could not show; play..load then end near page 21: L2_HEAD 22 (i16).
  pf84n / pf84d: the same over g84 (b84): night 2919 play page-ins (12 disc) from 65 functions (13 KB), DR 754 from 63
  (20 KB), none of them in the b84 order (they shared pages with code moved in by i15/i16 and faulted only once
  alone: each pass names the next layer). Head hits during stage play are logged from i17 on (pages 18-21 at night).
  pf88n / pf88d: the same over g88 (b88 = i17), head hits included: night 1362 play page-ins (10 disc) from 61 functions
  (11 KB) on 24 pages, DR 705 from 68 (26 KB) on 31 pages.
  DEFS.pkl: name -> size of the linked ELF's text symbols ({elf: [(name, size)]}; sh-elf-nm -S) or tests/mem/coldorder.py
  report build/game/objs.list build/hot_eff.txt build/pinned.txt PHASES.tsv --cache DEFS.pkl
  c1213 (menu/load/boot phases of the demoted code): covphase.py COV.tsv DIR dr=RUN s12=RUN sv=RUN, per phase the
  non-resident names: loop = steady title/attract/autoload/SELECT FILE windows, play = steady play windows, load = load
  windows, boot = the rest that ran. The gameplay cluster is ~7 pages; it and the menu loops sit inside the dc_cold L2
  head (18 pages, docs/MEMORY_FIT.md section 18); load code follows the DR load cluster, boot-only code after it."""
import sys, os, pickle, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from coldorder import read_phase
a = sys.argv[1:]; hot = set(); defs = None; tail = []
while '--hot' in a: i = a.index('--hot'); hot |= {l.strip() for l in open(a[i+1]) if l.strip()}; del a[i:i+2]
if '--defs' in a: i = a.index('--defs'); defs = pickle.load(open(a[i+1], 'rb')); del a[i:i+2]
if '--tail' in a: i = a.index('--tail'); tail = [l.strip() for l in open(a[i+1]) if l.strip()]; del a[i:i+2]
size = {n: s for f, l in (defs or {}).items() for n, s in l}
out, tiers = a[0], a[1:]; order, seen, lines = [], set(), []
for t in tiers + ['tail']:
    w = collections.Counter()
    if '=' in t.split(',')[0]: tname, t = t.split('=', 1); lines.append('#tier ' + tname)   # coldsplit.py tier symbol
    if t == 'tail': names = [n for n in tail if not n.startswith('#')]
    else:
        parts = t.split('&')                # A,B&C,D: names of (A u B) that are also in (C u D), weights of A u B
        for f in parts[0].split(','):
            f, _, mn = f.partition('@')
            for n, x in read_phase(f).items():
                if x >= int(mn or 0): w[n] = max(w[n], x)
        for part in parts[1:]:
            keep = set()
            for f in part.split(','):
                f, _, mn = f.partition('@')
                keep |= {n for n, x in read_phase(f).items() if x >= int(mn or 0)}
            w = collections.Counter({n: x for n, x in w.items() if n in keep})
        names = sorted(w, key=lambda n: (-w[n], n))
    new = [n for n in names if n not in seen and n not in hot and n in size]
    seen.update(new); order += new; lines += new
    print('tier %-40s %5d names %7d B (cumulative %7d B = %.1f pages nm-size)' % (t[-40:], len(new), sum(size[n] for n in new), sum(size[n] for n in order), sum(size[n] for n in order) / 65536))
open(out, 'w').write(''.join(n + '\n' for n in lines))
