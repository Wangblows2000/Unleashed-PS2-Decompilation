"""build_dc_afs plugin: a stage's hidden lists (assets/hidden/MD5.hid, MD5: of its clip_cube.wcb; made by hidden.py from the same disc's data) go behind its clip boxes,
and behind those the rings that course hides (MD5.rng, hidden_rings.py; made for the same models: its check word).
The game reads as many boxes as the file's head says; src/platform/dc_hidden.c finds the table after them.  A stage without lists keeps its file."""
import glob, hashlib, os, struct, zlib
_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'hidden')
_FILES = sorted(glob.glob(os.path.join(_DIR, '*.hid')) + glob.glob(os.path.join(_DIR, '*.rng')))
ROOM = 8192      # both together: they lie in the game's own heap

def convert(b, name=''):
    f = os.path.join(_DIR, hashlib.md5(b).hexdigest() + '.hid')
    if b[:4] != b'CUB.' or not os.path.exists(f): return None
    t = open(f, 'rb').read()
    if len(b) != 0x20 + 0xA0 * struct.unpack_from('<I', b, 8)[0] or t[:4] != b'HID1' or struct.unpack_from('<I', t, 12)[0] & 0xFFFFF != len(t): raise ValueError('hidden lists: ' + f)
    g = f[:-4] + '.rng'
    if not os.path.exists(g): return b + t
    r = open(g, 'rb').read(); n = struct.unpack_from('<H', t, 8)[0]
    if r[:4] != b'RNG1' or struct.unpack_from('<I', r, 12)[0] & 0xFFFFF != len(r) or struct.unpack_from('<I', r, 4)[0] != zlib.crc32(t[16:16 + 4 * n]): raise ValueError('rings behind course: ' + g)
    if len(t) + len(r) > ROOM: raise ValueError(f'hidden lists and rings: {len(t)} + {len(r)} bytes, room for {ROOM}: ' + g)
    return b + t + r[:4] + t[4:8] + r[8:]      # in the game the block names the table before it: what an older file left in the heap behind a table without rings is not taken

_h = hashlib.sha1(open(os.path.abspath(__file__), 'rb').read())
for _f in _FILES: _h.update(os.path.basename(_f).encode() + open(_f, 'rb').read())
CONVERTERS = {'.wcb': ('hid1-' + _h.hexdigest()[:8], convert)} if _FILES else {}   # no lists in the tree: no converter (build_dc_afs stops at one that converts nothing)
