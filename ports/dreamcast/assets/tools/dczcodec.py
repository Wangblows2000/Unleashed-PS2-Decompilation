"""Stream codec of 'DCZ3' / 'DCZ4' AFS entries (LZ4 sequences, src/platform/dc_lzs.h) for the build and check tools.

lz_compress(buf) -> stream (len(buf) <= 64 KiB; verified against the runtime decoder inside the library).
lz_decompress(stream, raw_len) -> bytes.
stream_decode(lz, stream, raw_len) -> bytes: lz False = raw DEFLATE ('DCZ1' / 'DCZ2', old discs).
LZ_TAGS: entry tags whose streams are LZ; entry layouts are those of 'DCZ1' ('DCZ3') and 'DCZ2' ('DCZ4').
The C library (assets/tools/dclz.c: the coldlz parsers + the runtime decoder) is compiled on first use into
ports/dreamcast/build/host/ (keyed by its sources); without a C compiler only the pure-Python decoder works."""
import ctypes, hashlib, os, subprocess, zlib

LZ_TAGS = (b'DCZ3', b'DCZ4')
CHUNK = 65536
_HERE = os.path.dirname(os.path.abspath(__file__))
_PORT = os.path.dirname(os.path.dirname(_HERE))
_SRCS = [os.path.join(_HERE, 'dclz.c'), os.path.join(_PORT, 'src/mem/tools/coldlz.c'), os.path.join(_PORT, 'src/mem/dc_lzp.c'),
         os.path.join(_PORT, 'src/mem/dc_lzp.h'), os.path.join(_PORT, 'src/platform/dc_lzs.c'), os.path.join(_PORT, 'src/platform/dc_lzs.h')]
_lib = None

def _load():
    global _lib
    if _lib is not None: return _lib
    key = hashlib.sha1(b''.join(open(p, 'rb').read() for p in _SRCS)).hexdigest()[:12]
    d = os.path.join(_PORT, 'build', 'host')
    so = os.path.join(d, 'libdclz-%s.so' % key)
    if not os.path.exists(so):
        os.makedirs(d, exist_ok=True)
        tmp = so + '.%d.tmp' % os.getpid()
        subprocess.run([os.environ.get('HOSTCC', 'cc'), '-O2', '-shared', '-fPIC', _SRCS[0], '-o', tmp], check=True)
        os.replace(tmp, so)
    _lib = ctypes.CDLL(so)
    _lib.dclz_compress.restype = ctypes.c_uint32
    _lib.dclz_compress.argtypes = [ctypes.c_char_p, ctypes.c_uint32, ctypes.c_char_p]
    _lib.dclz_decompress.restype = ctypes.c_int
    _lib.dclz_decompress.argtypes = [ctypes.c_char_p, ctypes.c_uint32, ctypes.c_char_p, ctypes.c_uint32, ctypes.c_uint32]
    return _lib

def lz_compress(buf):
    buf = bytes(buf)
    if not buf: return b''
    if len(buf) > CHUNK: raise ValueError('lz_compress: %d bytes (a stream holds at most %d)' % (len(buf), CHUNK))
    dst = ctypes.create_string_buffer(2 * CHUNK)
    n = _load().dclz_compress(buf, len(buf), dst)
    if not n: raise RuntimeError('lz_compress: the runtime decoder did not reproduce the input')
    return dst.raw[:n]

def _py_decompress(z, raw_len):
    out = bytearray(); i = 0
    while len(out) < raw_len:
        t = z[i]; i += 1; L = t >> 4
        if L == 15:
            while True:
                b = z[i]; i += 1; L += b
                if b != 255: break
        out += z[i:i + L]; i += L
        if len(out) >= raw_len: break
        off = z[i] | z[i + 1] << 8; i += 2; M = t & 15
        if M == 15:
            while True:
                b = z[i]; i += 1; M += b
                if b != 255: break
        M += 4
        if not off or off > len(out): raise ValueError('lz_decompress: bad offset')
        for _ in range(M): out.append(out[-off])
    if len(out) != raw_len: raise ValueError('lz_decompress: %d bytes, expected %d' % (len(out), raw_len))
    return bytes(out)

def lz_decompress(z, raw_len):
    z = bytes(z)
    if not raw_len: return b''
    try: lib = _load()
    except (OSError, subprocess.CalledProcessError): return _py_decompress(z, raw_len)
    out = ctypes.create_string_buffer(raw_len)
    if lib.dclz_decompress(z, len(z), out, raw_len, 0): raise ValueError('lz_decompress: corrupt stream')
    return out.raw

def stream_decode(lz, z, raw_len):
    if lz: return lz_decompress(z, raw_len)
    r = zlib.decompress(bytes(z), -15)
    if len(r) != raw_len: raise ValueError('inflate: %d bytes, expected %d' % (len(r), raw_len))
    return r

if __name__ == '__main__':   # self-test: python3 assets/tools/dczcodec.py
    import random
    random.seed(7)
    for n in (1, 3, 4, 5, 17, 255, 4096, 65535, 65536):
        for kind in range(4):
            b = (bytes(random.randrange(256) for _ in range(n)), bytes(n), bytes(random.choice(b'abc') for _ in range(n)),
                 (b'0123456789abcdef' * 4096)[:n - 1] + b'z')[kind][:n]
            z = lz_compress(b)
            assert lz_decompress(z, n) == b and _py_decompress(z, n) == b, (n, kind)
            for cut in (1, n // 2, n - 1):
                if 0 < cut < n: assert lz_decompress(z, cut) == b[:cut], (n, kind, cut)
    print('dczcodec: ok')
