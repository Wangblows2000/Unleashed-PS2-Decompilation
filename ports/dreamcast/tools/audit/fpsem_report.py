#!/usr/bin/env python3
"""EE float semantics vs SH-4 IEEE: dynamic evidence per class (docs/ABI_AUDIT.md section 17).

Joins the probe table of a flycast interpreter boot (tools/audit/fpsem/fpsem_probe.h: pc, event, count, first operands, caller)
with the function ranges / kinds of the same link (fpsem_scan.py: sh4_fp_ranges.tsv) and prints, per event:
occurrences, distinct pcs, functions, split by kind (translated, decomp, vu, platform, lib), and the top functions.
usage: python3 tools/audit/fpsem_report.py SNAPDIR PROBE.tsv [--top N] [--classes]
  --classes: the section 17 class table (static sites from SNAPDIR mips_sites.tsv / sh4_sites.tsv, game code = translated,
  decomp, vu; dynamic columns from PROBE)
Output: PROBE.tsv -> PROBE_fn.tsv (event, kind, function, pcs, count, first operands, caller function)."""
import os, sys, bisect, collections

KINDS = ('translated', 'decomp', 'vu', 'platform', 'lib', '?')


def load_ranges(snap):
    r = []
    for l in open(os.path.join(snap, 'sh4_fp_ranges.tsv')):
        a, sz, n, k = l.rstrip('\n').split('\t'); r.append((int(a, 16), int(sz), n, k))
    r.sort(); return r, [x[0] for x in r]


def where(pc, r, starts):
    i = bisect.bisect_right(starts, pc) - 1
    if i >= 0 and r[i][0] <= pc < r[i][0] + r[i][1]: return r[i][2], r[i][3]
    return f'?{pc:08x}', '?'


def load_probe(path):
    hdr = {}; rows = []
    for l in open(path):
        if l.startswith('# fpsem:'):
            p = l.split(); hdr['fp_ops'] = int(p[3]); hdr['arith'] = int(p[5])
        elif l.startswith('# total'):
            p = l.split(); hdr[p[2]] = int(p[3])
        elif l.strip():
            q = l.rstrip('\n').split('\t'); rows.append((int(q[0], 16), q[1], int(q[2]), q[3], q[4], q[5] if len(q) > 5 else ''))
    return hdr, rows


def op_class(op):
    """SH-4 F-line opcode -> site class of section 17 (the probe's exec rows carry the opcode in column a)"""
    lo = op & 15; sub = (op >> 4) & 15
    if lo == 3: return 'fdiv'
    if lo in (4, 5): return 'fcmp'
    if lo == 0xE: return 'fmac'
    if lo in (0, 1, 2): return 'arith'
    if lo == 0xD: return {2: 'float', 3: 'ftrc', 6: 'fsqrt', 7: 'fsrra', 0xE: 'fipr', 0xF: 'ftrv', 0xA: 'cnv', 0xB: 'cnv'}.get(sub, 'other')
    return 'other'


OPC = ('fdiv', 'fsqrt', 'fsrra', 'ftrc', 'fcmp', 'arith', 'fmac', 'fipr', 'ftrv', 'float', 'cnv')


def executed(snap, probe):
    """{kind: {class: [pcs, ops]}} from the exec rows"""
    r, starts = load_ranges(snap); hdr, rows = load_probe(probe)
    ex = collections.defaultdict(lambda: collections.defaultdict(lambda: [0, 0]))
    for pc, e, n, a, b, c in rows:
        if e != 'exec': continue
        k = where(pc, r, starts)[1]; x = ex[k][op_class(int(a, 16))]; x[0] += 1; x[1] += n
    return ex


def summarize(snap, probe):
    r, starts = load_ranges(snap); hdr, rows = load_probe(probe)
    ev = collections.defaultdict(lambda: collections.defaultdict(lambda: [0, 0, set(), collections.Counter()]))
    fn = collections.defaultdict(lambda: [0, set(), '', '', ''])
    for pc, e, n, a, b, c in rows:
        f, k = where(pc, r, starts)
        s = ev[e][k]; s[0] += n; s[1] += 1; s[2].add(f); s[3][f] += n
        x = fn[(e, k, f)]; x[0] += n; x[1].add(pc)
        if not x[2]: x[2], x[3], x[4] = a, b, (where(int(c, 16), r, starts)[0] if c else '')
    out = os.path.splitext(probe)[0] + '_fn.tsv'
    with open(out, 'w') as fh:
        fh.write('event\tkind\tfunction\tpcs\tcount\top_a\top_b\tcaller\n')
        for (e, k, f), (n, pcs, a, b, c) in sorted(fn.items(), key=lambda x: (x[0][0], -x[1][0])):
            fh.write(f'{e}\t{k}\t{f}\t{len(pcs)}\t{n}\t{a}\t{b}\t{c}\n')
    return hdr, ev, out


def main():
    snap, probe = sys.argv[1], sys.argv[2]
    top = int(sys.argv[sys.argv.index('--top') + 1]) if '--top' in sys.argv else 4
    hdr, ev, out = summarize(snap, probe)
    print(f'fpsem_report {os.path.basename(probe)}: FPU ops {hdr.get("fp_ops", 0):,} (arithmetic {hdr.get("arith", 0):,}); -> {out}')
    for e in sorted(ev):
        tot = sum(s[0] for s in ev[e].values()); pcs = sum(s[1] for s in ev[e].values())
        print(f'  {e:9s} {tot:12,d} events  {pcs:6d} pcs  ' + '  '.join(
            f'{k} {ev[e][k][0]:,}/{ev[e][k][1]}pc/{len(ev[e][k][2])}fn' for k in KINDS if k in ev[e]))
        if e != 'exec':
            allf = collections.Counter()
            for k, s in ev[e].items():
                for f, n in s[3].items(): allf[(k, f)] += n
            print('            top: ' + ', '.join(f'{f} [{k}] {n:,}' for (k, f), n in allf.most_common(top)))
    if '--classes' in sys.argv:
        print('\n'.join(class_table(snap, probe)))
    ex = executed(snap, probe)
    print('executed FPU instructions (distinct pcs / executions) per kind:')
    for k in KINDS:
        if k in ex: print(f'  {k:10s} ' + '  '.join(f'{c} {ex[k][c][0]}/{ex[k][c][1]:,}' for c in OPC if c in ex[k]))


GAME = ('translated', 'decomp', 'vu')
# class -> (MIPS columns, SH-4 columns, executed op classes, probe events: occurrences, deviation events (hw != ee), fix)
CLASSES = (
    ('x/0 (div.s, rsqrt.s, vdiv, vrsqrt)', ('div', 'rsqrt', 'vdiv', 'vrsqrt'), ('fdiv',), ('fdiv',), ('div0',), ('d_div',),
     'integrated: mips2c dc_ee_divf / dc_ee_rsqrtf (ee_div.patch), decomp mwret eediv, VU vu_div'),
    ('overflow to inf', ('arith', 'varith'), ('farith',), ('arith', 'fmac'), ('res_inf',), ('d_rnd',),
     'integrated: FPSCR RM=01 (fpscr_round_zero): IEEE round-to-zero overflow = +-Fmax'),
    ('sqrt / rsqrt of a negative', ('sqrt', 'vsqrt', 'rsqrt', 'vrsqrt'), ('fsqrt',), ('fsqrt',), ('sqrt_neg',), ('d_sqrt',),
     'integrated: mips2c sqrtf(fabsf), __wrap_sqrtf (ee_sqrtf), vu1c sqrtf(fabsf)'),
    ('NaN / inf in compares', ('cmp',), ('fcmp',), ('fcmp',), ('cmp_nan', 'cmp_inf'), ('d_cmp',), 'see exp-255 data'),
    ('denormal operands', (), (), (), ('opnd_den',), ('d_den',), 'integrated: FPSCR DN=1 (KOS default, main.c)'),
    ('float -> int (cvt.w.s / ftrc)', ('cvtws', 'vftoi'), ('ftrc',), ('ftrc',), ('ftrc_oor',), ('d_cvt',),
     'none: ftrc saturates by sign like cvt.w.s; differs only for a +NaN pattern (see exp-255 data)'),
    ('exp-255 data in arithmetic', ('infnan_const',), (), (), ('opnd_nan', 'opnd_inf', 'load_nan', 'load_inf'), ('d_nan', 'd_vec'), 'section 17'),
    ('fused madd (FMAC)', (), ('fmac',), ('fmac',), (), ('d_fma',), 'fpsem_flags.patch'),
    ('double precision (PR=1)', (), ('pr1',), ('cnv',), ('pr1',), (), 'none (decomp f64 under RZ; MW soft-float rounds to nearest)'),
)


def tsv_sum(path, key, kinds):
    rows = [l.rstrip('\n').split('\t') for l in open(path)]; h = rows[0]; k = h.index(key); out = collections.Counter()
    for r in rows[1:]:
        if r[k] in kinds:
            for i, c in enumerate(h):
                if i > k and r[i].lstrip('-').isdigit(): out[c] += int(r[i])
    return out


def class_table(snap, probe):
    """markdown rows: class | static sites (MIPS translated+decomp; SH-4 game code) | executed | events | deviations | fix"""
    ms = tsv_sum(os.path.join(snap, 'mips_sites.tsv'), 'form', ('translated', 'decomp'))
    ss = tsv_sum(os.path.join(snap, 'sh4_sites.tsv'), 'kind', GAME)
    hdr, rows = load_probe(probe); r, starts = load_ranges(snap)
    ex = executed(snap, probe)
    evk = collections.defaultdict(lambda: [0, set()])
    for pc, e, n, a, b, c in rows:
        if where(pc, r, starts)[1] in GAME: x = evk[e]; x[0] += n; x[1].add(pc)
    out = ['| class | MIPS sites | SH-4 sites (game code) | executed pcs / ops (game code) | events (pcs) | hw != EE (pcs) | fix |',
           '|---|---|---|---|---|---|---|']
    for name, mc, sc, oc, evs, dv, fix in CLASSES:
        m = ' + '.join(f'{x} {ms[x]:,}' for x in mc if ms[x]) or '-'
        s_ = ' + '.join(f'{x} {ss[x]:,}' for x in sc) or '-'
        e_p = sum(ex[k][c][0] for k in GAME for c in oc if k in ex); e_n = sum(ex[k][c][1] for k in GAME for c in oc if k in ex)
        ev = ', '.join(f'{x} {evk[x][0]:,} ({len(evk[x][1])})' for x in evs) or '-'
        d = ', '.join(f'{x} {evk[x][0]:,} ({len(evk[x][1])})' for x in dv) or '-'
        out.append(f'| {name} | {m} | {s_} | {e_p:,} / {e_n:,} | {ev} | {d} | {fix} |' if oc else f'| {name} | {m} | {s_} | - | {ev} | {d} | {fix} |')
    return out


if __name__ == '__main__':
    main()
