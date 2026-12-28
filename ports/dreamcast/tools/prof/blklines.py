#!/usr/bin/env python3
"""src/mem/blocks.txt for the native C files without a new trace: what ran in an older trace, carried over by source line.

usage (port root, env.sh sourced; tools/prof/newblocks.sh does it all): blklines.py OLD_COMMIT|SOURCES.tgz OLD.elf PREFIX [PREFIX...] [--tmp DIR] [--share 0.25] [--only FILE,FILE] [--check] [--old-vars VARS] [--also FOLDER]...
       blklines.py --pack LIST [--tmp DIR]: DIR/new.elf again, with this list
OLD.elf + PREFIX.trc: a cache simulator trace (docs/SH4_PERF.md) of a build of OLD_COMMIT.  Each src/*.c whose functions run in it is compiled as
OLD_COMMIT had it, with its flags of then (--old-vars NOSTATS=: a build with statistics; the default is a release build): same sizes as in OLD.elf, so an address of the trace is a line and column of the source.  The present file is compiled with
the block list open (blkpack.cc), and each of its blocks gets the share of the calls that ran its lines (the median of its instructions; new lines count
as run).  The lines of those functions in blocks.txt are replaced; game functions keep theirs.  The objects are linked by themselves, order as GCC
made it (DIR/open.elf) and, with --pack, packed (DIR/new.elf), for blkcheck.py.  --check: the present sources are OLD_COMMIT's; prints how well the lines repeat the trace.
--also FOLDER: another build's traces, with its sym.elf and SOURCE (newblocks.sh); a block gets the larger of its shares.
OLD_COMMIT's objects stay in DIR/o for the next run (another commit or elf: another DIR).
Only the layout depends on all this: a wrong guess costs time, never correctness."""
import argparse, bisect, collections, difflib, hashlib, json, os, pickle, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import blkalign, blocks
PORT = blocks.PORT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '../..'))
ap = argparse.ArgumentParser(usage=__doc__); ap.add_argument('old', nargs='?'); ap.add_argument('elf', nargs='?'); ap.add_argument('runs', nargs='*'); ap.add_argument('--pack', default=''); ap.add_argument('--tmp', default='/dev/shm/blklines')
ap.add_argument('--share', type=float, default=0.25); ap.add_argument('--only', default=''); ap.add_argument('--check', action='store_true'); ap.add_argument('--jobs', type=int, default=2)
ap.add_argument('--also', action='append', default=[]); ap.add_argument('--weight', default='', help='TEXT=N,..: calls of the traces with TEXT in their name count N times'); ap.add_argument('--old-vars', default='NOSTATS=1', help='make variables OLD.elf was built with')
o = ap.parse_args(); T = o.tmp; os.makedirs(T, exist_ok=True)


def run(c, **k): return subprocess.run(c, shell=isinstance(c, str), capture_output=True, text=True, **k)


def calls(elf, runs):
    """counted once and kept in the --tmp folder: a minute or more a trace"""
    k = hashlib.sha1(repr([o.weight] + [(os.path.basename(f), os.path.getsize(f), int(os.path.getmtime(f))) for f in [elf] + [r + '.trc' for r in runs]]).encode()).hexdigest()[:16]; f = '%s/calls.%s.pickle' % (o.tmp, k)
    if not os.path.exists(f):
        r = count(elf, runs)
        with open(f + '.new', 'wb') as h: pickle.dump(r, h)
        os.replace(f + '.new', f)
    return pickle.load(open(f, 'rb'))


def count(elf, runs):
    """trace -> {old function: (entries, {offset: calls that ran the instruction there})}; statics of one name by address"""
    F = blocks.functions(elf); A = [f[0] for f in F]; ent = collections.Counter(); ran = collections.Counter()
    for r in runs:
        k_ = max([int(x.split('=')[1]) for x in o.weight.split(',') if x and x.split('=')[0] in os.path.basename(r)] or [1])
        t = np.fromfile(r + '.trc', np.uint32); t = t[:len(t) & ~1].reshape(-1, 2).tolist(); u = set(map(tuple, t)); lead = collections.defaultdict(set); own = {}
        for a, n in u:
            i = bisect.bisect_right(A, a) - 1
            if i < 0 or a >= A[i] + F[i][1]: continue
            own[a, n] = i; lead[i].add(a); lead[i].add(a + n)
        cut = {}
        for (a, n), i in own.items():
            L = lead[i] if isinstance(lead[i], list) else lead.__setitem__(i, sorted(lead[i])) or lead[i]
            k = bisect.bisect_left(L, a); p = []
            while k < len(L) and L[k] < a + n: p.append((L[k], L[k + 1] if k + 1 < len(L) else a + n)); k += 1
            cut[a, n] = i, p
        inv = collections.Counter(); last = {}; cnt = collections.Counter()
        for a, n in t:
            c = cut.get((a, n))
            if c is None: continue
            i, p = c
            if a == A[i]: inv[i] += 1
            for q in p:
                if last.get(q[0]) != inv[i]: last[q[0]] = inv[i]; cnt[i, q] += 1
        for i, c in inv.items(): ent[i] += c * k_
        for (i, (x, y)), c in cnt.items():
            for z in range(x, y, 2): ran[i, z - A[i]] += c * k_
    out = collections.defaultdict(list)
    for i, c in ent.items(): out[F[i][2]].append((F[i][1], c, {}))
    at = {i: out[F[i][2]][[j for j in ent if F[j][2] == F[i][2]].index(i)] for i in ent}
    for (i, z), c in ran.items():
        if i in at: at[i][2][z] = c
    return out


def linetab(elf):
    """sorted [(address, file, line, column)] from .debug_line"""
    r = []; files = []; a = ln = 0; col = 0; f = 1; v5 = False
    for l in run(['sh-elf-objdump', '--dwarf=rawline', elf]).stdout.splitlines():
        l = l.strip()
        m = re.match(r'(\d+)\t(\d+)\t(?:\(indirect line string, offset: 0x[0-9a-f]+\): )?(\S+)$', l) or re.match(r'(\d+)\t(\d+)\t.*?(\S+)$', l)
        if m: files.append((int(m[1]), m[3])); continue
        if l.startswith('The File Name Table'): files = []; continue
        m = re.match(r'\[0x[0-9a-f]+\]\s+(.*)', l)
        if not m: continue
        l = m[1]
        def put(): r.append((a, dict(files).get(f, '?'), ln, col))
        if l.startswith('Extended opcode'):
            if 'End of Sequence' in l: r.append((a, None, 0, 0)); a = 0; ln = 1; col = 0; f = 1
            else:
                m = re.search(r'set Address to 0x([0-9a-f]+)', l)
                if m: a = int(m[1], 16)
        elif l.startswith('Special opcode'):
            m = re.search(r'to 0x([0-9a-f]+).*Line by -?\d+ to (\d+)', l); a = int(m[1], 16); ln = int(m[2]); put()
        elif l.startswith('Copy'): put()
        elif l.startswith('Advance Line'): ln = int(re.search(r'to (\d+)', l)[1])
        elif l.startswith('Advance PC') or l.startswith('Advance') and 'to 0x' in l: a = int(re.search(r'to 0x([0-9a-f]+)', l)[1], 16)
        elif l.startswith('Set File Name'): f = int(re.search(r'entry (\d+)', l)[1])
        elif l.startswith('Set column'): col = int(re.search(r'to (\d+)', l)[1])
    e = collections.OrderedDict()
    for x in sorted(r, key=lambda x: (x[0], x[1] is not None)): e[x[0]] = x      # of several at one address the last
    return list(e.values())


def commands(tree, var='NOSTATS=1'):
    """{src/FILE.c: compile command without output}, from the tree's Makefile"""
    c = sorted(f for d in os.listdir(tree + '/src') if os.path.isdir(tree + '/src/' + d) for f in [d + '/' + x for x in os.listdir(tree + '/src/' + d) if x.endswith('.c')])
    var = var.replace('NOSTATS=0', 'NOSTATS=')                  # (the Makefile takes any word for yes)
    r = run(['make', '-n', '-k', '-B'] + var.split() + ['build/obj/%s.o' % f[:-2] for f in c], cwd=tree).stdout; k = {}
    for l in r.splitlines():
        m = re.match(r'(kos-cc .*) -c (src/\S+\.c) ', l)
        if m: k[m[2]] = re.sub(r' -MMD| -fplugin\S*', '', m[1])
    return k


def compile_all(tree, cmd, files, d, extra='', keep=False):
    os.makedirs(d, exist_ok=True)
    def one(f):
        if keep and os.path.exists('%s/%s.o' % (d, f[4:-2].replace('/', '_'))): return None
        x = run('%s -w -g %s -c %s -o %s/%s.o' % (cmd[f], extra, f, d, f[4:-2].replace('/', '_')), cwd=tree, env=dict(os.environ, TMPDIR=T))
        return None if not x.returncode else f + ': ' + x.stderr.strip().split('\n')[0]
    with ThreadPoolExecutor(o.jobs) as p: bad = [x for x in p.map(one, files) if x]
    for b in bad: print('blklines:', b)
    return {f for f in files if not any(b.startswith(f + ':') for b in bad)}


def link(d, files, out, stubs=False):
    """stubs: every symbol from outside is a function of its own, 256 bytes from the next, and calls something (blkcheck.py tells one callee from another,
    knows nothing of what it reads or returns; a bare rts it would take for an empty function and leave out)"""
    ob = ['%s/%s.o' % (d, f[4:-2].replace('/', '_')) for f in files]
    if stubs:
        have = set(); want = set()
        for l in run(['sh-elf-nm'] + ob).stdout.splitlines():
            p = l.split()
            if len(p) == 3 and p[1] not in 'Uw': have.add(p[2])
            elif len(p) == 2 and p[0] in 'Uw': want.add(p[1])
        open(d + '/stubs.s', 'w').write('\t.text\n' + ''.join('\t.balign 256\n\t.global %s\n\t.type %s, @function\n%s:\tjsr @r0\n\tnop\n\trts\n\tnop\n\t.size %s, 8\n' % (n, n, n, n) for n in sorted(want - have)))
        x = run(['sh-elf-as', '-little', '-o', d + '/stubs.o', d + '/stubs.s'])
        if x.returncode: sys.exit('blklines: ' + x.stderr[-600:])
        ob.append(d + '/stubs.o')
    if os.path.exists(out): os.remove(out)
    x = run(['sh-elf-ld', '-EL', '--unresolved-symbols=ignore-all', '--allow-multiple-definition', '-e', '0', '-Ttext', '0x8c100000', '-o', out] + ob)
    if not os.path.exists(out): sys.exit('blklines: ' + x.stderr[-600:])


def plugin(tree=PORT, name='blkpack'):
    """a tree's own plugin (what it does to constants decides the sizes), compiled here: build/blkpack.so can be older than its source (a tree from an archive has the times of the commits)"""
    os.makedirs(T + '/' + name, exist_ok=True); pl = T + '/' + name + '/blkpack.so'; subprocess.run('g++ -shared -fPIC -fno-rtti -O2 -I$(sh-elf-g++ -print-file-name=plugin)/include -I$HOME/src/gmpdev/root/usr/include/x86_64-linux-gnu -I$HOME/src/gmpdev/root/usr/include -o %s %s/tools/gccplugin/blkpack.cc' % (pl, tree), shell=True, check=True)
    return pl


def pack(l, pl):
    fn = json.load(open(T + '/files.json')); compile_all(PORT, commands(PORT), fn, T + '/p', ' -fplugin=%s -fplugin-arg-blkpack-calls -fplugin-arg-blkpack-list=%s' % (pl, os.path.abspath(l))); link(T + '/p', fn, T + '/new.elf', True)


def near(tab):
    A = [x[0] for x in tab]
    def at(a):
        i = bisect.bisect_right(A, a) - 1
        return tab[i][1:] if i >= 0 and tab[i][1] else None
    return at


def lines_run(src, elf, runs, old_vars, cn, T):
    """what ran in the traces of one old build, by source line -> (function: calls, counts by line, entries, files, line numbers now -> then)"""
    ran = calls(elf, runs); old = T + '/oldsrc'; os.makedirs(old, exist_ok=True)
    if not os.path.exists(old + '/Makefile'):
        if os.path.isfile(src): subprocess.run(['tar', '-xzf', os.path.abspath(src), '-C', old], check=True)
        else:
            subprocess.run('git archive %s Makefile src third_party tools | tar -x -C %s' % (src, old), shell=True, check=True, cwd=PORT)
    co = commands(old, old_vars); text = {}
    names = {n.lstrip('_') for n in ran}
    def uses(t, f):
        s = open(t + '/' + f, errors='replace').read(); text[t, f] = s
        w = set(re.findall(r'[A-Za-z_]\w*', s)); return sum(1 for n in names if n.split('.')[0] in w)
    only = set(o.only.split(',')) - {''}
    fo = [f for f in co if (not only or os.path.basename(f) in only) and uses(old, f) >= 1]
    po = plugin(old, os.path.relpath(T, o.tmp) + '/blkold' if T != o.tmp else 'blkold') if os.path.exists(old + '/tools/gccplugin/blkpack.cc') else plugin()
    print('blklines: %d old files' % len(fo), flush=True)
    lo = old + '/src/mem/blocks.txt'   # (the traced build had the blocks of its own list behind the others)
    fo = sorted(compile_all(old, co, fo, T + '/o', ' -fplugin=%s -fplugin-arg-blkpack-list=%s' % (po, lo) if os.path.exists(lo) else '', keep=True))
    # keys: (file, line, column) with the outer function, and without
    C = {}; E = {}; seen = set(); size = [0, 0, 0]; oc = blkalign.Code(elf)
    for f in fo:
        e = T + '/one.elf'; link(T + '/o', [f], e); at = near(linetab(e)); ec = blkalign.Code(e)
        for a, z, n in blocks.functions(e):
            c = [x for x in ran.get(n, []) if x[0] == z]
            if n in ran and not c:                      # litpack took its constants away: the same instructions, other offsets
                if len(ran[n]) != 1 or len(oc.at[n]) != 1: size[1] += 1; continue
                x = oc.tokens(oc.at[n][0], [(0, 0)]); y = ec.tokens(a, [(0, 0)]); m = blkalign.align(x, y); w = ran[n][0]
                if sum(i is not None for i in m) < 0.7 * len(m): size[1] += 1; continue
                size[2] += 1; c = [(z, w[1], {**dict.fromkeys(range(0, z, 2)), **{y[j][2]: w[2].get(x[i][2], 0) for j, i in enumerate(m) if i is not None}})]
            if not c: c = [(z, 0, {})]
            else: size[0] += 1
            for x in range(0, z, 2):
                k = at(a + x)
                if not k: continue
                v = c[0][2].get(x, 0); fl = os.path.basename(k[0])
                if v is None: continue
                for q in ((n.split('.')[0], fl, k[1], k[2]), (n.split('.')[0], fl, k[1]), (fl, k[1], k[2]), (fl, k[1])): C[q] = max(C.get(q, 0), v)
            if c[0][1]: E[n.split('.')[0]] = max(E.get(n.split('.')[0], 0), c[0][1]); seen.add(f)
        os.remove(e)
    print('blklines: %d functions of the trace at their old size, %d not, %d more found again' % tuple(size), flush=True)
    # line numbers now -> then, per file name
    back = {}
    for d in ('src/platform', 'src/pvr', 'src/mem', 'src/aica', 'src/dma', 'src'):
        if not os.path.isdir(PORT + '/' + d): continue
        for b in os.listdir(PORT + '/' + d):
            if b.endswith(('.c', '.h')) and os.path.isfile(PORT + '/' + d + '/' + b) and os.path.isfile(old + '/' + d + '/' + b):
                x = open(old + '/' + d + '/' + b, errors='replace').read().split('\n'); y = open(PORT + '/' + d + '/' + b, errors='replace').read().split('\n')
                if x == y: continue
                m = {}
                for i, j, n in difflib.SequenceMatcher(None, x, y, autojunk=False).get_matching_blocks() if len(x) * len(y) < 6e7 else (): m.update((j + q + 1, i + q + 1) for q in range(n))
                back[b] = m
    new = {f for f in cn if f not in co and uses(PORT, f) >= 2}
    return ran, C, E, seen | new, back


def main():
    if o.pack: return pack(o.pack, plugin())
    only = set(o.only.split(',')) - {''}; cn = commands(PORT); fn = [f for f in cn if not only or os.path.basename(f) in only]; pl = plugin()
    sets = [lines_run(o.old, o.elf, o.runs, o.old_vars, cn, T)]
    for i, d in enumerate(o.also):
        q = open(d + '/SOURCE').read().split('\n'); src = q[0].strip(); src = d + '/' + src if src.endswith('.tgz') and not os.path.exists(src) else src; t = '%s/also%d' % (T, i); os.makedirs(t, exist_ok=True)
        print('blklines: and', d, flush=True); sets.append(lines_run(src, d + '/sym.elf', sorted(d + '/' + x[:-4] for x in os.listdir(d) if x.endswith('.trc')), q[1].strip() if len(q) > 1 else '', cn, t))
    ran = sets[0][0]; seen = set().union(*(x[3] for x in sets))
    # present files: those with old ones that ran, or that share a function name with them
    fn = sorted(f for f in fn if f in seen)
    lst = T + '/open.txt'
    # every name of a present object is open: a first compile gives them
    ok = compile_all(PORT, cn, fn, T + '/n', '-g0'); fn = [f for f in fn if f in ok]; N = set()
    for f in fn: N.update(p[2] for p in (l.split() for l in run(['sh-elf-nm', '%s/n/%s.o' % (T, f[4:-2].replace('/', '_'))]).stdout.splitlines()) if len(p) == 3 and p[1] in 'tTwW')
    N = sorted({re.sub(r'\.(part|constprop|isra|cold)\..*', '', n) for n in N} | N)
    open(lst, 'w').write('\n'.join('%s 0 0 0' % n for n in N) + '\n')
    plug = ' -fplugin=%s -fplugin-arg-blkpack-calls -fplugin-arg-blkpack-list=' % pl
    compile_all(PORT, cn, fn, T + '/n', plug + lst); link(T + '/n', fn, T + '/open.elf', True)
    print('blklines: %d present files' % len(fn), flush=True)
    tab = linetab(T + '/open.elf'); at = near(tab); fs = {a: z for a, z, _ in blocks.functions(T + '/open.elf')}; lines = []; stat = collections.Counter(); err = collections.Counter()
    for fnc, crc, n, name, bl in blocks.records(T + '/open.elf'):
        if fnc not in fs: continue
        base = name.split('.')[0]; ends = [x for x, _ in bl[1:]] + [fs[fnc]]; sh = None
        for _, C, E, _, back in sets:
            v = []
            for (x, b), y in zip(bl, ends):
                w = []
                for a in range(fnc + x, fnc + y, 2):
                    k = at(a)
                    if not k: continue
                    fl = os.path.basename(k[0]); m = back.get(fl); l = k[1] if m is None else m.get(k[1])
                    if l is None: w.append(None); continue
                    for q in ((base, fl, l, k[2]), (base, fl, l), (fl, l, k[2]), (fl, l)):
                        if q in C: w.append(C[q]); break
                    else: w.append(None)
                v.append(w)
            known = [c for w in v for c in w if c is not None]
            e = E.get(base) or max(known or [0])
            if not e or e < 4: continue
            prev = None; one = []
            for w in v:
                k = sorted(c for c in w if c is not None); prev = prev if not w else None if len(k) * 2 < len(w) else k[len(k) // 2] / e      # None: lines that build did not have
                one.append(prev)
            sh = [(p,) for p in one] if sh is None else [p + (q,) for p, q in zip(sh, one)]
        if sh is None: continue
        sh = [max((s for s in p if s is not None), default=1.0) for p in sh]
        m1 = m2 = 0
        for (x, b), s in zip(bl, sh):
            if b >= n: continue
            if s > 0: m1 |= 1 << b
            if 0 < s < o.share: m2 |= 1 << b
        if o.check:
            c = [q for q in ran.get(name, []) if q[0] == fs[fnc]]
            if c and c[0][1] >= 4:
                for (x, b), y, s in zip(bl, ends, sh):
                    t = max([c[0][2].get(q, 0) for q in range(x, y, 2)] or [0]) / c[0][1]; cl = lambda z: 'never' if not z else 'few' if z < o.share else 'often'
                    err[cl(t) + ' -> ' + cl(s)] += y - x
        stat['functions'] += 1; stat['bytes'] += fs[fnc]; stat['often'] += sum(y - x for (x, b), y, s in zip(bl, ends, sh) if s >= o.share); stat['few'] += sum(y - x for (x, b), y, s in zip(bl, ends, sh) if 0 < s < o.share)
        lines.append('%s %d %08x %x' % (name, n, crc, m1) + (' %x' % m2 if m2 else ''))
    print('blklines:', dict(stat))
    if o.check: print('blklines: bytes, trace -> by lines:', dict(err))
    p = PORT + '/src/mem/blocks.txt'; have = [l.rstrip('\n') for l in open(p) if l[0] != '#']; mine = set(N)
    keep = [l for l in have if l.split()[0] not in mine]; new = sorted(set(keep) | set(lines))
    print('blklines: %d lines of native functions replaced by %d, %d others stay' % (len(have) - len(keep), len(set(lines)), len(keep)))
    out = T + '/blocks.txt'; open(out, 'w').write(blocks.HEAD + '\n'.join(new) + '\n')
    json.dump(fn, open(T + '/files.json', 'w')); print('blklines: list in %s; for the check: blklines.py --pack LIST, blkcheck.py %s/new.elf %s/open.elf LIST' % (out, T, T))


if __name__ == '__main__': main()
