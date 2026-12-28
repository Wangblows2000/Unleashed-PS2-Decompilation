#!/usr/bin/env python3
"""Real-mesh corpus for the VU1 -> GS -> PVR path (build time, test only; docs/VU1.md "Mesh corpus").

usage: mesh_corpus.py OUT.vmc [--json OUT.json] [--assets assets/extracted/oneps2/unpacked] [--max-qwc N] MODEL.sno...
  MODEL.sno  paths relative to --assets (or absolute); every mesh set of every model becomes one corpus mesh.

How the game draws a Ninja model (SLUS_218.46, PX library 0x536000-0x538500, Ninja renderer 0x522000-0x534000):
  - The mesh geometry is a PREBUILT VIF1 packet inside the .sno (NSOB vertex list {flags, qwc, packet, nmtx, mtxpal}):
    batches of STCYCL + UNPACK (header {nvert,0,0,nvert*208}, GIF tag, vertices) + MSCNT. The renderer sends it
    as a DMA REF (func_00523060 / func_00522F20 -> func_00537220 -> func_00537A30, FLUSH in the tag).
  - Before it: the microcode (MPG to micro 0) when the program key changes. Key k = state D_0089C934 |
    (flags & 3) << 11 | (skinned: (flags & 0x70) << 1, rigid: (flags & 8) << 28); k -> D_0076A2B0 / D_0076AF30 ->
    id -> func_00536110 tables 0x76BC80.. -> packet {u16 qwc, ..} + 0x10 (DMA REF, func_00537CF0). State 0 here.
  - The library microcode (unit 11, micro 1024..1827, packet 0x702700) is uploaded once by PX_Initialize.
  - Constants (UNPACK V4-32): bones 0x180 + 4i (func_00522E50, nmtx), material 0x1F0 (4 qw, func_00536390),
    0x1F4 (func_005363A0), PRMODE A+D GIF packet 0x1F8 (func_005363E0 / func_00536410; kicked by the program's
    init), guard band 0x1FA (2 qw from 0x76BA10, func_00536460), world*view*proj 0x1FC (func_00536B00), viewport
    0x2DA (func_005369E0 / func_00536A10: {w/2, -h/2, 0xFFFFFF, 1}, {2048, 2048, 0, 2040}), fog 0xDA (3 qw,
    func_00536BF0 / func_00536CE0), light directions 0x3F8 and colours 0x3FC (func_00536840).
  - Then BASE 0, OFFSET 0x200, MSCAL 0 (func_00537EA0): the program's init part loads the constants, kicks the PRMODE
    packet and ends; every MSCNT of the mesh packet transforms one batch and XGKICKs it (PATH1).
Constants here: a camera framing the model (NSOB centre/radius), one white directional light + ambient, PX_Initialize
viewport/fog/guard defaults, identity bones (bind pose: node * inverse bind = I), rigid mesh sets at their node's bind
pose (inverse of the inverse-bind matrix).

Output .vmc (little endian; tests/vu1/vmc.h is the C reader):
  header  'VMC1', version 1, nmesh, nstream, off_mesh, off_stream, off_str, total
  stream  {off, qwc, kind (0 library microcode, 1 program microcode, 2 constants + MSCAL, 3 mesh packet), key}
  mesh    16 words: name, model, s_lib, s_prog, s_const, s_mesh, chunk key, program key k, vtx flags, nvert, nbatch,
          texture name, texture index, prmode, mvp word offset in the const stream, prmode word offset
  strings NUL-terminated
Every stream is a whole VIF1 code stream (qword multiple, 16-aligned) that dc_vu1_vifcode / the dc_ps2hw VIF1 DMA
path consumes as is.
"""
import argparse, json, math, os, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.join(HERE, '..', '..')
ELF = os.path.join(ROOT, '..', '..', 'orig', 'SLUS_218.46')
B = 0x20                                              # NSIF data base: pointers are relative to file + 0x20

# ------------------------------------------------------------------ SLUS
class Slus:
    def __init__(self, path):
        d = open(path, 'rb').read(); self.d = d; self.segs = []
        phoff, = struct.unpack_from('<I', d, 0x1C); phnum, = struct.unpack_from('<H', d, 0x2C)
        for i in range(phnum):
            t, off, va, pa, fsz, msz, fl, al = struct.unpack_from('<8I', d, phoff + 32 * i)
            if t == 1: self.segs.append((va, off, fsz))
    def rd(self, a, n=4):
        for va, off, fsz in self.segs:
            if va <= a and a + n <= va + fsz: return self.d[off + a - va:off + a - va + n]
        raise KeyError('%08x' % a)
    def w(self, a): return struct.unpack('<I', self.rd(a))[0]
    def packet(self, p):
        """microcode packet {u16 qwc ...} -> the REF data p + 0x10 (func_00537CF0)"""
        q = self.w(p) & 0xFFFF
        return self.rd(p + 0x10, 16 * q)
    def program(self, k):
        """program key -> (microcode id, packet address)  (func_00522F20 / func_00523060 + func_00536110)"""
        tp = self.w(0x76AF30 + 4 * ((k & 0x3FF00) >> 8)) if k & 0x80000000 else self.w(0x76A2B0 + 4 * (k >> 8))
        if not tp: raise KeyError('program key %08x: no table' % k)
        idv = self.w(tp + 4 * (k & 0x7F)); i = idv & 0xFFF
        if idv & 0x80000000: base = 0x76C0E0 if idv & 0x100000 else 0x76BF80
        else:
            sw = idv & 0xF0000
            if sw == 0x10000: base = 0x76C340 if idv & 0x100000 else 0x76BE80
            elif sw == 0x40000: base = 0x76C4C0 if (idv & 0xF000) == 0x1000 else (0x76C480 if idv & 0x100000 else 0x76C440)
            elif sw == 0x50000: base = 0x76C540 if idv & 0x100000 else 0x76C500
            else: base = 0x76BD80 if (idv & 0xF000) == 0x1000 else (0x76C240 if idv & 0x100000 else 0x76BC80)
        return idv, self.w(base + 4 * i)

LIB_PACKET = 0x702700                                 # PX_Initialize: func_005371E0(0x702700)

def mpg_key(data):
    """chunk key of the first MPG in a microcode stream (dc_vu1.c hash_chunk)"""
    p = 0
    while p + 4 <= len(data):
        code = struct.unpack_from('<I', data, p)[0]; p += 4
        if (code >> 24) & 0x7F == 0x4A:
            n = ((code >> 16) & 0xFF) or 256; addr = code & 0xFFFF
            h = ((0x811C9DC5 ^ addr) * 0x01000193) & 0xFFFFFFFF
            for x in struct.unpack_from('<%dI' % (2 * n), data, p): h = ((h ^ x) * 0x01000193) & 0xFFFFFFFF
            return h
    return 0

# ------------------------------------------------------------------ Ninja .sno
class Sno:
    def __init__(self, b):
        if b[:4] != b'NSIF': raise ValueError('not NSIF')
        self.b = b; self.ch = {}; p = 0
        while p + 8 <= len(b):
            tag, n = b[p:p + 4], struct.unpack_from('<I', b, p + 4)[0]
            self.ch.setdefault(tag, p + 8)
            if tag == b'NEND': break
            p += 8 + n
        o = self.u(self.ch[b'NSOB']) + B
        w = struct.unpack_from('<4f15I', b, o)
        self.center, self.radius = w[0:3], w[3]
        self.nmat, self.pmat, self.nvtx, self.pvtx = w[4], w[5], w[6], w[7]
        self.nnode, self.pnode, self.nsub, self.psub = w[10], w[12], w[14], w[15]
    def u(self, o): return struct.unpack_from('<I', self.b, o)[0]
    def textures(self):
        if b'NSTL' not in self.ch: return []
        n, p = struct.unpack_from('<II', self.b, self.u(self.ch[b'NSTL']) + B)
        out = []
        for i in range(n):
            q = self.u(p + B + 20 * i + 4)
            out.append(self.b[q + B:self.b.index(b'\0', q + B)].decode('ascii', 'replace') if q else '')
        return out
    def material(self, i):
        t, p = struct.unpack_from('<II', self.b, self.pmat + B + 8 * i)
        return struct.unpack_from('<%dI' % (56 if t & 0x800 else 28), self.b, p + B)          # (0x800: two layers, 0x70 bytes each)
    def vtxlist(self, i):
        t, p = struct.unpack_from('<II', self.b, self.pvtx + B + 8 * i)
        fl, qwc, pk, nm, mp = struct.unpack_from('<5I', self.b, p + B)
        return dict(flags=fl, qwc=qwc, data=self.b[pk + B:pk + B + 16 * qwc], nmtx=nm)
    def inv_bind(self, i):
        return struct.unpack_from('<16f', self.b, self.pnode + B + 0x90 * i + 48)
    def meshsets(self):
        out = []
        for s in range(self.nsub):
            ty, n, p, nt, pt = struct.unpack_from('<5I', self.b, self.psub + B + 20 * s)
            for i in range(n):
                node, mtx, mat, vl, pl = struct.unpack_from('<5i', self.b, p + B + 36 * i + 16)
                out.append(dict(sub=ty, node=node, mtx=mtx, mat=mat, vtx=vl))
        return out

def batches(data):
    """(nbatch, nvert) of a mesh packet: UNPACK headers at 0x000 / 0x200"""
    p, nb, nv = 0, 0, 0
    while p + 4 <= len(data):
        w = struct.unpack_from('<I', data, p)[0]; p += 4
        cmd, num, imm = (w >> 24) & 0x7F, (w >> 16) & 0xFF, w & 0xFFFF
        if cmd >= 0x60:
            vn, vl = (cmd >> 2) & 3, cmd & 3; n = num or 256
            if cmd == 0x6C and (imm & 0x1FF) == 0: nb += 1; nv += struct.unpack_from('<I', data, p)[0]
            p += ((n * ((32 >> vl) * (vn + 1) if vl != 3 else 16)) + 31) // 32 * 4
        elif cmd == 0x20: p += 4
        elif cmd in (0x30, 0x31): p += 16
        elif cmd == 0x4A: p += 8 * (num or 256)
        elif cmd in (0x50, 0x51): p = (p + 15) & ~15; p += 16 * (imm or 65536)
    return nb, nv

# ------------------------------------------------------------------ math (column vectors, M[r][c])
def mmul(a, b): return [[sum(a[r][k] * b[k][c] for k in range(4)) for c in range(4)] for r in range(4)]
def ident(): return [[float(r == c) for c in range(4)] for r in range(4)]
def from_ps2(m16):
    """PS2 row-vector matrix (v' = v M, rows = basis images) -> column-vector M[r][c]"""
    return [[m16[4 * c + r] for c in range(4)] for r in range(4)]
def inverse(m):
    a = [row[:] + [float(r == c) for c in range(4)] for r, row in enumerate(m)]
    for c in range(4):
        p = max(range(c, 4), key=lambda r: abs(a[r][c])); a[c], a[p] = a[p], a[c]
        d = a[c][c]
        if abs(d) < 1e-12: raise ValueError('singular')
        a[c] = [x / d for x in a[c]]
        for r in range(4):
            if r != c: f = a[r][c]; a[r] = [x - f * y for x, y in zip(a[r], a[c])]
    return [row[4:] for row in a]
def norm(v): l = math.sqrt(sum(x * x for x in v)) or 1.0; return [x / l for x in v]
def cross(a, b): return [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]

VP_W, VP_H = 640, 448                                 # viewport (func_00501480: display w/2, -h/2)
def camera(center, radius, yaw=0.0, pitch=0.25, dist=2.6, fov=55.0, turn=0.0, at=None):
    """view * projection for the VU: clip x,y in [-w,w], clip w = view depth, clip z = near (z/w = near/depth)"""
    c = list(center)
    d = [math.sin(yaw) * math.cos(pitch), math.sin(pitch), math.cos(yaw) * math.cos(pitch)]
    eye = [c[i] + d[i] * dist * radius for i in range(3)]
    f = norm([c[i] - eye[i] for i in range(3)])
    if at: eye, f = list(at[:3]), norm([at[3 + i] - at[i] for i in range(3)])
    if turn:                                          # the view direction turned about the vertical (pi: away from it)
        ct, st = math.cos(turn), math.sin(turn); f = norm([f[0] * ct + f[2] * st, f[1], -f[0] * st + f[2] * ct])
    s = norm(cross(f, [0, 1, 0])); u = cross(s, f)
    V = [[s[0], s[1], s[2], -sum(s[i] * eye[i] for i in range(3))],
         [u[0], u[1], u[2], -sum(u[i] * eye[i] for i in range(3))],
         [-f[0], -f[1], -f[2], sum(f[i] * eye[i] for i in range(3))], [0, 0, 0, 1]]
    t = 1.0 / math.tan(math.radians(fov) / 2); near = 0.15 if at else 0.05 * radius
    P = [[t * 0.75, 0, 0, 0], [0, t, 0, 0], [0, 0, 0, near], [0, 0, -1, 0]]   # 4:3 display
    return mmul(P, V), V

def f32(x): return struct.pack('<f', x)
def qw_cols(M):
    """VU matrix layout: qword i = column i (MULA vf1 * x + vf2 * y + vf3 * z + vf4 * w)"""
    return b''.join(f32(M[r][c]) for c in range(4) for r in range(4))
def unpack(addr, data):
    n = len(data) // 16
    assert len(data) % 16 == 0 and 0 < n <= 256
    return struct.pack('<I', 0x6C000000 | ((n & 0xFF) << 16) | addr) + data

MIRROR = False                                        # --bones-mirror
def bone(rng, scale=1.0):
    """a test bone: rotation up to ~35 degrees about a random axis, translation up to 0.1 (--bones-seed); --bones-scale S: each scaled by 1 / S to S"""
    ax = norm([rng.uniform(-1, 1) for _ in range(3)]); t = rng.uniform(-0.6, 0.6); c, s_ = math.cos(t), math.sin(t)
    x, y, z = ax
    R = [[c + x * x * (1 - c), x * y * (1 - c) - z * s_, x * z * (1 - c) + y * s_],
         [y * x * (1 - c) + z * s_, c + y * y * (1 - c), y * z * (1 - c) - x * s_],
         [z * x * (1 - c) - y * s_, z * y * (1 - c) + x * s_, c + z * z * (1 - c)]]
    if scale != 1.0:
        k = scale ** rng.uniform(-1, 1); R = [[k * x for x in r] for r in R]
    if MIRROR and rng.random() < 0.4: R = [[-r[0], r[1], r[2]] for r in R]
    return [R[0] + [rng.uniform(-0.1, 0.1)], R[1] + [rng.uniform(-0.1, 0.1)], R[2] + [rng.uniform(-0.1, 0.1)], [0.0, 0.0, 0.0, 1.0]]

def const_stream(slus, mat, nmtx, mvp, light_local, state=0, extrude=0.0, rng=None, scale=1.0):
    """VIF1 stream: constants + BASE/OFFSET/MSCAL 0 (word offsets of the MVP data and the PRMODE value returned)"""
    two = state & 7                                                    # a second layer (404d6534 family), see below
    s = b''
    if two:                                                            # TEST_1, TEST_2, ZBUF_1, ZBUF_2 of the material's layers (dc_nnmat.c); a one-layer material: tested, written
        te, zm = zip(*((mat[15 + o], mat[16 + o] >> 16 & 1) if len(mat) > 28 else (0x5000D, 0) for o in (0, 28)))
        zb = [struct.pack('<2I', 0x0A0000B6, z) for z in zm]           # (D_00768C88 as the game fills it; [0]: ZMSK 1)
        s = struct.pack('<4I', 0, 0, 0, 0x50000005) + struct.pack('<4I', 4 | 0x8000, 0x10000000, 0xE, 0) + struct.pack('<4I4I', te[0], 0, 0x47, 0, te[1], 0, 0x48, 0)
        s += zb[0] + struct.pack('<2I', 0x4E, 0) + zb[1] + struct.pack('<2I', 0x4F, 0)
    s += struct.pack('<I', 0x01000404)                                 # STCYCL 4/4
    if nmtx: s += unpack(0x180, b''.join(qw_cols(bone(rng, scale) if rng else ident()) for _ in range(nmtx)))
    m0 = list(mat[0:16])                                               # material colours (func_00536390)
    if two: m0[7] = 0x43000000                                         # (alpha 128: with less, a blended first layer is the program's, and no model with two layers has less)
    s += unpack(0x1F0, struct.pack('<16I', *m0))
    # a second layer: its colours, caps (an alpha cap that bites, the first layer's does not), environment map, PRMODE (blended)
    s += unpack(0x1F4, struct.pack('<16f', 64, 77, 90, 0, 128, 128, 128, 102, 0, 0, 0, 0, 0, 255, 60, 0) if two else bytes(64))
    prmode = mat[17] | (0x40 if two else 0)
    s += struct.pack('<I', 0x6C020000 | 0x1F8)
    prmode_word = len(s) // 4 + 4
    s += struct.pack('<4I', 1 | 0x8000, 0x10000000, 0xE, 0) + struct.pack('<4I', prmode, prmode | 0x240 if two else 0, 0x1B, 0)
    s += unpack(0x1FA, slus.rd(0x76BA10, 32))                          # guard band (func_00536460, data defaults)
    mvp_word = len(s) // 4 + 1
    s += unpack(0x1FC, qw_cols(mvp))
    s += unpack(0x2DA, f32(VP_W / 2) + f32(-VP_H / 2) + f32(16777215.0) + f32(1.0) + f32(2048.0) + f32(2048.0) + f32(0.0) + f32(2040.0))
    if state & 0x10000:                                                # 8a6fabee family: light direction, extrusion length
        s += unpack(0x2DC, b''.join(f32(x) for x in (light_local[0], light_local[1], light_local[2], extrude)))
    # fog (func_00536B80 -> func_00536BF0(1, 10000, 0, 255), func_00536CD0(1); D_008A4300 3 qw -> 0xDA)
    n_, f_, a_, b_, k_ = 1.0, 10000.0, 0.0, 255.0, 1.0
    t3 = (a_ - b_) * (f_ + n_) / (f_ - n_); c30c = (a_ + b_ + t3) / 2; c31c = f_ * n_ * (b_ - a_) / (f_ - n_)
    c32c = min(max(c31c / k_ + c30c, 0.0), 255.0)
    s += unpack(0xDA, f32(0) + f32(0) + f32(0) + f32(c30c) + f32(1) + f32(1) + f32(0) + f32(c31c)
                + struct.pack('<I', 1) + struct.pack('<I', 0x300EC000) + f32(0) + f32(c32c))
    # light 0 = white directional (model / node space), lights 1-2 off, ambient channel w
    L = [[light_local[0], 0, 0, 0], [light_local[1], 0, 0, 0], [light_local[2], 0, 0, 0], [0, 0, 0, 1]]
    s += unpack(0x3F8, b''.join(f32(x) for q in L for x in q))
    if state & 0x10:                                                   # environment map (0x51E4E0): column j = {s, t, q} of normal component j
        s += unpack(0x3F0, b''.join(f32(x) for q in ([0.4, -0.18, 0, 0], [0, -0.4, 0, 0], [0.3, 0.24, 0, 0], [0.5, 0.5, 1, 0]) for x in q))
    if two: s += unpack(0x3F4, b''.join(f32(x) for q in ([0.4, -0.18, 0, 0], [0, -0.4, 0, 0], [0.3, 0.24, 0, 0], [0.5, 0.5, 1, 0]) for x in q))
    s += unpack(0x3FC, b''.join(f32(x) for x in (0.7, 0.7, 0.7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.45, 0.45, 0.45, 1.0)))
    s += struct.pack('<4I', 0x03000000, 0x02000200, 0x14000000, 0)     # BASE 0, OFFSET 0x200, MSCAL 0 (func_00537EA0)
    while len(s) % 16: s += bytes(4)
    return s, mvp_word, prmode_word

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out'); ap.add_argument('models', nargs='+')
    ap.add_argument('--json'); ap.add_argument('--assets', default=os.path.join(ROOT, 'assets', 'extracted', 'oneps2', 'unpacked'))
    ap.add_argument('--slus', default=ELF)
    ap.add_argument('--dist', type=float, default=2.6, help='camera distance in bounding radii (close: < 1.5 puts '
                    'vertices outside the guard band, i.e. the clipper path)')
    ap.add_argument('--eye', help='x,y,z,x,y,z: the camera there, looking at the second point (near plane 0.15 as in the game)')
    ap.add_argument('--yaw', type=float, default=0.0, help='camera yaw, radians')
    ap.add_argument('--turn', type=float, default=0.0, help='view direction turned from the model, radians (2.4: most '
                    'of it behind the camera, the library\'s all-behind exit)')
    ap.add_argument('--state', type=lambda x: int(x, 0), default=0, help='render state ORed into the program key '
                    '(D_0089C934; 0x10000: the extruded-silhouette programs, 8a6fabee for 2-bone skins)')
    ap.add_argument('--bones-seed', type=int, help='random test bones (rotation + translation) instead of the bind pose')
    ap.add_argument('--bones-scale', type=float, default=1.0, help='with --bones-seed: evenly scaled bones, 1 / S to S (the programs without the clip library light with the scaled normal)')
    ap.add_argument('--bones-mirror', action='store_true', help='with --bones-seed: two of five bones mirrored (what faces the camera turns away)')
    ap.add_argument('--flags', type=lambda x: [int(k, 0) for k in x.split(',')], help='only vertex lists with these flags (0x12,0x32)')
    a = ap.parse_args()
    slus = Slus(a.slus)
    rng = None
    global MIRROR; MIRROR = a.bones_mirror
    if a.bones_seed is not None:
        import random
        rng = random.Random(a.bones_seed)
    streams, skey, meshes, strs = [], {}, [], bytearray(b'\0')
    def stream(data, kind, key):
        k = (kind, key if kind < 2 else len(streams))
        if k not in skey: skey[k] = len(streams); streams.append((data, kind, key))
        return skey[k]
    def sid(s):
        o = len(strs); strs.extend(s.encode() + b'\0'); return o
    lib = slus.packet(LIB_PACKET); s_lib = stream(lib, 0, mpg_key(lib))
    index = []
    for mp in a.models:
        path = mp if os.path.isabs(mp) else os.path.join(a.assets, mp)
        m = Sno(open(path, 'rb').read()); tex = m.textures()
        mvp_cam, view = camera(m.center, m.radius, yaw=a.yaw, dist=a.dist, turn=a.turn, at=a.eye and [float(x) for x in a.eye.split(',')])
        light = norm([-0.35, 0.55, 0.75])
        for i, ms in enumerate(m.meshsets()):
            v = m.vtxlist(ms['vtx']); mat = m.material(ms['mat'])
            skinned = v['nmtx'] > 0 or ms['mtx'] < 0
            fl = v['flags']
            if a.flags and fl not in a.flags: continue
            k = a.state | ((fl & 3) << 11) | (((fl & 0x70) << 1) if skinned else ((fl & 8) << 28))
            idv, pk = slus.program(k)
            prog = slus.packet(pk); key = mpg_key(prog)
            W = ident() if skinned or ms['node'] < 0 else inverse(from_ps2(m.inv_bind(ms['node'])))
            R3 = [[W[r][c] for c in range(3)] for r in range(3)]
            ll = norm([sum(R3[r][c] * light[r] for r in range(3)) for c in range(3)])   # world light -> node space
            cs, mvp_w, prm_w = const_stream(slus, mat, v['nmtx'], mmul(mvp_cam, W), ll, a.state, 0.15 * m.radius, rng, a.bones_scale)
            nb, nv = batches(v['data'])
            ti = mat[21] >> 16
            name = '%s#%d' % (os.path.basename(path), i)
            rec = [sid(name), sid(mp), s_lib, stream(prog, 1, key), stream(cs, 2, 0), stream(v['data'], 3, 0), key, k, fl, nv, nb,
                   sid(tex[ti] if ti < len(tex) else ''), ti, mat[17], mvp_w, prm_w]
            meshes.append(rec)
            index.append(dict(name=name, model=mp, chunk='%08x' % key, program_key='%08x' % k, microcode_id='%08x' % idv,
                              packet='%08x' % pk, flags=fl, nmtx=v['nmtx'], node=ms['node'], nvert=nv, nbatch=nb,
                              mesh_qwc=v['qwc'], texture=tex[ti] if ti < len(tex) else '', tex_index=ti, prmode=mat[17]))
    nm, ns = len(meshes), len(streams)
    off_mesh = 32; off_stream = off_mesh + 64 * nm; off_str = off_stream + 16 * ns
    off_data = (off_str + len(strs) + 15) & ~15
    out = bytearray(); hdr_streams = []; pos = off_data
    for data, kind, key in streams:
        hdr_streams.append(struct.pack('<4I', pos, len(data) // 16, kind, key)); pos += (len(data) + 15) & ~15
    out += b'VMC1' + struct.pack('<7I', 1, nm, ns, off_mesh, off_stream, off_str, pos)
    for r in meshes: out += struct.pack('<16I', *r)
    for h in hdr_streams: out += h
    out += strs; out += bytes(off_data - len(out))
    for data, kind, key in streams: out += data + bytes(((len(data) + 15) & ~15) - len(data))
    assert len(out) == pos
    open(a.out, 'wb').write(out)
    if a.json: json.dump(dict(meshes=index, streams=[dict(kind=k, key='%08x' % kk, qwc=len(d) // 16) for d, k, kk in streams]),
                         open(a.json, 'w'), indent=1)
    print('mesh_corpus: %d meshes, %d streams, %d bytes, %d vertices, programs %s' % (
        nm, ns, len(out), sum(r[9] for r in meshes), ' '.join(sorted({'%08x' % r[6] for r in meshes}))))

if __name__ == '__main__':
    main()
