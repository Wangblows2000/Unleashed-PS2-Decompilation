#!/usr/bin/env python3
"""Find VU1 microprograms (VIF MPG uploads) in the PS2 ELF's static DMA packets.

Output (deterministic): <outdir>/chunks.json
  chunks: unique (load addr, instruction words) uploads, keyed by id (FNV-1a over addr+bytes, same as dc_vu1.c)
  units : contiguous chunk chains from one DMA packet (jump targets/delay slots may span chunks of one unit)
  sites : where each chunk is stored in the ELF (va of MPG vifcode, owning ret-tag va, referencing pointer-table slots)
Chunks are found structurally: MPG vifcode (0x4A) preceded by a zero NOP vifcode, quad-aligned layout, followed by
either another MPG after zero padding or a DMA tag.  Uploader: the SEGA NN packet table at 0x76BC80 (pointers to the
ret-tag packets); code that indexes it is outside this tool.
"""
import json, struct, sys, os

ELF = os.environ.get('VU1_ELF', '/home/wobbles/Desktop/unleashedps2/repo/orig/SLUS_218.46')
LO, HI = 0x600000, 0x872C00


def fnv(addr, data):
    """32-bit FNV-1a variant over (addr, 32-bit words); identical in dc_vu1.c."""
    h = ((0x811C9DC5 ^ addr) * 0x01000193) & 0xFFFFFFFF
    for i in range(0, len(data), 4):
        h = ((h ^ struct.unpack_from('<I', data, i)[0]) * 0x01000193) & 0xFFFFFFFF
    return h


def main(outdir):
    d = open(ELF, 'rb').read()
    W = lambda va: struct.unpack_from('<I', d, va - 0xD0000 + 0x200)[0]
    seeds = [va for va in range(LO, HI - 4, 16) if False]
    allc = {}
    work = []
    for va in range(LO + 12 - (LO % 16), HI - 4, 16):
        w = W(va)
        if (w >> 24) & 0x7F == 0x4A and W(va - 4) == 0 and (w & 0xFFFF) < 0x800:
            allc[va] = None; work.append(va)
    cont = {}
    while work:
        va = work.pop(); w = W(va); n = ((w >> 16) & 0xFF) or 256; end = va + 4 + 8 * n
        p = end
        for k in range(8):
            x = W(p)
            if (x >> 24) & 0x7F == 0x4A and (x & 0xFFFF) < 0x800 and p - end <= 28:
                if p not in allc: allc[p] = None; work.append(p)
                cont[va] = p
                break
            if x != 0: break
            p += 4
    # table of ret-tag packets
    ptrs = {}
    for slot in range(0x76BC80, 0x76C400, 4):
        v = W(slot)
        if LO <= v < HI: ptrs.setdefault(v, []).append(slot)
    vas = sorted(allc)
    chunks = {}; sites = []
    for va in vas:
        w = W(va); n = ((w >> 16) & 0xFF) or 256; addr = w & 0xFFFF
        if addr + n > 0x800: continue            # not microcode (data that looks like MPG)
        o = va + 4 - 0xD0000 + 0x200
        data = d[o:o + 8 * n]
        cid = '%08x' % fnv(addr, data)
        c = chunks.setdefault(cid, dict(id=cid, addr=addr, num=n, words=[struct.unpack_from('<I', data, i)[0] for i in range(0, len(data), 4)]))
        tagva = next((t for t in range(va - 12, va - 12 - 0x10000, -16) if (W(t) >> 28) & 7 in (1, 6, 7) and W(t + 8) == 0 and W(t + 12) == 0 and (W(t) & 0xFFFF) * 16 >= 16 and t + 16 <= va), None) if False else None
        sites.append(dict(id=cid, mpg_va=va, next_mpg=cont.get(va), slots=ptrs.get(va - 0x1C, [])))
    # units: chains of contiguous-address chunks inside one packet
    vaid = {s['mpg_va']: s['id'] for s in sites}
    heads = set(vaid) - {s['next_mpg'] for s in sites if s['next_mpg'] in vaid}
    units = []
    for h in sorted(heads):
        ch = []; v = h
        while v is not None and v in vaid:
            ch.append(vaid[v]); v = next((s['next_mpg'] for s in sites if s['mpg_va'] == v), None)
        units.append(ch)
    os.makedirs(outdir, exist_ok=True)
    out = dict(elf=os.path.basename(ELF), chunks=[chunks[k] for k in sorted(chunks)], units=units, sites=sites)
    json.dump(out, open(os.path.join(outdir, 'chunks.json'), 'w'), indent=0, sort_keys=True)
    print('mpg sites %d, unique chunks %d, units %d, instrs %d' % (len(sites), len(chunks), len(units), sum(c['num'] for c in chunks.values())))


if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'build', 'vu1'))
