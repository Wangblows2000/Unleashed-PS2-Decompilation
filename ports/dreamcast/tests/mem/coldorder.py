#!/usr/bin/env python3
"""Co-access ordering of .cold (docs/MEMORY_FIT.md): pack each phase's working set into the fewest 64 KiB cold pages.

usage: coldorder.py make PHASES.tsv OUT_ORDER.txt [--hot HOT.txt ...] [--core N]
       coldorder.py report OBJS_LIST HOT.txt PINNED.txt PHASES.tsv [--order ORDER.txt] [--cache X.pkl]
PHASES.tsv: "phase<TAB>file[<TAB>weight-column]" per line; files hold one function name per line (hot.txt format), or
tracehot.py --seen TSV (header '#', name in the last column, windows in column 0). Phases: stage-gameplay phases
(any name starting with 'st_') and non-stage phases (everything else, e.g. title, save).
make: every function in some phase file that is not in --hot gets a signature (the set of stage phases using it);
functions used by several stage phases come first (all stages, then pairs in the order of the phase list), then
single-stage functions, then functions of non-stage phases only. Inside a cluster: windows seen (hotter first), then
name. The order file is one name per line; coldsplit.py --order places the objects defining those names first, in
that order, in .cold; the rest keep the objs.list order.
report: static page count of every phase under the layout of the given order (objects sized by sh-elf-nm -S, 64 KiB
pages from the start of .cold), against the order-less layout."""
import sys, os, itertools, pickle, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

def read_phase(path):
    names = collections.OrderedDict()
    for l in open(path):
        l = l.rstrip('\n')
        if not l.strip() or l.startswith('#'): continue
        c = l.split('\t')
        if len(c) >= 5 and c[0].isdigit():   # tracehot --seen row: windows trace samples size cold name
            names[c[-1]] = max(names.get(c[-1], 0), int(c[0]))
        else:
            names.setdefault(l.strip(), 1)
    return names

def read_phases(tsv):
    ph = collections.OrderedDict()
    base = os.path.dirname(os.path.abspath(tsv))
    for l in open(tsv):
        if not l.strip() or l.startswith('#'): continue
        c = l.rstrip('\n').split('\t')
        d = ph.setdefault(c[0], collections.OrderedDict())
        for n, w in read_phase(c[1] if os.path.isabs(c[1]) else os.path.join(base, c[1])).items(): d[n] = max(d.get(n, 0), w)
    return ph

CORE = 4

def make(a):
    global CORE
    hot = set()
    if '--core' in a:
        i = a.index('--core'); CORE = int(a[i + 1]); del a[i:i + 2]
    while '--hot' in a:
        i = a.index('--hot'); hot |= {l.strip() for l in open(a[i + 1]) if l.strip()}; del a[i:i + 2]
    tsv, out = a
    ph = read_phases(tsv)
    stages = [p for p in ph if p.startswith('st_')]
    others = [p for p in ph if p not in stages]
    sig, weight = {}, collections.Counter()
    for p in ph:
        for n, w in ph[p].items():
            if n in hot: continue
            sig.setdefault(n, set()).add(p); weight[n] += w
    # cluster key: number of stage phases (descending), then the stage-phase signature in phase-list order
    def key(n):
        s = sig[n]; st = [p for p in stages if p in s]
        # tier 0: core (heat >= CORE in some stage phase: windows seen / fault count), 1: other stage code, 2: the rest
        if st:
            heat = max(ph[p].get(n, 0) for p in st)
            return (0 if heat >= CORE else 1, -len(st), [stages.index(p) for p in st], -weight[n], n)
        return (2, others.index(min(s, key=others.index)), [], -weight[n], n)
    order = sorted(sig, key=key)
    open(out, 'w').write(''.join(n + '\n' for n in order))
    print('coldorder: %d names (%d stage, %d other) -> %s' % (len(order), sum(1 for n in order if any(p in sig[n] for p in stages)),
          sum(1 for n in order if not any(p in sig[n] for p in stages)), out))

def report(a):
    import coldsplit
    order = None
    if '--order' in a:
        i = a.index('--order'); order = [l.strip() for l in open(a[i + 1]) if l.strip()]; del a[i:i + 2]
    cache = None
    if '--cache' in a:
        i = a.index('--cache'); cache = a[i + 1]; del a[i:i + 2]
    if '--core' in a:
        global CORE
        i = a.index('--core'); CORE = int(a[i + 1]); del a[i:i + 2]
    objs, hot_txt, pinned, tsv = a
    hot = {l.strip() for l in open(hot_txt) if l.strip()} | {l.strip() for l in open(pinned) if l.strip()}
    files = [f for f in open(objs).read().split() if f.endswith('.o')]
    if cache and os.path.exists(cache): defs = pickle.load(open(cache, 'rb'))
    else:
        defs = coldsplit.nm_defs(files)
        if cache: pickle.dump(defs, open(cache, 'wb'))
    cold = [f for f in files if defs.get(f) and not any(n in hot for n, _ in defs[f])]
    ph = read_phases(tsv)
    def layout(ordered):
        fl = list(cold)
        if ordered:
            rank = {n: i for i, n in enumerate(ordered)}
            fl.sort(key=lambda f: min((rank[n] for n, _ in defs[f] if n in rank), default=1 << 30))
        pos, fn = 0, {}
        for f in fl:
            pos = (pos + 3) & ~3
            for n, s in defs[f]: fn[n] = pos
            pos += sum(s for _, s in defs[f])
        return fn, pos
    print('cold objects %d' % len(cold))
    for tag, o in (('objs.list order', None), ('co-access order', order)):
        if tag != 'objs.list order' and o is None: continue
        fn, tot = layout(o)
        print('%s: cold %d KiB (%d pages)' % (tag, tot // 1024, (tot + 65535) // 65536))
        for p, names in ph.items():
            pages = {fn[n] >> 16 for n in names if n in fn}
            by = sum(s for f in cold for n, s in defs[f] if n in names)
            core = {fn[n] >> 16 for n, w in names.items() if n in fn and w >= CORE}
            cb = sum(s for f in cold for n, s in defs[f] if names.get(n, 0) >= CORE)
            print('  %-8s all: %4d fns %5d KiB -> %3d pages | core(>=%d): %4d KiB -> %3d pages' % (p, sum(1 for n in names if n in fn), by // 1024, len(pages), CORE, cb // 1024, len(core)))

if __name__ == '__main__':
    {'make': make, 'report': report}[sys.argv[1]](sys.argv[2:])
#!/usr/bin/env python3
"""Co-access ordering of .cold (docs/MEMORY_FIT.md): pack each phase's working set into the fewest 64 KiB cold pages.

usage: coldorder.py make PHASES.tsv OUT_ORDER.txt [--hot HOT.txt ...]
       coldorder.py report OBJS_LIST HOT.txt PINNED.txt PHASES.tsv [--order ORDER.txt] [--cache X.pkl]
PHASES.tsv: "phase<TAB>file[<TAB>weight-column]" per line; files hold one function name per line (hot.txt format), or
tracehot.py --seen TSV (header '#', name in the last column, windows in column 0). Phases: stage-gameplay phases
(any name starting with 'st_') and non-stage phases (everything else, e.g. title, save).
make: every function in some phase file that is not in --hot gets a signature (the set of stage phases using it);
functions used by several stage phases come first (all stages, then pairs in the order of the phase list), then
single-stage functions, then functions of non-stage phases only. Inside a cluster: windows seen (hotter first), then
name. The order file is one name per line; coldsplit.py --order places the objects defining those names first, in
that order, in .cold; the rest keep the objs.list order.
report: static page count of every phase under the layout of the given order (objects sized by sh-elf-nm -S, 64 KiB
pages from the start of .cold), against the order-less layout."""
import sys, os, itertools, pickle, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

def read_phase(path):
    names = collections.OrderedDict()
    for l in open(path):
        l = l.rstrip('\n')
        if not l.strip() or l.startswith('#'): continue
        c = l.split('\t')
        if len(c) >= 5 and c[0].isdigit():   # tracehot --seen row: windows trace samples size cold name
            names[c[-1]] = max(names.get(c[-1], 0), int(c[0]))
        else:
            names.setdefault(l.strip(), 1)
    return names

def read_phases(tsv):
    ph = collections.OrderedDict()
    base = os.path.dirname(os.path.abspath(tsv))
    for l in open(tsv):
        if not l.strip() or l.startswith('#'): continue
        c = l.rstrip('\n').split('\t')
        d = ph.setdefault(c[0], collections.OrderedDict())
        for n, w in read_phase(c[1] if os.path.isabs(c[1]) else os.path.join(base, c[1])).items(): d[n] = max(d.get(n, 0), w)
    return ph

def make(a):
    hot = set()
    while '--hot' in a:
        i = a.index('--hot'); hot |= {l.strip() for l in open(a[i + 1]) if l.strip()}; del a[i:i + 2]
    tsv, out = a
    ph = read_phases(tsv)
    stages = [p for p in ph if p.startswith('st_')]
    others = [p for p in ph if p not in stages]
    sig, weight = {}, collections.Counter()
    for p in ph:
        for n, w in ph[p].items():
            if n in hot: continue
            sig.setdefault(n, set()).add(p); weight[n] += w
    # cluster key: number of stage phases (descending), then the stage-phase signature in phase-list order
    def key(n):
        s = sig[n]; st = [p for p in stages if p in s]
        if st: return (0, -len(st), [stages.index(p) for p in st], -weight[n], n)
        return (1, others.index(min(s, key=others.index)), [], -weight[n], n)
    order = sorted(sig, key=key)
    open(out, 'w').write(''.join(n + '\n' for n in order))
    print('coldorder: %d names (%d stage, %d other) -> %s' % (len(order), sum(1 for n in order if any(p in sig[n] for p in stages)),
          sum(1 for n in order if not any(p in sig[n] for p in stages)), out))

def report(a):
    import coldsplit
    order = None
    if '--order' in a:
        i = a.index('--order'); order = [l.strip() for l in open(a[i + 1]) if l.strip()]; del a[i:i + 2]
    cache = None
    if '--cache' in a:
        i = a.index('--cache'); cache = a[i + 1]; del a[i:i + 2]
    objs, hot_txt, pinned, tsv = a
    hot = {l.strip() for l in open(hot_txt) if l.strip()} | {l.strip() for l in open(pinned) if l.strip()}
    files = [f for f in open(objs).read().split() if f.endswith('.o')]
    if cache and os.path.exists(cache): defs = pickle.load(open(cache, 'rb'))
    else:
        defs = coldsplit.nm_defs(files)
        if cache: pickle.dump(defs, open(cache, 'wb'))
    cold = [f for f in files if defs.get(f) and not any(n in hot for n, _ in defs[f])]
    ph = read_phases(tsv)
    def layout(ordered):
        fl = list(cold)
        if ordered:
            rank = {n: i for i, n in enumerate(ordered)}
            fl.sort(key=lambda f: min((rank[n] for n, _ in defs[f] if n in rank), default=1 << 30))
        pos, fn = 0, {}
        for f in fl:
            pos = (pos + 3) & ~3
            for n, s in defs[f]: fn[n] = pos
            pos += sum(s for _, s in defs[f])
        return fn, pos
    print('cold objects %d' % len(cold))
    for tag, o in (('objs.list order', None), ('co-access order', order)):
        if tag != 'objs.list order' and o is None: continue
        fn, tot = layout(o)
        print('%s: cold %d KiB (%d pages)' % (tag, tot // 1024, (tot + 65535) // 65536))
        for p, names in ph.items():
            pages = {fn[n] >> 16 for n in names if n in fn}
            by = sum(s for f in cold for n, s in defs[f] if n in names)
            print('  %-12s %4d cold fns %5d KiB -> %2d pages' % (p, sum(1 for n in names if n in fn), by // 1024, len(pages)))

if __name__ == '__main__':
    {'make': make, 'report': report}[sys.argv[1]](sys.argv[2:])
