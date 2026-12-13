#!/usr/bin/env python3
"""Build-time palette RAM plan: which 4-bit (T4) stage textures are baked to direct colour / VQ (pvrtex FORCE_T4BAKE).

usage: t4_plan.py ASSETS_DIR OUT.tsv [--budget N]          (afs_plugin.py reads PVRTEX_OUT/t4_plan.tsv)

Why: the backend binds a T4 texture as PAL4 with its CLUT in palette RAM (src/pvr/gs_pvr.c pal_bind: 64 units of 16
entries, shared by CLUT content). A stage whose resident T4 textures use more distinct CLUTs than fit cannot bind the
rest (stg031: 104 PAL4 textures drawn per frame, 24 failed binds per frame, docs/PVR.md stress). Their CLUT is applied
at build time instead (the T8 form: record aux = CLUT transfer identity, checked at bind), so the game's uploads and
draws are unchanged.

Stage family: a run of AFS entries between space.bin entries that holds a stgNNN entry (stage_model, stgNNN,
stage_model_NN, havok_X: loaded together). Per family, distinct T4 CLUTs (by content, as pal_bind shares units) above
--budget (default 40 of 64 units: the rest stays for HUD / character / effect palettes and PAL8 banks) are removed by
baking every T4 SVR of the CLUT, cheapest CLUT first. Cost of a CLUT = sum over its SVRs of the baked native leaf
size minus the PAL4 leaf size, both converted here exactly as the AFS stage will (class VQ gate, VQ cache
PVRTEX_OUT/vq shared with it): a 16-bit bake is 4x the PS2 texel bytes, a VQ bake (>= 64x64 and above the class
gate) about 0.5x + codebook, so this keeps RAM and VRAM growth smallest (ties: smaller texel area, CLUT sha1).
A sha1 planned in one family is baked everywhere (correct anywhere: the record carries its CLUT identity).
Texture class = the AFS stage's (afs_plugin._classes: inventory class, then 'btn' for the original and substituted
sha1 of every converted/buttons/map.csv prompt, so this stage runs after the buttons stage). Button prompts are never
baked (pvrtex.leaf_svr keeps them PAL4/PAL8, exact glyphs): their CLUTs stay in palette RAM, cost 1 << 40 (never
planned; planning one would count a CLUT as removed that stays bound).
Rows: sha1, family, w, h, clut sha1 (first line: header)."""
import collections, hashlib, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import pvrtex  # noqa: E402
from pvrtex import VQEncodeError
import svr  # noqa: E402  (pvrtex put assets/tools on the path)

STG = re.compile(r'^\d{4}_stg\d+\.one$')

def families(paths):
    """{family: [extracted paths]} of the stage families (entry dir names NNNN_name in the unpacked tree)"""
    ent = {}
    for p in paths:
        parts = p.replace('\\', '/').split('/')
        e = next((x for x in parts if x[:4].isdigit() and x[4:5] == '_'), None)
        if e: ent.setdefault(e, []).append(p)
    names = sorted(set(ent) | {d for d in os.listdir(UNP)} if os.path.isdir(UNP) else set(ent))
    fam, run, out = None, [], {}
    def close():
        if fam: out[fam] = [p for e in run for p in ent.get(e, [])]
    for e in names:
        if e.endswith('_space.bin'):
            close(); fam, run = None, []; continue
        run.append(e)
        if STG.match(e): fam = e[5:-4]
    close()
    return out

def t4_info(path):
    """(w, h, clut key) of a T4 SVR, else None"""
    b = open(path, 'rb').read()
    try:
        pf, df, w, h, o, ln = svr.header(b)
        if df not in (0x66, 0x67, 0x68, 0x69): return None
        xf = pvrtex.svr_transfers(b)
    except VQEncodeError:
        raise
    except Exception:
        return None
    c = next((t for t in xf if t[0] == 'clut'), None)
    if c is None: return None
    return w, h, hashlib.sha1(bytes([c[2]]) + c[1]).hexdigest()

CLS = {}
def classes(assets, work):
    """{sha1: class} as the AFS stage assigns it (afs_plugin._classes, button prompts 'btn'), for assets / work dir"""
    keep = pvrtex.FORCE_VQ, pvrtex.FORCE_T4BAKE
    import afs_plugin  # noqa: E402  (its import loads the RAM / T4 plans into pvrtex: not inputs of this plan)
    pvrtex.FORCE_VQ, pvrtex.FORCE_T4BAKE = keep
    afs_plugin.ASSETS, afs_plugin.OUT, afs_plugin._cls = assets, work, None
    afs_plugin.BTN_MAP = os.path.join(assets, 'converted', 'buttons', 'map.csv')
    return afs_plugin._classes()

NEVER = 1 << 40   # cost of a texture that cannot be baked: its CLUT is never planned
COST = {}
def bake_cost(path, sha, vq):
    """baked native leaf bytes - PAL4 native leaf bytes of the T4 SVR at path (memoized by sha1); 1 << 40: never"""
    if sha not in COST:
        b = open(path, 'rb').read(); cls = CLS.get(sha, 'world')
        if cls == 'btn': COST[sha] = NEVER; return COST[sha]
        keep = pvrtex.FORCE_T4BAKE
        try:
            pvrtex.FORCE_T4BAKE = frozenset(); a = len(pvrtex.leaf_svr(b, vq, cls))
            pvrtex.FORCE_T4BAKE = frozenset([sha]); z = len(pvrtex.leaf_svr(b, vq, cls))
            COST[sha] = z - a
        except VQEncodeError:
            raise
        except Exception:
            COST[sha] = NEVER
        finally:
            pvrtex.FORCE_T4BAKE = keep
    return COST[sha]

def plan(fams, assets, idx, budget, vq):
    rows = {}
    for fam, paths in sorted(fams.items()):
        tex, where = {}, {}                       # sha1 -> (w, h, clut) / extracted path
        for p in paths:
            s = idx.get(p)
            if s and s not in tex:
                i = t4_info(os.path.join(assets, p))
                if i: tex[s] = i; where[s] = os.path.join(assets, p)
        by_clut = collections.defaultdict(list)
        for s, (w, h, c) in tex.items(): by_clut[c].append(s)
        n = len(by_clut)
        if n <= budget: continue
        cost = {c: sum(bake_cost(where[s], s, vq) for s in by_clut[c]) for c in by_clut}
        order = sorted((c for c in by_clut if cost[c] < NEVER),
                       key=lambda c: (cost[c], sum(tex[s][0] * tex[s][1] for s in by_clut[c]), c))
        for c in order[:n - budget]:
            for s in by_clut[c]: rows.setdefault(s, (fam, tex[s][0], tex[s][1], c))
        print('t4_plan: %s: %d T4 textures, %d CLUTs > %d: %d baked, %+d B, %d CLUTs not bakeable (button prompts)' % (
              fam, len(tex), n, budget, sum(len(by_clut[c]) for c in order[:n - budget]),
              sum(cost[c] for c in order[:n - budget]), n - len(order)))
    return rows

def main(a):
    global UNP
    assets, out = a[0], a[1]
    budget = int(a[a.index('--budget') + 1]) if '--budget' in a else 40
    UNP = os.path.join(assets, 'extracted', 'oneps2', 'unpacked')
    work = os.environ.get('PVRTEX_OUT', os.path.join(HERE, '..', '..', '..', 'build-pvr', 'pvrtex'))
    os.makedirs(work, exist_ok=True)
    pvrtex._hashlib(work)
    idx = pvrtex.svr_index(assets, work)
    CLS.update(classes(assets, work))
    print('t4_plan: %d button-prompt sha1 (class btn, never baked)' % sum(c == 'btn' for c in CLS.values()))
    rows = plan(families(idx), assets, idx, budget, os.path.join(work, 'vq'))
    tmp = '%s.%d.tmp' % (out, os.getpid())
    with open(tmp, 'w') as f:
        f.write('sha1\tfamily\tw\th\tclut\n')
        for s in sorted(rows): f.write('%s\t%s\t%d\t%d\t%s\n' % ((s,) + rows[s]))
    os.replace(tmp, out)
    print('t4_plan: %s: %d T4 textures baked' % (out, len(rows)))

UNP = ''
if __name__ == '__main__':
    main(sys.argv[1:])
