"""build_dc_afs.py --plugin: put the build-time Dreamcast button prompts into the DC AFS.

Leaves whose ORIGINAL sha1 is listed in converted/buttons/map.csv (written by gen_buttons.py) are replaced by
converted/buttons/<orig sha1>.svr|.fco under the same name, in the same container and order, so the game's own
UI code loads them through the original AFS ids, file names, texture coordinates and glyph codes.
Load this plugin LAST: a '.svr' converter registered by an earlier --plugin (e.g. a PVR-native texture converter)
is chained and receives the substituted bytes. With no earlier '.svr' converter and DC_AFS_TEX=dt, the substituted
SVR is mapped to converted/tex/<sha1>.dt exactly like build_dc_afs's built-in dt branch (converting it once if the
.dt is missing). The cache tag covers map.csv, the dt mode and the chained converter's tag."""
import csv, hashlib, os, sys

A = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '../..'))
D = os.path.join(A, 'converted/buttons')
_mapfn = os.path.join(D, 'map.csv')
MAP = {r['orig_sha1']: r['ext'] for r in csv.DictReader(open(_mapfn))}
_main = sys.modules.get('__main__')
_prev = dict(getattr(_main, 'CONVERTERS', {}) or {})
_dt = os.environ.get('DC_AFS_TEX', 'svr') == 'dt'
_tag = 'buttons-' + hashlib.sha1(open(_mapfn, 'rb').read()).hexdigest()[:12]

def substitute(b):
    """original leaf bytes -> Dreamcast prompt version (or the same object when the leaf has no prompt)"""
    k = hashlib.sha1(b).hexdigest()
    ext = MAP.get(k)
    return open(os.path.join(D, k + ext), 'rb').read() if ext else b

def _svr(b, name):
    s = substitute(b)
    if '.svr' in _prev:
        r = _prev['.svr'][1](s, name)
        return r if r is not None else (s if s is not b else None)
    if _dt:
        h = hashlib.sha1(s).hexdigest(); dt = os.path.join(A, 'converted/tex', h + '.dt')
        if not os.path.exists(dt):
            import tempfile
            sys.path.insert(0, os.path.join(A, 'tools')); import convert_textures
            with tempfile.NamedTemporaryFile(suffix='.svr', delete=False) as t: t.write(s)
            convert_textures.conv((h, t.name, dt)); os.unlink(t.name)
        if os.path.exists(dt): return open(dt, 'rb').read()
    return s if s is not b else None

def _fco(b, name):
    s = substitute(b)
    if '.fco' in _prev:
        r = _prev['.fco'][1](s, name)
        return r if r is not None else (s if s is not b else None)
    return s if s is not b else None

CONVERTERS = {
    '.svr': ('%s-svr%s%s' % (_tag, '-dt' if _dt else '', '-' + _prev['.svr'][0] if '.svr' in _prev else ''), _svr),
    '.fco': ('%s-fco%s' % (_tag, '-' + _prev['.fco'][0] if '.fco' in _prev else ''), _fco),
}
