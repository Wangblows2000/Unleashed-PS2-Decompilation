"""build_dc_afs plugin: the models inside particle leaves (.nep) get native mesh packets like .sno files (afs_plugin.py convert).

A .nep is a list of chunks (pvrtex.nep_chunks); type 1 is a whole NSIF model, which the game reads with the .sno loader's own calls.  The chunk keeps its header; its data and total sizes
follow the smaller model, and the list is walked by the totals (func_000DD850), so nothing else has an offset to change.  Runs after the texture converter of the same leaves."""
import hashlib, importlib.util, os, struct, sys
_D = os.path.dirname(os.path.abspath(__file__))
def _load(name, path):
    s = importlib.util.spec_from_file_location(name, path); m = importlib.util.module_from_spec(s); s.loader.exec_module(m); return m
_sno = _load('nep_sno', os.path.join(_D, 'afs_plugin.py'))
sys.path.insert(0, os.path.join(_D, '..', 'pvrtex'))
import pvrtex

def models(b, name=''):
    """.nep -> the same with NM1 mesh packets in its models; None = no model with one"""
    ch = pvrtex.nep_chunks(b)
    if ch is None: return None
    out, done = bytearray(), 0
    for p, t, hs, ds, ts in ch[:-1]:
        r = _sno.convert(b[p + hs:p + hs + ds], name) if t == 1 else None
        if r is None: out += b[p:p + ts]; continue
        tot = (hs + len(r) + 31) & ~31; h = bytearray(b[p:p + hs]); struct.pack_into('<II', h, 8, len(r), tot)
        out += h + r + bytes(tot - hs - len(r)); done += 1
    return bytes(out + b[ch[-1][0]:]) if done else None

_prev = getattr(sys.modules.get('__main__'), 'CONVERTERS', {}).get('.nep', ('', None))
def convert(b, name=''):
    t = _prev[1](b, name) if _prev[1] else None
    r = models(b if t is None else t, name)
    return t if r is None else r

_h = hashlib.sha1(open(os.path.abspath(__file__), 'rb').read() + _sno.CONVERTERS['.sno'][0].encode() + _prev[0].encode()).hexdigest()[:8]
CONVERTERS = {'.nep': ('nep-nm1-' + _h, convert)}
