"""afs_rt.py OLD.AFS NEW.AFS [nrand]: every id decodes identically; new DCZ2 segments <= 64 KiB raw; random 64 KiB
page re-reads through the segment index (reader emulation: per overlapping segment decode from its start) match."""
import os, struct, sys, zlib, random, mmap
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'assets', 'tools'))
from dczcodec import stream_decode
C = 65536
def load(p):
    f = open(p, 'rb'); return mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ)
def u(d, o): return struct.unpack_from('<I', d, o)[0]
def segs(d, o):
    ns = u(d, o + 8); return [struct.unpack_from('<IIII', d, o + 16 + 16 * k) for k in range(ns)]
def decode(d, o, s):
    m = d[o:o + 4]
    lz = m in (b'DCZ3', b'DCZ4')
    if m in (b'DCZ1', b'DCZ3'):
        raw = u(d, o + 4); b = stream_decode(lz, d[o + 16:o + 16 + u(d, o + 8)], raw); assert len(b) == raw; return b
    if m in (b'DCZ2', b'DCZ4'):
        raw = u(d, o + 4); out = bytearray(raw); cov = 0
        for oo, rl, src, zl in segs(d, o):
            cov += rl
            if src == 0xFFFFFFFF: continue
            b = stream_decode(lz, d[src:src + zl], rl); assert len(b) == rl; out[oo:oo + rl] = b
        assert cov == raw; return bytes(out)
    return bytes(d[o:o + s])
def page(d, o, eoff):
    """reader emulation (cri_adxf_dc.c adxf_refill, DCZ2): -> (page bytes, inflated bytes, nseg)"""
    raw = u(d, o + 4); pg = bytearray(C); work = 0; n = 0
    if eoff >= raw: return bytes(pg), 0, 0
    for oo, rl, src, zl in segs(d, o):
        if oo >= eoff + C or oo + rl <= eoff or not rl: continue
        assert src != 0xFFFFFFFF and rl <= C, (oo, rl)
        a, b = max(oo, eoff), min(oo + rl, eoff + C)
        x = stream_decode(True, d[src:src + zl], b - oo) if d[o:o + 4] == b'DCZ4' else zlib.decompressobj(-15).decompress(d[src:src + zl], b - oo)
        assert len(x) >= b - oo
        pg[a - eoff:b - eoff] = x[a - oo:b - oo]; work += b - oo; n += 1
    return bytes(pg), work, n
def main(a):
    od, nd = load(a[0]), load(a[1]); nr = int(a[2]) if len(a) > 2 else 4
    n = u(od, 4); assert n == u(nd, 4)
    st = dict(ids=0, dcz2=0, big=0, pages=0, work=0, maxwork=0, maxseg=0, skipent=0)
    random.seed(7)
    for i in range(n):
        oo_, os_ = u(od, 8 + 8 * i), u(od, 12 + 8 * i); no, ns_ = u(nd, 8 + 8 * i), u(nd, 12 + 8 * i)
        A = decode(od, oo_, os_); B = decode(nd, no, ns_)
        assert A == B, 'id %d differs' % i
        st['ids'] += 1
        if nd[no:no + 4] in (b'DCZ1', b'DCZ3'): assert u(nd, no + 4) <= C, 'big DCZ1 id %d' % i
        if nd[no:no + 4] not in (b'DCZ2', b'DCZ4'): continue
        st['dcz2'] += 1
        sg = segs(nd, no)
        if any(s[2] == 0xFFFFFFFF for s in sg): st['skipent'] += 1; continue   # never file-noted (SKIP)
        for s in sg: assert s[1] <= C, 'id %d segment %d raw' % (i, s[1])
        st['maxseg'] = max(st['maxseg'], len(sg))
        raw = len(B)
        offs = [0, (raw - 1) & ~(C - 1)] + [random.randrange(raw) for _ in range(nr)] + [random.randrange(0, raw, C) for _ in range(nr)]
        for e in offs:
            pg, w, k = page(nd, no, e)
            exp = B[e:e + C]; exp += bytes(C - len(exp))
            assert pg == exp, 'id %d page %#x' % (i, e)
            st['pages'] += 1; st['work'] += w; st['maxwork'] = max(st['maxwork'], w)
    st['avgwork'] = st['work'] // max(1, st['pages']); print('afs_rt OK', st)
main(sys.argv[1:])
