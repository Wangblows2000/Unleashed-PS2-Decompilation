"""build_dc_afs plugin: a stage's hidden lists (assets/hidden/MD5.hid, MD5: of its clip_cube.wcb; made by hidden.py from the same disc's data) go behind its clip boxes.
The game reads as many boxes as the file's head says; src/platform/dc_hidden.c finds the table after them.  A stage without lists keeps its file."""
import glob, hashlib, os, struct
_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'hidden')
_FILES = sorted(glob.glob(os.path.join(_DIR, '*.hid')))

def convert(b, name=''):
    f = os.path.join(_DIR, hashlib.md5(b).hexdigest() + '.hid')
    if b[:4] != b'CUB.' or not os.path.exists(f): return None
    t = open(f, 'rb').read()
    if len(b) != 0x20 + 0xA0 * struct.unpack_from('<I', b, 8)[0] or t[:4] != b'HID1' or struct.unpack_from('<I', t, 12)[0] & 0xFFFFF != len(t): raise ValueError('hidden lists: ' + f)
    return b + t

_h = hashlib.sha1(open(os.path.abspath(__file__), 'rb').read())
for _f in _FILES: _h.update(os.path.basename(_f).encode() + open(_f, 'rb').read())
CONVERTERS = {'.wcb': ('hid1-' + _h.hexdigest()[:8], convert)} if _FILES else {}   # no lists in the tree: no converter (build_dc_afs stops at one that converts nothing)
