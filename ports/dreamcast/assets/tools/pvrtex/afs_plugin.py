"""build_dc_afs.py --plugin: native PVR texture leaves (PVN1, src/pvr/pvrtex.h). Replaces the texture payload of
every .svr leaf and every SVR embedded in a .nep particle leaf with its build-time PowerVR2 form, so ONEPS2.AFS
carries the native textures instead of the PS2 ones (no separate texture pack on disc or in RAM).

The game still parses the result through its original calls: the GBIX/PVRT chunk headers are unchanged (PVRT length
keeps the original value, so func_005341F0 derives the same mip count); the payload is only ever used as the DMA REF
source address of the GS upload packets (func_00534AB0 / func_00535080 / func_00538C00 never dereference it) or
copied: whole (CSD staging buffer, func_004F64E0), or by func_00504520's payload cache func_005041B0 at the GS payload
size of the header, which src/pvr/gs_pvr.c (__wrap_func_005041B0) resizes to the native leaf (its data is longer
than the original payload for baked / PAL4 forms). .svr leaves shrink to header + native data (the loader allocates
the rebuilt file size, func_000D4810 -> smaller TEMP/AREA buffers). .nep leaves are chunk lists walked by their
size fields (func_000DD850): each texture chunk is replaced by the native leaf form of its SVR and its size fields
rewritten (pvrtex.leaf_nep), the other chunks are copied unchanged at their new (32-aligned) offsets.

Work directory (default build-pvr/pvrtex, PVRTEX_OUT overrides): svr_sha1.tsv (inventory path -> SVR sha1, for the
texture class; rebuilt from assets/manifest.csv when stale), vq/ (VQ encode cache), libpvrhash.so (host build of
src/pvr/pvr_hash.h). The leaf cache tag covers the converter sources, the format version, the VQ gates and the
button-prompt texture set.

Chaining with assets/tools/buttons/afs_plugin.py (loaded AFTER this one): that plugin substitutes the Dreamcast prompt
version of a leaf, then calls conv_svr with the substituted bytes, so the PVN1 records, stub check and svr_id are
built from the substituted pixels. Both the original and the substituted sha1 of every map.csv .svr row are class
'btn' (never VQ), so prompt glyphs are stored exact (T4 -> PAL4 + ARGB8888 CLUT, T8 / CT32 -> 16-bit colour).

RAM plan (PVRTEX_PLAN, default PVRTEX_OUT/ram_plan.tsv, written by ram_plan.py before the AFS stage): SVRs listed
there take their VQ form at any PSNR (pvrtex.FORCE_VQ), so no stored entry is larger in RAM than the PS2 original.
The plan is part of the cache tag. No plan file: gates only (how ram_plan.py measures the unplanned sizes).
"""
import hashlib, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import pvrtex  # noqa: E402
from pvrtex import VQEncodeError

OUT = os.environ.get('PVRTEX_OUT', os.path.normpath(os.path.join(HERE, '..', '..', '..', 'build-pvr', 'pvrtex')))
VQ = os.path.join(OUT, 'vq')
PLAN = os.environ.get('PVRTEX_PLAN', os.path.join(OUT, 'ram_plan.tsv'))
_cls = None

def plan_shas(path=PLAN):
    """sha1s of the RAM plan's forced-VQ SVRs (empty without a plan file)"""
    if not path or not os.path.exists(path): return frozenset()
    return frozenset(l.split('\t', 1)[0] for l in open(path).read().splitlines()[1:] if l)
pvrtex.FORCE_VQ = plan_shas()
T4PLAN = os.environ.get('PVRTEX_T4PLAN', os.path.join(OUT, 't4_plan.tsv'))
pvrtex.FORCE_T4BAKE = plan_shas(T4PLAN)   # t4_plan.py: T4 textures baked (palette RAM overflow of their stage)

ASSETS = os.environ.get('PVRTEX_ASSETS', os.path.normpath(os.path.join(HERE, '..', '..')))   # assets/ (manifest, buttons)
BTN_MAP = os.path.join(ASSETS, 'converted', 'buttons', 'map.csv')

def btn_shas():
    """original + substituted sha1 of every button-prompt texture (assets/tools/buttons/gen_buttons.py map.csv)"""
    if not os.path.exists(BTN_MAP): return set()
    import csv
    return {r[k] for r in csv.DictReader(open(BTN_MAP)) if r['ext'] == '.svr' for k in ('orig_sha1', 'out_sha1')}

SUBST = {}   # substituted .svr sha1 -> class inherited from its original (part of the cache tag)
def subst_rows():
    """(original sha1, substituted sha1) of every .svr that a later plugin in the chain substitutes before calling this
    converter: converted/vmutext/map.csv (memory-card wording atlases, options-menu label images) and
    converted/buttons/map.csv. The converter only sees the substituted bytes, whose sha1 is in no inventory."""
    import csv
    for m in (os.path.join(ASSETS, 'converted', 'vmutext', 'map.csv'), BTN_MAP):
        if os.path.exists(m):
            yield from ((r['orig_sha1'], r['out_sha1']) for r in csv.DictReader(open(m)) if r['ext'] == '.svr')

def _classes():
    """{sha1: class} from the inventory (UI wins when one texture is shared by several classes); a substituted SVR
    takes its original's class; then 'btn'. Without the inheritance a reworded UI atlas fell to 'world' and was
    stored at 1/8 per side (the VMU caution / save message text and the options labels were unreadable)."""
    global _cls
    if _cls is None:
        _cls, rank = {}, {'ui': 2, 'chr': 1, 'world': 0}
        idx = pvrtex.svr_index(ASSETS, OUT) if os.path.exists(os.path.join(ASSETS, 'manifest.csv')) else {}
        for path, sha in idx.items():
            c = pvrtex.path_class(path)
            if rank[c] >= rank[_cls.get(sha, 'world')]: _cls[sha] = c
        SUBST.clear()
        for orig, out in subst_rows():
            c = _cls.get(orig, 'world')
            if out not in idx and rank[c] >= rank[SUBST.get(out, 'world')]: SUBST[out] = c
        _cls.update(SUBST)
        for sha in btn_shas(): _cls[sha] = 'btn'
    return _cls

def _init():
    os.makedirs(VQ, exist_ok=True)
    pvrtex._hashlib(OUT)

def conv_svr(b, name):
    _init()
    try:
        return pvrtex.leaf_svr(b, VQ, _classes().get(hashlib.sha1(b).hexdigest(), 'world'))
    except VQEncodeError:
        raise
    except Exception as e:
        print('pvrtex plugin: %s kept (%s)' % (name, e), file=sys.stderr)
        return None

def conv_nep(b, name):
    _init()
    return pvrtex.leaf_nep(b, VQ, pvrtex.nep_class(name))

_classes()   # once, in build_dc_afs's main process (the worker processes are forked after the plugin is loaded)
# The tag also covers the converter's sources (Makefile PVRTEX_DEPS): a code change without a CLASS_VERSION bump must
# not leave an incremental tree serving older leaves from converted/leaf_cache while a fresh tree converts anew.
_SRC = b''.join(open(os.path.join(HERE, f), 'rb').read() for f in (
    'afs_plugin.py', 'pvrtex.py', 'join.py', 'join.tsv', 'pvrhash.c', '../svr.py', '../../../src/pvr/pvr_hash.h'))
_TAG = hashlib.sha1(_SRC + repr((sorted(pvrtex.VQ_GATE.items()), pvrtex.CLASS_VERSION, sorted(btn_shas()),
                          sorted(pvrtex.FORCE_VQ), sorted(pvrtex.FORCE_T4BAKE), sorted(SUBST.items()))).encode() + b'pvn1-v1'
                   + repr((sorted(pvrtex.DIET.items()), pvrtex.DIET_MIN)).encode() + b'diet-v5').hexdigest()[:8]
CONVERTERS = {'.svr': ('pvn1-svr-' + _TAG, conv_svr), '.nep': ('pvn1-nep2-' + _TAG, conv_nep)}   # nep2: chunks rewritten
