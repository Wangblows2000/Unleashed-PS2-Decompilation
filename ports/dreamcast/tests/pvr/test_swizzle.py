#!/usr/bin/env python3
"""Host test: the PSMT4 / PSMT8 swizzle maps (assets/tools/svr.py map4 / map8, used by the build-time converter
assets/tools/pvrtex and the buttons plugin; the GS_PVR_DEV_CONVERT copies in src/pvr/gs_pvr.c) against an exact GS
local-memory model built from the GS manual block / column tables.

The game uploads PSMT4 textures of >= 128x128 as PSMCT32 (w/2, h/4) and PSMT8 of >= 128x64 as PSMCT32 (w/2, h/2), in
raster order, DBW = upload width / 64; it samples them as PSMT4 / PSMT8 with TBW = w / 64. A map gives, per texel in
raster order, the nibble (T4) / byte (T8) index into the uploaded data.

usage: test_swizzle.py [--svr-py DIR] [--gs-pvr FILE] [SVR ...]
  --svr-py DIR   directory holding the svr.py under test (default assets/tools)
  --gs-pvr FILE  also compile map8 / map4 out of this gs_pvr.c (host gcc) and check them (default src/pvr/gs_pvr.c)
  SVR ...        also decode these .svr files with svr.decode and compare with the exact model (game data, optional)
Exit status 0 when every check passes."""
import argparse, os, re, subprocess, sys, tempfile
import numpy as np

PORT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
ap = argparse.ArgumentParser()
ap.add_argument('--svr-py', default=os.path.join(PORT, 'assets/tools'))
ap.add_argument('--gs-pvr', default=os.path.join(PORT, 'src/pvr/gs_pvr.c'))
ap.add_argument('svr', nargs='*')
a = ap.parse_args()
sys.path.insert(0, a.svr_py)
import svr  # noqa: E402

# GS manual: block order in a page, word / pixel order in a block
BLK32 = np.array([[0, 1, 4, 5, 16, 17, 20, 21], [2, 3, 6, 7, 18, 19, 22, 23], [8, 9, 12, 13, 24, 25, 28, 29],
                  [10, 11, 14, 15, 26, 27, 30, 31]])                       # PSMCT32 / PSMT8: 8 x 4 blocks
BLK4 = np.array([[0, 2, 8, 10], [1, 3, 9, 11], [4, 6, 12, 14], [5, 7, 13, 15], [16, 18, 24, 26], [17, 19, 25, 27],
                 [20, 22, 28, 30], [21, 23, 29, 31]])                      # PSMCT16 / PSMT4: 4 x 8 blocks
COL32 = np.array([[0, 1, 4, 5, 8, 9, 12, 13], [2, 3, 6, 7, 10, 11, 14, 15], [16, 17, 20, 21, 24, 25, 28, 29],
                  [18, 19, 22, 23, 26, 27, 30, 31], [32, 33, 36, 37, 40, 41, 44, 45], [34, 35, 38, 39, 42, 43, 46, 47],
                  [48, 49, 52, 53, 56, 57, 60, 61], [50, 51, 54, 55, 58, 59, 62, 63]])   # word in an 8x8 block
COL8 = np.array([
    [0, 4, 16, 20, 32, 36, 48, 52, 2, 6, 18, 22, 34, 38, 50, 54], [8, 12, 24, 28, 40, 44, 56, 60, 10, 14, 26, 30, 42, 46, 58, 62],
    [33, 37, 49, 53, 1, 5, 17, 21, 35, 39, 51, 55, 3, 7, 19, 23], [41, 45, 57, 61, 9, 13, 25, 29, 43, 47, 59, 63, 11, 15, 27, 31],
    [96, 100, 112, 116, 64, 68, 80, 84, 98, 102, 114, 118, 66, 70, 82, 86],
    [104, 108, 120, 124, 72, 76, 88, 92, 106, 110, 122, 126, 74, 78, 90, 94],
    [65, 69, 81, 85, 97, 101, 113, 117, 67, 71, 83, 87, 99, 103, 115, 119],
    [73, 77, 89, 93, 105, 109, 121, 125, 75, 79, 91, 95, 107, 111, 123, 127],
    [128, 132, 144, 148, 160, 164, 176, 180, 130, 134, 146, 150, 162, 166, 178, 182],
    [136, 140, 152, 156, 168, 172, 184, 188, 138, 142, 154, 158, 170, 174, 186, 190],
    [161, 165, 177, 181, 129, 133, 145, 149, 163, 167, 179, 183, 131, 135, 147, 151],
    [169, 173, 185, 189, 137, 141, 153, 157, 171, 175, 187, 191, 139, 143, 155, 159],
    [224, 228, 240, 244, 192, 196, 208, 212, 226, 230, 242, 246, 194, 198, 210, 214],
    [232, 236, 248, 252, 200, 204, 216, 220, 234, 238, 250, 254, 202, 206, 218, 222],
    [193, 197, 209, 213, 225, 229, 241, 245, 195, 199, 211, 215, 227, 231, 243, 247],
    [201, 205, 217, 221, 233, 237, 249, 253, 203, 207, 219, 223, 235, 239, 251, 255]])   # byte in a 16x16 block
COL4 = np.array([
    [0, 8, 32, 40, 64, 72, 96, 104, 2, 10, 34, 42, 66, 74, 98, 106, 4, 12, 36, 44, 68, 76, 100, 108, 6, 14, 38, 46, 70, 78, 102, 110],
    [16, 24, 48, 56, 80, 88, 112, 120, 18, 26, 50, 58, 82, 90, 114, 122, 20, 28, 52, 60, 84, 92, 116, 124, 22, 30, 54, 62, 86, 94, 118, 126],
    [65, 73, 97, 105, 1, 9, 33, 41, 67, 75, 99, 107, 3, 11, 35, 43, 69, 77, 101, 109, 5, 13, 37, 45, 71, 79, 103, 111, 7, 15, 39, 47],
    [81, 89, 113, 121, 17, 25, 49, 57, 83, 91, 115, 123, 19, 27, 51, 59, 85, 93, 117, 125, 21, 29, 53, 61, 87, 95, 119, 127, 23, 31, 55, 63],
    [192, 200, 224, 232, 128, 136, 160, 168, 194, 202, 226, 234, 130, 138, 162, 170, 196, 204, 228, 236, 132, 140, 164, 172, 198, 206, 230, 238, 134, 142, 166, 174],
    [208, 216, 240, 248, 144, 152, 176, 184, 210, 218, 242, 250, 146, 154, 178, 186, 212, 220, 244, 252, 148, 156, 180, 188, 214, 222, 246, 254, 150, 158, 182, 190],
    [129, 137, 161, 169, 193, 201, 225, 233, 131, 139, 163, 171, 195, 203, 227, 235, 133, 141, 165, 173, 197, 205, 229, 237, 135, 143, 167, 175, 199, 207, 231, 239],
    [145, 153, 177, 185, 209, 217, 241, 249, 147, 155, 179, 187, 211, 219, 243, 251, 149, 157, 181, 189, 213, 221, 245, 253, 151, 159, 183, 191, 215, 223, 247, 255],
    [256, 264, 288, 296, 320, 328, 352, 360, 258, 266, 290, 298, 322, 330, 354, 362, 260, 268, 292, 300, 324, 332, 356, 364, 262, 270, 294, 302, 326, 334, 358, 366],
    [272, 280, 304, 312, 336, 344, 368, 376, 274, 282, 306, 314, 338, 346, 370, 378, 276, 284, 308, 316, 340, 348, 372, 380, 278, 286, 310, 318, 342, 350, 374, 382],
    [321, 329, 353, 361, 257, 265, 289, 297, 323, 331, 355, 363, 259, 267, 291, 299, 325, 333, 357, 365, 261, 269, 293, 301, 327, 335, 359, 367, 263, 271, 295, 303],
    [337, 345, 369, 377, 273, 281, 305, 313, 339, 347, 371, 379, 275, 283, 307, 315, 341, 349, 373, 381, 277, 285, 309, 317, 343, 351, 375, 383, 279, 287, 311, 319],
    [448, 456, 480, 488, 384, 392, 416, 424, 450, 458, 482, 490, 386, 394, 418, 426, 452, 460, 484, 492, 388, 396, 420, 428, 454, 462, 486, 494, 390, 398, 422, 430],
    [464, 472, 496, 504, 400, 408, 432, 440, 466, 474, 498, 506, 402, 410, 434, 442, 468, 476, 500, 508, 404, 412, 436, 444, 470, 478, 502, 510, 406, 414, 438, 446],
    [385, 393, 417, 425, 449, 457, 481, 489, 387, 395, 419, 427, 451, 459, 483, 491, 389, 397, 421, 429, 453, 461, 485, 493, 391, 399, 423, 431, 455, 463, 487, 495],
    [401, 409, 433, 441, 465, 473, 497, 505, 403, 411, 435, 443, 467, 475, 499, 507, 405, 413, 437, 445, 469, 477, 501, 509, 407, 415, 439, 447, 471, 479, 503, 511]])  # nibble in a 32x16 block

ok = True
def check(cond, msg):
    global ok
    print(('PASS ' if cond else 'FAIL ') + msg); ok &= bool(cond)

check(sorted(COL4.ravel()) == list(range(512)) and sorted(COL8.ravel()) == list(range(256)) and
      sorted(COL32.ravel()) == list(range(64)), 'column tables are permutations')

def ct32_inverse(W, H):
    """GS word address (PSMCT32, DBW = W/64, base 0) -> index of the word in the raster-order upload of W x H."""
    Y, X = np.mgrid[0:H, 0:W]
    adr = ((Y // 32) * (W // 64) + X // 64) * 2048 + BLK32[(Y % 32) // 8, (X % 64) // 8] * 64 + COL32[Y % 8, X % 8]
    inv = np.full(adr.max() + 1, -1, np.int64); inv[adr.ravel()] = (Y * W + X).ravel()
    return inv

def exact4(w, h):
    inv = ct32_inverse(w // 2, h // 4)
    y, x = np.mgrid[0:h, 0:w]
    adr = ((y // 128) * (w // 128) + x // 128) * 16384 + BLK4[(y % 128) // 16, (x % 128) // 32] * 512 + COL4[y % 16, x % 32]
    return (inv[(adr >> 3).ravel()] * 8 + (adr.ravel() & 7))

def exact8(w, h):
    inv = ct32_inverse(w // 2, h // 2)
    y, x = np.mgrid[0:h, 0:w]
    adr = ((y // 64) * (w // 128) + x // 128) * 8192 + BLK32[(y % 64) // 16, (x % 128) // 16] * 256 + COL8[y % 16, x % 16]
    return (inv[(adr >> 2).ravel()] * 4 + (adr.ravel() & 3))

SIZES4 = [(w, h) for w in (128, 256, 512, 1024) for h in (128, 256, 512, 1024)]
SIZES8 = [(w, h) for w in (128, 256, 512, 1024) for h in (64, 128, 256, 512, 1024)]
bad4 = [(w, h) for w, h in SIZES4 if not np.array_equal(svr.map4(w, h), exact4(w, h))]
bad8 = [(w, h) for w, h in SIZES8 if not np.array_equal(svr.map8(w, h), exact8(w, h))]
check(not bad4, 'svr.map4 == GS model for %d PSMT4 sizes 128..1024 (wrong: %s)' % (len(SIZES4), bad4))
check(not bad8, 'svr.map8 == GS model for %d PSMT8 sizes 128..1024 x 64..1024 (wrong: %s)' % (len(SIZES8), bad8))

# the GS_PVR_DEV_CONVERT copies in gs_pvr.c (static inline map8 / map4), compiled for the host
if a.gs_pvr and os.path.exists(a.gs_pvr):
    src = open(a.gs_pvr).read()
    fns = [re.search(r'static inline uint32_t %s\(.*?\n}\n' % n, src, re.S) for n in ('map8', 'map4')]
    if not all(fns): check(False, 'map8 / map4 found in %s' % a.gs_pvr)
    else:
        sig4 = re.match(r'static inline uint32_t map4\(([^)]*)\)', fns[1].group(0)).group(1).count(',') + 1
        prog = '#include <stdint.h>\n#include <stdio.h>\n#include <stdlib.h>\n' + fns[0].group(0) + fns[1].group(0) + r'''
int main(int c, char **v) { uint32_t w = atoi(v[2]), h = atoi(v[3]);
    for (uint32_t y = 0; y < h; y++) for (uint32_t x = 0; x < w; x++)
        printf("%u\n", v[1][0] == '8' ? map8(x, y, w) : map4(x, y, w''' + (', h' if sig4 == 4 else '') + ''')); return 0; }
'''
        with tempfile.TemporaryDirectory() as d:
            open(os.path.join(d, 'm.c'), 'w').write(prog)
            subprocess.check_call(['gcc', '-O1', '-o', os.path.join(d, 'm'), os.path.join(d, 'm.c')])
            def cmap(bits, w, h):
                out = subprocess.run([os.path.join(d, 'm'), str(bits), str(w), str(h)], capture_output=True, text=True).stdout
                return np.array(out.split(), np.int64)
            b4 = [(w, h) for w, h in SIZES4 if w * h <= 512 * 512 and not np.array_equal(cmap(4, w, h), exact4(w, h))]
            b8 = [(w, h) for w, h in SIZES8 if w * h <= 512 * 512 and not np.array_equal(cmap(8, w, h), exact8(w, h))]
            check(not b4, 'gs_pvr.c map4 == GS model (wrong: %s)' % b4)
            check(not b8, 'gs_pvr.c map8 == GS model (wrong: %s)' % b8)

# real assets: svr.decode == the exact model's decode
for p in a.svr:
    b = open(p, 'rb').read(); pf, df, w, h, o, ln = svr.header(b)
    bits = 4 if df in (0x66, 0x67, 0x68, 0x69) else 8 if df in (0x6A, 0x6B, 0x6C, 0x6D) else 0
    if not bits or not svr.swizzled(bits, w, h): print('skip %s (not a swizzled indexed texture)' % p); continue
    n = 16 if bits == 4 else 256; psz = n * (4 if pf == 9 else 2)
    d = np.frombuffer(b[o + psz:o + psz + w * h * bits // 8], np.uint8)
    if bits == 4:
        nib = np.empty(w * h, np.uint8); nib[0::2] = d & 15; nib[1::2] = d >> 4; idx = nib[exact4(w, h)]
    else: idx = d[exact8(w, h)]
    pal = svr.colors32(b[o:o + psz]) if pf == 9 else svr.colors16(np.frombuffer(b[o:o + psz], '<u2'))
    pal = svr.clut_csm1(pal)
    ref = pal[idx].reshape(h, w, 4)
    got = np.asarray(svr.decode(p).convert('RGBA'))
    check(np.array_equal(got, ref), 'svr.decode %s (%dx%d T%d) == GS model' % (os.path.basename(p), w, h, bits))
    if bits == 4:   # the build-time converter's PAL4 leaf (twiddled indices) for the level-0 transfer
        sys.path.insert(0, os.path.join(PORT, 'assets/tools/pvrtex'))
        import pvrtex  # noqa: E402  (imports the svr module loaded above)
        xf = [t for t in pvrtex.svr_transfers(b) if t[5]][0]
        fmt, kind, nat = pvrtex.view_native(xf[1], xf[2], xf[3], xf[4], 0x14, w, h)
        q = np.frombuffer(nat, np.uint8); tw = np.empty(w * h, np.uint8); tw[0::2] = q & 15; tw[1::2] = q >> 4
        check(np.array_equal(tw[pvrtex.twid(w, h).ravel()], idx), 'pvrtex PAL4 leaf %s == GS model' % os.path.basename(p))
sys.exit(0 if ok else 1)
