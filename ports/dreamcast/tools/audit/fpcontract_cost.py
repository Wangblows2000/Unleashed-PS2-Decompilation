#!/usr/bin/env python3
"""Cost of -ffp-contract=off for game units (docs/ABI_AUDIT.md section 17, class "fused madd").

GCC contracts a*b+c into the SH-4 FMAC (one rounding, flycast models it with std::fma). The EE rounds the product first
(MADD.S / separate MUL.S + ADD.S: two roundings, PCSX2 FPU.cpp). This tool recompiles the units holding the most FMAC
sites (per sh4_sites.tsv of a snapshot) with gamelink's exact command, once as is and once with -ffp-contract=off,
into build-abi/fpsem/fpc/, and reports FMAC removed and .text bytes added per unit, the per-site cost and its
extrapolation to every FMAC site of the kind.
usage: . ./env.sh; ~/src/venv/bin/python tools/audit/fpcontract_cost.py SNAPDIR [N per kind (default 20)] [--max-kb K (default 60)]
  (sources above K KiB are skipped: the largest VU0 units take minutes per -Os compile)
Reads build/game (generated sources, read only). Two compiler jobs at a time."""
import os, re, sys, subprocess, collections
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(PORT, 'tools'))
import gamelink as G
OUTD = os.path.join(PORT, 'build-abi', 'fpsem', 'fpc')
MG = [os.path.join(PORT, 'tools', 'memguard.sh'), '700']


def source_of(obj):
    """generated / original source compiled into a unit object, and whether it is a mips2c unit"""
    rel = os.path.relpath(obj, os.path.join(G.OUT, 'obj'))[:-2]   # strip .o
    base = os.path.basename(rel)
    if rel.startswith(('asm/', 'bin2asm/')) or '/asm/' in rel:
        p = os.path.join(G.OUT, 'mips2c', base)
        return (p, True) if os.path.exists(p) else (None, True)
    for d in (os.path.join(G.OUT, 'hw'), os.path.join(G.OUT, 'mwabi')):
        p = os.path.join(d, rel)
        if os.path.exists(p): return p, False
    p = os.path.join(G.SRC, rel)
    return (p, False) if os.path.exists(p) else (None, False)


def build(src, is_m2c, obj, off):
    txt = open(src, errors='replace').read()
    abi = list(getattr(G, 'M2C_FLAGS', [])) if is_m2c else ['-fpcc-struct-return', '-fplugin=' + G.MWRET] + G.DECOMP_FLAGS
    xinc = ['-include', G.XARGS_H] if not is_m2c and any(n in txt for n in G.XARGS_NAMES) else []
    defs = ['-DFAMILY_INSTANCE=-1'] if '/families/' in src else []
    lang = ['-x', 'c'] if src.endswith('.c') else []
    cmd = MG + [G.CXX] + G.FLAGS + abi + xinc + defs + lang + (['-ffp-contract=off'] if off else []) + [src, '-o', obj]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode: return None
    t = sum(int(l.split()[0]) for l in subprocess.run(['sh-elf-size', obj], capture_output=True, text=True).stdout.splitlines()[1:])
    d = subprocess.run(['sh-elf-objdump', '-d', obj], capture_output=True, text=True).stdout
    return t, len(re.findall(r'\tfmac\t', d)), len(re.findall(r'\tf(?:mul|add|sub)\t', d))


def main():
    args = [x for x in sys.argv[1:] if not x.startswith('--')]
    mk = int(sys.argv[sys.argv.index('--max-kb') + 1]) if '--max-kb' in sys.argv else 60
    if '--max-kb' in sys.argv: args.remove(str(mk))
    snap = args[0]; N = int(args[1]) if len(args) > 1 else 20
    rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(snap, 'sh4_sites.tsv'))]
    h = rows[0]; ik, im = h.index('kind'), h.index('fmac')
    tot = collections.Counter(); best = collections.defaultdict(list)
    for r in rows[1:]:
        tot[r[ik]] += int(r[im])
        if r[ik] in ('translated', 'decomp') and int(r[im]): best[r[ik]].append((int(r[im]), r[0]))
    objs = [l.strip() for l in open(os.path.join(snap, 'units.lst')) if l.strip()]
    byaddr = collections.defaultdict(list)
    for o in objs:
        for m in re.findall(r'([0-9A-F]{8})', os.path.basename(o)): byaddr[m].append(o)
    os.makedirs(OUTD, exist_ok=True)
    jobs = []
    for k in ('translated', 'decomp'):
        seen = set()
        for n, fn in sorted(best[k], reverse=True):
            m = re.search(r'([0-9A-F]{8})', fn)
            if not m: continue
            for o in byaddr.get(m.group(1), []):
                src, is_m2c = source_of(o)
                if src and src not in seen and is_m2c == (k == 'translated') and os.path.getsize(src) <= mk * 1024:
                    seen.add(src); jobs.append((k, src, is_m2c)); break
            if len(seen) >= N: break
    res = collections.defaultdict(list)
    def one(j):
        k, src, is_m2c = j
        b = os.path.join(OUTD, k + '_' + os.path.basename(src))
        x, y = build(src, is_m2c, b + '.on.o', False), build(src, is_m2c, b + '.off.o', True)
        return k, src, x, y
    with ThreadPoolExecutor(2) as ex:
        for k, src, x, y in ex.map(one, jobs):
            if x and y: res[k].append((os.path.basename(src), x, y))
            else: print(f'  compile failed: {src}')
    with open(os.path.join(OUTD, 'cost.tsv'), 'w') as f:
        f.write('kind\tunit\ttext_on\ttext_off\tfmac_on\tfmac_off\tfarith_on\tfarith_off\n')
        for k, L in res.items():
            for u, x, y in L: f.write(f'{k}\t{u}\t{x[0]}\t{y[0]}\t{x[1]}\t{y[1]}\t{x[2]}\t{y[2]}\n')
    print('fpcontract_cost: -ffp-contract=off on the units with the most FMAC sites (gamelink command) -> ' + os.path.join(OUTD, 'cost.tsv'))
    for k in ('translated', 'decomp'):
        L = res[k]
        if not L: continue
        dt = sum(y[0] - x[0] for _, x, y in L); df = sum(x[1] - y[1] for _, x, y in L); left = sum(y[1] for _, x, y in L)
        per = dt / df if df else 0
        print(f'  {k:10s} {len(L)} units: fmac {sum(x[1] for _, x, y in L)} -> {left}, .text {sum(x[0] for _, x, y in L):,} -> '
              f'{sum(y[0] for _, x, y in L):,} B (+{dt:,} B, {per:.2f} B per fmac); all {tot[k]:,} {k} fmac sites: ~+{per * tot[k] / 1024:.1f} KiB')


if __name__ == '__main__':
    main()
