#!/usr/bin/env python3
"""Skinned meshes with vertex colours (flags 0x12 / 0x32: 1a472631 / eb12b6d1) as DC_NM1_SKIN records: the programs' output before and after.

usage: skinc_test.py MESHRUN WORKDIR MODEL.sno...      (MESHRUN: tests/vu1/Makefile; host, no emulator; the strips themselves: tests/vu1/stripbench.sh)
One corpus with random bones, the disc's packets and the converter's parts (vmc_nm1.py --keep: the strips in their order), which dc_nnmesh_run gives the same programs as VIF codes.  meshrun checks
the translation against the reference interpreter and keeps the GIF packets: every vertex must have the same colour (above 0x80 is the PVR's 255 like 0x80), ADC bit, fog and q,
a one-bone vertex the same position, a two-bone one within 1 / 16 pixel (the weight in 1 / 65535), s / q and t / q within 1 / 4096.  Controls: a colour, a weight, a bone, a uv changed in the
records must each fail."""
import collections, os, struct, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [HERE, os.path.join(HERE, '../../assets/tools/sno')]
run, work = os.path.abspath(sys.argv[1]), sys.argv[2]; models = [os.path.abspath(m) for m in sys.argv[3:]]; os.makedirs(work, exist_ok=True)
py = lambda s, *a: subprocess.run([sys.executable, os.path.join(HERE, s), *a], check=True, stdout=subprocess.DEVNULL)

def meshes(c):
    b = open(c, 'rb').read(); nm, ns, om, os_ = struct.unpack_from('<4I', b, 8); return [struct.unpack_from('<16I', b, om + 64 * i) for i in range(nm)], os_
def gif(c):
    g = c + '.gif'; r = subprocess.run([run, c, '-g', g], stdout=subprocess.PIPE, text=True)
    if 'mismatching runs 0 ' not in r.stdout: sys.exit('skinc_test: meshrun: ' + r.stdout[-600:])
    b = open(g, 'rb').read(); os.remove(g); p = 0; out = collections.defaultdict(list)
    while p < len(b):
        m, q = struct.unpack_from('<2I', b, p); d = b[p + 8:p + 8 + 16 * q]; p += 8 + 16 * q; o = 0
        while o < len(d):
            l0, l1, l2, _ = struct.unpack_from('<4I', d, o); n = l0 & 0x7FFF; o += 16
            if l1 >> 28 == 3 and l2 & 0xFFF == 0x412: out[m] += [d[o + 48 * i:o + 48 * i + 48] for i in range(n)]; o += 48 * n
            else: o += 16 * n * (l1 >> 28 or 16)
    return out
def broken(src, dst, bad):
    """one field of one record of each converted mesh"""
    b = bytearray(open(src, 'rb').read()); M, so = meshes(src)
    for m in M:
        if m[8] not in (0x12, 0x32): continue
        p = struct.unpack_from('<I', b, so + 16 * m[5])[0] + 32; nb, nu, nr, _ = struct.unpack_from('<4H', b, p); q = p + 8 + 4 * nb; r = q + 4 * nr + (2 * nb + 3 & ~3); e = r + 20 * nu
        if bad == 'colour': b[r + 13] ^= 8                  # the first part's first vertex (in some strip), run, strip vertex; all weights
        elif bad == 'uv': b[e + 2] ^= 16
        elif bad == 'bone': b[q:q + 2] = [1 if x != 1 else 0 for x in b[q:q + 2]]
        elif bad == 'weight':
            k = sum(n for x, y, n in struct.iter_unpack('<2BH', b[q:q + 4 * nr]) if x == y)
            for x in range(k, nu): b[r + 20 * x + 19] ^= 0x20
    open(dst, 'wb').write(b)
def compare(a, b, M):
    n = collections.Counter(); w = [0, 0.0]; err = ''
    for i, m in enumerate(M):
        if m[8] not in (0x12, 0x32): continue
        x, y = a[i], b[i]
        if len(x) != len(y) or not x: return n, w, 'mesh %d: %d and %d vertices' % (i, len(x), len(y))
        for u, v in zip(x, y):
            U, V = struct.unpack('<3f9I', u), struct.unpack('<3f9I', v); n[m[8]] += 1
            if [min(k, 128) for k in U[4:8]] != [min(k, 128) for k in V[4:8]]: err = err or 'mesh %d: colour' % i
            if U[11] != V[11]: err = err or 'mesh %d: fog / ADC' % i
            p = max(abs(k - l) for k, l in zip(struct.unpack('<2i', struct.pack('<2I', *U[8:10])), struct.unpack('<2i', struct.pack('<2I', *V[8:10])))); w[0] = max(w[0], p)
            if p > (1 if m[8] == 0x12 else 0) or m[8] == 0x32 and U[10] != V[10]: err = err or 'mesh %d: position' % i
            if U[2]:
                e = max(abs(U[k] / U[2] - V[k] / V[2]) - 1e-6 * abs(U[k] / U[2]) for k in (0, 1)); w[1] = max(w[1], e)
                if e > 1 / 4096: err = err or 'mesh %d: uv' % i
    return n, w, err
fail = 0
for name, args in (('whole', []), ('close', ['--dist', '0.9']), ('turned', ['--yaw', '2.5'])):
    c = os.path.join(work, name + '.vmc'); py('mesh_corpus.py', c, *args, '--bones-seed', '7', *models); py('vmc_nm1.py', c, c + '2', '--keep'); M = meshes(c)[0]; A = gif(c)
    for bad in ('',) + (('colour', 'uv', 'bone', 'weight') if name == 'whole' else ()):
        d = c + '2'
        if bad: broken(d, c + '3', bad); d = c + '3'
        n, w, err = compare(A, gif(d), M); full = all(n[f] == sum(m[9] for m in M if m[8] == f) > 0 for f in (0x12, 0x32))
        ok = full and err.endswith({'': '', 'colour': 'colour', 'uv': 'uv', 'bone': ('position', 'ADC')}.get(bad, 'position')) and bool(err) == bool(bad); fail |= not ok
        print('%-6s %-15s %d + %d vertices, position within %d / 16, uv within %.7f %s: %s' % (name, bad and 'control ' + bad, n[0x12], n[0x32], w[0], w[1], err, 'ok' if ok else 'FAIL'), flush=True)
print('skinc_test:', 'FAIL' if fail else 'PASS'); sys.exit(fail)
