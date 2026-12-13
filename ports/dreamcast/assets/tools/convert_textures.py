#!/usr/bin/env python3
"""Convert every unique SVR texture to a Dreamcast .DT texture (pvrtex, VQ-compressed, twiddled).

usage: convert_textures.py ASSETS_DIR [--jobs N] [--pvrtex PATH] [--rescan]
Reads extracted/oneps2/unpacked/**.svr, writes converted/tex/<sha1-of-svr>.dt (+ textures.csv).
Content-addressed: identical SVRs (35,399 files, 9,153 unique) convert once; reruns skip existing outputs unless
svr.DECODE_VERSION of that pixel format changed since the stamp converted/tex/DECODER (then those are reconverted:
2026-12-08 CT16 fix, pf 8).
Format choice: pvrtex -f AUTO (RGB565 opaque / ARGB1555 1-bit alpha / ARGB4444 graded alpha) with VQ
(-c small: codebook sized to the texture). Dimensions are kept (all SVRs are power-of-two 8..1024).
"""
import csv, hashlib, os, struct, subprocess, sys, tempfile
from multiprocessing import Pool

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import svr

PVRTEX = os.path.expanduser('~/src/pvrtex/pvrtex')

def pixel_fmt(src):
    try: return svr.header(open(src, 'rb').read(64))[0]
    except (AssertionError, struct.error): return None

def conv(job):
    h, src, out, stale = job
    if os.path.exists(out) and not (stale and pixel_fmt(src) in stale):
        return h, 'cached', os.path.getsize(out), ''
    try:
        im = svr.decode(src)
        w, hh = im.size
        with tempfile.TemporaryDirectory() as t:
            png = os.path.join(t, 'i.png'); im.save(png)
            args = [PVRTEX, '-i', png, '-o', out + '.tmp.dt', '-f', 'AUTO']
            if w * hh >= 32 * 32: args += ['-c', 'small']     # tiny textures: VQ codebook would exceed raw size
            if w < 8 or hh < 8 or (w & (w - 1)) or (hh & (hh - 1)): args += ['-r', 'NEAR']
            r = subprocess.run(args, capture_output=True, text=True)
            if r.returncode or not os.path.exists(out + '.tmp.dt'):
                return h, 'error', 0, (r.stderr or r.stdout).strip().splitlines()[-1:]
            os.replace(out + '.tmp.dt', out)
        return h, 'ok', os.path.getsize(out), ''
    except Exception as e:
        return h, 'error', 0, repr(e)

def svr_index(assets, src_root, rescan):
    """[(sha1, path)] of every unpacked .svr, sorted by path. Cached in converted/svr_index.tsv, valid while the
    extraction is unchanged (identity of extracted/oneps2/one_tree.csv, written by afs_extract.py): a rerun of
    this stage then reads 35k small files' hashes from one file instead of 944 MB from the HDD (~17 min cold).
    Path order, not os.walk order: walk order depends on the filesystem, and readers take the first path of a sha1
    (gen_buttons.py's map.csv 'name' -> the buttons plugin cache tag differed between the laptop and the Deck)."""
    tree = os.path.join(assets, 'extracted/oneps2/one_tree.csv'); idx = os.path.join(assets, 'converted/svr_index.tsv')
    st = os.stat(tree); key = 'one_tree %d %d' % (st.st_size, st.st_mtime_ns)
    rows = None
    if not rescan and os.path.exists(idx):
        with open(idx) as f:
            if f.readline().rstrip('\n') == key:
                rows = [tuple(l.rstrip('\n').split('\t', 1)) for l in f]
                if rows == sorted(rows, key=lambda r: r[1]):
                    return [(h, os.path.join(src_root, r)) for h, r in rows]
                rows.sort(key=lambda r: r[1])                    # index written in walk order: rewrite it sorted
    if rows is None:
        rows = []
        for root, _, fs in os.walk(src_root):
            for f in fs:
                if f.lower().endswith('.svr'):
                    p = os.path.join(root, f)
                    rows.append((hashlib.sha1(open(p, 'rb').read()).hexdigest(), os.path.relpath(p, src_root)))
        rows.sort(key=lambda r: r[1])
    with open(idx + '.tmp', 'w') as g:
        g.write(key + '\n'); g.writelines('%s\t%s\n' % r for r in rows)
    os.replace(idx + '.tmp', idx)
    return [(h, os.path.join(src_root, r)) for h, r in rows]

def main(a):
    assets = a[0]
    jobs_n = int(a[a.index('--jobs') + 1]) if '--jobs' in a else 2
    global PVRTEX
    if '--pvrtex' in a: PVRTEX = a[a.index('--pvrtex') + 1]
    src_root = os.path.join(assets, 'extracted/oneps2/unpacked')
    out_dir = os.path.join(assets, 'converted/tex'); os.makedirs(out_dir, exist_ok=True)
    uniq = {}; refs = {}
    for h, p in svr_index(assets, src_root, '--rescan' in a):
        uniq.setdefault(h, p); refs[h] = refs.get(h, 0) + 1
    stamp = os.path.join(out_dir, 'DECODER')
    have = eval(open(stamp).read()) if os.path.exists(stamp) else {8: 1, 9: 1}   # no stamp: outputs predate versioning
    stale = frozenset(pf for pf, v in svr.DECODE_VERSION.items() if have.get(pf) != v)
    if stale: print(f'reconverting pixel formats {sorted(stale)} (decoder changed)')
    jobs = [(h, p, os.path.join(out_dir, h + '.dt'), stale) for h, p in sorted(uniq.items())]
    res = []
    with Pool(jobs_n) as pool:
        for i, r in enumerate(pool.imap_unordered(conv, jobs, chunksize=8)):
            res.append(r)
            if i % 500 == 0: print(f'{i}/{len(jobs)}', flush=True)
    srcsz = {h: os.path.getsize(p) for h, p in uniq.items()}
    with open(os.path.join(assets, 'converted/textures.csv'), 'w', newline='') as g:
        w = csv.writer(g); w.writerow(['sha1', 'example_source', 'refs', 'status', 'svr_bytes', 'dt_bytes', 'note'])
        for h, st, sz, note in sorted(res):
            w.writerow([h, os.path.relpath(uniq[h], src_root), refs[h], st, srcsz[h], sz, note])
    ok = [r for r in res if r[1] != 'error']
    if len(ok) == len(res): open(stamp + '.tmp', 'w').write(repr(svr.DECODE_VERSION)); os.replace(stamp + '.tmp', stamp)
    print(f'unique {len(jobs)}, converted {len(ok)}, errors {len(res) - len(ok)}, '
          f'svr {sum(srcsz.values())/1e6:.1f} MB -> dt {sum(r[2] for r in ok)/1e6:.1f} MB')

if __name__ == '__main__':
    main(sys.argv[1:])
