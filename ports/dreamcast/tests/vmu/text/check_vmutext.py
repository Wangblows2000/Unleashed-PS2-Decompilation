#!/usr/bin/env python3
"""Checks of the build-time Dreamcast memory-card wording (assets/tools/vmutext). Run from ports/dreamcast after
vmutext.py:   python3 tests/vmu/text/check_vmutext.py [--src DIR]      (DIR holding vmu/vmu_card.c, default src)
  1. every output leaf parses to its exact end and writes back byte-identically (fcofte / svrio)
  2. groups, cells and names unchanged; unchanged cells byte-identical; every glyph code within the .fte; runs in range
  3. .fte: the original glyph entries unchanged, entries only appended; .svr: same size and header, pixels identical
     outside the appended glyph rectangles, which were empty in the original
  4. no 'memory card' / 'MEMORY CARD' shaped word left in any output table (glyph-identity independent pattern), while
     the originals have them; no PS2 wording in the decoded new texts (report.tsv)
  5. fit: no changed cell gets more lines than it had, no line wider than its budget (cell / group widest original line)
  6. capacity: vmutext.py's block counts use the same mapping as the C mcc_free_clusters (compiled here, 0..255 blocks);
     the four messages naming both sizes state the combined SYS + DAT count
  7. afs_plugin.py substitutes exactly the map.csv leaves and keeps any other leaf
  8. pvrtex (the next plugin in the chain) stores each reworded atlas exactly like its original: same records (CLUT +
     PAL4, no VQ path for PSMT4) and block size under every texture class (the new sha1 has no inventory class)
Exit 1 on any failure. Read only (except scratch files in build-vmu/: capacity binary, pvrtex hash library)."""
import csv, hashlib, os, re, subprocess, sys
import numpy as np
R = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../..'))
sys.path.insert(0, os.path.join(R, 'assets/tools/buttons')); sys.path.insert(0, os.path.join(R, 'assets/tools/vmutext'))
import fcofte, fcorender, svrio, vmutext
src = sys.argv[sys.argv.index('--src') + 1] if '--src' in sys.argv else os.path.join(R, 'src')
A = os.path.join(R, 'assets'); D = os.path.join(A, 'converted/vmutext')
fails = 0
def check(c, msg):
    global fails
    if not c: fails += 1; print('FAIL', msg)

def words(codes, boxes):
    t = []
    for c in codes:
        if c == 0 or boxes[c - 10][1] is None:
            if not t or t[-1] != 'SP': t.append('SP')
        else: t.append(c - 10)
    return t
def memcard(t):
    """X E X O R Y _ C A R D: the shape of 'memory card' in any case and any glyph numbering"""
    for i in range(len(t) - 10):
        w = t[i:i + 11]
        if w[6] != 'SP' or 'SP' in w[:6] + w[7:]: continue
        a, b, a2, c, d, e, _, f, g, d2, h = w
        if a == a2 and d == d2 and len({a, b, c, d, e, f, g, h}) == 8: return True
    return False

rows = list(csv.DictReader(open(os.path.join(D, 'map.csv'))))
by = {}
for r in rows: by.setdefault(r['name'].split('/')[0], {})[r['ext']] = r
for table, rs in sorted(by.items()):
    d = os.path.join(A, 'extracted/oneps2/unpacked', table); stem = table[5:-4]
    orig = {e: open(os.path.join(d, os.path.basename(r['name'])), 'rb').read() for e, r in rs.items()}
    new = {}
    for e, r in rs.items():
        check(hashlib.sha1(orig[e]).hexdigest() == r['orig_sha1'], table + e + ': original sha1')
        new[e] = open(os.path.join(D, r['orig_sha1'] + e), 'rb').read()
        check(hashlib.sha1(new[e]).hexdigest() == r['out_sha1'], table + e + ': output sha1')
    fte_o = fcofte.read_fte(open(os.path.join(d, stem + '.fte'), 'rb').read())
    fte_n = fcofte.read_fte(new['.fte']) if '.fte' in new else fte_o
    if '.fte' in new:
        check(fcofte.write_fte(fte_n) == new['.fte'], table + ': fte round trip')
        check(fte_n['tex'] == fte_o['tex'] and fte_n['hdr'] == fte_o['hdr'], table + ': fte textures/header changed')
        check(fte_n['glyphs'][:len(fte_o['glyphs'])] == fte_o['glyphs'], table + ': original glyph entries changed')
    fo, fn = fcofte.read_fco(orig['.fco']), fcofte.read_fco(new['.fco'])
    check(fcofte.write_fco(fn) == new['.fco'], table + ': fco round trip')
    check([(g['name'], [c['name'] for c in g['cells']]) for g in fo['groups']] ==
          [(g['name'], [c['name'] for c in g['cells']]) for g in fn['groups']], table + ': groups/cells changed')
    bo, bn = fcorender.glyph_boxes(fte_o), fcorender.glyph_boxes(fte_n)
    n_o = n_n = changed = 0
    for go, gn in zip(fo['groups'], fn['groups']):
        for co, cn in zip(go['cells'], gn['cells']):
            n_o += memcard(words(co['codes'], bo)); n_n += memcard(words(cn['codes'], bn))
            if co == cn: continue
            changed += 1
            check(all(0 <= c < len(fte_n['glyphs']) + 10 for c in cn['codes']), '%s %s: glyph code out of range' % (table, cn['name']))
            for k in ('runs1', 'runs2'):
                check(len(cn[k]) == len(co[k]) and all(r[2:] == q[2:] and 0 <= r[0] <= r[1] < len(cn['codes']) for r, q in zip(cn[k], co[k])),
                      '%s %s: runs' % (table, cn['name']))
            check(cn['runs3'] == co['runs3'], table + ': ruby runs changed')
    check(n_n == 0, '%s: %d memory-card shaped words left' % (table, n_n))
    print('%s: %d cells changed, memory-card words %d -> %d, glyphs %d -> %d' % (table, changed, n_o, n_n, len(fte_o['glyphs']), len(fte_n['glyphs'])))
    if '.svr' in new:
        to, tn = svrio.read(orig['.svr']), svrio.read(new['.svr'])
        check(svrio.write(tn) == new['.svr'] and len(new['.svr']) == len(orig['.svr']) and new['.svr'][:to.o] == orig['.svr'][:to.o], table + ': svr size/header')
        m = np.zeros(to.idx.shape, bool)
        for g in bn[len(bo):]:
            if g[1] is not None: m[g[2]:g[4], g[1]:g[3]] = True
        check((to.idx[~m] == tn.idx[~m]).all(), table + ': svr pixels changed outside the added glyphs')
        check(not to.idx[m].any(), table + ': added glyphs overwrite used atlas pixels')
        check((to.pal == tn.pal).all(), table + ': palette changed')

# 4/5: decoded texts and fit (report.tsv from vmutext.py)
W = vmutext.load_wording()
rep = list(csv.DictReader(open(os.path.join(D, 'report.tsv')), delimiter='\t'))
for r in rep:
    check(not W['forbid'].search(r['text'].replace('|', ' ')), 'PS2 wording left: ' + r['text'])
    check(int(r['lines_new']) <= int(r['lines_orig']), '%s %s: %s lines > %s' % (r['table'], r['cell'], r['lines_new'], r['lines_orig']))
    check(float(r['width_new']) <= float(r['width_budget']) + 1e-6, '%s %s: width %s > %s' % (r['table'], r['cell'], r['width_new'], r['width_budget']))
print('report: %d reworded cells, widest new/budget %.0f%%' % (len(rep), 100 * max(float(r['width_new']) / float(r['width_budget']) for r in rep)))

# 6: capacity mapping mirror
exe = os.path.join(R, 'build-vmu/vmutext_cap')
c = os.path.join(R, 'build-vmu/vmutext_cap.c')
open(c, 'w').write('#include <stdio.h>\n#include "vmu/vmu_card.h"\nint main(void){for(int b=0;b<256;b++)printf("%d\\n",mcc_free_clusters(b));return 0;}\n')
subprocess.check_call(['cc', '-std=c11', '-O1', '-I' + src, '-o', exe, c] + [os.path.join(src, 'vmu', f) for f in ('vmu_card.c', 'vmu_fs.c', 'vmu_util.c')])
cv = [int(x) for x in subprocess.check_output([exe]).split()]
os.environ.setdefault('VMU_CARD_H', os.path.join(src, 'vmu/vmu_card.h'))
k = vmutext.vmu_consts(R)
check(cv == [vmutext.free_clusters(b, k) for b in range(256)], 'capacity mapping differs from mcc_free_clusters')
both = vmutext.blocks_for(k['MCC_PS2_SYS_CLUSTERS'] + k['MCC_PS2_SLOT_CLUSTERS'], k)
print('capacity: system data %d blocks, game data %d blocks, both %d (PS2 %d / %d / %d KiB)' % (
    vmutext.blocks_for(k['MCC_PS2_SYS_CLUSTERS'], k), vmutext.blocks_for(k['MCC_PS2_SLOT_CLUSTERS'], k), both,
    k['MCC_PS2_SYS_CLUSTERS'], k['MCC_PS2_SLOT_CLUSTERS'], k['MCC_PS2_SYS_CLUSTERS'] + k['MCC_PS2_SLOT_CLUSTERS']))
# messages naming both sizes (no card / boot check 0x50BE30, which tests SYS + DAT0 together) state the combined count
nb = 0
for r in rep:
    t = re.sub(' +', ' ', r['text'].replace('|', ' '))
    if 'system data' in t and 'game data' in t and 'blocks' in t:
        nb += 1
        check('at least %d free blocks are needed to save system data and game data' % both in t.lower(), 'combined count: ' + t)
check(nb == 4, 'cells naming both sizes: %d (SaveQuestionPS2_00/01/38/39)' % nb)
# 7: the AFS plugin substitutes exactly these leaves (alone in the chain here; build_dc_afs loads it after pvrtex)
import importlib.util
main = sys.modules['__main__']; saved = getattr(main, 'CONVERTERS', None); main.CONVERTERS = {}
spec = importlib.util.spec_from_file_location('vmutext_afs_plugin', os.path.join(A, 'tools/vmutext/afs_plugin.py'))
pl = importlib.util.module_from_spec(spec); spec.loader.exec_module(pl)
main.CONVERTERS = saved
check(sorted(pl.CONVERTERS) == ['.fco', '.fte', '.svr'], 'plugin converter set')
for table, rs in sorted(by.items()):
    for e, r in rs.items():
        ob = open(os.path.join(A, 'extracted/oneps2/unpacked', r['name']), 'rb').read()
        out = pl.CONVERTERS[e][1](ob, os.path.basename(r['name']))
        check(out is not None and hashlib.sha1(out).hexdigest() == r['out_sha1'], 'plugin: ' + r['name'])
check(pl.CONVERTERS['.fco'][1](b'not a reworded leaf', 'x.fco') is None, 'plugin: unrelated leaf must be kept')
# 8: pvrtex treatment of the reworded atlases
sys.path.insert(0, os.path.join(A, 'tools/pvrtex')); import pvrtex
lib = os.path.join(R, 'build-vmu/pvrtex_lib'); os.makedirs(os.path.join(lib, 'vq'), exist_ok=True); pvrtex._hashlib(lib)
for table, rs in sorted(by.items()):
    if '.svr' not in rs: continue
    r = rs['.svr']
    o = open(os.path.join(A, 'extracted/oneps2/unpacked', r['name']), 'rb').read()
    n = open(os.path.join(D, r['orig_sha1'] + '.svr'), 'rb').read()
    for cls in sorted(pvrtex.VQ_GATE):
        ko, kn = [(lambda x: ([q[2:4] for q in x[4]], len(x[2]), x[5]))(pvrtex.native_block(b, *pvrtex.vq_args(b, os.path.join(lib, 'vq'), cls), 64, t8_pal=cls == 'btn')) for b in (o, n)]
        check(ko == kn and not any('vq' in t for t in kn[2]), '%s: pvrtex %s %s != %s' % (table, cls, kn, ko))
    print('%s: pvrtex records %s, block %d B (every class)' % (table, kn[0], kn[1]))
print('VMUTEXT CHECKS: ' + ('ALL PASS' if not fails else '%d FAILURES' % fails))
sys.exit(1 if fails else 0)
