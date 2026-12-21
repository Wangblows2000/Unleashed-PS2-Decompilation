#!/usr/bin/env python3
"""Re-audit every MWCC-ABI unit (tools/mwabi.py) for missing vtable stores (ABI audit 2026-12-20 F1 / F2).
usage: mwabi_audit.py [UNITS_LIST] [--vtables=CSV] [-j N]   (~/src/venv/bin/python: libclang)

Runs mwabi on each unit gamelink would rewrite (decomp C++ with `virtual` or a pmf, not asm) -- the linked ones of a
units.list (paths re-rooted at this tree's src/), else every such file under src/ -- with the family define gamelink
uses, and sums its diagnostics:
  NO_VTABLE_ADDR (constructor | implicit constructor)  a polymorphic constructor without its MW vtable row: gamelink
                                                       fails the unit (bin2asm fallback); must be 0 for linked units
  NO_VTABLE_ADDR (destructor | implicit base constructor)  listed only (base dtors rewrite their own vptr; a class
                                                       built here only as a base gets its derived class's vptr)
  MI_VTABLE_MISMATCH                                   embedded MI vtable not found where info() puts it
  MI_VPTR                                              secondary-base vptr stores emitted (multiple inheritance)
  VTABLE_LAYOUT_DECL                                   declared layout departs from the original (listed)
  VTABLE_LAYOUT_MISMATCH                               a call / delete uses a shifted word: gamelink fails the unit
Exit 1 when a linked constructor lacks a store or a call uses a shifted vtable word. Output: one line per constructor finding + counters."""
import collections, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SRC = os.path.abspath(os.path.join(PORT, '..', '..', 'src'))
VPY = os.path.expanduser('~/src/venv/bin/python')
PMF_RE = re.compile(r'\w\s*::\s*\*')

def units(ul):
    out = set()
    if ul:
        for l in open(ul):
            p = l.rstrip('\n').split('\t')
            if '/src/' not in p[0] or '/build/' in p[0] or '/ports/dreamcast/' in p[0]: continue   # decomp src/ only
            out.add((os.path.join(SRC, p[0].split('/src/', 1)[1]), None if len(p) < 2 or p[1] == '-' else int(p[1])))
    else:
        for d, _, fs in os.walk(SRC):
            for f in fs:
                if f.endswith('.cpp'): out.add((os.path.join(d, f), None))
    keep = []
    for p, i in sorted(out, key=lambda x: (x[0], -1 if x[1] is None else x[1])):
        if not os.path.exists(p) or '/asm/' in p: continue
        t = open(p, errors='replace').read()
        if re.search(r'^extern "C" asm ', t, re.M) or not ('virtual' in t or PMF_RE.search(t)): continue
        keep.append((p, i))
    return keep

def run(job, csv, tmp):
    p, i = job
    defs = [f'-DFAMILY_INSTANCE={i}'] if i is not None else (['-DFAMILY_INSTANCE=-1'] if '/families/' in p else [])
    out = os.path.join(tmp, f'{abs(hash(job))}.cpp')
    r = subprocess.run([VPY, os.path.join(PORT, 'tools', 'mwabi.py'), p, out] + defs + [f'--vtables={csv}'],
                       capture_output=True, text=True)
    if os.path.exists(out): os.remove(out)
    return job, r.returncode, [l for l in r.stderr.splitlines() if l.startswith('mwabi: ')]

def main():
    a = [x for x in sys.argv[1:] if not x.startswith('-')]
    csv = next((x[10:] for x in sys.argv[1:] if x.startswith('--vtables=')), os.path.join(PORT, 'src', 'game', 'mw_vtables.csv'))
    nj = int(sys.argv[sys.argv.index('-j') + 1]) if '-j' in sys.argv else 4
    if '-j' in sys.argv: a = [x for x in a if x != sys.argv[sys.argv.index('-j') + 1]]
    jobs = units(a[0] if a else None)
    tmp = os.path.join(os.environ.get('TMPDIR', '/tmp'), f'mwabi_audit.{os.getpid()}'); os.makedirs(tmp, exist_ok=True)
    cnt = collections.Counter(); bad = []; errs = []
    with ThreadPoolExecutor(nj) as ex:
        for (p, i), rc, ds in ex.map(lambda j: run(j, csv, tmp), jobs):
            if rc: errs.append((p, i)); continue
            for d in ds:
                kind = d.split()[1]; what = re.search(r'\((implicit base constructor|implicit constructor|constructor|destructor)\)', d)
                k = f'{kind} {what.group(1) if what else "-"}'; cnt[k] += 1
                if (kind in ('NO_VTABLE_ADDR', 'MI_VTABLE_MISMATCH') and what and what.group(1) in ('constructor', 'implicit constructor')) \
                        or kind == 'VTABLE_LAYOUT_MISMATCH':
                    bad.append(f'{os.path.relpath(p, SRC)}{"" if i is None else f" [{i}]"}: {d[7:]}')
    os.rmdir(tmp)
    for b in bad: print('BAD', b)
    print(f'units {len(jobs)} mwabi_errors {len(errs)} ' + ' '.join(f'{k.replace(" ", ":")}={v}' for k, v in sorted(cnt.items())))
    sys.exit(1 if bad else 0)

if __name__ == '__main__': main()
