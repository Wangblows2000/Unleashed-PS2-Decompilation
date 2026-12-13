#!/usr/bin/env python3
"""RAM plan for the native texture leaves: choose the T8 SVRs that take their VQ form below the class gate, so that no
stored AFS entry is larger in RAM than its PS2 original (written before the AFS stage, read by afs_plugin.py).

usage: ram_plan.py ASSETS --plugin pvrtex/afs_plugin.py [--plugin buttons/afs_plugin.py] [--jobs N]
                   [--floor ui=26,world=24,chr=24,fx=24] [--out PLAN.tsv]
Default --out: PVRTEX_OUT/ram_plan.tsv (+ ram_plan.txt, the report). Same plugin chain as the AFS stage.

RAM the game spends per entry (decomp): func_000D6690 allocates the whole inflated entry; func_000D1D70
(TextureArchiveData, pattern '*.?vr') copies the .svr leaves of a package into one block of 8 + 40 n + the leaves'
32-aligned sizes. Scopes checked: every stored entry (rebuilt size vs PS2 size) and every container of it (sum of
32-aligned .svr leaf sizes directly in it, which bounds any package the game builds from it).

Unplanned sizes: build_dc_afs.rebuild with the plugins loaded under PVRTEX_PLAN='' (gates only; leaf cache shared
with the AFS stage's unplanned tag; the palette plan t4_plan.tsv applies). Candidates: T8 SVRs and T4 SVRs baked by
the palette plan (.svr leaves and the SVRs of .nep leaves) of at least 64x64 (the VQ minimum), not class 'btn', whose VQ form is smaller than the stored form. Greedy over the scopes still
larger than PS2: best PSNR first, down to the class floor; a SVR is forced everywhere it occurs. The scopes containing
a forced SVR are rebuilt with the plan for the exact result. Whatever stays larger (PAL4 leaves: ~128 B record /
stub overhead per leaf, no T8 in the scope) is listed in the report for the lead: per entry the inflated delta, the
largest container .svr-sum delta (svr_sum_delta; the summary adds these per entry), the .svr leaves that grew and the
T8 SVRs whose VQ form is smaller but below the class floor (t8_below_floor).
"""
import csv, hashlib, importlib.util, os, re, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..'))
os.environ['PVRTEX_PLAN'] = ''           # the plugins must measure the unplanned forms
import build_dc_afs as B  # noqa: E402
CONVERTERS = B.CONVERTERS                # buttons/afs_plugin.py chains through __main__.CONVERTERS
PT = None                                # pvrtex plugin module
FLOOR = {'ui': 26.0, 'world': 24.0, 'chr': 24.0, 'fx': 24.0}
def a32(n): return (n + 31) & ~31

def load_plugins(a):
    global PT
    for i, x in enumerate(a):
        if x == '--plugin':
            spec = importlib.util.spec_from_file_location('afs_plugin_%d' % i, a[i + 1])
            m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
            CONVERTERS.update(m.CONVERTERS)
            if hasattr(m, 'conv_nep'): PT = m
    if PT is None: sys.exit('ram_plan: the pvrtex afs_plugin.py must be one of the --plugin files')

def walk(buf, path=()):
    """(path, name, ext, bytes) of every leaf of a 'one.' container tree"""
    for raw, off, size in B.parse_one(buf) or ():
        sub = buf[off:off + size]; name = raw.split(b'\0')[0].decode('ascii', 'replace')
        if B.parse_one(sub) is not None: yield from walk(sub, path + (name,)); continue
        yield path, name, os.path.splitext(name.lower())[1] or '(none)', sub

def t8_big(b):
    """(w, h) of a VQ candidate SVR: T8, or T4 baked by the palette plan (t4_plan.py, FORCE_T4BAKE), >= 64x64"""
    try:
        pf, df, w, h, o, ln = PT.pvrtex.svr.header(b)
    except PT.pvrtex.VQEncodeError:
        raise
    except Exception:
        return None
    if w * h < 4096: return None
    if df in (0x6A, 0x6B, 0x6C, 0x6D): return w, h
    if df in (0x66, 0x67, 0x68, 0x69) and PT.pvrtex.FORCE_T4BAKE and hashlib.sha1(b).hexdigest() in PT.pvrtex.FORCE_T4BAKE:
        return w, h
    return None

def vq_psnr(notes):
    m = [re.match(r'.*: vq ([\d.]+) dB$', x) for x in notes]
    return next((float(x.group(1)) for x in m if x), None)

def forced(kind, b, sha, cache):
    """(forced leaf length, psnr) of leaf b with SVR sha forced to VQ (cached by leaf + SVR + converter tag)"""
    cp = os.path.join(cache, hashlib.sha1(b).hexdigest()[:2], hashlib.sha1(b).hexdigest() + '.' + sha)
    if os.path.exists(cp):
        n, p = open(cp).read().split(); return int(n), (None if p == '-' else float(p))
    pv = PT.pvrtex; pv.FORCE_VQ = frozenset([sha])
    try:
        if kind == '.svr':
            o = pv.svr.header(b)[4]
            r = pv.native_block(b, PT.VQ, -1.0, o + 16, t4_bake=sha in pv.FORCE_T4BAKE); n, p = o + 16 + len(r[2]), vq_psnr(r[5])
        else:
            n = len(pv.leaf_nep(b, PT.VQ, 'fx') or b)
            d = [b[q + hs:q + hs + ds] for q, t, hs, ds, ts in (pv.nep_chunks(b) or [])[:-1] if t == 0] or \
                [b[g:g + k] for g, k in pv.embedded_svrs(b)]
            s = next(x for x in d if hashlib.sha1(x).hexdigest() == sha)
            p = vq_psnr(pv.native_block(s, PT.VQ, -1.0, 0)[5])
    except PT.pvrtex.VQEncodeError:
        raise
    except Exception:
        n, p = len(b) + (1 << 30), None
    finally:
        pv.FORCE_VQ = frozenset()
    os.makedirs(os.path.dirname(cp), exist_ok=True)
    open(cp + '.%d.tmp' % os.getpid(), 'w').write('%d %s' % (n, '-' if p is None else '%.2f' % p))
    os.replace(cp + '.%d.tmp' % os.getpid(), cp)
    return n, p

def survey(job):
    """one stored entry -> (id, ps2, dc, leaves, cands). leaves: (scope path, ext, ps2, dc, [svr sha]); cands: {sha:
    (cls, w, h, [(leaf index, forced length)], psnr)}, computed only when a scope of the entry is larger than PS2."""
    i, fn, cache = job
    buf = open(fn, 'rb').read()
    nb = B.rebuild(buf, None)
    leaves, blobs = [], []
    for (path, name, ext, sub), (_, _, _, nsub) in zip(walk(buf), walk(nb)):   # same tree, same order
        n, conv = len(nsub), nsub != sub
        shas = []
        if ext == '.svr' and conv and t8_big(sub):
            shas = [hashlib.sha1(sub).hexdigest()]
        elif ext == '.nep' and conv:
            pv = PT.pvrtex
            d = [sub[q + hs:q + hs + ds] for q, t, hs, ds, ts in (pv.nep_chunks(sub) or [])[:-1] if t == 0] or \
                [sub[g:g + k] for g, k in pv.embedded_svrs(sub)]
            shas = [hashlib.sha1(x).hexdigest() for x in d if t8_big(x)]
        leaves.append((path, ext, len(sub), n, shas)); blobs.append(sub)
    dc = len(nb)
    over = dc > len(buf) or any(v > 0 for v in svr_sums(leaves).values())
    cands = {}
    if over:
        cls = PT._classes()
        for k, (path, ext, ps, n, shas) in enumerate(leaves):
            for sha in shas:
                c = 'fx' if ext == '.nep' else cls.get(sha, 'world')
                if c == 'btn': continue
                fl, p = forced(ext, blobs[k], sha, cache)
                if p is None or a32(fl) >= a32(n): continue
                e = cands.setdefault(sha, [c, 0, 0, [], p])
                if ext == '.svr': e[1], e[2] = t8_big(blobs[k])
                e[3].append((k, fl))
    return i, len(buf), dc, leaves, cands

def rebuilt(job):
    """(id, (rebuilt size, [leaf sizes])) under the current FORCE_VQ, no leaf cache"""
    buf = open(job[1], 'rb').read(); nb = B.rebuild(buf, None)
    return job[0], (len(nb), [len(x[3]) for x in walk(nb)])

def svr_sums(leaves, n_of=None):
    """{container path: DC - PS2 of the 32-aligned .svr leaves directly in it}"""
    s = {}
    for k, (path, ext, ps, n, shas) in enumerate(leaves):
        if ext == '.svr': s[path] = s.get(path, 0) + a32(n_of(k) if n_of else n) - a32(ps)
    return s

def main(a):
    assets = a[0]
    jobs = int(a[a.index('--jobs') + 1]) if '--jobs' in a else 2
    if '--floor' in a:
        FLOOR.update({k: float(v) for k, v in (x.split('=') for x in a[a.index('--floor') + 1].split(','))})
    B.LEAF_CACHE = os.path.join(assets, 'converted/leaf_cache')
    load_plugins(a)
    out = a[a.index('--out') + 1] if '--out' in a else os.path.join(PT.OUT, 'ram_plan.tsv')
    cache = os.path.join(PT.OUT, 'ramplan', CONVERTERS['.nep'][0])
    ex = os.path.join(assets, 'extracted/oneps2')
    entries = list(csv.DictReader(open(os.path.join(ex, 'afs_entries.csv'))))
    remap = list(csv.DictReader(open(os.path.join(assets, 'afs_langremap.csv'))))
    eng = {int(r['from_index']): int(r['to_index']) for r in remap if r['lang_code'] == '1'}
    alias = {}
    for r in remap:                                   # build_dc_afs.main: the ids whose own data is stored
        f, t = int(r['from_index']), int(r['to_index'])
        if r['lang_code'] == '1': alias[f] = t
        else: alias[t] = eng.get(f, f)
    name, seen, jobl = {}, {}, []
    for r in entries:
        i = int(r['afs_index'])
        if i in alias: continue
        fn = os.path.join(ex, 'raw', r['raw_file']); name[i] = r['raw_file']
        k = (int(r['size']), hashlib.sha1(open(fn, 'rb').read()).hexdigest())
        if k not in seen: seen[k] = i; jobl.append((i, fn, cache))
    with B.Pool(jobs) as pool:                       # forked workers: they inherit PT and the plugins
        res = {r[0]: r for r in pool.imap(survey, jobl, chunksize=2)}
    ids = sorted(res)
    # ---- greedy
    cinfo, occ = {}, {}                               # sha -> (cls, w, h, psnr); sha -> [(id, leaf, forced len)]
    for i in ids:
        for sha, (c, w, h, lk, p) in res[i][4].items():
            cinfo[sha] = (c, w, h, p)
            occ.setdefault(sha, []).extend((i, k, fl) for k, fl in lk)
    plan, fmap = set(), {(i, k, s): fl for s, lk in occ.items() for i, k, fl in lk}
    def length(i, k):
        """leaf length under the plan (a .nep with several forced SVRs: the best single one; exact pass below)"""
        return min([res[i][3][k][3]] + [fmap[i, k, s] for s in res[i][3][k][4] if s in plan and (i, k, s) in fmap])
    def scopes(i):
        """[(scope, excess, leaf indices)]: the entry, then each container's direct .svr leaves"""
        _, ps, dc, lv, _ = res[i]
        e = dc - sum(a32(lv[k][3]) - a32(length(i, k)) for k in range(len(lv)) if lv[k][4])
        out = [(('entry',), e - ps, range(len(lv)))]
        for path, v in svr_sums(lv, lambda k: length(i, k)).items():
            out.append((('svr',) + path, v, [k for k in range(len(lv)) if lv[k][0] == path and lv[k][1] == '.svr']))
        return out
    changed = True
    while changed:
        changed = False
        for i in ids:
            for sc, x, ks in scopes(i):
                if x <= 0: continue
                cand = sorted({s for k in ks for s in res[i][3][k][4] if s in cinfo and s not in plan
                               and cinfo[s][3] >= FLOOR[cinfo[s][0]]}, key=lambda s: (-cinfo[s][3], s))
                for s in cand:
                    if x <= 0: break
                    sv = sum(a32(length(i, k)) for k in ks if s in res[i][3][k][4])
                    plan.add(s); changed = True
                    x -= sv - sum(a32(length(i, k)) for k in ks if s in res[i][3][k][4])
    # ---- exact pass: rebuild the entries holding a forced SVR with the plan
    PT.pvrtex.FORCE_VQ = frozenset(plan); B.LEAF_CACHE = None     # (the workers fork after this)
    todo = [j for j in jobl if any(s in plan for lv in res[j[0]][3] for s in lv[4])]
    with B.Pool(jobs) as pool:
        exact = dict(pool.imap(rebuilt, todo, chunksize=1))
    PT.pvrtex.FORCE_VQ = frozenset()
    rows, tot = [], [0, 0, 0, 0]
    for i in ids:
        _, ps, dc, lv, _ = res[i]
        if i in exact:
            dc = exact[i][0]; lv = [x[:3] + (n,) + x[4:] for x, n in zip(lv, exact[i][1])]
        sv = max(svr_sums(lv).values(), default=0)
        tot[0] += ps; tot[1] += dc; tot[2] += max(dc - ps, 0); tot[3] += max(sv, 0)
        if dc > ps or sv > 0:
            rows.append((i, name[i], ps, dc, dc - ps, sv, sum(1 for x in lv if x[1] == '.svr' and a32(x[3]) > a32(x[2])),
                         sum(1 for s in res[i][4] if s not in plan)))     # VQ smaller but below the class floor
    tmp = '%s.%d.tmp' % (out, os.getpid())
    with open(tmp, 'w') as f:
        f.write('sha1\tpsnr\tclass\tw\th\tsaving\n')
        for s in sorted(plan, key=lambda s: (-cinfo[s][3], s)):
            c, w, h, p = cinfo[s]
            sv = sum(a32(res[i][3][k][3]) - a32(fl) for i, k, fl in occ[s])
            f.write('%s\t%.2f\t%s\t%d\t%d\t%d\n' % (s, p, c, w, h, sv))
    os.replace(tmp, out)
    rep = os.path.splitext(out)[0] + '.txt'
    with open(rep + '.%d.tmp' % os.getpid(), 'w') as f:
        pp = sorted(cinfo[s][3] for s in plan)
        f.write('ram_plan: %d distinct stored entries; floors %s; forced VQ %d SVRs (PSNR min %.2f, median %.2f dB)\n'
                % (len(ids), ','.join('%s=%g' % kv for kv in sorted(FLOOR.items())), len(plan),
                   pp[0] if pp else 0, pp[len(pp) // 2] if pp else 0))
        f.write('PS2 %d B, DC %d B (%+d); entries larger than PS2: %d (+%d B); .svr container sums larger: %d (+%d B)\n'
                % (tot[0], tot[1], tot[1] - tot[0], sum(1 for r in rows if r[4] > 0), tot[2],
                   sum(1 for r in rows if r[5] > 0), tot[3]))
        f.write('id\tname\tps2\tdc\tentry_delta\tsvr_sum_delta\tsvr_leaves_grown\tt8_below_floor\n')
        for r in sorted(rows, key=lambda r: (-max(r[4], r[5]), r[0])):
            f.write('%d\t%s\t%d\t%d\t%+d\t%+d\t%d\t%d\n' % r)
    os.replace(rep + '.%d.tmp' % os.getpid(), rep)
    print(open(rep).read().split('\nid\t')[0])
    print('ram_plan: %s, %s' % (out, rep))

if __name__ == '__main__':
    main(sys.argv[1:])
