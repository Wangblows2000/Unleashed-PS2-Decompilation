#!/usr/bin/env python3
"""Completeness audit of a game link (docs/COMPLETENESS.md, docs/PERF_RESCUE.md "untested is not unused").

usage: completeness.py BUILD_GAME_DIR SLUS_ELF PSDATA_BIN [--tsv OUT.tsv]
  BUILD_GAME_DIR  build/game of the link (report.txt, stubs.c, funcaddrs.txt, fnptr.c)
Reads: the `missing` / `fail` rows and the trap stubs really emitted; every function address the discovery knows
(funcaddrs.txt) against the linked entries (fnptr.c game_funcs); the original text (jal / j targets, with the function
holding each call site) and the data window (words equal to a code address, with their neighbours).
Per function address that is NOT linked:
  frag    a label inside a linked function (no call reaches it; data words are that function's jump table)
  dead    no reference at all from linked code or data (only from other unlinked code, or none)
  DATA    named by a data word next to pointers to LINKED functions (a vtable / callback table of live code): a call
          through it stops at mips_resolve ("not-linked computed call")
  data?   named by a data word with no linked neighbour (a table of unlinked code, or an integer)
  CALL    called (jal / j) from a linked function's address range although the link has no such symbol
Prints the counts and the DATA / CALL rows; --tsv writes every row."""
import sys, os, re, struct, bisect, collections

def main():
    a = sys.argv[1:]; tsv = None
    if '--tsv' in a: i = a.index('--tsv'); tsv = a[i + 1]; del a[i:i + 2]
    g, slus, psd = a
    rep = open(os.path.join(g, 'report.txt'), errors='replace').read().splitlines()
    missing = [l.split()[1] for l in rep if l.startswith('missing ')]
    fails = [l for l in rep if l.startswith('fail ')]
    stubs = open(os.path.join(g, 'stubs.c'), errors='replace').read()
    traps = sorted(set(re.findall(r'\{ trap\("([^"]+)"\); \}', stubs)))
    hard = [l for l in fails if 'bin2asm fallback]' not in l and 'linked as is' not in l]
    print('report: missing %d (trap stubs emitted: %d%s), compile_fail %d (bin2asm fallback %d, linked as is %d, no translation %d)'
          % (len(missing), len(traps), ': ' + ' '.join(traps) if traps else '', len(fails), sum('bin2asm fallback]' in l for l in fails),
             sum('linked as is' in l for l in fails), len(hard)))
    for l in hard: print('  ' + l[:200])
    fa = sorted({int(l, 16) for l in open(os.path.join(g, 'funcaddrs.txt')) if l.strip()})
    fp = open(os.path.join(g, 'fnptr.c')).read()
    k = fp.index('game_funcs[]')
    linked = {int(m, 16) for m in re.findall(r'\{0x([0-9A-F]{8})u, ', fp[k:])}
    patched = {int(m, 16) for m in re.findall(r'\{0x([0-9A-F]{8})u, ', fp[:k])}      # data words rewritten to SH-4 addresses
    un = [x for x in fa if x not in linked]
    # original text
    e = open(slus, 'rb').read()
    phoff, phes, phn = struct.unpack_from('<I', e, 28)[0], struct.unpack_from('<H', e, 42)[0], struct.unpack_from('<H', e, 44)[0]
    text = None
    for i in range(phn):
        pt, off, va, pa, fsz, msz = struct.unpack_from('<IIIIII', e, phoff + i * phes)
        if pt == 1 and va <= 0xD0000 < va + fsz: text = (va, e[off:off + fsz])
    va0, tb = text
    lo, hi = 0xD0000, 0x6FF1E0
    words = struct.unpack_from('<%dI' % ((hi - lo) // 4), tb, lo - va0)
    def holder(addr):                      # the discovered function whose range holds addr
        i = bisect.bisect_right(fa, addr) - 1
        return fa[i] if i >= 0 else 0
    calls = collections.defaultdict(list)  # target -> [(site, kind)]
    unset = set(un)
    for i, w in enumerate(words):
        op = w >> 26
        if op in (2, 3):
            t = ((lo + i * 4 + 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
            if t in unset: calls[t].append((lo + i * 4, 'jal' if op == 3 else 'j'))
    d = open(psd, 'rb').read()
    dw = struct.unpack('<%dI' % (len(d) // 4), d[:len(d) // 4 * 4])
    DB = 0x600000
    dref = collections.defaultdict(list)
    for i, w in enumerate(dw):
        if w in unset: dref[w].append(i)
    rows = []; cnt = collections.Counter()
    for t in un:
        if not lo + 8 <= t < hi: cnt[('other', 'outside the main text')] += 1; continue
        cs = calls.get(t, [])
        lc = [(s, k2) for s, k2 in cs if holder(s) in linked and holder(s) != holder(t - 4)]
        own = [(s, k2) for s, k2 in cs if holder(s) == holder(t - 4) and holder(s) in linked]
        prev = holder(t - 4)
        ds = dref.get(t, [])
        live = 0; tbl = 0
        for i in ds:
            nb = [dw[j] for j in (i - 2, i - 1, i + 1, i + 2) if 0 <= j < len(dw)]
            live += any(x in linked for x in nb)
            tbl += sum(1 for x in nb if lo <= x < hi and x not in linked and holder(x) == prev) >= 1
        before = words[(t - lo) // 4 - 2] if t - 8 >= lo else 0
        entry_like = before == 0x03E00008 or words[(t - lo) // 4 - 1] == 0 or (t & 7) == 0 and before == 0x03E00008   # after jr ra / padding
        if lc: c = 'CALL'
        elif ds and tbl >= max(1, len(ds) // 2) and prev in linked and not live: c = 'frag'
        elif ds and live: c = 'DATA'
        elif ds: c = 'data?'
        elif own and not entry_like: c = 'frag'
        else: c = 'dead'
        if c == 'dead' and prev in linked and not entry_like and not cs: c = 'frag'
        reg = 'sdk' if t >= 0x650000 else 'game'
        cnt[(reg, c)] += 1
        rows.append((c, reg, t, prev, len(cs), len(lc), [DB + i * 4 for i in ds], [s for s, _ in lc]))
    print('function addresses %d, linked entries %d, not linked %d' % (len(fa), len(linked), len(un)))
    for reg in ('game', 'sdk'):
        print('  %s: ' % reg + ', '.join('%s %d' % (c, cnt[(reg, c)]) for c in ('CALL', 'DATA', 'data?', 'frag', 'dead')))
    for c in ('CALL', 'DATA'):
        for r in rows:
            if r[0] != c: continue
            print('%s %s func_%08X  data words: %s  call sites in linked code: %s' % (c, r[1], r[2], ' '.join('%08X' % x for x in r[6][:6]) or '-',
                  ' '.join('%08X(func_%08X)' % (s, holder(s)) for s in r[7][:6]) or '-'))
    if cnt[('other', 'outside the main text')]: print('  outside the main text (overlay code, not analysed here): %d' % cnt[('other', 'outside the main text')])
    if tsv:
        with open(tsv, 'w') as o:
            o.write('# class\tregion\taddress\tholder_before\tcalls\tcalls_from_linked\tdata_words\tsites\n')
            for r in rows: o.write('%s\t%s\t%08X\t%08X\t%d\t%d\t%s\t%s\n' % (r[0], r[1], r[2], r[3], r[4], r[5], ','.join('%08X' % x for x in r[6]), ','.join('%08X' % x for x in r[7])))

if __name__ == '__main__': main()
