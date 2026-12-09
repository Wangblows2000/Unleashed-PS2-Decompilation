#!/usr/bin/env python3
"""Host test data for the SE bank pack (tests/aica/host_sebank.c): OUT/ONEPS2.AFS with the given AFS entries rebuilt
by assets/tools/build_dc_afs.py + src/aica/tools/afs_plugin_aica.py (DCZ2 with SKIP segments), OUT/SEBANK.BIN, and
per entry the logical bytes (ref_<i>.bin), its skip ranges (skips_<i>.txt) and, per bank, the leaf offset and the
converted SPU part as the original path would have uploaded it (bank_<i>_<n>.spu, from the converted full bank).
usage: mk_sebank_test.py OUT ID..."""
import os, struct, sys
P = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
sys.path.insert(0, os.path.join(P, 'assets', 'tools'))
import build_dc_afs as B
B.load_plugins(['--plugin', os.path.join(P, 'src', 'aica', 'tools', 'afs_plugin_aica.py')])
out, ids = sys.argv[1], [int(x) for x in sys.argv[2:]]
os.makedirs(out, exist_ok=True)
ex = os.path.join(P, 'assets', 'extracted', 'oneps2')
import csv
names = {int(r['afs_index']): r['raw_file'] for r in csv.DictReader(open(os.path.join(ex, 'afs_entries.csv')))}
n = max(ids) + 1
hdr = 8 + 8 * (n + 1); pos = (hdr + 2047) & ~2047
table = [(0, 0)] * n; body = bytearray(); keys = set()
for i in ids:
    raw = open(os.path.join(ex, 'raw', names[i]), 'rb').read()
    buf, skips, ks = B.rebuild_ex(raw, None); keys |= ks
    full = bytearray(B.rebuild(raw, None))      # same layout: the split keeps sizes
    data = B.dcz2_inline(pos + len(body), len(buf), B.segments(buf, [], set(), skips, 'zlib', None))
    table[i] = (pos + len(body), len(data)); body += data + b'\0' * (-len(data) % 2048)
    open(os.path.join(out, 'ref_%d.bin' % i), 'wb').write(buf)
    with open(os.path.join(out, 'skips_%d.txt' % i), 'w') as g:
        for o, l in skips: g.write('%d %d\n' % (o, l))
    # banks: leaf offset = skip start - iop - 32; expected SPU bytes from the unsplit conversion
    with open(os.path.join(out, 'banks_%d.txt' % i), 'w') as g:
        for k, (o, l) in enumerate(skips):
            stub = buf[o - 32:o]; spu_off, spu_len = struct.unpack_from('<II', stub, 4)
            iop = None
            # find the leaf start: header 'ps2_DTPK' whose +0x10 (iop size) + 32 == o - leaf
            for leaf in range(o - 32 - 0x20, -1, -4):
                if buf[leaf:leaf + 8] == b'ps2_DTPK' and struct.unpack_from('<I', buf, leaf + 0x10)[0] == o - 32 - leaf:
                    iop = o - 32 - leaf; break
            assert iop is not None
            open(os.path.join(out, 'bank_%d_%d.spu' % (i, k)), 'wb').write(bytes(full_conv := b''))  # placeholder
            g.write('%d %d %d\n' % (leaf, spu_off, spu_len))
# expected SPU parts: run the converter on the leaves without the split
B.SPLITS.clear()
for i in ids:
    raw = open(os.path.join(ex, 'raw', names[i]), 'rb').read()
    full = B.rebuild(raw, None)
    for k, ln in enumerate(open(os.path.join(out, 'banks_%d.txt' % i))):
        leaf, so, sl = map(int, ln.split())
        open(os.path.join(out, 'bank_%d_%d.spu' % (i, k)), 'wb').write(full[leaf + so:leaf + so + sl])
with open(os.path.join(out, 'ONEPS2.AFS'), 'wb') as f:
    f.write(b'AFS\0' + struct.pack('<I', n) + b''.join(struct.pack('<II', *t) for t in table) + struct.pack('<II', 0, 0))
    f.write(b'\0' * (pos - f.tell())); f.write(body)
B.PACKS[0](keys, out)
print('mk_sebank_test: %d entries, %d wave parts' % (len(ids), len(keys)))
