#!/usr/bin/env python3
"""A mesh corpus with its mesh packets as native packets (NM1): vmc_nm1.py IN.vmc OUT.vmc
The converter is the game's (assets/tools/sno/afs_plugin.py packet()); a packet it leaves alone stays."""
import importlib.util, os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sp = importlib.util.spec_from_file_location('sno_plugin', os.path.join(HERE, '..', '..', 'assets/tools/sno/afs_plugin.py'))
plug = importlib.util.module_from_spec(sp); sp.loader.exec_module(plug)
b = open(sys.argv[1], 'rb').read()
mg, ver, nm, ns, om, os_, ost, tot = struct.unpack_from('<4s7I', b, 0)
st = [struct.unpack_from('<4I', b, os_ + 16 * i) for i in range(ns)]
base = min(s[0] for s in st); out = bytearray(b[:base]); conv = 0
for i, (off, qwc, kind, key) in enumerate(st):
    d = b[off:off + 16 * qwc]
    if kind == 3:
        r = plug.packet(d)
        if r is not None: d = r; conv += 1
    struct.pack_into('<4I', out, os_ + 16 * i, len(out), len(d) // 16, kind, key); out += d
struct.pack_into('<I', out, 28, len(out))
open(sys.argv[2], 'wb').write(out)
print('vmc_nm1: %d of %d mesh packets native, %d -> %d bytes' % (conv, sum(s[2] == 3 for s in st), len(b), len(out)))
