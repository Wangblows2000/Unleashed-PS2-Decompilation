"""Two textures of a two-layer material, the second one added (join.tsv: sha1 of both .svr): the first is stored as min(255, first + glow), the glow as what is over 255, per texel.

Their sum is the same everywhere, also filtered (both have one size), but the glow is black nearly everywhere, and there assets/tools/sno/layers.py draws one layer.  Only for pairs that no other
material uses, whose layers have the same colours, texture function and u v (Dark Gaia 2's glow is not lit: not here).  Both are worked out and stored at the first one's size on the disc, as 16-bit colour (the glow finer than before)."""
import csv, hashlib, os
HERE = os.path.dirname(os.path.abspath(__file__))
OF, _names = {}, set()                             # sha1 of either -> (first, glow)
for _r in csv.DictReader(open(os.path.join(HERE, 'join.tsv')), delimiter='\t'): OF[_r['first']] = OF[_r['glow']] = (_r['first'], _r['glow']); _names |= {_r['first_name'], _r['glow_name']}
_file = {}

def _find(sha):
    """the .svr with this sha1, by the manifest (names of the pairs' files only)"""
    A = os.environ.get('PVRTEX_ASSETS', os.path.normpath(os.path.join(HERE, '..', '..')))
    if not _file:
        for r in csv.DictReader(open(os.path.join(A, 'manifest.csv'))):
            p = r['extracted_path']
            if r['format'] == 'svr_texture' and os.path.basename(p) in _names: _file[hashlib.sha1(open(os.path.join(A, p), 'rb').read()).hexdigest()] = p
    return os.path.join(A, _file[sha]), _file[sha]

def pair(sha):
    """(first, glow) as they are stored: arrays (h, w, 3) of 0..255, for the sha1 of either"""
    import numpy as np, pvrtex, svr
    F = [_find(s) for s in OF[sha]]; a, b = (np.asarray(svr.decode(p).convert('RGBA')).astype(np.float64) for p, _ in F)
    if (a[:, :, 3] != 255).any() or (b[:, :, 3] != 255).any(): raise ValueError('join: a texture with alpha')
    h, w = a.shape[:2]; s = pvrtex.diet_shift(pvrtex.path_class(F[0][1]), w, h); h >>= s[1]; w >>= s[0]
    def box(x):
        if x.shape[0] % h or x.shape[1] % w: raise ValueError('join: sizes')
        return x[:, :, :3].reshape(h, x.shape[0] // h, w, x.shape[1] // w, 3).mean((1, 3))
    t = np.rint(box(a) + box(b)).astype(int)
    return np.minimum(t, 255), np.maximum(t - 255, 0)

def stored(sha, w, h):
    """a view of w x h of the .svr with this sha1: (ARGB8888 raster, the shifts (u, v) at which it holds all of it)"""
    import numpy as np
    t = pair(sha)[OF[sha].index(sha)]; y, x = t.shape[:2]
    if w % x or h % y: raise ValueError('join: a view smaller than what is stored')
    t = t.repeat(h // y, 0).repeat(w // x, 1).reshape(-1, 3).astype(np.uint32)
    return 0xFF000000 | t[:, 0] << 16 | t[:, 1] << 8 | t[:, 2], ((w // x).bit_length() - 1, (h // y).bit_length() - 1)
