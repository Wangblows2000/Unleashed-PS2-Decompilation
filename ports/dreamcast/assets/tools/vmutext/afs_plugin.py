"""build_dc_afs.py --plugin: put the build-time Dreamcast memory-card wording (vmutext.py) into the DC AFS.

Leaves whose ORIGINAL sha1 is listed in converted/vmutext/map.csv are replaced by converted/vmutext/<orig sha1>.<ext>
under the same name, in the same container and order (.fco message tables, .fte glyph tables, .svr glyph atlases),
so the game's own UI code loads them through the original AFS ids, file names, cell names and calls.
Chain position: after the texture plugin (pvrtex), before the buttons plugin (which must stay LAST). The two sets of
leaves are disjoint (vmutext.py asserts none of its inputs is a buttons leaf), so the order between them only decides
who calls whom: buttons calls this plugin's converter, which substitutes and then calls the earlier one (e.g. PVN1
texture conversion of the substituted atlas). With no earlier '.svr' converter and DC_AFS_TEX=dt, a substituted SVR is
mapped to converted/tex/<sha1>.dt like build_dc_afs's built-in dt branch. The cache tag covers map.csv and the
chained converter's tag."""
import csv, hashlib, os, sys

A = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '../..'))
D = os.path.join(A, 'converted/vmutext')
_mapfn = os.path.join(D, 'map.csv')
MAP = {r['orig_sha1']: r['ext'] for r in csv.DictReader(open(_mapfn))}
_main = sys.modules.get('__main__')
_prev = dict(getattr(_main, 'CONVERTERS', {}) or {})
_dt = os.environ.get('DC_AFS_TEX', 'svr') == 'dt'
_tag = 'vmutext-' + hashlib.sha1(open(_mapfn, 'rb').read()).hexdigest()[:12]

def substitute(b):
    """original leaf bytes -> Dreamcast wording version (or the same object when the leaf is not reworded)"""
    k = hashlib.sha1(b).hexdigest()
    ext = MAP.get(k)
    return open(os.path.join(D, k + ext), 'rb').read() if ext else b

def _chain(ext, b, name):
    s = substitute(b)
    if ext in _prev:
        r = _prev[ext][1](s, name)
        return r if r is not None else (s if s is not b else None)
    if ext == '.svr' and _dt and s is not b:
        h = hashlib.sha1(s).hexdigest(); dt = os.path.join(A, 'converted/tex', h + '.dt')
        if not os.path.exists(dt):
            import tempfile
            sys.path.insert(0, os.path.join(A, 'tools')); import convert_textures
            with tempfile.NamedTemporaryFile(suffix='.svr', delete=False) as t: t.write(s)
            convert_textures.conv((h, t.name, dt)); os.unlink(t.name)
        if os.path.exists(dt): return open(dt, 'rb').read()
    return s if s is not b else None

def _conv(ext):
    return lambda b, name: _chain(ext, b, name)

CONVERTERS = {e: ('%s%s%s%s' % (_tag, e.replace('.', '-'), '-dt' if (_dt and e == '.svr' and e not in _prev) else '',
                                 '-' + _prev[e][0] if e in _prev else ''), _conv(e))
              for e in ('.svr', '.fco', '.fte')}
