#!/usr/bin/env python3
"""Flags 6 mesh lists as flags 0xA ones (afs_plugin.py short_uv): the programs' output before and after.

usage: uv16_test.py MESHRUN WORKDIR MODEL.sno...      (MESHRUN: tests/vu1/Makefile; host, no emulator)
Two corpora of the same meshes and cameras: the disc's packets under d8dd38e2 / c515657b, and the converter's s16 uvs as the VIF codes other stage
meshes have, under c7a466da / 6acba9e3.  meshrun runs both (the translation, checked against the reference interpreter) and keeps the GIF packets:
every vertex must have the same position, fog, ADC bit and colour, and the same s / q, t / q but for 1 / 8192 and whole textures.
Views: the whole model, and one close enough for the clipper.  Two controls with wrong uvs must fail."""
import json, math, os, struct, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [HERE, os.path.join(HERE, '../../assets/tools/sno')]
import mesh_corpus as mc, afs_plugin as ap
run, work = os.path.abspath(sys.argv[1]), sys.argv[2]; models = [os.path.abspath(m) for m in sys.argv[3:]]; os.makedirs(work, exist_ok=True)
slus = mc.Slus(mc.ELF)

def v16(d, repeat, bad):
    """a flags 6 packet as VIF codes with V2-16 uvs; None: it stays"""
    w = struct.unpack('<%dI' % (len(d) // 4), d); fmt, st = ap.parse(w); r = ap.short_uv(d, st, repeat)
    if fmt != ap.COL_USN or not r: return None
    q = struct.unpack('<%dI' % (len(r[0]) // 4), r[0]); o = []; top = 0x200
    for n, p, c, t in r[1]:
        uv = list(q[t:t + n])
        if bad == 1: uv = [(x & 0xFFFF0000) | ((x + 3) & 0xFFFF) for x in uv]
        if bad == 2: uv[-1] = uv[0] ^ 0x400
        o += w[p - 12:c + n] + (0x75000000 | n << 16 | (top + 4),) + tuple(uv) + (0x17000000,); top ^= 0x200
    o += [0x01000404]; o += [0] * (-len(o) % 4)
    return struct.pack('<%dI' % len(o), *o)

def corpus(out, args): subprocess.run([sys.executable, os.path.join(HERE, 'mesh_corpus.py'), out, *args, *models], check=True, stdout=subprocess.DEVNULL)

def change(src, dst, state, bad):
    """the corpus src with every flags 6 mesh the converter takes in its new form -> the meshes changed"""
    b = open(src, 'rb').read(); mg, ver, nm, ns, om, os_, ost, tot = struct.unpack_from('<4s7I', b, 0)
    M = [list(struct.unpack_from('<16I', b, om + 64 * i)) for i in range(nm)]; S = [struct.unpack_from('<4I', b, os_ + 16 * i) for i in range(ns)]
    D = [(b[o:o + 16 * n], k, y) for o, n, k, y in S]; prog = {}; hit = []; i = 0
    for m in models:
        s = mc.Sno(open(m, 'rb').read())
        clamped = {x['vtx'] for x in s.meshsets() if s.material(x['mat'])[21] & 0xFFFF}
        for x in s.meshsets():
            r = M[i]
            if r[8] == 6:
                d = v16(D[r[5]][0], x['vtx'] not in clamped, bad)
                if d:
                    k = 0x80001000 | state; p = slus.packet(slus.program(k)[1]); y = mc.mpg_key(p)
                    if y not in prog: prog[y] = len(D); D.append((p, 1, y))
                    r[3] = prog[y]; r[6] = y; r[7] = k; r[8] = 0xA; r[5] = len(D); D.append((d, 3, 0)); hit.append(i)
            i += 1
    assert i == nm
    strs = b[ost:min(s[0] for s in S)]; os2 = om + 64 * nm; o2 = os2 + 16 * len(D); pos = (o2 + len(strs) + 15) & ~15; h = b''; body = b''
    for d, k, y in D: d += bytes(-len(d) % 16); h += struct.pack('<4I', pos + len(body), len(d) // 16, k, y); body += d
    out = struct.pack('<4s7I', mg, ver, nm, len(D), om, os2, o2, pos + len(body)) + b[32:om] + b''.join(struct.pack('<16I', *r) for r in M) + h + strs
    open(dst, 'wb').write(out + bytes(pos - len(out)) + body); return hit

def gif(c, native):
    g = c + '.gif'; r = subprocess.run([run, c, '-g', g] + (['-N'] if native else []), stdout=subprocess.PIPE, text=True)
    if 'mismatching runs 0 ' not in r.stdout: sys.exit('uv16_test: meshrun: ' + r.stdout[-600:])
    b = open(g, 'rb').read(); os.remove(g); p = 0; out = {}
    while p < len(b):
        m, q = struct.unpack_from('<2I', b, p); d = b[p + 8:p + 8 + 16 * q]; p += 8 + 16 * q; o = 0
        while o < len(d):
            l0, l1, l2, _ = struct.unpack_from('<4I', d, o); n = l0 & 0x7FFF; o += 16
            if l1 >> 28 == 3 and l2 & 0xFFF == 0x412: out.setdefault(m, []).extend(d[o + 48 * i:o + 48 * i + 48] for i in range(n)); o += 48 * n
            else: o += 16 * n * (l1 >> 28 or 16)
    return out

def compare(a, b, hit):
    """-> vertices, worst uv difference, first fault"""
    n, e = 0, 0.0
    for i in range(max(list(a) + list(b) + [-1]) + 1):
        x, y = a.get(i, []), b.get(i, [])
        if i not in hit:
            if x != y: return n, e, 'mesh %d, not converted, differs' % i
            continue
        if len(x) != len(y): return n, e, 'mesh %d: %d and %d vertices' % (i, len(x), len(y))
        for u, v in zip(x, y):
            if u[8:12] != v[8:12] or u[16:] != v[16:]: return n, e, 'mesh %d: position, colour or q' % i
            s, t, q = struct.unpack_from('<3f', u); S, T = struct.unpack_from('<2f', v); n += 1
            if u[44:48] != v[44:48] or not q: continue
            for k, l in ((s / q, S / q), (t / q, T / q)):
                d = abs(k - l - round(k - l)); e = max(e, d - 2e-6 * abs(k))
    return n, e, None if e <= 1.0 / 8192 else 'uv %.7f' % e

fail = 0
for name, args in (('whole', []), ('close', ['--dist', '0.9'])):
    for state in (0, 0x2000):
        c = os.path.join(work, '%s_%x.vmc' % (name, state)); corpus(c, args + ['--state', hex(state)])
        A = {k: gif(c, k) for k in (0, 1)}
        for bad in (0, 1, 2):
            hit = set(change(c, c + '2', state, bad))
            for native in ((0, 1) if not bad else (0,)):
                n, e, err = compare(A[native], gif(c + '2', native), hit); ok = (err is None) != bool(bad); fail |= not ok
                print('%-5s state %4x %-10s %-9s %4d meshes %6d vertices, uv within %.7f %s: %s' % (name, state, 'kernels' if native else 'programs', 'control %d' % bad if bad else '', len(hit), n, e, err or '', 'ok' if ok else 'FAIL'), flush=True)
        os.remove(c); os.remove(c + '2')
print('uv16_test:', 'FAIL' if fail else 'PASS'); sys.exit(fail)
