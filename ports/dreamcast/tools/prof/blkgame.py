#!/usr/bin/env python3
"""The game's units with a line in blocks.txt, compiled twice for blkcheck.py: as the build does, and with an open list (GCC's order).

usage: blkgame.py TREE DIR [--jobs 4] [--list LIST]     TREE: a built port tree (only read: its tools and generated sources are used); LIST: default the tree's
src/mem/blocks.txt.  DIR gets open.elf, new.elf, blocks.txt (the lines found in them); then blkcheck.py DIR/new.elf DIR/open.elf DIR/blocks.txt.
       blkgame.py TREE DIR --elf PRELIT.elf      is that what was linked?  Every function of DIR/new.elf against the link before tools/litpack.py
(build/prelit.elf): same instructions, same numbers, and address constants that lead to the same symbol and distance or to the same bytes.  Prints those that differ, exit 1.
       blkgame.py TREE DIR --units OLD --list NEW      how many game units does the change from one list to the other compile again?  A unit counts when its text has all words of
a changed name, so a name like _give or one of the translation prelude costs thousands: DIR/list.txt is NEW with OLD's lines for the names that cost more than 300 each."""
import argparse, collections, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
ap = argparse.ArgumentParser(usage=__doc__); ap.add_argument('tree'); ap.add_argument('dir'); ap.add_argument('--jobs', type=int, default=4); ap.add_argument('--elf', default=''); ap.add_argument('--list', default=''); ap.add_argument('--units', default='')
o = ap.parse_args(); D = os.path.abspath(o.dir); TREE = os.path.abspath(o.tree); os.makedirs(D, exist_ok=True); LIST = os.path.abspath(o.list or TREE + '/src/mem/blocks.txt')
sys.argv = ['x', 'x', 'x', 'x', '--tmp', D, '--jobs', str(o.jobs)]
import blklines as B, blkcheck, blocks


def unit(G, built, obj):
    """what gamelink's unit_input wants for an object of the build"""
    rel = os.path.relpath(obj, built + '/obj')[:-2]; m = re.match(r'(.*\.\w+)\.(\d+)$', rel); r, inst = (m[1], int(m[2])) if m else (rel, None); tag = '.%d' % inst if m else ''
    path = os.path.join(G.SRC, r); path = path if os.path.exists(path) else os.path.join(built, r)
    if not os.path.exists(path): return None
    is_asm, is_mw, x = G.unit_class(path)
    src = os.path.join(built, 'mips2c', os.path.basename(path)) if is_asm else os.path.join(built, 'mwabi', r.replace('.cpp', tag + '.cpp')) if is_mw else path
    return (path, src, r, tag, inst, os.path.exists(obj + '.o2'), x) if os.path.exists(src) else None


def main():
    sys.path.insert(1, TREE + '/tools'); import gamelink as G
    built = G.OUT; G.OUT = D + '/gen'; os.makedirs(G.OUT, exist_ok=True); G.BLOCKS = LIST; G.BLKPACK = B.plugin(); lists = {'p': LIST, 'n': D + '/open.txt'}
    objs = list(dict.fromkeys(open(built + '/objs.list').read().split())); lost = []; todo = []
    packed = {l.split()[0] for l in open(LIST) if l[0] != '#' and l.split()[1] != '0'}   # by the built objects' symbols: which of them define one
    r = subprocess.run(['xargs', 'sh-elf-nm', '-A', '--defined-only'], input='\n'.join(q for q in objs if q.startswith(built + '/obj/')), capture_output=True, text=True).stdout
    here = {l.split(':', 1)[0] for l in r.split('\n') if l and l.split()[-1] in packed}
    for q in objs:
        if q not in here: continue
        u = unit(G, built, q)
        if u is None: lost.append(q)
        else: todo.append(u)
    print('blkgame: %d objects, %d define a listed function, %d without a source found %s' % (len(objs), len(todo), len(lost), lost[:3]), flush=True)
    names = sorted({l.split()[0] for l in open(LIST) if l[0] != '#'}); open(lists['n'], 'w').write(''.join('%s 0 0 0\n' % n for n in names)); bad = []; plain = []
    def one(k):
        i, (path, src, rel, tag, inst, o2, x) = k; defs = ['-DFAMILY_INSTANCE=%d' % inst] if inst is not None else ['-DFAMILY_INSTANCE=-1'] if '/families/' in path else []
        cmd = [a for a in G.unit_input(path, src, rel, tag, D + '/x.o', o2, x, defs, None)[0] if '-fplugin-arg-blkpack-list=' not in a]
        if '-fplugin=' + G.BLKPACK not in cmd: plain.append(rel + tag); return None   # its text has not all words of the name (gamelink.blk_lines): the build compiles it without the plugin too
        for s, l in lists.items():
            c = list(cmd); c[c.index('-o') + 1] = '%s/%s/%d.o' % (D, s, i); c += ['-fplugin-arg-blkpack-list=' + l, '-fplugin-arg-blkpack-calls']
            r = subprocess.run(c, capture_output=True, text=True, cwd=TREE, env=dict(os.environ, TMPDIR=D))
            if r.returncode: bad.append((rel + tag, r.stderr.strip().split('\n')[0][:160])); print('blkgame: not compiled:', *bad[-1], flush=True); return None
        return i
    for s in lists: os.makedirs(D + '/' + s, exist_ok=True)
    with ThreadPoolExecutor(o.jobs) as p: done = [i for i in p.map(one, enumerate(todo)) if i is not None]
    for s, e in (('n', 'open.elf'), ('p', 'new.elf')): B.link(D + '/' + s, ['src/%d.c' % i for i in done], D + '/' + e, True)
    r = subprocess.run(['xargs', 'sh-elf-nm', '--defined-only'], input='\n'.join('%s/p/%d.o' % (D, i) for i in done), capture_output=True, text=True).stdout
    have = {l.split()[-1] for l in r.split('\n') if len(l.split()) == 3 and l.split()[1] in 'tTwW'}   # not the link's stand-ins for what lies outside
    ls = [l for l in open(LIST) if l[0] != '#' and l.split()[0] in have and l.split()[1] != '0']; open(D + '/blocks.txt', 'w').writelines(ls)
    print('blkgame: %d units compiled, %d not, %d the build leaves in GCC\'s order; %d lines of %d functions' % (len(done), len(bad), len(plain), len(ls), len({l.split()[0] for l in ls})), flush=True)


def again():
    sys.path.insert(1, TREE + '/tools'); import gamelink as G
    def load(p):
        d = collections.defaultdict(list)
        for l in open(p):
            if l.strip() and l[0] != '#': d[l.split()[0]].append(l)
        return d
    old, new = load(o.units), load(LIST); by = collections.defaultdict(list); why = collections.defaultdict(set)
    for n in old.keys() | new.keys():
        if sorted(old.get(n, [])) != sorted(new.get(n, [])): i = G.blk_idents(n); by[i[-1]].append((set(i), n))
    for q in dict.fromkeys(open(G.OUT + '/objs.list').read().split()):
        u = unit(G, G.OUT, q) if q.startswith(G.OUT + '/obj/') else None
        if not u: continue
        w = set(re.findall(r'[A-Za-z_]\w*', open(u[1], errors='replace').read()))
        for k in w & by.keys():
            for i, n in by[k]:
                if i <= w: why[n].add(q)
    dear = {n for n in why if len(why[n]) > 300}; rest = set().union(*(v for n, v in why.items() if n not in dear)) if why else set()
    print('blkgame: %d game units with all changed lines; %d with the old lines of %s' % (len(set().union(*why.values())) if why else 0, len(rest), ' '.join(sorted(dear)) or 'none'))
    out = [l for l in open(LIST) if l[0] == '#' or l.split()[0] not in dear] + [l for n in dear for l in old.get(n, [])]
    open(D + '/list.txt', 'w').writelines([l for l in out if l[0] == '#'] + sorted((l for l in out if l[0] != '#'), key=lambda l: l.split()[0]))


def linked():
    n, e = blkcheck.Elf(D + '/new.elf'), blkcheck.Elf(o.elf); c = collections.Counter(); bad = []; at = collections.defaultdict(set); names = collections.defaultdict(set)     # local names occur more than once
    for l in subprocess.run(['sh-elf-nm', D + '/new.elf'], capture_output=True, text=True).stdout.split('\n'):
        if len(l.split()) == 3: names[int(l.split()[0], 16)].add(l.split()[2])
    for l in subprocess.run(['sh-elf-nm', o.elf], capture_output=True, text=True).stdout.split('\n'):
        if len(l.split()) == 3: at[l.split()[2]].add(int(l.split()[0], 16))
    import bisect
    marks = sorted(set(n.at) | {n.rd(p, 4) for p in n.rel}); seen = {}
    def alike(v, w, deep=0):
        """do the addresses v (units) and w (link) mean the same: symbol and distance; without a symbol what lies there, up to the next address that something names"""
        if (v, w) in seen: return seen[v, w]
        seen[v, w] = True; i = bisect.bisect_right(n.sorted, v) - 1; t = n.sorted[i] if i >= 0 else 0
        u = n.name(v)
        if isinstance(u, tuple) and u[0] == 'sym':
            m = names[t]; ok = any(w - (v - t) in at[x] | at['___wrap' + x] | at[x + '__gcc'] for x in m); how = 'symbol and distance'
            if not ok and m <= {'_end', '__end', '_edata'}: ok = None
        else: ok = None
        if ok is None:
            try:
                k = bisect.bisect_right(marks, v); z = max((marks[k] if k < len(marks) else v + 4) - v, 1); z = min(z, 4096, *(h + len(d) - v for h, d, _ in n.img if h <= v < h + len(d))); x, y = n.bytes(v, z), e.bytes(w, z); how = 'bytes there'
                ok = deep < 9 and all(alike(n.rd(v + j, 4), e.rd(w + j, 4), deep + 1) if v + j in n.rel and w + j in e.rel else x[j:j + 4] == y[j:j + 4] for j in range(0, z, 4))
                if not ok:                                               # a string: what follows it in the units' own link is another one
                    y = e.bytes(w, min(4096, len(x))); q = x.find(b'\0'); ok = q > 0 and x[:q + 1] == y[:q + 1] and all(31 < i < 127 or i in (9, 10, 13, 27) or i > 127 for i in x[:q]); how = 'the string there'
                if not ok:                                               # or the last constants of this unit, and behind them another unit's
                    q = next((i for i in range(len(x)) if x[i:i + 1] != y[i:i + 1]), len(x)); ok = any(0 < i <= q and n.bytes(v + i - len(t), len(t)) == t for t in own() for i in range(1, len(t) + 1)); how = 'the bytes of its unit there'
            except blkcheck.Bad: ok = v == w; how = 'number'
        if not deep: c['  constants compared by ' + how] += 1
        seen[v, w] = ok; return ok
    def own():
        """the constant sections of the object that defines the function in hand"""
        r = subprocess.run('sh-elf-nm -A --defined-only %s/p/*.o | grep " [tTwW] %s$"' % (D, l), shell=True, capture_output=True, text=True).stdout.split(':')[0]; o = []
        for x in subprocess.run(['sh-elf-readelf', '-SW', r], capture_output=True, text=True).stdout.split('\n'):
            w = x[7:].split()
            if len(w) > 5 and w[0].startswith('.rodata') and w[1] == 'PROGBITS': o.append(open(r, 'rb').read()[int(w[3], 16):int(w[3], 16) + int(w[4], 16)])
        return o
    def differ(a, b, z):
        k = 0
        while k < z - 1:
            if a + k in n.rel or b + k in e.rel:
                r = n.rel.get(a + k, '.').split()[0]; v = n.rd(a + k, 4); w = e.rd(b + k, 4)
                if r[0] != '.' and r in n.where and w - (v - n.where[r]) in at[r]: c['  constants compared by symbol and distance'] += 1
                elif not alike(v, w): return 'constant %r, linked %r' % (n.const(a + k), e.const(b + k))
                k += 4
            elif n.rd(a + k, 2) != e.rd(b + k, 2): return 'instruction at +%#x' % k
            else: k += 2
    for l in sorted({l.split()[0] for l in open(D + '/blocks.txt')}):
        for a, z in n.fn.get(l, []):
            q = [b for b, y in e.fn.get(l, []) if y == z]; why = [differ(a, b, z) for b in q]
            if not e.fn.get(l): c['not in the link (removed, or one with an equal function)'] += 1
            elif None in why: c['as linked'] += 1
            else: c['NOT AS LINKED'] += 1; bad.append((l, why[0] if why else 'size %d, linked %s' % (z, [y for _, y in e.fn[l]])))
    for k, v in c.items(): print('blkgame: %6d %s' % (v, k))
    for b in bad: print('blkgame: %s: %s' % b)
    sys.exit(bool(bad))


if __name__ == '__main__': again() if o.units else linked() if o.elf else main()
