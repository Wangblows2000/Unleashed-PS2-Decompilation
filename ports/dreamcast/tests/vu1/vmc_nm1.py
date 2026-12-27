#!/usr/bin/env python3
"""A mesh corpus with its mesh packets as native packets (NM1): vmc_nm1.py IN.vmc OUT.vmc
IN.vmc OUT.vmc --rigid: the skinned meshes left as they are (their records round: tests/vu1/stripbench.sh compares them).  
IN.vmc OUT.vmc --keep: skinned strips in the file's order.
IN.vmc OUT.vmc --capped: tests/vu1/nntest.sh's reference.  The converter is the game's (assets/tools/sno/afs_plugin.py packet()); a packet it leaves alone stays."""
import importlib.util, os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sp = importlib.util.spec_from_file_location('sno_plugin', os.path.join(HERE, '..', '..', 'assets/tools/sno/afs_plugin.py'))
plug = importlib.util.module_from_spec(sp); sp.loader.exec_module(plug)
plug.NEW = False                                           # the exporter's strips: the corpora are compared with its packets
b = open(sys.argv[1], 'rb').read()
mg, ver, nm, ns, om, os_, ost, tot = struct.unpack_from('<4s7I', b, 0)
st = [struct.unpack_from('<4I', b, os_ + 16 * i) for i in range(ns)]
fl = {}
for i in range(nm):
    m = struct.unpack_from('<16I', b, om + 64 * i); fl[m[5]] = m[8]
base = min(s[0] for s in st); out = bytearray(b[:base]); conv = 0
for i, (off, qwc, kind, key) in enumerate(st):
    d = b[off:off + 16 * qwc]
    if kind == 3:
        if '--capped' in sys.argv:      # the packets as they are; colours over 0x80 of those that become records cut to 0x80 (the PVR's 255 either way),
            # lit ones with the records' rounding
            r = plug.packet(d, fl.get(i, 0), free='--keep' not in sys.argv)
            if fl.get(i, 0) & 0x10: pass           # (skinned)
            elif r is not None and r[10] & plug.TA:
                d = bytearray(d)
                for s in plug.parse(struct.unpack('<%dI' % (len(d) // 4), d))[1]:
                    for j in range(4 * s[2], 4 * (s[3] - 1)): d[j] = min(d[j], 0x80)
                d = bytes(d); conv += 1
            elif r is not None and struct.unpack_from('<H', r, 10)[0] & (plug.LIT | plug.N16) == plug.LIT:   # float normals and uvs as the records round them
                f = plug.parse(struct.unpack('<%dI' % (len(d) // 4), d))[1]; us = 2048 if struct.unpack_from('<H', r, 10)[0] & plug.UV11 else 4096
                d = bytearray(d); g = struct.Struct('<f')
                for n, p, c, t in f:
                    q = plug.lit(bytes(12 * n), d[4 * c:4 * c + 12 * n], d[4 * t:4 * t + 8 * n], plug.SHAPE_L | (plug.UV11 if us == 2048 else 0))
                    for j in range(n):
                        for k in range(3): g.pack_into(d, 4 * c + 12 * j + 4 * k, g.unpack(g.pack(struct.unpack_from('<h', q, 24 * j + 16 + 2 * k)[0] * g.unpack(g.pack(1 / 32767))[0]))[0])
                        for k in range(2): g.pack_into(d, 4 * t + 8 * j + 4 * k, struct.unpack_from('<h', q, 24 * j + 2 * k)[0] / us)
                d = bytes(d); conv += 1
            r = None
        else: r = None if fl.get(i, 0) & 0x10 and '--rigid' in sys.argv else plug.packet(d, fl.get(i, 0), free='--keep' not in sys.argv)
        if r is not None: d = r; conv += 1
    struct.pack_into('<4I', out, os_ + 16 * i, len(out), len(d) // 16, kind, key); out += d
struct.pack_into('<I', out, 28, len(out))
open(sys.argv[2], 'wb').write(out)
print('vmc_nm1: %d of %d mesh packets native, %d -> %d bytes' % (conv, sum(s[2] == 3 for s in st), len(b), len(out)))
