#!/usr/bin/env python3
"""A scene of the game as a mesh corpus: ram_vmc.py OUT.vmc DIR/NAME.ram [DIR/serial.txt] [--max BYTES] [--chain N]
DIR/NAME.ram: the main RAM of a run (tools/input/run_script.py: `dump NAME`), serial.txt: its log (where the paged heaps' tables are).  The longest VIF1 chain in it is walked as
src/platform/dc_ps2hw.c dma_chain1 walks it; every mesh packet in it becomes one corpus mesh with the program, the matrices, the lights and the other constants it was drawn with
(a mesh drawn twice from the same packet, program and constants: once).  The packets are the game's: records, batch boxes, directions as its converter made them, so make the file anew when
their format changes (dc_nnmesh.h).  Not in it: textures and GS registers (tests/pvr/pvrtest_run.c sets its own).  Game data: never into the repository."""
import argparse, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mesh_corpus as mc
ap = argparse.ArgumentParser(); ap.add_argument('out'); ap.add_argument('ram'); ap.add_argument('serial', nargs='?'); ap.add_argument('--max', type=int, default=1 << 20)
ap.add_argument('--chain', type=int, default=0); a = ap.parse_args()
R = open(a.ram, 'rb').read(); log = open(a.serial or os.path.join(os.path.dirname(a.ram) or '.', 'serial.txt'), errors='replace').read()
T = [(int(v, 16), int(n, 16), int(s), int(t, 16) & 0xFFFFFF) for v, n, s, t in re.findall(r'vmem: anon table va (\w+) size (\w+) shift (\d+) apt (\w+)', log)]
W = lambda o: struct.unpack_from('<I', R, o)[0]
def place(va):
    for v, n, s, t in T:
        if v <= va < v + n:
            f = W(t + ((va - v) >> s) * 4) & 0xFFFFFF
            return f + ((va - v) & ((1 << s) - 1)) if f else None
    return va & 0xFFFFFF if va >> 28 in (8, 10) else None
def data(va, n):                                       # n bytes, page by page
    o = b''
    while n:
        p = place(va); k = min(n, 0x1000 - (va & 0xFFF))
        if p is None or p + k > len(R): return None
        o += R[p:p + k]; va += k; n -= k
    return o
def tag(va): d = data(va, 16); return struct.unpack('<4I', d) if d else None
NM1 = 0x004E4D31
def is_mesh(va, q):
    d = data(va, 16) if q else None
    return d is not None and struct.unpack_from('<2I', d) == (NM1, 4 * q)
def step(va, t):
    i, q = t[0] >> 28, t[0] & 0xFFFF
    if t[0] & 0x0FFF0000: return None
    return va + 16 + 16 * q if i == 1 else t[1] if i == 2 else va + 16 if i in (3, 4, 5) else None
# ---- where the chains start: back from every mesh tag to the longest walk that reaches it
marks = {}; back = {}
for v, n, s, t in T:
    for i in range(n >> s):
        f = W(t + 4 * i) & 0xFFFFFF
        if f: back.setdefault(f >> s << s, v + (i << s))
sh = T[0][2] if T else 16
for o in range(0, len(R) - 16, 16):
    t = struct.unpack_from('<4I', R, o)
    if t[0] >> 28 in (3, 4) and t[0] & 0xFFFF and not t[0] & 0x0FFF0000 and t[3] >> 24 in (0, 0x0B):
        va = back.get(o >> sh << sh)
        va = (va + (o & (1 << sh) - 1)) if va is not None else 0x8C000000 + o
        if is_mesh(t[1], t[0] & 0xFFFF): marks[va] = 1
if not marks: sys.exit('ram_vmc: no mesh tags')
memo = {}
def count(va):
    path = []
    while va is not None and va not in memo and len(path) < 60000:
        path.append(va); memo[va] = 0; t = tag(va); va = step(va, t) if t else None
    c = memo.get(va, 0) if va is not None else 0
    for x in reversed(path): c += x in marks; memo[x] = c
    return c
cand = sorted(((count(va), va) for pg in {m & ~0xFFFF for m in marks} for va in range(pg - 0x10000, pg + 0x10000, 16)), key=lambda x: (-x[0], x[1]))
chains = []; used = set()
for c, va in cand:
    if c < 20 or len(chains) > 3: break
    s = []; x = va
    while x is not None and len(s) < 60000:
        t = tag(x)
        if t is None: break
        s.append(x); x = step(x, t)
    m = [x for x in s if x in marks]
    if used & set(m): continue
    used.update(m); chains.append(s)
print('ram_vmc: chains with meshes:', [(hex(s[0]), len(s), sum(x in marks for x in s)) for s in chains])
if a.chain >= len(chains): sys.exit('ram_vmc: no such chain')
# ---- the walk
SL = mc.Slus(mc.ELF); gone = []; V = {}; prog = None; other = {}; found = []; calls = {}
def const(ad, d):
    for i in range(len(d) // 16): V[ad + i & 0x3FF] = d[16 * i:16 * i + 16]
def vif(d):                                            # codes with their data: constants, programs, starts
    global prog
    if d[:4] == b'\x55\x51\0\0': other['quads'] = other.get('quads', 0) + 1; return      # (dc_quad.h: its data are no codes)
    p = 0
    while p + 4 <= len(d):
        c = struct.unpack_from('<I', d, p)[0]; p += 4; k = c >> 24 & 0x7F; n = (c >> 16 & 255) or 256
        if k == 0x4A:
            if (c & 0xFFFF) < 0x400: prog = d
            p += 8 * n
        elif k in (0x50, 0x51): return
        elif k & 0x60 == 0x60:
            b = 4 * ((k >> 2 & 3) + 1) >> (k & 3) if k & 3 != 3 else 2
            q = (b * n + 3) & ~3
            if k & 0x6F == 0x6C and not c & 0x8000: const(c & 0x3FF, d[p:p + 16 * n])
            p += q
        elif k in (0x14, 0x15): calls[c & 0xFFFF] = calls.get(c & 0xFFFF, 0) + 1
        elif k == 0x20: p += 4
        elif k in (0x30, 0x31): p += 16
        elif k not in (0, 1, 2, 3, 4, 5, 6, 7, 0x10, 0x11, 0x13, 0x17): other[k] = other.get(k, 0) + 1; return
for va in chains[a.chain]:
    t = tag(va); i = t[0] >> 28; q = t[0] & 0xFFFF; c = t[3]; at = va + 16 if i == 1 else t[1]; k = c >> 24
    if k in (0x50, 0x51, 0x08, 0x09, 0x0A, 0x0D, 0x0E) or i == 5 or not q: continue
    d = data(at, 16 * q)
    if d is None:                                      # paged out: the program's own data as it is in its file (the microcode)
        try: d = SL.rd(at, 16 * q)
        except KeyError: gone.append((hex(at), q, hex(c))); continue
    if k == 0x0C: const(c & 0x3FF, d[:16 * (c >> 16 & 255)])
    elif c >> 16 == (0x6C00 | q): const(c & 0x3FF, d)
    elif is_mesh(at, q): found.append((at, d, prog, dict(V)))
    else: vif(d)
print('ram_vmc: %d meshes, other packets: %s, program starts %s, paged out: %d%s' % (len(found), other, calls, len(gone), ' ' + str(gone[:6]) if gone else ''))
# ---- the corpus
NEED = [(0x1FA, 2), (0x1FC, 4)]
def cs(v):
    s = struct.pack('<I', 0x01000404); fix = {0x1F8, 0x1F9, 0x1FA, 0x1FB, 0x1FC, 0x1FD, 0x1FE, 0x1FF}
    ad = sorted(x for x in v if x not in fix)
    while ad:                                          # what else there is, in runs
        n = 1
        while n < len(ad) and n < 128 and ad[n] == ad[0] + n: n += 1
        s += mc.unpack(ad[0], b''.join(v[x] for x in ad[:n])); ad = ad[n:]
    s += mc.unpack(0x1F8, v[0x1F8] + v[0x1F9]); pw = len(s) // 4 - 4
    s += mc.unpack(0x1FA, v[0x1FA] + v[0x1FB]); mw = len(s) // 4 + 1
    s += mc.unpack(0x1FC, b''.join(v[0x1FC + i] for i in range(4))) + struct.pack('<4I', 0x03000000, 0x02000200, 0x14000000, 0)
    return s + bytes(-len(s) % 16), mw, pw
streams = []; key = {}; meshes = []; strs = bytearray(b'\0'); size = 0; short = 0; seen = set(); left = 0
def stream(d, kind, k):
    global size
    if (kind, d) not in key: key[kind, d] = len(streams); streams.append((d, kind, k)); size += len(d) + 16
    return key[kind, d]
lib = mc.Slus(mc.ELF).packet(mc.LIB_PACKET); sl = stream(lib, 0, mc.mpg_key(lib))
dflt = mc.Slus(mc.ELF).rd(0x76BA10, 32)
new = [f for i, f in enumerate(found) if f[0] not in {g[0] for g in found[:i]}] if len(found) < 4000 else found
for at, d, p, v in new + [f for f in found if f not in new]:   # every packet once, then the ones drawn again elsewhere
    if p is None or any(x not in v for x in (0x1F8, 0x1F9, *range(0x1FC, 0x200))): short += 1; continue
    v = {0x1FA: dflt[:16], 0x1FB: dflt[16:], **v}; c, mw, pw = cs(v)
    if (d, p, c) in seen: continue
    seen.add((d, p, c))
    if size + len(c) + (0 if (3, d) in key else len(d)) > a.max: left += 1; continue
    nb, fmt, nv = struct.unpack_from('<2HI', d, 8); nm = len(strs); strs += b'%x\0' % at; k = mc.mpg_key(p)
    meshes.append([nm, nm, sl, stream(p, 1, k), stream(c, 2, 0), stream(d, 3, 0), k, 0, fmt, nv, nb, 0, 0, struct.unpack_from('<I', c, 4 * pw)[0], mw, pw])
if not meshes: sys.exit('ram_vmc: nothing to write (%d without a program or constants)' % short)
om, os_ = 32, 32 + 64 * len(meshes); ost = os_ + 16 * len(streams); pos = off = ost + len(strs) + 15 & ~15; h = b''; body = b''
for d, kind, k in streams: d += bytes(-len(d) % 16); h += struct.pack('<4I', pos, len(d) // 16, kind, k); body += d; pos += len(d)
o = b'VMC1' + struct.pack('<7I', 1, len(meshes), len(streams), om, os_, ost, pos) + b''.join(struct.pack('<16I', *m) for m in meshes) + h + strs
open(a.out, 'wb').write(o + bytes(off - len(o)) + body)
fm = [m[8] for m in meshes]
print('ram_vmc: %s: %d meshes (%d with batch boxes, %d with directions, %d skinned, %d lit), %d vertices, %d programs, %d bytes; %d left out for the size, %d without a program or constants' % (
    a.out, len(meshes), sum(f >> 11 & 1 for f in fm), sum(f >> 10 & 1 for f in fm), sum(f >> 6 & 1 for f in fm), sum(f >> 8 & 1 for f in fm), sum(m[9] for m in meshes), sum(s[1] == 1 for s in streams), pos, left, short))
