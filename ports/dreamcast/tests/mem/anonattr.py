#!/usr/bin/env python3
"""Summarize the dc_vmem attribution lines (anon: rate / own / hot / rr / delta, zram: rate) of a run over a field range:
rates, frames by holder, per-owner resident / touched / refused / restores, reuse distances, hottest pages with PCs, re-reads.
usage: anonattr.py SERIAL_FIELDS LO HI [ELF]   (ELF: name the PCs; docs/MEMORY_FIT.md 19.4)"""
import re, sys, collections, subprocess, bisect, shutil
sf, lo, hi = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
elf = sys.argv[4] if len(sys.argv) > 4 else None
addrs, names = [], []
if elf:
    nm = subprocess.run([shutil.which('sh-elf-nm') or '/opt/toolchains/sh-elf/bin/sh-elf-nm', '-n', '--defined-only', elf], capture_output=True, text=True).stdout
    for l in nm.splitlines():
        p = l.split()
        if len(p) >= 3 and p[1] in 'tTwW': addrs.append(int(p[0], 16)); names.append(p[2])
def sym(pc):
    if not addrs: return '%08x' % pc
    i = bisect.bisect_right(addrs, pc & ~1) - 1
    return (names[i] if i >= 0 else '?') + ('[dma]' if pc & 1 else '')
own = collections.defaultdict(lambda: [0] * 11)   # res tch cold nz nzt z pin fr fd rs nwin
nwin = 0
hot = collections.Counter(); hotpc = {}
reuse = [0] * 8
rate = collections.defaultdict(list)
rr = collections.Counter(); rrpc = collections.Counter()
dl = None
for l in open(sf, errors='replace'):
    if '\t' not in l: continue
    f, t = l.rstrip('\n').split('\t', 1)
    try: f = int(f)
    except ValueError: continue
    if not (lo <= f <= hi): continue
    if t.startswith('anon: rate'):
        m = re.search(r'st (\d+) rs (\d+) drop (\d+) reread (\d+) /s .*cpu (\d+) ms/s \(zram (\d+) ms, reread (\d+) ms', t)
        if m:
            for k, v in zip(('st', 'rs', 'drop', 'rr', 'cpu', 'zram2s', 'rr2s'), m.groups()): rate[k].append(int(v))
        m = re.search(r'frames free (\d+)', t); rate['free'].append(int(m.group(1))) if m else None
        m = re.search(r'nz (\d+)', t); rate['nz'].append(int(m.group(1))) if m else None
        m = re.search(r'in (\d+) zframes', t); rate['zf'].append(int(m.group(1))) if m else None
        m = re.search(r'kept (\d+)', t); rate['kept'].append(int(m.group(1))) if m else None
        m = re.search(r'delta (\d+) \((\d+) KiB\) drops (\d+) rereads (\d+) big (\d+)', t)
        if m: rate['delta'].append(int(m.group(1))); rate['dKiB'].append(int(m.group(2))); rate['ddrops'].append(int(m.group(3))); rate['drr'].append(int(m.group(4))); rate['dbig'].append(int(m.group(5)))
    elif t.startswith('zram: rate'):
        m = re.search(r'store (\d+)/s (\d+) us avg .*restore (\d+)/s (\d+) us avg; cpu (\d+) ms/s', t)
        if m:
            for k, v in zip(('zc', 'zc_us', 'zd', 'zd_us', 'zcpu'), m.groups()): rate[k].append(int(v))
    elif t.startswith('anon: own'):
        nwin += 1
        for m in re.finditer(r' (\w+) (\d+)/(\d+)/(\d+) (\d+)/(\d+) z(\d+)(?: p(\d+))?(?: f(\d+)/(\d+))? rs(\d+)', t):
            a = own[m.group(1)]
            vals = [int(x) if x else 0 for x in m.groups()[1:]]
            for i in range(10): a[i] += vals[i]
            a[10] += 1
    elif t.startswith('anon: hot'):
        body, _, rd = t.partition('| reuse')
        for m in re.finditer(r' ([0-9a-f]{8}):(\d+)@([0-9a-f]{8})', body):
            va = int(m.group(1), 16); hot[va] += int(m.group(2)); hotpc.setdefault(va, collections.Counter())[int(m.group(3), 16)] += int(m.group(2))
        v = [int(x) for x in re.findall(r' (\d+)', rd)]
        if len(v) >= 8:
            # labels: <16 <32 <64 <128 <256 <1k more first
            nums = [int(x) for x in re.findall(r'(?:<\d+k?|more|first) (\d+)', rd)]
            if len(nums) == 8: reuse = [a + b for a, b in zip(reuse, nums)]
    elif t.startswith('anon: rr'):
        for m in re.finditer(r' ([0-9a-f]{8})@([0-9a-f]{8})/(-?\d+)', t):
            rr[int(m.group(1), 16)] += 1; rrpc[int(m.group(2), 16)] += 1
    elif t.startswith('anon: delta hist'):
        dl = t
span = (hi - lo) / 59.94
print(f'fields {lo}-{hi} ({span:.1f} s), {nwin} own windows')
def avg(k): v = rate.get(k); return sum(v) / len(v) if v else float('nan')
print('anon/s st %.0f rs %.0f drop %.1f rr %.2f | cpu %.0f ms/s (zram %.0f, reread %.0f ms/s) | zram compress %.0f/s %.0f us, decompress %.0f/s %.0f us, cpu %.0f ms/s'
      % (avg('st'), avg('rs'), avg('drop'), avg('rr'), avg('cpu'), avg('zram2s') / 2, avg('rr2s') / 2, avg('zc'), avg('zc_us'), avg('zd'), avg('zd_us'), avg('zcpu')))
print('frames free %.1f nz %.1f zframes %.1f kept %.1f delta %.1f (%.0f KiB) ddrops %s drr %s dbig %s'
      % (avg('free'), avg('nz'), avg('zf'), avg('kept'), avg('delta'), avg('dKiB'), rate['ddrops'][-1:] , rate['drr'][-1:], rate['dbig'][-1:]))
print('owner: res/touched/cold nz/nzt z pin file(res/dropped) restores/s (averages per window)')
for o, a in sorted(own.items(), key=lambda x: -x[1][9]):
    n = max(a[10], 1)
    print('  %-10s %5.1f/%5.1f/%5.1f  %5.1f/%5.1f  z%5.1f p%4.1f f%4.1f/%4.1f  rs/s %5.1f' % (o, a[0]/n, a[1]/n, a[2]/n, a[3]/n, a[4]/n, a[5]/n, a[6]/n, a[7]/n, a[8]/n, a[9] / span))
tot = [sum(a[i] / max(a[10], 1) for a in own.values()) for i in range(10)]
print('total (per window): resident %.1f refused %.1f -> evictable %.1f | compressed %.1f | file records resident %.1f dropped %.1f | restores/s %.1f'
      % (tot[0], tot[3], tot[0] - tot[3], tot[5], tot[7], tot[8], sum(a[9] for a in own.values()) / span))
print('reuse distance of restores (evictions since own eviction) <16 <32 <64 <128 <256 <1k more first:', reuse)
print('hot pages (restores in range, top PCs):')
for va, n in hot.most_common(20):
    pcs = ', '.join('%s:%d' % (sym(pc), c) for pc, c in hotpc[va].most_common(3))
    print('  %08x %5d  %s' % (va, n, pcs))
if rr:
    print('re-reads by page:', ', '.join('%08x:%d' % (va, n) for va, n in rr.most_common(12)))
    print('re-reads by pc:', ', '.join('%s:%d' % (sym(pc), n) for pc, n in rrpc.most_common(8)))
if dl: print('last', dl[:400])
