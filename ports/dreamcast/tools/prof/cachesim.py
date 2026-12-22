#!/usr/bin/env python3
"""Tables from the cache simulator of the Flycast fork (branch hw-cachesim, core/hw/sh4/cachesim.cpp).

usage: cachesim.py cachesim_K.txt ELF [--top N] [--pairs N] [--data N] [--lines N] [--csv OUT.csv] [--base OTHER.txt OTHER_ELF]

Run (docs/SH4_PERF.md "Cache simulator"):
  FLYCAST_DIR=<dir with the fork's flycast_libretro.so> FLYCAST_CACHESIM='mark=TEXT@FIELDS;updates=30' run_script.py ...
All figures are per game update. Stall figures are CPU cycles (200 MHz) of the model whose constants are listed at the
top of cachesim.cpp. Cold functions are linked at 0x40000000+ and run at those virtual addresses, so the ELF symbol
is the function whatever frame its page sits in.
"""
import argparse, bisect, collections, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from symbolize import load_syms
import subprocess

AREA = {0: 'area0 regs', 1: 'VRAM', 2: 'area2', 3: 'RAM P2', 4: 'TA/VRAM64', 5: 'G2/AICA', 6: 'area6', 7: 'P4', 8: 'P4'}


def load(path):
    r = dict(P={}, U=[], D={}, I=[], O=[], H={}, T=[], M=[])
    for ln in open(path):
        t = ln.split()
        if t[0] == 'P': r['P'][int(t[1], 16)] = tuple(map(int, t[2:]))
        elif t[0] == 'U': r['U'].append((int(t[1], 16), int(t[2], 16), int(t[3]), int(t[4]), int(t[5])))
        elif t[0] == 'D': r['D'][int(t[1], 16)] = (int(t[2]), int(t[3]))
        elif t[0] == 'T': r['T'].append((int(t[1], 16), int(t[2]), int(t[3]), ' '.join(t[4:])))
        elif t[0] == 'M': r['M'].append((t[1], int(t[2]), int(t[3])))
        elif t[0] in 'IO': r[t[0]].append((int(t[1], 16), int(t[2], 16), int(t[3])))
        elif t[0] == 'H': r['H'] = {t[i]: (int(t[i + 1], 16) if t[i] == 'ccr' else int(t[i + 1])) for i in range(1, len(t) - 1, 2)}
    return r


class Syms:
    def __init__(self, elf):
        self.addrs, self.info = load_syms(elf)
        out = subprocess.run(['sh-elf-nm', '-n', '-S', '--defined-only', elf], capture_output=True, text=True).stdout
        self.d = sorted((int(p[0], 16), int(p[1], 16), p[3].lstrip('_')) for p in (l.split() for l in out.splitlines()) if len(p) == 4 and p[2] in 'bBdDrRVv')
        self.da = [x[0] for x in self.d]
        self.c = {}

    def func(self, pc):
        r = self.c.get(pc)
        if r is None:
            i = bisect.bisect_right(self.addrs, pc) - 1
            while i > 0 and (self.info[i][1].startswith('L_') or self.info[i][1].startswith('.L')) and self.info[i][0] == 0: i -= 1
            r = self.c[pc] = self.info[i][1] if i >= 0 else '?'
        return r

    def data(self, va):
        i = bisect.bisect_right(self.da, va) - 1
        if i >= 0 and va < self.d[i][0] + max(self.d[i][1], 1): return self.d[i][2]
        i = bisect.bisect_right(self.addrs, va) - 1
        if i >= 0 and va < self.addrs[i] + self.info[i][0]: return 'text:' + self.info[i][1]
        if va < 0x02000000: return 'ps2:%05x000' % (va >> 12)
        return '%05x000' % (va >> 12)


def funcs(r, s):
    f = collections.defaultdict(lambda: [0] * 12)
    for pc, v in r['P'].items():
        t = f[s.func(pc)]
        for i, x in enumerate(v): t[i] += x
    return f


# columns of a P line
EX, IM, DR, DW, WB, PF, TL, CY, IS, DS, US, LS = range(12)    # LS: register / FPU latency and branch bubbles (0 in dumps of older cores)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('dump'); ap.add_argument('elf')
    ap.add_argument('--top', type=int, default=50); ap.add_argument('--pairs', type=int, default=25)
    ap.add_argument('--data', type=int, default=25); ap.add_argument('--lines', type=int, default=0)
    ap.add_argument('--csv'); ap.add_argument('--base', nargs=2)
    a = ap.parse_args()
    s = Syms(a.elf); r = load(a.dump); H = r['H']; n = max(H['updates'], 1)
    f = funcs(r, s)
    tot = [sum(v[i] for v in f.values()) for i in range(12)]
    ms = lambda c: c / n / 200e3
    busy = tot[CY] + tot[LS] + tot[IS] + tot[DS] + tot[US]
    print('window: %d updates, %d fields, elapsed %.1f ms/update, busy %.1f ms/update, CCR %08x, I-cache invalidations %.1f/update'
          % (H['updates'], H['fields'], ms(H['elapsed']), ms(busy), H['ccr'], H['ici'] / n))
    print('per update: %.0fk instructions; issue %.1f ms; latency %.1f ms; I-stall %.1f ms (%.0fk misses, %.2f%% of instructions); D-stall %.1f ms (read misses %.1fk, '
          'write misses %.1fk, write-backs %.1fk, pref %.1fk); uncached %.1f ms; UTLB misses %.0f'
          % (tot[EX] / n / 1e3, ms(tot[CY]), ms(tot[LS]), ms(tot[IS]), tot[IM] / n / 1e3, 100 * tot[IM] / max(tot[EX], 1), ms(tot[DS]), tot[DR] / n / 1e3,
             tot[DW] / n / 1e3, tot[WB] / n / 1e3, tot[PF] / n / 1e3, ms(tot[US]), tot[TL] / n))
    for nm, lo, hi in (('resident', 0x80000000, 0xffffffff), ('.cold', 0x40000000, 0x7fffffff), ('other', 0, 0x3fffffff)):
        t = [sum(v[i] for pc, v in r['P'].items() if lo <= pc <= hi and i < len(v)) for i in range(12)]
        if t[EX]: print('  %-9s %8.0fk instr  %6.1fk I-miss (%.2f%%)  issue %5.1f  lat %5.1f  I %5.1f  D %5.1f  unc %5.1f ms; %d lines touched'
                        % (nm, t[EX] / n / 1e3, t[IM] / n / 1e3, 100 * t[IM] / t[EX], ms(t[CY]), ms(t[LS]), ms(t[IS]), ms(t[DS]), ms(t[US]),
                           len({pc >> 5 for pc, v in r['P'].items() if lo <= pc <= hi})))
    for k, c, x, nm in sorted(r['T'], key=lambda t: -t[1]):
        if c / n > 2000: print('  thread %-34s %6.2f ms %7.0fk instr' % (nm or hex(k), ms(c), x / n / 1e3))
    for nm, c, by in r['M']: print('  DMA %-6s %6.1f transfers %9.0f bytes per update' % (nm, c / n, by / n))
    b = None
    if a.base:
        s2 = Syms(a.base[1]); r2 = load(a.base[0]); n2 = max(r2['H']['updates'], 1)
        b = {k: (v[LS] + v[IS] + v[DS] + v[US]) / n2 for k, v in funcs(r2, s2).items()}
    print('\n%-44s %9s %7s %7s %7s %7s %6s %8s %8s %8s %8s %8s%s' % ('function (per update)', 'instr', 'I-miss', 'D-rd', 'D-wr', 'wback', 'utlb',
          'issue us', 'lat us', 'I us', 'D us', 'unc us', '   base stall us' if b else ''))
    rows = sorted(f.items(), key=lambda kv: -(kv[1][LS] + kv[1][IS] + kv[1][DS] + kv[1][US]))
    us = lambda c: c / n / 200
    for k, v in rows[:a.top]:
        print('%-44s %9.0f %7.0f %7.0f %7.0f %7.0f %6.1f %8.0f %8.0f %8.0f %8.0f %8.0f%s' % (k[:44], v[EX] / n, v[IM] / n, v[DR] / n, v[DW] / n, v[WB] / n,
              v[TL] / n, us(v[CY]), us(v[LS]), us(v[IS]), us(v[DS]), us(v[US]), '%18.0f' % (b.get(k, 0) / 200) if b else ''))
    if a.csv:
        with open(a.csv, 'w') as o:
            o.write('function,instr,imiss,drmiss,dwmiss,wb,pref,utlb,issue_cyc,i_stall,d_stall,unc_stall,latency\n')
            for k, v in rows: o.write(k + ',' + ','.join('%.2f' % (x / n) for x in v) + '\n')
    print('\nuncached accesses by area (per update)')
    ua = collections.defaultdict(lambda: [0, 0, 0]); uf = collections.defaultdict(lambda: [0, 0, 0])
    for pc, k, c, by, st in r['U']:
        nm = ('SQ->' + AREA.get(k >> 5 & 7, '?')) if (k & 0x3e) == 0x20 or k >= 0x20 else AREA.get(k >> 1, '?')
        for d, key in ((ua, (nm, k & 1)), (uf, (nm, k & 1, s.func(pc)))):
            d[key][0] += c; d[key][1] += by; d[key][2] += st
    for (nm, w), v in sorted(ua.items(), key=lambda kv: -kv[1][2]):
        print('  %-16s %-5s %9.0f accesses %9.0f bytes  stall %7.0f us' % (nm, 'write' if w else 'read', v[0] / n, v[1] / n, us(v[2])))
    for (nm, w, fn), v in sorted(uf.items(), key=lambda kv: -kv[1][2])[:20]:
        print('    %-14s %-5s %-40s %8.0f acc %8.0f B  stall %7.0f us' % (nm, 'write' if w else 'read', fn[:40], v[0] / n, v[1] / n, us(v[2])))
    for key, ttl in (('I', 'instruction cache: A evicts B, then B is evicted by ... (misses of A on a line that held B)'), ('O', 'operand cache: A evicts B')):
        c = collections.Counter(); nmf = s.func if key == 'I' else s.data
        for x, y, k in r[key]: c[(nmf(x), nmf(y))] += k
        print('\n' + ttl)
        for (x, y), k in c.most_common(a.pairs): print('  %8.0f  %-44s %s' % (k / n, x[:44], y[:44]))
    c = collections.Counter(); cw = collections.Counter(); ln = collections.Counter()
    for va, (x, w) in r['D'].items(): d = s.data(va); c[d] += x; cw[d] += w; ln[d] += 1
    print('\noperand misses by data object (per update): read, write, distinct lines in the window')
    for k, v in (c + cw).most_common(a.data): print('  %8.0f %8.0f %7d  %s' % (c[k] / n, cw[k] / n, ln[k], k))
    if a.lines:
        print('\ntop instruction addresses by stall')
        for pc, v in sorted(r['P'].items(), key=lambda kv: -(kv[1][LS] + kv[1][IS] + kv[1][DS] + kv[1][US]))[:a.lines]:
            print('  %08x %-40s ex %8.0f  I %6.0f  D %6.0f  unc %6.0f us' % (pc, s.func(pc)[:40], v[EX] / n, us(v[IS]), us(v[DS]), us(v[US])))


if __name__ == '__main__':
    main()
