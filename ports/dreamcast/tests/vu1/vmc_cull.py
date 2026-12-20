#!/usr/bin/env python3
"""A mesh corpus with the programs' backface test on: in.vmc -> out.vmc with the cull sign (VF16.z = VU memory 506.z,
the third word of every mesh's UNPACK to 0x1FA in its constant stream; the game data default is 0 = both faces) set to
+1 / -1 alternating per mesh.  The corpora made by mesh_corpus.py carry no ADC triangles; the game's single-sided
materials do (Dragon Road: about a third of the triangles), so the strip-run TA paths need this one.
    python3 tests/vu1/vmc_cull.py build-vu1/meshes/dr.vmc build-vu1/meshes/dr_bf.vmc"""
import struct, sys
d = bytearray(open(sys.argv[1], 'rb').read())
n = 0
for o in range(0, len(d) - 20, 4):
    if struct.unpack_from('<I', d, o)[0] == 0x6C0201FA and struct.unpack_from('<I', d, o + 12)[0] == 0:
        struct.pack_into('<f', d, o + 12, -1.0 if n & 1 else 1.0)
        n += 1
if not n: sys.exit('vmc_cull: no constant stream found')
open(sys.argv[2], 'wb').write(d)
print('vmc_cull: %d meshes' % n)
