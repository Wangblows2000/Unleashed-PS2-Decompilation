#!/usr/bin/env python3
"""Build-time PVR texture pack (PVRTEX.BIN): every GS IMAGE transfer the game can make for a texture asset, converted
once into the PowerVR2-native form the runtime backend (src/pvr/gs_pvr.c) binds without any per-texel work.

usage:
  pvrtex.py svr   ASSETS_DIR OUT_DIR [--jobs N] [--limit N]   all unique .svr of the inventory -> OUT_DIR/PVRTEX.BIN
                                                              + OUT_DIR/coverage.csv (per manifest row) + stats
  pvrtex.py xfers LIST.bin OUT.bin [SVR ...]                  explicit transfer list (tests/pvr) [+ .svr files]
  native leaves (the game's form): afs_plugin.py -> leaf_svr / leaf_embedded, records inside the asset (PVN1)

Identity: a record is keyed by pvr_hash(transfer bytes) + byte count (src/pvr/pvr_hash.h, compiled for the host
here, so both sides run one source). The original asset bytes are not modified: the game parses and uploads them
as before; the backend hashes each completed IMAGE transfer and binds the record's native data instead.

Transfers of an SVR (reproduced from the original upload builder func_00534AB0 / func_00538C00 and the PSM table
at 0x817C20 of SLUS_218.46: {bpp, x shift, y shift, min w, min h} per PSM):
  CLUT  (indexed): CT16 (pf 8) / CT32 (pf 9), 8x2 for 16 colours, 16x16 for 256.
  level (per mip level, offsets rounded to 16): with w >= min_w and h >= min_h the level is uploaded as PSMCT32
        (w >> xs, h >> ys) = data stored in GS memory order of its PSM ("swizzled"); else in its own PSM, w x h.
        T8 128x64 (1,1), T4 128x128 (1,2), CT16 64x64 (0,1), CT32 2048 (never). Levels of >= 0x7FFF1 bytes are
        sent in 2^k row bands (one transfer each): the first band carries the record, the others are covered.
Native forms (bit-exact with the runtime converter they replace, which stays in gs_pvr.c only under
GS_PVR_DEV_CONVERT, except VQ):
  T4   -> PAL4 twiddled (indices unchanged) + CLUT record: ARGB8888 palette entries (CSM1 order resolved, alpha
          0x80 -> 255); palette RAM units are shared by CLUT identity.
  T8   -> colour baked with the CLUT the asset pairs it with (record aux = CLUT identity, checked at bind time):
          VQ (PVR 2x2 vector quantisation, pvrtex small codebook) when its PSNR against the exact image is >= --vq-psnr
          (default 35 dB) and it is smaller, else RGB565 / ARGB1555 / ARGB4444 by alpha content (exact).
          Reason: 2870 of 2877 256-colour CLUTs are distinct and 682 AFS entries hold > 4 of them, while palette
          RAM holds 4 banks of 256, so PAL8 would need runtime colour baking.
  CT32 -> RGB565 / ARGB1555 / ARGB4444 by alpha content, CT16 -> ARGB1555 (also the CT16-in-CT32 GS memory order
          of uploads >= 64x64, which the runtime converter never handled), CT24 -> RGB565.
  Mip levels > 0 are covered without data (the backend samples level 0). Banded levels: the record (key = first band,
  flags bits 4-5 = bands - 1) holds the whole level; the other bands are covered records whose aux = first band's
  hash low word, which the backend checks before binding.
"""
import csv, ctypes, hashlib, os, re, struct, subprocess, sys
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..'))
import join, svr  # noqa: E402  (map8 / map4 swizzle maps, header parser)

MAGIC, VERSION = 0x58545650, 1            # 'PVTX'
K_TEX, K_CLUT, K_KNOWN = 1, 2, 3
FL_BAKED, FL_VQ = 4, 8                    # record flags (bits 0-1: alpha kind 0 opaque / 1 binary / 2 graded; bits 4-5: bands - 1)
FL_AMIN_SHIFT = 6                         # bits 6-7: lowest GS texel alpha of the view (the game's alpha test, src/pvr
                                          # gs_pvr.c PT -> OP): 0 some texel 0 / unknown, 1 all >= 1, 2 all >= 0x80
PAL4_MASK = 1 << 16                       # aux of an unbaked PAL4 record: this bit | mask of the palette indices used
F_VQ = 1 << 30
PVRTEX_BIN = os.path.expanduser('~/src/pvrtex/pvrtex')
VQ_PSNR = 35.0
# KOS PVR_TXRFMT_* (dc/pvr.h)
F_ARGB1555, F_RGB565, F_ARGB4444, F_PAL4, F_PAL8 = 0 << 27, 1 << 27, 2 << 27, 5 << 27, 6 << 27
PSM_TABLE = {0x00: (32, 0, 0, 2048, 2048), 0x01: (24, 0, 0, 2048, 2048), 0x02: (16, 0, 1, 64, 64),
             0x0A: (16, 0, 1, 64, 64), 0x13: (8, 1, 1, 128, 64), 0x14: (4, 1, 2, 128, 128)}
SPLIT = 0x7FFF1

# ---------------------------------------------------------------- hash (host build of src/pvr/pvr_hash.h)
_lib = None
def _hashlib(outdir):
    global _lib
    if _lib is None:
        so = os.path.join(outdir, 'libpvrhash.so'); src = os.path.join(HERE, 'pvrhash.c')
        hdr = os.path.join(HERE, '..', '..', '..', 'src', 'pvr', 'pvr_hash.h')
        if not os.path.exists(so) or os.path.getmtime(so) < max(os.path.getmtime(src), os.path.getmtime(hdr)):
            tmp = f'{so}.{os.getpid()}.tmp'   # per-process: AFS --jobs workers may build it concurrently
            subprocess.check_call(['cc', '-O2', '-shared', '-fPIC', '-o', tmp, src]); os.replace(tmp, so)
        _lib = ctypes.CDLL(so); _lib.pvr_hash_buf.restype = ctypes.c_uint64
        _lib.pvr_hash_buf.argtypes = [ctypes.c_char_p, ctypes.c_uint32]
    return _lib
def phash(b): return _lib.pvr_hash_buf(bytes(b), len(b))

# ---------------------------------------------------------------- layouts
def spread(v):
    v = v.astype(np.uint32)
    v = (v | (v << 8)) & 0x00FF00FF; v = (v | (v << 4)) & 0x0F0F0F0F
    v = (v | (v << 2)) & 0x33333333; return (v | (v << 1)) & 0x55555555

def twid(w, h):
    """PVR twiddled texel index of raster (x, y): square mn x mn blocks along the long side (as gs_pvr.c TWID)."""
    mn = min(w, h); sh = mn.bit_length() - 1; m = mn - 1
    y, x = np.mgrid[0:h, 0:w].astype(np.uint32)
    return ((spread(y & m) | (spread(x & m) << 1)) + (((x >> sh) + (y >> sh)) << (2 * sh))).ravel()

# GS local memory tables (PSMCT32 / PSMCT16 block and column order)
BLK32 = np.array([[0, 1, 4, 5, 16, 17, 20, 21], [2, 3, 6, 7, 18, 19, 22, 23], [8, 9, 12, 13, 24, 25, 28, 29],
                  [10, 11, 14, 15, 26, 27, 30, 31]])
BLK16 = np.array([[0, 2, 8, 10], [1, 3, 9, 11], [4, 6, 12, 14], [5, 7, 13, 15], [16, 18, 24, 26], [17, 19, 25, 27],
                  [20, 22, 28, 30], [21, 23, 29, 31]])
COL32 = np.array([[0, 1, 4, 5, 8, 9, 12, 13], [2, 3, 6, 7, 10, 11, 14, 15], [16, 17, 20, 21, 24, 25, 28, 29],
                  [18, 19, 22, 23, 26, 27, 30, 31], [32, 33, 36, 37, 40, 41, 44, 45], [34, 35, 38, 39, 42, 43, 46, 47],
                  [48, 49, 52, 53, 56, 57, 60, 61], [50, 51, 54, 55, 58, 59, 62, 63]])
COL16 = np.array([[0, 2, 8, 10, 16, 18, 24, 26, 1, 3, 9, 11, 17, 19, 25, 27],
                  [4, 6, 12, 14, 20, 22, 28, 30, 5, 7, 13, 15, 21, 23, 29, 31],
                  [32, 34, 40, 42, 48, 50, 56, 58, 33, 35, 41, 43, 49, 51, 57, 59],
                  [36, 38, 44, 46, 52, 54, 60, 62, 37, 39, 45, 47, 53, 55, 61, 63],
                  [64, 66, 72, 74, 80, 82, 88, 90, 65, 67, 73, 75, 81, 83, 89, 91],
                  [68, 70, 76, 78, 84, 86, 92, 94, 69, 71, 77, 79, 85, 87, 93, 95],
                  [96, 98, 104, 106, 112, 114, 120, 122, 97, 99, 105, 107, 113, 115, 121, 123],
                  [100, 102, 108, 110, 116, 118, 124, 126, 101, 103, 109, 111, 117, 119, 125, 127]])

def ct16_in_ct32(w, h):
    """Raster CT16 texel (x, y) -> halfword index into data uploaded as PSMCT32 (w, h/2) with TBW = w/64."""
    bw = max(w // 64, 1)
    y, x = np.mgrid[0:h, 0:w]
    a16 = ((y // 64) * bw + x // 64) * 4096 + BLK16[(y % 64) // 8, (x % 64) // 16] * 128 + COL16[y % 8, x % 16]
    Y, X = np.mgrid[0:max(h // 2, 1), 0:w]                       # inverse of the CT32 upload address
    a32 = ((Y // 32) * bw + X // 64) * 2048 + BLK32[(Y % 32) // 8, (X % 64) // 8] * 64 + COL32[Y % 8, X % 8]
    inv = np.full(a32.max() + 1, -1, np.int64); inv[a32.ravel()] = (Y * w + X).ravel()
    word = inv[(a16 >> 1).ravel()]
    assert (word >= 0).all()
    return word * 2 + (a16.ravel() & 1)

# ---------------------------------------------------------------- conversion (mirrors gs_pvr.c view_convert / clut_read)
def clut_entries(raw, dpsm, cnt):
    """ARGB8888 palette table t: the runtime writes t[csa*16 + i] (cnt >= 256) or t[i] (cnt < 256) to palette RAM."""
    if dpsm == 0:
        c = np.frombuffer(raw[:cnt * 4], '<u4').astype(np.uint32)
        r, g, b, a = c & 255, (c >> 8) & 255, (c >> 16) & 255, c >> 24
        a = np.where(a >= 128, 255, a * 2)
    else:
        c = np.frombuffer(raw[:cnt * 2], '<u2').astype(np.uint32)
        r, g, b = (c & 31) << 3, ((c >> 5) & 31) << 3, ((c >> 10) & 31) << 3
        r, g, b = r | (r >> 5), g | (g >> 5), b | (b >> 5); a = np.where(c >> 15, 255, 0)
    t = (a << 24) | (r << 16) | (g << 8) | b
    if cnt >= 256:
        j = np.arange(cnt); j = (j & ~0x18) | ((j & 8) << 1) | ((j & 0x10) >> 1); t = t[j]
    return t.astype('<u4').tobytes()

def pal128(t):
    """256 ARGB8888 entries -> (map: old index -> new, the 256 new entries: 128 colours, then 0). The nearest colours (as seen on black and on
    white, weighted by the entries they stand for) become one, a pair at a time; alpha 0 and 255 stay what they are. From the palette alone: textures
    with one palette share its units by the transfer's hash, so all of them need the same map."""
    p = np.asarray(t, np.uint32); a = (p >> 24).astype(float); c = np.stack([p >> 16 & 255, p >> 8 & 255, p & 255], 1) * (a[:, None] / 255)
    f = np.concatenate([c, c + 255 - a[:, None]], 1)
    k = np.where(p >> 24 == 0, 0, np.where(p >> 24 == 255, 2, 1))
    n = np.ones(256); at = np.arange(256); live = np.ones(256, bool)
    D = ((f[:, None] - f[None]) ** 2).sum(2) * .5; D[k[:, None] != k[None]] = np.inf; np.fill_diagonal(D, np.inf)
    for _ in range(128):
        i, j = divmod(int(D.argmin()), 256); i, j = min(i, j), max(i, j)
        f[i] = (f[i] * n[i] + f[j] * n[j]) / (n[i] + n[j]); n[i] += n[j]; at[at == j] = i; live[j] = False; D[j] = D[:, j] = np.inf
        d = ((f - f[i]) ** 2).sum(1) * (n * n[i] / (n + n[i])); d[~live | (k != k[i])] = np.inf; d[i] = np.inf; D[i] = D[:, i] = d
    u = np.flatnonzero(live); m = np.searchsorted(u, at)
    al = 255 - (f[u, 3:] - f[u, :3]).mean(1); al = np.where(k[u] == 0, 0, np.where(k[u] == 2, 255, np.clip(np.round(al), 1, 254)))
    q = np.clip(np.round(f[u, :3] * 255 / np.maximum(al, 1)[:, None]), 0, 255).astype(np.uint32); q[k[u] == 0] = 0
    o = np.zeros(256, np.uint32); o[:128] = al.astype(np.uint32) << 24 | q[:, 0] << 16 | q[:, 1] << 8 | q[:, 2]
    return m.astype(np.uint8), o

def alevel(a):
    """FL_AMIN level of converted alpha (GS alpha a >= 0x80 -> 255, else 2a: 255 <=> a >= 0x80, > 0 <=> a >= 1)"""
    a = np.asarray(a)
    return 2 if (a == 255).all() else 1 if (a > 0).all() else 0

def pack16(kind, argb):
    a, r, g, b = argb >> 24, (argb >> 16) & 255, (argb >> 8) & 255, argb & 255
    if kind == 0: v = ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)
    elif kind == 1: v = ((a >= 0x80).astype(np.uint32) << 15) | ((r >> 3) << 10) | ((g >> 3) << 5) | (b >> 3)
    else: v = ((a >> 4) << 12) | ((r >> 4) << 8) | ((g >> 4) << 4) | (b >> 4)
    return v.astype(np.uint16)

def view_native(raw, dpsm, rrw, rrh, psm, w, h, info=None):
    """(fmt, alpha_kind, native bytes) of TEX0 view (psm, w, h) at offset 0 of an upload, or (None, reason, None).
    info (dict): receives 'alevel' (FL_AMIN level of a direct view's alpha as drawn: CT32 converted, CT16 bit 15 -> 255 / 0,
    CT24 opaque; the backend does not apply TEXA, so this is what the PVR alpha-tests)."""
    if not (8 <= w <= 1024 and 8 <= h <= 1024): return None, 'size outside PVR range', None
    nb = len(raw); a8 = np.frombuffer(raw, np.uint8); tw = twid(w, h)
    pal = 8 if psm == 0x13 else 4 if psm == 0x14 else 0
    if pal:
        swz = False
        if dpsm == psm: sw = rrw
        elif dpsm == 0 and ((pal == 8 and w >= 128 and h >= 64) or (pal == 4 and w >= 128 and h >= 128)) \
                and nb * 2 >= w * h * (2 if pal == 8 else 1): swz = True
        elif dpsm == 0: sw = rrw * (4 if pal == 8 else 8)
        else: return None, 'unsupported upload/TEX0 PSM', None
        if swz:
            if pal == 8: idx = a8[svr.map8(w, h) % nb]
            else:
                n = svr.map4(w, h); idx = (a8[(n >> 1) % nb] >> ((n & 1) * 4)) & 15
        else:
            y = np.minimum(np.arange(h), rrh - 1); x = np.minimum(np.arange(w), sw - 1)
            i = (y[:, None] * sw + x[None, :]).ravel()
            idx = a8[i] if pal == 8 else (a8[i >> 1] >> ((i & 1) * 4)) & 15
        out = np.zeros(w * h, np.uint8); out[tw] = idx
        if pal == 8: return F_PAL8, 0, out.tobytes()
        return F_PAL4, 0, (out[0::2] | (out[1::2] << 4)).astype(np.uint8).tobytes()
    if psm in (2, 0x0A) and dpsm == 0 and w >= 64 and h >= 64:      # CT16 stored as CT32 (GS memory order)
        hw = np.frombuffer(raw, '<u2'); c = hw[ct16_in_ct32(w, h) % len(hw)].astype(np.uint32)
        v = ((c >> 15) << 15) | ((c & 31) << 10) | (((c >> 5) & 31) << 5) | ((c >> 10) & 31)
        if info is not None: info['alevel'] = 2 if (c >> 15).all() else 0
        out = np.zeros(w * h, np.uint16); out[tw] = v; return F_ARGB1555, 1, out.tobytes()
    if not (dpsm == psm or (psm in (2, 0x0A) and dpsm in (2, 0x0A))) or dpsm not in (0, 1, 2, 0x0A):
        return None, 'unsupported upload/TEX0 PSM', None
    y = np.minimum(np.arange(h), rrh - 1); x = np.minimum(np.arange(w), rrw - 1)
    i = (y[:, None] * rrw + x[None, :]).ravel()
    if dpsm == 0:
        c = np.frombuffer(raw[:rrw * rrh * 4], '<u4').astype(np.uint32)[i]
        al = c >> 24
        kind = 0 if (al >= 0x80).all() else 2 if ((al > 0) & (al < 0x80)).any() else 1
        a = np.where(al >= 0x80, 255, al * 2)
        if info is not None: info['alevel'] = alevel(a)
        argb = (a << 24) | ((c & 255) << 16) | (((c >> 8) & 255) << 8) | ((c >> 16) & 255)
        v = pack16(kind, argb)
    elif dpsm == 1:
        p = a8[:rrw * rrh * 3].reshape(-1, 3).astype(np.uint32)[i]; kind = 0
        if info is not None: info['alevel'] = 2
        v = pack16(0, (255 << 24) | (p[:, 0] << 16) | (p[:, 1] << 8) | p[:, 2])
    else:
        c = np.frombuffer(raw[:rrw * rrh * 2], '<u2').astype(np.uint32)[i]; kind = 1
        if info is not None: info['alevel'] = 2 if (c >> 15).all() else 0
        v = ((c >> 15) << 15) | ((c & 31) << 10) | (((c >> 5) & 31) << 5) | ((c >> 10) & 31)
    out = np.zeros(w * h, np.uint16); out[tw] = v
    return (F_RGB565, F_ARGB1555, F_ARGB4444)[kind], kind, out.tobytes()

def t8_indices(raw, dpsm, rrw, rrh, w, h):
    fmt, _, nat = view_native(raw, dpsm, rrw, rrh, 0x13, w, h)
    if fmt is None: return None
    return np.frombuffer(nat, np.uint8)[twid(w, h)]           # raster order

class VQEncodeError(RuntimeError):
    '''The VQ encoder itself failed (environment/tool problem): always fatal, never a per-texture "not converted".'''

def vq_encode(argb, w, h, cache):
    """pvrtex VQ (small codebook) of an ARGB8888 raster -> (fmt, cb_bytes + index bytes, psnr) or None."""
    from PIL import Image
    import tempfile
    rgba = np.stack([(argb >> 16) & 255, (argb >> 8) & 255, argb & 255, argb >> 24], -1).astype(np.uint8).reshape(h, w, 4)
    key = hashlib.sha1(rgba.tobytes() + struct.pack('<II', w, h)).hexdigest()
    dt = os.path.join(cache, key + '.dt')
    if not os.path.exists(dt):
        # A fresh tree has no cache dir: without it pvrtex cannot write and every texture silently lost its VQ form
        # (first from-scratch build on the Steam Deck, 2026-12-13: ram_plan forced 0 VQ, AFS entries up to 2x larger).
        os.makedirs(cache, exist_ok=True)
        with tempfile.TemporaryDirectory() as t:
            png = os.path.join(t, 'i.png'); Image.fromarray(rgba, 'RGBA').save(png)
            tmp = f'{dt}.{os.getpid()}.tmp.dt'   # per-process: the same texture can be encoded by two AFS workers
            try: r = subprocess.run([PVRTEX_BIN, '-i', png, '-o', tmp, '-f', 'AUTO', '-c', 'small'], capture_output=True)
            except OSError as e: raise VQEncodeError('pvrtex VQ encoder %s not runnable: %s' % (PVRTEX_BIN, e)) from e
            if r.returncode or not os.path.exists(tmp):   # an encoder failure is a build error, never a quiet non-VQ result
                raise VQEncodeError('pvrtex VQ encode failed (rc %d, %dx%d): %s' % (r.returncode, w, h, r.stderr.decode(errors='replace')[-300:]))
            os.replace(tmp, dt)
    d = open(dt, 'rb').read()
    hs, cbn, ptype = 32 * (d[9] + 1), d[10] + 1, struct.unpack_from('<I', d, 16)[0]
    if not (ptype >> 30) & 1 or struct.unpack_from('<HH', d, 12) != (w, h): return None
    pfmt = (ptype >> 27) & 7
    data = d[hs:hs + cbn * 8 + w * h // 4]
    cb = np.frombuffer(data[:cbn * 8], '<u2').reshape(cbn, 4)
    ind = np.frombuffer(data[cbn * 8:], np.uint8).astype(np.int64) - (256 - cbn)
    y, x = np.mgrid[0:h, 0:w]; bt = twid(w // 2, h // 2).reshape(h // 2, w // 2)
    v = cb[ind[bt[y // 2, x // 2]], (x & 1) * 2 + (y & 1)].astype(np.int64).ravel()
    if pfmt == 1: q = [((v >> 11) & 31) * 255 // 31, ((v >> 5) & 63) * 255 // 63, (v & 31) * 255 // 31, np.full_like(v, 255)]
    elif pfmt == 0: q = [((v >> 10) & 31) * 255 // 31, ((v >> 5) & 31) * 255 // 31, (v & 31) * 255 // 31, (v >> 15) * 255]
    elif pfmt == 2: q = [((v >> 8) & 15) * 17, ((v >> 4) & 15) * 17, (v & 15) * 17, (v >> 12) * 17]
    else: return None
    ref = rgba.reshape(-1, 4).astype(np.float64)
    mse = ((ref - np.stack(q, -1)) ** 2).mean()
    return (pfmt << 27) | F_VQ, data, 10 * np.log10(255.0 ** 2 / max(mse, 1e-9)), cbn * 8

def t4_indices(raw, dpsm, rrw, rrh, w, h):
    fmt, _, nat = view_native(raw, dpsm, rrw, rrh, 0x14, w, h)
    if fmt is None: return None
    p = np.frombuffer(nat, np.uint8); t = np.empty(w * h, np.uint8); t[0::2] = p & 15; t[1::2] = p >> 4
    return t[twid(w, h)]                                      # raster order

def t8_baked(raw, dpsm, rrw, rrh, w, h, clut_raw, clut_dpsm, vq_cache, vq_psnr, bits=8, sh=(0, 0), sha=None):
    """(fmt, flags, data, note) of a T8 view (bits 4: T4) with its CLUT applied at build time (sh: texture diet)."""
    idx = (t8_indices if bits == 8 else t4_indices)(raw, dpsm, rrw, rrh, w, h)
    if idx is None: return None, 0, None, 'unsupported upload/TEX0 PSM'
    pal = np.frombuffer(clut_entries(clut_raw, clut_dpsm, 256 if bits == 8 else 16), '<u4').astype(np.uint32)
    argb = pal[idx]
    if sha:                                                   # join.py's texels, always at their own size
        argb, sh = join.stored(sha, w, h)
        return _direct(argb, w, h, sh, vq_cache, vq_psnr, True)
    red = diet_direct(argb, w, h, sh, vq_cache, vq_psnr, True) if any(sh) else None
    al = argb >> 24
    kind = 0 if (al == 255).all() else 2 if ((al > 0) & (al < 255)).any() else 1
    lv = alevel(al) << FL_AMIN_SHIFT
    out = np.zeros(w * h, np.uint16); out[twid(w, h)] = pack16(kind, argb)
    exact = out.tobytes()
    if vq_cache and w * h >= 64 * 64:
        r = vq_encode(argb, w, h, vq_cache)
        if r and r[2] >= vq_psnr and len(r[1]) < len(exact):
            full = r[0], FL_BAKED | FL_VQ | lv | (0 if r[0] >> 27 & 7 == 1 else 1 if r[0] >> 27 & 7 == 0 else 2), r[1], 'vq %.1f dB' % r[2]
            return red if red and len(red[2]) < len(full[2]) else full   # diet: only when it is smaller than the VQ form
        note = 'vq %.1f dB rejected' % r[2] if r else 'vq failed'
    else: note = ''
    if red: return red
    return (F_RGB565, F_ARGB1555, F_ARGB4444)[kind], FL_BAKED | lv | kind, exact, note

# ---------------------------------------------------------------- transfers of one SVR
def svr_transfers(b, offs=None):
    """[(role, bytes, dpsm, rrw, rrh, view)] in upload order; view = (psm, tw, th) for level 0, else None.
    offs (list): receives each transfer's source offset from the payload start (= header bytes, svr.header 'o')."""
    pf, df, w, h, o, ln = svr.header(b)
    end = o - 8 + ln
    bits = 4 if df in (0x66, 0x67, 0x68, 0x69) else 8 if df in (0x6A, 0x6B, 0x6C, 0x6D) else 0
    if not bits and df not in (0x60, 0x61): raise ValueError('data format 0x%x not handled' % df)
    if pf not in (8, 9): raise ValueError('pixel format %d not handled' % pf)
    psm = 0x14 if bits == 4 else 0x13 if bits == 8 else 0 if pf == 9 else 2
    out, off = [], o
    if bits:
        n = 16 if bits == 4 else 256; psz = n * (4 if pf == 9 else 2)
        out.append(('clut', b[off:off + psz], 0 if pf == 9 else 2, 8 if n == 16 else 16, 2 if n == 16 else 16, None))
        if offs is not None: offs.append(off - o)
        off += psz
    bpp, xs, ys, mw, mh = PSM_TABLE[psm]
    mips = df in (0x61, 0x67, 0x69, 0x6B, 0x6D)
    lw, lh, lev = w, h, 0
    while lw and lh:
        lb = lw * lh * bpp // 8
        if off + lb > end: break
        if lw < mw or lh < mh: up, uw, uh, ubpp = psm, lw, lh, bpp
        else: up, uw, uh, ubpp = 0, lw >> xs, lh >> ys, 32
        nch = 1
        if lb >= SPLIT:
            k = 1
            while (lb >> k) >= SPLIT: k += 1
            nch = 1 << k
        rows = uh // nch; cb = uw * rows * ubpp // 8
        for c in range(nch):
            view = (psm, lw.bit_length() - 1, lh.bit_length() - 1) if lev == 0 and c == 0 else None
            out.append(('level%d' % lev if nch == 1 else 'level%d.%d/%d' % (lev, c, nch), b[off + c * cb:off + (c + 1) * cb],
                        up, uw, rows, view))
            if offs is not None: offs.append(off + c * cb - o)
        off += (lb + 15) & ~15; lev += 1
        if not mips: break
        lw >>= 1; lh >>= 1
    return out

# ---------------------------------------------------------------- pack
class Pack:
    """Records in memory, native data streamed to a side file (deduplicated by content, 32-byte aligned)."""
    def __init__(self, tmp):
        self.recs, self.blobs, self.size, self.tmp = [], {}, 0, tmp
        self.f = open(tmp, 'wb')
    def blob(self, b):
        k = hashlib.sha1(b).digest()
        if k not in self.blobs:
            self.blobs[k] = self.size; pad = (-len(b)) & 31
            self.f.write(b); self.f.write(b'\0' * pad); self.size += len(b) + pad
        return self.blobs[k]
    def add(self, h, usize, kind, psm=0, tw=0, th=0, flags=0, fmt=0, data=b'', aux=0):
        off = self.blob(data) if data else 0
        r = (h >> 32, h & 0xFFFFFFFF, usize, kind, psm, tw | (th << 4), flags, fmt, off, len(data), aux)
        self.recs.append(r)
    def write(self, path):
        import shutil
        self.f.close()
        recs = sorted(set(self.recs))
        hdr_sz, rec_sz = 32, 32 * len(recs)
        data_off = (hdr_sz + rec_sz + 31) & ~31
        ntex = sum(1 for r in recs if r[3] == K_TEX); nclut = sum(1 for r in recs if r[3] == K_CLUT)
        with open(path + '.tmp', 'wb') as f:
            f.write(struct.pack('<8I', MAGIC, VERSION, len(recs), hdr_sz, data_off, self.size, ntex, nclut))
            for r in recs: f.write(struct.pack('<3I4B4I', *r))
            f.write(b'\0' * (data_off - hdr_sz - rec_sz))
            with open(self.tmp, 'rb') as d: shutil.copyfileobj(d, f, 1 << 20)
        os.replace(path + '.tmp', path); os.remove(self.tmp)
        return len(recs), ntex, nclut, data_off + self.size

CLUT_HALF = 128             # aux of a CLUT record of 256 entries whose texels name only the first 128 (pal128)
CLUT_DROPPED = 0xFFFFFFFE   # aux of a KNOWN record standing for a CLUT transfer whose entries are never read

# ---------------------------------------------------------------- texture diet (16 MiB: stage file buffers + VRAM)
# Fixed build policy (docs/PVR.md "Texture diet"; the record format change makes it part of the afs_plugin cache tag).
# User directive 2026-12-13: every non-UI texture may be stored at down to 1/5 of its resolution per side (goal 33 ms
# frames on stock 16 MiB: texture bytes cost VRAM, which squeezes the VRAM L2 code cache, game-heap pages that ANON
# paging cycles, and upload CPU in gs_pvr.c). Power-of-two PVR sizes give 1/4 per side as the deepest step.
# DIET[class] = tiers (min larger side, shift per side), first match wins; each side keeps >= DIET_MIN texels (its
# shift is lowered until it does). World and effects: larger side >= 256 (the heaviest views: ~14% of the converted
# bytes) -> 1/8 per side (1/64 of the texels; 1/6 is no PVR size, 1/8 is the next power of two beyond 1/5), 128 -> 1/4
# per side (1/16 of the texels; these hold ~85% of the world texel bytes), 32 or 64 -> 1/2 per side (small tiling detail would turn to mush at 1/4),
# smaller: full size. Player characters ('chr', always on screen, 140 KB in all): 1/2 per side from 32 up. UI ('ui',
# path_class) and button prompts ('btn') are never reduced; PAL8 views never. The record's fmt bits 0-1 / 2-3 (FMT_NS) carry the U / V shift; the game still uploads
# the original transfer sizes and draws with its TEX0 TW/TH: src/pvr/gs_pvr.c keeps the UVs normalized to TW/TH and
# sizes the PVR texture from the record (pvrtex.h PVTX_FMT_NS), so a reduced texture maps exactly like the original.
# Filter: box, colour weighted by alpha (premultiplied average: no dark fringes); binary-alpha sources stay binary, so
# alpha-tested cut-outs keep their 1555 / PT form; a texel is kept from half coverage, or less where thin parts would
# fail the game's alpha test (cut_level; hw-order 2026-12-22: palm crowns kept 5% of their texture, 28% on the PS2). A cut-out whose
# pattern would be lost (nets, grilles) is reduced less, as far as the pattern stays (cut_shift; hw-water 2026-12-24: 23 of 383). Mip levels > 0 carry
# no data (the backend samples level 0), so the chain stays consistent.
# Formats at the reduced size: direct and baked views -> 16-bit or VQ (class gate VQ_GATE, also for direct CT32 /
# CT16 / CT24 views, which are 16-bit otherwise; a full-size VQ form that is smaller wins); PAL4 stays PAL4 (indices
# chosen per block as the palette entry closest to the block average, with the SVR's own CLUT).
FMT_NS = 15
DIET_MIN = 8
DIET = {'world': ((256, 3), (128, 2), (32, 1)), 'fx': ((256, 3), (128, 2), (32, 1)), 'chr': ((32, 1),)}

def ns_bits(s): return s[0] | s[1] << 2
def ns_of(fmt): return fmt & 3, (fmt >> 2) & 3

def diet_shift(cls, w, h):
    '''(u, v) reduction shifts of a level-0 view (w, h) of class cls ((0, 0): stored at full size)'''
    for side, s in DIET.get(cls, ()):
        if max(w, h) >= side:
            return tuple(max(0, min(s, n.bit_length() - 1 - (DIET_MIN.bit_length() - 1))) for n in (w, h))
    return (0, 0)

def untwid16(fmt, nat, w, h):
    '''twiddled 16-bit PVR texels -> ARGB8888 raster (exact expansion of the stored bits)'''
    v = np.frombuffer(nat, '<u2').astype(np.uint32)[twid(w, h)]
    pf = (fmt >> 27) & 7
    if pf == 1: a, r, g, b = np.full_like(v, 255), ((v >> 11) & 31) * 255 // 31, ((v >> 5) & 63) * 255 // 63, (v & 31) * 255 // 31
    elif pf == 0: a, r, g, b = (v >> 15) * 255, ((v >> 10) & 31) * 255 // 31, ((v >> 5) & 31) * 255 // 31, (v & 31) * 255 // 31
    else: a, r, g, b = (v >> 12) * 17, ((v >> 8) & 15) * 17, ((v >> 4) & 15) * 17, (v & 15) * 17
    return (a << 24) | (r << 16) | (g << 8) | b

def _planes(argb):
    return np.stack([(argb >> 24) & 255, (argb >> 16) & 255, (argb >> 8) & 255, argb & 255], -1).astype(np.float64)

CUT_STRAY = 0.01                          # share of texels with a graded alpha up to which a texture counts as binary
def _pass_area(a, W, H):
    '''share of a W x H grid over the texture (alpha plane a) where the bilinear alpha is full: what the game's alpha test
    (GREATER 127, linear filter) keeps'''
    return _pass_mask(a, W, H).mean()
def cut_level(a, am, w, h):
    '''box alpha from which a reduced cut-out texel is opaque: half, or lower where that keeps under 90% of the area the
    original keeps in the alpha test (bars and leaves thinner than a reduced texel): the level that comes closest'''
    want = _pass_area(a, 2 * w, 2 * h)
    err = lambda t: abs(_pass_area(np.where(am >= t, 255.0, 0.0), 2 * w, 2 * h) - want)
    if err(127.5) <= 0.1 * want or _pass_area(np.where(am >= 127.5, 255.0, 0.0), 2 * w, 2 * h) > want: return 127.5
    return min((127.5, 112, 96, 80, 64, 48), key=err)

CUT_KEEP, CUT_AREA = 0.4, 0.05
def _pass_mask(a, W, H):
    '''the W x H grid of _pass_area as a mask'''
    h, w = a.shape; y = (np.arange(H) + .5) / H * h - .5; x = (np.arange(W) + .5) / W * w - .5
    y0, x0 = np.floor(y).astype(int), np.floor(x).astype(int); fy, fx = (y - y0)[:, None], (x - x0)[None]
    g = lambda i, j: a[i % h][:, j % w]
    v = (g(y0, x0) * (1 - fx) + g(y0, x0 + 1) * fx) * (1 - fy) + (g(y0 + 1, x0) * (1 - fx) + g(y0 + 1, x0 + 1) * fx) * fy
    return v >= 254.5
def cut_shift(argb, w, h, s):
    '''the shifts up to s at which a cut-out texture keeps its pattern: a net or a grille whose holes are smaller than a reduced
    texel closes to solid blocks with a few square holes whatever the level.  Kept: the drawn and the original mask agree
    clearly better than two unrelated masks of the same areas (Cohen's kappa >= CUT_KEEP), or differ on <= CUT_AREA of the texture'''
    al = (argb >> 24) & 255
    if ((al > 0) & (al < 255)).mean() > CUT_STRAY or not (al < 128).any(): return tuple(s)
    a = al.reshape(h, w).astype(np.float64); m0 = _pass_mask(a, 2 * w, 2 * h); p0 = m0.mean()
    for k in range(max(s), 0, -1):
        t = min(s[0], k), min(s[1], k); r = (box_down(argb, w, h, t) >> 24).reshape(h >> t[1], w >> t[0]).astype(np.float64)
        m = _pass_mask(r, 2 * w, 2 * h); p, same = m.mean(), (m == m0).mean(); rnd = p0 * p + (1 - p0) * (1 - p)
        if 1 - same <= CUT_AREA or same - rnd >= CUT_KEEP * (1 - rnd): return t
    return 0, 0

def box_down(argb, w, h, s):
    '''ARGB8888 raster (w, h) -> (w >> su, h >> sv): alpha-weighted box filter; binary alpha (but for a few stray texels)
    stays binary (cut_level)'''
    fu, fv = 1 << s[0], 1 << s[1]; nw, nh = w >> s[0], h >> s[1]
    c = _planes(argb).reshape(nh, fv, nw, fu, 4)
    a = c[..., 0]; wsum = a.sum((1, 3))
    rgb = np.where(wsum[..., None] > 0, (c[..., 1:] * a[..., None]).sum((1, 3)) / np.maximum(wsum, 1)[..., None],
                   c[..., 1:].mean((1, 3)))
    am = a.mean((1, 3))
    al0 = (argb >> 24) & 255
    if ((al0 > 0) & (al0 < 255)).mean() <= CUT_STRAY and (al0 < 128).any(): am = np.where(am >= cut_level(a.reshape(h, w), am, w, h), 255.0, 0.0)
    o = np.concatenate([am[..., None], rgb], -1)
    o = np.clip(np.rint(o), 0, 255).astype(np.uint32).reshape(-1, 4)
    return (o[:, 0] << 24) | (o[:, 1] << 16) | (o[:, 2] << 8) | o[:, 3]

def argb_kind(argb):
    al = argb >> 24
    return 0 if (al == 255).all() else 2 if ((al > 0) & (al < 255)).any() else 1

def _direct(argb, w, h, s, vq_cache, vq_psnr, baked):
    small = box_down(argb, w, h, s); nw, nh = w >> s[0], h >> s[1]
    kind = argb_kind(small); lv = alevel(small >> 24) << FL_AMIN_SHIFT
    out = np.zeros(nw * nh, np.uint16); out[twid(nw, nh)] = pack16(kind, small)
    exact = out.tobytes(); bk = FL_BAKED if baked else 0; tag = 'diet %dx%d' % (nw, nh)
    if vq_cache and nw * nh >= 64 * 64:
        r = vq_encode(small, nw, nh, vq_cache)
        if r and r[2] >= vq_psnr and len(r[1]) < len(exact):
            pf = r[0] >> 27 & 7
            return r[0] | ns_bits(s), bk | FL_VQ | lv | (0 if pf == 1 else 1 if pf == 0 else 2), r[1], '%s vq %.1f dB' % (tag, r[2])
    return (F_RGB565, F_ARGB1555, F_ARGB4444)[kind] | ns_bits(s), bk | lv | kind, exact, tag

def diet_direct(argb, w, h, s, vq_cache, vq_psnr, baked):
    '''ARGB raster (w, h) -> (fmt, flags, data, note) at the diet size: 16-bit by alpha content, or VQ when it passes the
    gate and is smaller (fmt carries the shifts in FMT_NS). A 1/8 step (shift 3) falls back to 1/4 when that form is
    smaller (VQ needs >= 64x64 texels, so a 256x256 at 1/8 is a 2 KiB 16-bit 32x32 against a 1.4 KiB VQ 64x64)'''
    s = cut_shift(argb, w, h, s)
    r = _direct(argb, w, h, s, vq_cache, vq_psnr, baked)
    if max(s) > 2:
        r2 = _direct(argb, w, h, (min(s[0], 2), min(s[1], 2)), vq_cache, vq_psnr, baked)
        if len(r2[2]) < len(r[2]): return r2
    return r

def diet_pal4(nat, w, h, s, clut_raw, clut_dpsm):
    '''PAL4 twiddled indices (w, h) -> ((u, v) shifts, indices at the diet size): per block, the palette entry closest
    (RGBA) to the block's alpha-weighted average under the SVR's own CLUT'''
    p = np.frombuffer(nat, np.uint8); t = np.empty(w * h, np.uint8); t[0::2] = p & 15; t[1::2] = p >> 4
    idx = t[twid(w, h)]
    pal = np.frombuffer(clut_entries(clut_raw, clut_dpsm, 16), '<u4').astype(np.uint32)
    argb = pal[idx]; s = cut_shift(argb, w, h, s)
    avg = box_down(argb, w, h, s)
    pc = np.stack([(pal >> 24) & 255, (pal >> 16) & 255, (pal >> 8) & 255, pal & 255], -1).astype(np.int64)
    ac = np.stack([(avg >> 24) & 255, (avg >> 16) & 255, (avg >> 8) & 255, avg & 255], -1).astype(np.int64)
    ni = ((ac[:, None, :] - pc[None, :, :]) ** 2).sum(-1).argmin(1).astype(np.uint8)
    nw, nh = w >> s[0], h >> s[1]
    out = np.zeros(nw * nh, np.uint8); out[twid(nw, nh)] = ni
    return s, (out[0::2] | (out[1::2] << 4)).astype(np.uint8).tobytes()

def convert_transfers(xf, vq_cache=None, vq_psnr=VQ_PSNR, t8_pal=False, t4_bake=False, cls=None, sha=None):
    """[(role, bytes, dpsm, rrw, rrh, view[, clut transfer index])] -> records
    (h, usize, kind, psm, tw, th, flags, fmt, data, aux) + notes. A T8 view is baked with the CLUT given by index
    (default: the last CLUT transfer before it, the SVR pairing); t8_pal: kept as PAL8 instead (exact, 1 B/texel like
    the PS2 asset; its CLUT record keeps the entries, bound to palette RAM at draw time like PAL4).
    CLUTs paired only with T8 views (no T4 view in the list) become KNOWN records without data (aux CLUT_DROPPED):
    the backend always binds T8 through the baked record and pairs it by the CLUT transfer's identity (gs_pvr.c
    view_load), never reading the entries (1 KiB less per T8 leaf in RAM).
    t4_bake: T4 views are baked like T8 (palette RAM overflow plan, FORCE_T4BAKE); else PAL4 (aux = PAL4_MASK | used
    index mask). Every view record carries its lowest texel alpha level in flags bits 6-7 (FL_AMIN_SHIFT).
    sha: a texture of join.py. cls: texture class for the diet (DIET, diet_shift; None = full size); a reduced record has fmt & FMT_NS = shifts."""
    recs, notes, first, last_clut = [], [], None, None
    paired, t4 = set(), not t4_bake and any(t[5] and t[5][0] == 0x14 for t in xf)
    for n, t in enumerate(xf):
        role, raw, dpsm, rrw, rrh, view = t[:6]
        h = phash(raw)
        if role == 'clut':
            last_clut = n
            recs.append((h, len(raw), K_CLUT, dpsm, 0, 0, 0, rrw * rrh, clut_entries(raw, dpsm, rrw * rrh), 0))
        elif view:
            psm, tw, th = view
            w, hh = 1 << tw, 1 << th
            nch = int(role.split('/')[1]) if '/' in role else 1
            flags, aux = 0, 0
            sh = diet_shift(cls, w, hh) if cls and not (psm == 0x13 and t8_pal) else (0, 0)
            if (psm == 0x13 and not t8_pal) or (psm == 0x14 and t4_bake):
                ci = t[6] if len(t) > 6 and t[6] is not None else last_clut
                if ci is None: fmt, nat, note = None, None, 'T%d without CLUT' % (8 if psm == 0x13 else 4)
                else:
                    c = xf[ci]
                    fmt, flags, nat, note = t8_baked(raw, dpsm, rrw, rrh, w, hh, c[1], c[2], vq_cache, vq_psnr,
                                                     8 if psm == 0x13 else 4, sh, sha)
                    aux = phash(c[1]) & 0xFFFFFFFF
                    if fmt is not None: paired.add(ci)
                    if note.startswith(('vq ', 'diet')) and 'rejected' not in note: notes.append('%s: %s' % (role, note))
            else:
                full, frows = raw, rrh
                if nch > 1:   # banded level: the bands are consecutive in GS memory; the record holds the whole level
                    full = b''.join(x[1] for x in xf[n:n + nch]); frows = rrh * nch
                info = {}
                fmt, kind, nat = view_native(full, dpsm, rrw, frows, psm, w, hh, info)
                note = kind if fmt is None else ''
                flags = kind | info.get('alevel', 0) << FL_AMIN_SHIFT if fmt is not None else 0
                if any(sh) and fmt == F_PAL4 and last_clut is not None:   # diet: PAL4 at the reduced size (SVR's own CLUT)
                    s2, nat = diet_pal4(nat, w, hh, sh, xf[last_clut][1], xf[last_clut][2]); fmt |= ns_bits(s2)
                    notes.append('%s: diet %dx%d pal4' % (role, w >> s2[0], hh >> s2[1]))
                elif any(sh) and fmt in (F_RGB565, F_ARGB1555, F_ARGB4444):
                    fmt, flags, nat, note = diet_direct(untwid16(fmt, nat, w, hh), w, hh, sh, vq_cache, vq_psnr, False)
                    notes.append('%s: %s' % (role, note)); note = ''
                if fmt == F_PAL8 and last_clut is not None:   # half a palette bank instead of a whole one
                    m, t2 = pal128(np.frombuffer(clut_entries(xf[last_clut][1], xf[last_clut][2], 256), '<u4'))
                    nat = m[np.frombuffer(nat, np.uint8)].tobytes(); q = recs[last_clut]
                    recs[last_clut] = q[:8] + (t2.astype('<u4').tobytes(), CLUT_HALF)
                if fmt is not None and fmt & ~FMT_NS == F_PAL4:   # used palette indices: the backend checks the bound CLUT's alpha over them
                    p = np.frombuffer(nat, np.uint8); u = np.union1d(np.unique(p & 15), np.unique(p >> 4))
                    aux = PAL4_MASK | int(sum(1 << int(i) for i in u))
            if fmt is None: notes.append('%s: %s' % (role, note)); recs.append((h, len(raw), K_KNOWN, psm, tw, th, 0, 0, b'', 0xFFFFFFFF))
            else: recs.append((h, len(raw), K_TEX, psm, tw, th, flags | (nch - 1) << 4, fmt, nat, aux))
            first = h
        else:
            recs.append((h, len(raw), K_KNOWN, dpsm, 0, 0, 0, 0, b'', (first or 0) & 0xFFFFFFFF))
    if not t4:
        for ci in paired:
            r = recs[ci]
            if r[2] == K_CLUT: recs[ci] = (r[0], r[1], K_KNOWN, r[3], 0, 0, 0, 0, b'', CLUT_DROPPED)
    return recs, notes

# ---------------------------------------------------------------- native leaves (PVN1, src/pvr/pvrtex.h)
PVN_MAGIC = 0x314E5650                    # 'PVN1'
# T8 VQ gate per texture class (PSNR dB the VQ form must reach against the exact colour-baked image). A T8 texture that
# fails stays exact 16-bit = 2 B/texel, twice the PS2 asset in RAM. UI 40 dB since b170 (32 dB text was unreadable, user 2026-12-14); was 32 dB: text and line art below it keep exact
# colour (visual check: 32.7 dB banner, 34.7 dB logo with small print readable); world / character surfaces 30 dB,
# particles 28 dB (checked on backgrounds at 31.5-32.4 dB). At these gates UI T8 RAM stays below the PS2 size in
# aggregate (docs/PVR.md, Native leaves). 'btn' (None = never VQ): textures carrying Dreamcast button prompts
# (assets/tools/buttons, map.csv original and substituted sha1s), so glyph edges stay exact (T4 -> PAL4, T8 -> PAL8).
# Below the gate a T8 can still be forced to VQ by the RAM plan (FORCE_VQ, ram_plan.py).
VQ_GATE = {'ui': 40.0, 'world': 30.0, 'chr': 30.0, 'fx': 28.0, 'btn': None}
# Texture classes from the SOURCE CONTAINERS of a texture (inventory path: AFS entry, its nested 'one.' containers,
# then the leaf name), never from pixel content. 'ui' (never reduced by the diet, VQ gate 32 dB): 2D interface art =
#   - CSD projects and their texture sets: entries *.sncp, containers csd_* and the *cp* sets (cp_so_result, sonic_ncp,
#     evil_bcp, common_ecp, sonic_mcp, mcp_result ...), HUD packages (radar, gauges, cockpit, pointer, lockon, popup);
#   - fonts / text pages: entries *.fco (font conversion sheets), *_text / Sheet / converse / talk / telop / tutorial /
#     stage_call / info containers (rendered dialogue and caption pages);
#   - menus and screens: ui_*, title, pause, result / goal / start / gameover screens, save, loading, caution, option,
#     continue, mission, world map, gallery / extras (exbg art, media viewer, illustrations), movie subtitles, staff
#     roll (EDtxt), town screens (talk backgrounds bg_tbg_*, conversation sets cnv_*, their 2D NPC sprites), QTE prompts.
# 'chr': player characters (sonic / evil / ssonic packages). 'world': everything else (stage textures, enemies,
# gimmicks, havok sets, 3D NPCs, stage effects). A texture shared by several classes takes UI over chr over world
# (afs_plugin._classes), so anything that also appears in an interface package stays exact.
UI_ENTRY_EXT = ('.sncp', '.fco', '.fte', '.gif', '.snm')
UI_TOKEN = re.compile(r'(?:^|_)(?:ui|csd|[a-z]?cp|cnv|tbg|exbg|edtxt|font|telop|talk|converse|sheet\d*|text|txt|msg|info|'
                      r'tutorial|call|mission|radar|radarmap|result|goal|start|pause|gameover|continue|caution|'
                      r'cautionmessage|loading|save|savemain|option|window|gauge|cockpit|pointer|lockon|popup|qte|title|'
                      r'gallery|illustration|movie|worldmap|wmap|chip|screen|thx|mapicon|audio)(?=_|$|\d)')
UI_LEAF = ('ui_', 'cp_', 'bcp_', 'mcp_', 'ecp_', 'ncp_', 'font', 'telop', 'talk', 'mission', 'radar', 'result', 'window',
           'msg', 'txt', 'caution', 'loading', 'continue', 'save', 'tbg_', 'npc_talk', 'chip_talk', 'tgs_')
UI_LEAF_TOKEN = re.compile(r'(?:^|_)(?:text|txt|sheet\d*|telop|font|msg)(?=_|$|\d)')   # leaf names: text pages only
CHR_PREFIX = ('sonic', 'evil', 'ssonic')

def ui_name(name):
    """True when one container / leaf name (lower case, '.one.d' suffix and extension stripped) marks 2D interface art"""
    return bool(UI_TOKEN.search(name))

CLASS_VERSION = 10   # 4: baked T8 CLUT entries dropped (KNOWN), RAM plan (FORCE_VQ); 5: 'btn' T8 -> PAL8;
                    # 6: alpha level flags (FL_AMIN), PAL4 used-index mask (aux), T4 bake plan (FORCE_T4BAKE)
                    # 7: container-based UI class (path_class), diet 1/4 per side (2026-12-13)
                    # 8: diet tier: larger side >= 256 -> 1/8 per side
                    # 10: 'btn' T8: 128 colours (pal128)
# RAM plan (assets/tools/pvrtex/ram_plan.py, read by afs_plugin.py): sha1 of SVRs whose T8 view takes its VQ form at
# any PSNR, chosen so that no stored AFS entry is larger in RAM than the PS2 original (best PSNR first, per-class floor).
FORCE_VQ = frozenset()
FORCE_T4BAKE = frozenset()   # sha1 of SVRs whose T4 views are baked (t4_plan.py: palette RAM overflow of a stage)

def vq_args(b, vq_cache, cls):
    """(VQ cache or None, PSNR gate) for the SVR bytes b of class cls (FORCE_VQ: any PSNR)"""
    if FORCE_VQ and hashlib.sha1(b).hexdigest() in FORCE_VQ: return vq_cache, -1.0
    gate = VQ_GATE[cls]
    return (vq_cache if gate else None), (gate or 0)

def path_class(path):
    """Texture class of an inventory path (e.g. .../unpacked/0011_ui_bootmenu_ps2.sncp/x.svr): 'ui' when the AFS entry or
    any container on the way marks 2D interface art (UI_ENTRY_EXT, UI_TOKEN), or the leaf is named as such (UI_LEAF
    prefixes, UI_LEAF_TOKEN text pages; container tokens are too broad for leaves: eu_st_window01 is a wall); else
    'chr' for the player-character packages; else 'world'."""
    parts = path.replace('\\', '/').lower().split('/')
    i = next((k for k, x in enumerate(parts) if x[:4].isdigit() and '_' in x), 0)
    entry = parts[i].split('_', 1)[1] if '_' in parts[i] else parts[i]
    if entry.endswith(UI_ENTRY_EXT): return 'ui'
    conts = [entry] + parts[i + 1:-1]
    if any(ui_name(c[:-6] if c.endswith('.one.d') else os.path.splitext(c)[0]) for c in conts): return 'ui'
    leaf = parts[-1]
    if leaf.startswith(UI_LEAF) or UI_LEAF_TOKEN.search(os.path.splitext(leaf)[0]): return 'ui'
    if entry.startswith(CHR_PREFIX): return 'chr'
    return 'world'

def nep_class(name):
    """Class of a .nep particle leaf by its own name (the leaf cache key is its content; every .nep name is unique to its
    bytes): 'ui' for interface effects (ef_result_common_ps2.nep, results screen), else 'fx'."""
    return 'ui' if ui_name(os.path.splitext(os.path.basename(name).lower())[0]) else 'fx'

def native_block(b, vq_cache, vq_psnr, blk_pos, t8_pal=False, t4_bake=False, cls=None):
    """SVR bytes -> (o, span, block, check, recs, notes): o = payload offset in b, span = original payload bytes,
    block = pvn_blk_t + records + src offsets + data, laid out for a block at leaf offset blk_pos (data 32-aligned)."""
    offs = []
    xf = svr_transfers(b, offs)
    pf, df, w, h, o, ln = svr.header(b)
    sha = hashlib.sha1(b).hexdigest(); sha = sha if sha in join.OF else None
    recs, notes = convert_transfers(xf, vq_cache, vq_psnr, t8_pal, t4_bake or sha is not None, cls, sha)
    if not any(r[2] == K_TEX for r in recs): raise ValueError('no texture record: ' + '; '.join(notes))
    n = len(recs)
    hdr_len = 16 + 36 * n
    data_off = hdr_len + (-(blk_pos + hdr_len) % 32)
    blobs, data = {}, bytearray()
    fixed = []
    for r in recs:
        d = r[8]
        if d:
            k = hashlib.sha1(d).digest()
            if k not in blobs:
                blobs[k] = data_off + len(data); data += d + b'\0' * (-len(d) % 32)
            off = blobs[k]
        else: off = 0
        fixed.append((r[0] >> 32, r[0] & 0xFFFFFFFF, r[1], r[2], r[3], r[4] | (r[5] << 4), r[6], r[7], off, len(d), r[9]))
    svr_id = int(hashlib.sha1(b).hexdigest()[:8], 16)
    head = struct.pack('<4I', n, data_off, svr_id, 0) + b''.join(struct.pack('<3I4B4I', *f) for f in fixed) + \
        struct.pack('<%dI' % n, *offs)
    check = phash(head) & 0xFFFFFFFF
    block = head + b'\0' * (data_off - hdr_len) + bytes(data)
    return o, min(ln - 8, len(b) - o), block, check, recs, notes

def stub(check, blk, span):
    return struct.pack('<IIiI', PVN_MAGIC, check, blk, span)

def leaf_svr(b, vq_cache, cls='world'):
    """.svr leaf -> native leaf: original header (GBIX/PVRT chunks, original PVRT length), stub, block. None: keep.
    Class 'btn' (button prompts, never VQ): T8 stays PAL8 with 128 colours (pal128; PS2 size in RAM; baked 16-bit would double it)."""
    pf, df, w, h, o, ln = svr.header(b)
    o2, span, block, check, recs, notes = native_block(b, *vq_args(b, vq_cache, cls), o + 16, t8_pal=cls == 'btn',
                                                       t4_bake=cls != 'btn' and hashlib.sha1(b).hexdigest() in FORCE_T4BAKE,
                                                       cls=cls)
    return b[:o] + stub(check, 16, span) + block

def embedded_svrs(b):
    """[(gbix offset, svr length)] of SVRs embedded in a leaf (.nep particle files: GBIX + PVRT, payload at +0x20)."""
    out, i = [], 0
    while True:
        g = b.find(b'GBIX', i)
        if g < 0: return out
        i = g + 4
        if g + 32 > len(b) or b[g + 16:g + 20] != b'PVRT' or struct.unpack_from('<I', b, g + 4)[0] != 8: continue
        ln = struct.unpack_from('<I', b, g + 20)[0]
        pf, df = b[g + 24], b[g + 25]; w, h = struct.unpack_from('<HH', b, g + 28)
        if pf not in (8, 9) or df not in (0x60, 0x61, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D): continue
        if w & (w - 1) or h & (h - 1) or not 8 <= w <= 1024 or not 8 <= h <= 1024 or g + 24 + ln > len(b): continue
        out.append((g, 24 + ln)); i = g + 24 + ln

def leaf_embedded(b, vq_cache, cls='fx'):
    """Leaf with embedded SVRs -> same layout (every byte the game parses stays at its offset): each payload gets the
    stub at its first byte and is otherwise zeroed; the blocks are appended (32-aligned). None: nothing converted."""
    out = bytearray(b); tail = bytearray(); done = 0
    base = (len(b) + 31) & ~31
    for g, n in embedded_svrs(b):
        try:
            sub = b[g:g + n]
            pos = base + len(tail)
            o, span, block, check, recs, notes = native_block(sub, *vq_args(sub, vq_cache, cls), pos, cls=cls)
        except VQEncodeError:
            raise
        except Exception:
            continue
        so = g + o
        out[so:so + span] = stub(check, pos - so, span) + b'\0' * (span - 16)
        tail += block + b'\0' * (-len(block) % 32); done += 1
    if not done: return None
    return bytes(out) + b'\0' * (base - len(b)) + bytes(tail)

def nep_chunks(b):
    """[(off, type, hdr, data, total)] of a .nep chunk list up to its end chunk (type 3), or None.
    Layout (func_000DD850, the only reader of '.nep' leaves): chunk = {u32 type (0 texture SVR, 1 model, 2 particle,
    3 end), u32 header bytes (data at chunk + header), u32 data bytes, u32 total bytes (next chunk at chunk + total)}
    + name; every chunk starts 32-aligned (all 44 distinct .nep of the game)."""
    out, p = [], 0
    while p + 16 <= len(b):
        t, hs, ds, ts = struct.unpack_from('<4I', b, p)
        if t == 3: out.append((p, t, hs, ds, ts)); return out
        if t > 3 or hs < 16 or ts < hs + ds or ts % 32 or p + ts > len(b): return None
        out.append((p, t, hs, ds, ts)); p += ts
    return None

def leaf_nep(b, vq_cache, cls='fx'):
    """.nep leaf -> chunk list with every texture chunk (type 0) holding the native leaf form of its SVR (original
    GBIX/PVRT header incl. the original PVRT length, stub, block; data bytes / total bytes rewritten, total kept a
    multiple of 32 so every later chunk keeps its 32-byte alignment). func_000DD850 walks the chunks by their total
    field and hands each handler chunk + header (texture: NeParticle::Texture init, func_00100DF0, reads the GBIX/PVRT
    header and passes header + 0x20 to the upload builder, data bytes unused), so no other offset needs rewriting.
    Not a chunk list: leaf_embedded (in place). None: nothing converted."""
    ch = nep_chunks(b)
    if ch is None: return leaf_embedded(b, vq_cache, cls)
    out, done = bytearray(), 0
    for p, t, hs, ds, ts in ch[:-1]:
        if t == 0:
            d = b[p + hs:p + hs + ds]
            try:
                o = svr.header(d)[4]
                o2, span, block, check, recs, notes = native_block(d, *vq_args(d, vq_cache, cls), len(out) + hs + o + 16,
                                                                   cls=cls)
                nd = d[:o] + stub(check, 16, span) + block
                hdr = bytearray(b[p:p + hs]); tot = hs + len(nd) + (-(hs + len(nd)) % 32)
                struct.pack_into('<II', hdr, 8, len(nd), tot)
                out += hdr + nd + b'\0' * (tot - hs - len(nd)); done += 1
                continue
            except VQEncodeError:
                raise
            except Exception:
                pass
        out += b[p:p + ts]
    out += b[ch[-1][0]:]
    return bytes(out) if done else None

def _svr_job(args):
    sha, path, outdir, vq_psnr = args
    _hashlib(outdir)
    try:
        b = open(path, 'rb').read()
        recs, notes = convert_transfers(svr_transfers(b), os.path.join(outdir, 'vq') if vq_psnr else None, vq_psnr)
        return sha, recs, notes, ''
    except VQEncodeError:
        raise
    except Exception as e:
        return sha, [], [], repr(e)

def svr_index(assets, outdir):
    """{extracted_path: sha1} for every manifest svr_texture row (cached, keyed on the manifest identity)."""
    man = os.path.join(assets, 'manifest.csv'); st = os.stat(man)
    key = 'manifest %d %d' % (st.st_size, st.st_mtime_ns); cache = os.path.join(outdir, 'svr_sha1.tsv')
    if os.path.exists(cache):
        with open(cache) as f:
            if f.readline().rstrip('\n') == key: return dict(l.rstrip('\n').split('\t') for l in f)
    m = {}
    for r in csv.DictReader(open(man)):
        if r['format'] == 'svr_texture' and r['extracted_path'] not in m:
            m[r['extracted_path']] = hashlib.sha1(open(os.path.join(assets, r['extracted_path']), 'rb').read()).hexdigest()
    tmp = f'{cache}.{os.getpid()}.tmp'   # per-process (concurrent AFS workers)
    with open(tmp, 'w') as g:
        g.write(key + '\n'); g.writelines('%s\t%s\n' % kv for kv in m.items())
    os.replace(tmp, cache)
    return m

def cmd_svr(a):
    from multiprocessing import Pool
    assets, outdir = a[0], a[1]
    jobs = int(a[a.index('--jobs') + 1]) if '--jobs' in a else 2
    limit = int(a[a.index('--limit') + 1]) if '--limit' in a else 0
    vq_psnr = float(a[a.index('--vq-psnr') + 1]) if '--vq-psnr' in a else VQ_PSNR   # 0: no VQ
    os.makedirs(os.path.join(outdir, 'vq'), exist_ok=True); _hashlib(outdir)
    idx = svr_index(assets, outdir)
    uniq = {}
    for p, s in sorted(idx.items()): uniq.setdefault(s, os.path.join(assets, p))
    work = sorted(uniq.items())[:limit or None]
    pk, res = Pack(os.path.join(outdir, 'PVRTEX.data.tmp')), {}
    tot = {'tex': 0, 'clut': 0, 'known': 0, 'vram': 0, 'svr_bytes': 0, 'vq': 0, 'baked16': 0, 'pal4': 0, 'direct': 0}
    with Pool(jobs) as pool:
        for i, (sha, recs, notes, err) in enumerate(pool.imap_unordered(_svr_job, [(s, p, outdir, vq_psnr) for s, p in work], chunksize=16)):
            res[sha] = ([r[:8] for r in recs], notes, err)     # data not kept in memory
            for h, us, kind, psm, tw, th, flags, fmt, data, aux in recs:
                pk.add(h, us, kind, psm, tw, th, flags, fmt, data, aux)
                if kind == K_TEX:
                    tot['tex'] += 1; tot['vram'] += len(data)
                    tot['vq' if flags & FL_VQ else 'baked16' if flags & FL_BAKED else 'pal4' if psm == 0x14 else 'direct'] += 1
                elif kind == K_CLUT: tot['clut'] += 1
                else: tot['known'] += 1
            tot['svr_bytes'] += os.path.getsize(uniq[sha])
            if i % 1000 == 0: print('pvrtex: %d/%d' % (i, len(work)), flush=True)
    n, ntex, nclut, size = pk.write(os.path.join(outdir, 'PVRTEX.BIN'))
    # coverage per manifest row
    st = {'converted': 0, 'partial': 0, 'failed': 0, 'not_built': 0}
    with open(os.path.join(outdir, 'coverage.csv'), 'w', newline='') as g:
        w = csv.writer(g); w.writerow(['afs_index', 'original_path', 'sha1', 'status', 'records', 'note'])
        for r in csv.DictReader(open(os.path.join(assets, 'manifest.csv'))):
            if r['format'] != 'svr_texture': continue
            sha = idx[r['extracted_path']]
            if sha not in res: s, nrec, note = 'not_built', 0, ''
            else:
                recs, notes, err = res[sha]
                s = 'failed' if err or not any(x[2] == K_TEX for x in recs) else 'partial' if notes else 'converted'
                nrec, note = len(recs), err or '; '.join(notes)
            st[s] += 1; w.writerow([r['afs_index'], r['original_path'], sha, s, nrec, note])
    uni = {'converted': 0, 'partial': 0, 'failed': 0}
    for recs, notes, err in res.values():
        uni['failed' if err or not any(x[2] == K_TEX for x in recs) else 'partial' if notes else 'converted'] += 1
    lines = ['unique svr %d (%d bytes); manifest rows %d' % (len(work), tot['svr_bytes'], sum(st.values())),
             'unique: ' + ' '.join('%s %d' % kv for kv in uni.items()),
             'rows: ' + ' '.join('%s %d' % kv for kv in st.items()),
             'records %d (tex %d, clut %d, covered-only %d); pack %d bytes (data %d, deduped); native tex VRAM sum %d' %
             (n, ntex, nclut, n - ntex - nclut, size, pk.size, tot['vram']),
             'tex records: T8 vq %d, T8 baked 16-bit %d, T4 pal4 %d, direct 16-bit %d (vq psnr >= %.1f dB)' %
             (tot['vq'], tot['baked16'], tot['pal4'], tot['direct'], vq_psnr)]
    open(os.path.join(outdir, 'stats.txt'), 'w').write('\n'.join(lines) + '\n')
    print('\n'.join('pvrtex: ' + l for l in lines))

def cmd_xfers(a):
    """LIST.bin: repeated {u32 magic 'XFER', u32 dpsm, rrw, rrh, nbytes, nviews, (psm, tw, th, clut) * nviews,
    is_clut; data padded to 4}; clut = index of the CLUT transfer in the list (T8 views) or -1. Optional .svr paths
    add their transfers."""
    lst, out = a[0], a[1]
    _hashlib(os.path.dirname(os.path.abspath(out)))
    b = open(lst, 'rb').read(); o = 0; items = []
    while o < len(b):
        mg, dpsm, rrw, rrh, nb, nv = struct.unpack_from('<6I', b, o); o += 24
        assert mg == 0x52454658, 'bad transfer list'
        views = [struct.unpack_from('<3Ii', b, o + 16 * k) for k in range(nv)]; o += 16 * nv
        is_clut = struct.unpack_from('<I', b, o)[0]; o += 4
        items.append((dpsm, rrw, rrh, b[o:o + nb], views, is_clut)); o += (nb + 3) & ~3
    xf, cpos = [], {}
    for i, (dpsm, rrw, rrh, raw, views, is_clut) in enumerate(items):   # CLUTs first: views refer to them by position
        if is_clut: cpos[i] = len(xf); xf.append(('clut', raw, dpsm, rrw, rrh, None))
    for i, (dpsm, rrw, rrh, raw, views, is_clut) in enumerate(items):
        for v in views: xf.append(('level0', raw, dpsm, rrw, rrh, v[:3], cpos[v[3]] if v[3] >= 0 else None))
        if not views and not is_clut: xf.append(('data', raw, dpsm, rrw, rrh, None))
    for p in a[2:]: xf += svr_transfers(open(p, 'rb').read())
    vq = os.path.join(os.path.dirname(os.path.abspath(out)), 'vq'); os.makedirs(vq, exist_ok=True)
    pk = Pack(out + '.data.tmp'); recs, notes = convert_transfers(xf, vq)
    for r in recs: pk.add(*r)
    n, ntex, nclut, size = pk.write(out)
    print('pvrtex: %s: %d records (tex %d, clut %d), %d bytes%s' % (out, n, ntex, nclut, size,
          ''.join('\n  note: ' + x for x in notes)))

if __name__ == '__main__':
    if len(sys.argv) < 2 or sys.argv[1] not in ('svr', 'xfers'): sys.exit(__doc__)
    (cmd_svr if sys.argv[1] == 'svr' else cmd_xfers)(sys.argv[2:])
