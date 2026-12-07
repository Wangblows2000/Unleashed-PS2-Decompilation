#!/usr/bin/env python3
"""Extract the VU0 microprogram(s) the game uploads through VIF0 (DMA ch0) -> build/vu0/chunks.json (vu1c.py schema).
The only VIF0 upload in the game: func_005B6DC0 forms 0x7534E0 (lui/addiu at 0x5B6DD0) and passes it to the VIF0
DMA sender func_00551A40 (jal at 0x5B6DD4). The packet is NOP, MPG addr 0 x256, MPG addr 256 x45 (walked below,
verified at run time by the VIF0 log "00000000 4a000000 81e79b3c ..."). Chunk ids are the FNV hash shared with
dc_vu1.c hash_chunk, so the runtime matches uploads to translated code by content."""
import json, os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ELF = os.path.join(HERE, '..', '..', '..', 'orig', 'SLUS_218.46')
PACKETS = (0x7534E0,)
sys.path.insert(0, HERE)
from vu1_extract import fnv

def main(out):
    d = open(ELF, 'rb').read()
    W = lambda va: struct.unpack_from('<I', d, va - 0xD0000 + 0x200)[0]
    chunks = []; units = []
    for a in PACKETS:
        unit = []
        while True:
            c = W(a); cmd = (c >> 24) & 0x7F
            if cmd == 0: a += 4; continue
            if cmd != 0x4A: break
            n = ((c >> 16) & 0xFF) or 256; addr = c & 0xFFFF
            raw = d[a + 4 - 0xD0000 + 0x200: a + 4 + 8 * n - 0xD0000 + 0x200]
            cid = '%08x' % fnv(addr, raw)
            chunks.append({'addr': addr, 'id': cid, 'num': n, 'words': list(struct.unpack('<%dI' % (2 * n), raw)), 'va': a})
            unit.append(cid); a += 4 + 8 * n
        if not unit: sys.exit('vu0_extract: no MPG at 0x%X' % a)
        units.append(unit)
    if sum(c['num'] for c in chunks) > 512: sys.exit('vu0_extract: more than 4 KiB of VU0 micro memory')
    os.makedirs(out, exist_ok=True)
    json.dump({'chunks': chunks, 'units': units, 'sites': {}, 'elf': 'SLUS_218.46'}, open(os.path.join(out, 'chunks.json'), 'w'))
    sys.stderr.write('vu0 chunks %d (%s)\n' % (len(chunks), ', '.join('%s@%d x%d' % (c['id'], c['addr'], c['num']) for c in chunks)))

if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, '..', 'build', 'vu0'))
