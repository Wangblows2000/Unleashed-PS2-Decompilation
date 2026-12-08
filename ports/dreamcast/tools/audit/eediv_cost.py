#!/usr/bin/env python3
"""Text cost of the mwret eediv pass (tools/audit/patches/mwret_eediv.patch) over every LINKED decomp unit.
Units: build-abi/units.tsv (abi_sweep: objs.list snapshot, prepared unit text in build-abi/src/, exact gamelink compile
command). A unit whose comment/string-stripped text has no '/' and no sqrtf cannot contain a rewrite site (skipped).
The rest compile with the patched plugin (tests/audit/eediv/run.py builds build-abi/eediv/mwret.so) and
-fplugin-arg-mwret-eediv-stats; units with sites also compile without the pass and with -fplugin-arg-mwret-eediv-nosat.
Output: build-abi/eediv/cost.tsv  (unit  div  rsqrt  sqrt  const  text_base  text_eediv  text_nosat), summary on stdout.
usage: . ./env.sh; ~/src/venv/bin/python tools/audit/eediv_cost.py [-j 2] [--limit N]   (each compile: memguard 1000)"""
import os, re, sys, subprocess, time
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(PORT, 'tools'))
import gamelink as G
ABI = os.path.join(PORT, 'build-abi'); OUT = os.path.join(ABI, 'eediv'); SO = os.path.join(OUT, 'mwret.so')
OBJROOT = os.path.join(G.OUT, 'obj') + os.sep
MG = [os.path.join(PORT, 'tools', 'memguard.sh'), '1000']
SIZE = G.CXX.replace('g++', 'size')
STRIP = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', re.S)

def text_size(obj):
    l = subprocess.run([SIZE, obj], capture_output=True, text=True).stdout.splitlines()
    return int(l[1].split()[0]) if len(l) > 1 else -1

def one(row):
    obj, src, inst = row
    rel = obj[len(OBJROOT):-2]; ext = '.c' if src.endswith('.c') else '.cpp'
    gsrc = os.path.join(ABI, 'src', rel + ext)
    if not os.path.exists(gsrc): return rel, None
    txt = open(gsrc, errors='replace').read()
    code = STRIP.sub(' ', txt)
    if '/' not in code and 'sqrtf' not in code: return rel, (0, 0, 0, 0, 0, 0, 0)
    xinc = ['-include', G.XARGS_H] if any(n in txt for n in G.XARGS_NAMES) else []
    defs = [] if not inst else [f'-DFAMILY_INSTANCE={inst}']
    lang = ['-x', 'c'] if ext == '.c' else []
    tmp = os.path.join(OUT, 'cost_tmp', rel.replace('/', '_'))
    os.makedirs(os.path.dirname(tmp), exist_ok=True)
    def cc(extra, o):
        cmd = [G.CXX] + G.FLAGS + ['-fpcc-struct-return', '-fplugin=' + SO] + extra + G.DECOMP_FLAGS + xinc + defs + lang + \
              ['-iquote', os.path.dirname(src), gsrc, '-o', o]
        return subprocess.run(MG + cmd, capture_output=True, text=True)
    r = cc(['-fplugin-arg-mwret-eediv-stats'], tmp + '.e.o')
    m = re.search(r'mwret-eediv: div (\d+) rsqrt (\d+) sqrt (\d+) const-skipped (\d+)', r.stderr)
    if r.returncode or not m: return rel, None
    n = tuple(int(x) for x in m.groups())
    if not (n[0] or n[1] or n[2]):
        os.remove(tmp + '.e.o'); return rel, n + (0, 0, 0)
    te = text_size(tmp + '.e.o')
    rb = cc(['-fplugin-arg-mwret-no-eediv'], tmp + '.b.o'); rn = cc(['-fplugin-arg-mwret-eediv-nosat'], tmp + '.n.o')
    if rb.returncode or rn.returncode: return rel, None
    res = n + (text_size(tmp + '.b.o'), te, text_size(tmp + '.n.o'))
    for s in ('.e.o', '.b.o', '.n.o'): os.remove(tmp + s)
    return rel, res

def main():
    a = sys.argv
    jobs = min(2, int(a[a.index('-j') + 1]) if '-j' in a else 2)
    rows = []
    for l in open(os.path.join(ABI, 'units.tsv')):
        p = l.rstrip('\n').split('\t')
        if len(p) >= 5 and p[4].split(':')[0] in ('ok', 'cached'): rows.append((p[0], p[1], p[2]))
    if '--limit' in a: rows = rows[:int(a[a.index('--limit') + 1])]
    t = time.time(); res = []; k = 0
    with ThreadPoolExecutor(jobs) as ex:
        for r in ex.map(one, rows):
            res.append(r); k += 1
            if k % 500 == 0: print(f'{k}/{len(rows)} {time.time() - t:.0f}s', flush=True)
    with open(os.path.join(OUT, 'cost.tsv'), 'w') as f:
        f.write('unit\tdiv\trsqrt\tsqrt\tconst\ttext_base\ttext_eediv\ttext_nosat\n')
        for rel, v in res: f.write(rel + '\t' + ('\t'.join(map(str, v)) if v else 'FAIL') + '\n')
    ok = [v for _, v in res if v]; fail = len(res) - len(ok)
    site = [v for v in ok if v[0] or v[1] or v[2]]
    nd, nr, ns, nc = (sum(v[i] for v in ok) for i in range(4))
    tb, te, tn = (sum(v[i] for v in site) for i in (4, 5, 6))
    print(f'eediv_cost: {len(res)} units ({fail} failed) in {time.time() - t:.0f}s; {len(site)} units with sites')
    print(f'  sites: div {nd}, rsqrt {nr}, sqrt {ns}; constant divisors skipped {nc}')
    print(f'  text of units with sites: {tb} -> {te} (+{te - tb} bytes, {(te - tb) / max(1, nd + nr):.1f}/div site); '
          f'nosat {tn} (+{tn - tb}, {(tn - tb) / max(1, nd + nr):.1f}/div site)')

if __name__ == '__main__':
    main()
