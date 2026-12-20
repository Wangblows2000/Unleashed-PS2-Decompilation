#!/usr/bin/env python3
"""Data check for src/platform/dc_meshcull.c: every rigid mesh set's sphere {centre, radius} of every .sno model must
contain all of that mesh set's vertex positions (the cull trusts it). Positions = the V3-32 UNPACKs at VU address +2 of
the mesh's prebuilt VIF packet (prelit: pos +2 / colour +3 / uv +4; lit: pos +2 / normal +3), docs/VU1.md "Mesh corpus".
usage (from ports/dreamcast): find assets/extracted/oneps2/unpacked -name '*.sno' -type f | xargs python3 tests/asm_c/meshcull_bounds.py
Exit 1 when a vertex lies outside radius x 1.001 or a rigid mesh set has no positions / radius <= 0.
2026-12-20, full disc: 8,362 models, 37,797 rigid mesh sets, 0 outside."""
import math, struct, sys
B = 0x20   # NSIF data base

def positions(data):
    p, out = 0, []
    while p + 4 <= len(data):
        w = struct.unpack_from('<I', data, p)[0]; p += 4
        cmd, num, imm = (w >> 24) & 0x7F, (w >> 16) & 0xFF, w & 0xFFFF
        if cmd >= 0x60:
            vn, vl = (cmd >> 2) & 3, cmd & 3; n = num or 256
            if (cmd & 0x6F) == 0x68 and (imm & 0xFF) == 2:
                out += [struct.unpack_from('<3f', data, p + 12 * i) for i in range(n)]
            p += ((n * ((32 >> vl) * (vn + 1) if vl != 3 else 16)) + 31) // 32 * 4
        elif cmd == 0x20: p += 4
        elif cmd in (0x30, 0x31): p += 16
        elif cmd == 0x4A: p += 8 * (num or 256)
        elif cmd in (0x50, 0x51): p = (p + 15) & ~15; p += 16 * (imm or 65536)
    return out

def main():
    models = sets = bad = 0
    for path in sys.argv[1:]:
        b = open(path, 'rb').read()
        if b[:4] != b'NSIF': continue
        ch, p = {}, 0
        while p + 8 <= len(b):
            tag, n = b[p:p + 4], struct.unpack_from('<I', b, p + 4)[0]
            ch.setdefault(tag, p + 8)
            if tag == b'NEND': break
            p += 8 + n
        if b'NSOB' not in ch: continue
        models += 1
        w = struct.unpack_from('<4f15I', b, struct.unpack_from('<I', b, ch[b'NSOB'])[0] + B)
        pvtx, nsub, psub = w[7], w[14], w[15]
        cache = {}
        for s in range(nsub):
            ty, n, pm, _, _ = struct.unpack_from('<5I', b, psub + B + 20 * s)
            if ty & 0x200: continue   # skinned: not culled
            for i in range(n):
                cx, cy, cz, rad = struct.unpack_from('<4f', b, pm + B + 36 * i)
                vl = struct.unpack_from('<i', b, pm + B + 36 * i + 28)[0]
                if vl not in cache:
                    _, vp = struct.unpack_from('<II', b, pvtx + B + 8 * vl)
                    _, qwc, pk = struct.unpack_from('<3I', b, vp + B)
                    cache[vl] = positions(b[pk + B:pk + B + 16 * qwc])
                sets += 1
                pos = cache[vl]
                d = max((math.dist(q, (cx, cy, cz)) for q in pos), default=None)
                if d is None or not rad > 0 or d > rad * 1.001:
                    bad += 1
                    if bad <= 20: print(f'OUTSIDE {path} sub {s} set {i}: radius {rad:g}, farthest vertex {d}')
    print(f'meshcull_bounds: {models} models, {sets} rigid mesh sets, {bad} outside')
    return 1 if bad else 0

if __name__ == '__main__': sys.exit(main())
