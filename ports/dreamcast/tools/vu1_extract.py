#!/usr/bin/env python3
"""Find VU1 microprograms (VIF MPG uploads) in the PS2 ELF's static DMA packets.

Output (deterministic): <outdir>/chunks.json
  chunks: unique (load addr, instruction words) uploads, keyed by id (FNV-1a over addr+bytes, same as dc_vu1.c)
  units : contiguous chunk chains from one DMA packet (jump targets/delay slots may span chunks of one unit)
  sites : where each chunk is stored in the ELF (va of MPG vifcode, owning ret-tag va, referencing pointer-table slots)
  post  : static VIF codes that follow a unit's last MPG in the same packet (MSCAL/STCYCL/UNPACK/BASE/OFFSET...),
          {unit head id: [[code, [data words]], ...]} (tests replay them; the runtime gets them from the DMA stream)
Chunks are found structurally: MPG vifcode (0x4A, no interrupt bit) preceded by a zero NOP vifcode, data 64-bit
aligned (VIF requirement; the original scan only accepted 128-bit-aligned data and missed the 256@0 head of the
packet at 0x74F9E0), every instruction pair decodable, followed by another MPG after zero padding or by other data.
The VIF0 packet (VU0 microcode, tools/vu0_extract.py PACKETS) is excluded.
Uploader: the SEGA NN packet table at 0x76BC80 (pointers to the ret-tag packets); code that indexes it is outside
this tool."""
import json, struct, sys, os

HERE = os.path.dirname(os.path.abspath(__file__))
ELF = os.environ.get('VU1_ELF', os.path.join(HERE, '..', '..', '..', 'orig', 'SLUS_218.46'))
LO, HI = 0x600000, 0x872C00
VU0_PACKETS = (0x7534E0,)       # same as tools/vu0_extract.py (VIF0 upload by func_005B6DC0 -> func_00551A40)


def fnv(addr, data):
    """32-bit FNV-1a variant over (addr, 32-bit words); identical in dc_vu1.c."""
    h = ((0x811C9DC5 ^ addr) * 0x01000193) & 0xFFFFFFFF
    for i in range(0, len(data), 4):
        h = ((h ^ struct.unpack_from('<I', data, i)[0]) * 0x01000193) & 0xFFFFFFFF
    return h


def decodable(words):
    sys.path.insert(0, HERE)
    from vu1dec import decode_pair
    for k in range(0, len(words), 2):
        p = decode_pair(words[k], words[k + 1])
        if p['up']['op'] == '?' or p['lo']['op'] == '?': return False
    return True


def post_stream(W, va, limit=0x2000):
    """Static VIF codes after an MPG chain (stops at the first word that is not a plain VIF code)."""
    out = []; end = va + limit
    while va < end:
        c = W(va); cmd = (c >> 24) & 0x7F; num = (c >> 16) & 0xFF
        if c >> 31: break
        if cmd == 0: va += 4; continue
        if cmd in (0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x10, 0x11, 0x13, 0x14, 0x15, 0x17): n = 0
        elif cmd == 0x20: n = 1
        elif cmd in (0x30, 0x31): n = 4
        elif 0x60 <= cmd < 0x70 and num:                 # unmasked UNPACK, explicit count (masked/256 = tag data)
            vl, vn = cmd & 3, (cmd >> 2) & 3; bits = 16 if vl == 3 else (32 >> vl) * (vn + 1); n = (num * bits + 31) // 32
        else: break
        out.append([c, [W(va + 4 + 4 * k) for k in range(n)]])
        va += 4 + 4 * n
    while out and (out[-1][0] >> 24) & 0x7F in (0x01,): out.pop()   # trailing STCYCL before tag data
    return out


def main(outdir):
    d = open(ELF, 'rb').read()
    W = lambda va: struct.unpack_from('<I', d, va - 0xD0000 + 0x200)[0]
    vu0 = set()
    for a in VU0_PACKETS:                        # MPG vifcodes of the VIF0 packet(s)
        while True:
            c = W(a)
            if (c >> 24) & 0x7F == 0: a += 4; continue
            if (c >> 24) & 0x7F != 0x4A: break
            vu0.add(a); a += 4 + 8 * (((c >> 16) & 0xFF) or 256)
    allc = {}
    work = []
    for va in range(LO + 4, HI - 4, 8):         # MPG data (va+4) 64-bit aligned
        w = W(va)
        if w >> 24 == 0x4A and W(va - 4) == 0 and (w & 0xFFFF) < 0x800 and va not in vu0:
            n = ((w >> 16) & 0xFF) or 256
            if (w & 0xFFFF) + n > 0x800: continue
            if not decodable([W(va + 4 + 4 * k) for k in range(2 * n)]): continue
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
    for slot in range(0x76BC80, 0x76C560, 4):        # per-material program table (568 slots; 0x817EA0 follows)
        v = W(slot)
        if LO <= v < HI: ptrs.setdefault(v, []).append(slot)
    vas = sorted(allc)
    chunks = {}; sites = []
    for va in vas:
        w = W(va); n = ((w >> 16) & 0xFF) or 256; addr = w & 0xFFFF
        o = va + 4 - 0xD0000 + 0x200
        data = d[o:o + 8 * n]
        cid = '%08x' % fnv(addr, data)
        chunks.setdefault(cid, dict(id=cid, addr=addr, num=n, words=[struct.unpack_from('<I', data, i)[0] for i in range(0, len(data), 4)]))
        sites.append(dict(id=cid, mpg_va=va, next_mpg=cont.get(va), slots=ptrs.get(va - 0x1C, [])))
    # units: chains of contiguous-address chunks inside one packet
    vaid = {s['mpg_va']: s['id'] for s in sites}
    nxt = {s['mpg_va']: s['next_mpg'] for s in sites}
    heads = set(vaid) - {s['next_mpg'] for s in sites if s['next_mpg'] in vaid}
    units = []; post = {}
    for h in sorted(heads):
        ch = []; v = h; last = h
        while v is not None and v in vaid:
            ch.append(vaid[v]); last = v; v = nxt.get(v)
        units.append(ch)
        n = ((W(last) >> 16) & 0xFF) or 256
        ps = post_stream(W, last + 4 + 8 * n)
        if any((c >> 24) & 0x7F in (0x14, 0x15, 0x17) or (c >> 24) & 0x7F >= 0x60 for c, _ in ps): post[ch[0]] = ps
    os.makedirs(outdir, exist_ok=True)
    out = dict(elf=os.path.basename(ELF), chunks=[chunks[k] for k in sorted(chunks)], units=units, sites=sites, post=post)
    json.dump(out, open(os.path.join(outdir, 'chunks.json'), 'w'), indent=0, sort_keys=True)
    print('mpg sites %d, unique chunks %d, units %d, instrs %d, static post streams %d' % (
        len(sites), len(chunks), len(units), sum(c['num'] for c in chunks.values()), len(post)))


if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, '..', 'build', 'vu1'))
