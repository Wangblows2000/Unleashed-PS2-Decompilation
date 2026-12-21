#!/usr/bin/env python3
"""Post-link: the SH-4 game entry points mips_resolve's slow path must recognise as entries (src/platform/dc_mips_rt.c).

usage: entry_amb.py ELF [--stats]

resolve_slow answers an SH-4 code address `a` (inside [_start, _etext) or the linked .cold range) with
  a                  if a is a function entry (game_funcs[].fn or any STT_FUNC symbol),
  dc_bad_call_stub   else if the halfword at a-4 has the call + delay-slot shape (a saved return address),
  a                  otherwise.
An entry whose a-4 halfword does NOT have that shape gets `a` from the third case too, so only the "ambiguous" entries
need the table: entries whose a-4 halfword has the call shape, plus (conservatively, so the runtime never reads across a
page or section edge it did not read before) entries whose a-4 lies in another 4 KiB page or outside a's range. Those
are written, sorted, into the ELF's `dc_entry_amb` (word 0 = count, then the addresses; capacity = symbol size / 4 - 1)
in place: contents only, no relink, so no code byte or address changes. Fails if the set exceeds the capacity.
This replaces the 103,900-byte heap copy of all game_funcs entry addresses resolve_slow sorted at first use.
"""
import struct, sys

def elf(path):
    b = bytearray(open(path, 'rb').read())
    assert b[:4] == b'\x7fELF' and b[4] == 1 and b[5] == 1, 'ELF32 little-endian expected'
    shoff, = struct.unpack_from('<I', b, 0x20); shentsize, shnum, shstrndx = struct.unpack_from('<HHH', b, 0x2E)
    secs = [struct.unpack_from('<IIIIIIIIII', b, shoff + i * shentsize) for i in range(shnum)]
    # (name, type, flags, addr, offset, size, link, info, addralign, entsize)
    syms = {}
    for s in secs:
        if s[1] != 2: continue   # SHT_SYMTAB
        strs = secs[s[6]]
        for k in range(s[5] // 16):
            nm, val, sz, info, oth, shn = struct.unpack_from('<IIIBBH', b, s[4] + k * 16)
            e = b.index(0, strs[4] + nm); syms[bytes(b[strs[4] + nm:e]).decode()] = (val, sz, shn)
    return b, secs, syms

def off(secs, a, n=1):
    """file offset of [a, a+n) inside one PROGBITS section, else None"""
    for s in secs:
        if s[1] == 1 and s[2] & 2 and s[3] <= a and a + n <= s[3] + s[5]: return s[4] + a - s[3]
    return None

def funcsyms(b, secs):
    """addresses of all STT_FUNC symbols"""
    r = set()
    for s in secs:
        if s[1] != 2: continue
        for k in range(s[5] // 16):
            nm, val, sz, info, oth, shn = struct.unpack_from('<IIIBBH', b, s[4] + k * 16)
            if info & 15 == 2 and val: r.add(val & ~1)
    return r
def shape(h): return (h & 0xF0FF) == 0x400B or (h & 0xF000) == 0xB000 or (h & 0xF0FF) == 0x0003   # jsr @Rn / bsr / bsrf

def compute(b, secs, syms):
    gf = syms['_game_funcs'][0]; n, = struct.unpack_from('<I', b, off(secs, syms['_game_funcs_count'][0], 4))
    o = off(secs, gf, 8 * n); fns = {struct.unpack_from('<I', b, o + 8 * i + 4)[0] for i in range(n)}
    # plus every function symbol: C code also takes SH-4 addresses of functions outside game_funcs (gamelink ctor /
    # dtor wrappers such as func_003D7AE0, whose PS2 address maps to a different SH-4 body in game_funcs; platform
    # callbacks); such an entry whose a-4 halfword has the call shape was answered dc_bad_call_stub (b201p: section
    # clear -> NNModel array destructor -> 'computed call to SH-4 return address', game halted)
    fns = sorted(fns | funcsyms(b, secs))
    rngs = [(syms['_start'][0], syms['_etext'][0])]
    if '__cold_start' in syms: rngs.append((syms['__cold_start'][0], syms['__cold_end'][0]))
    amb, inr, out = [], 0, []
    for a in fns:
        r = next(((lo, hi) for lo, hi in rngs if lo <= a < hi), None)
        if r is None: out.append(a); continue   # outside .text/.cold: resolve_slow never tests it here
        inr += 1
        p = a - 4
        if p < r[0] or (p >> 12) != (a >> 12): amb.append(a); continue
        ho = off(secs, p, 2)
        if ho is None: amb.append(a); continue
        if shape(struct.unpack_from('<H', b, ho)[0]): amb.append(a)
    return n, fns, inr, amb, out

def main():
    path = sys.argv[1]; b, secs, syms = elf(path); n, fns, inr, amb, out = compute(b, secs, syms)
    if '--stats' in sys.argv:
        print(f'entry_amb: game_funcs {n} entries, {len(fns)} distinct SH-4 targets, {inr} in .text/.cold, '
              f'{len(amb)} ambiguous ({4 * len(amb)} B table vs {4 * n} B heap copy); outside: {len(out)} {" ".join("%x" % x for x in out[:8])}'); return 0
    if '_dc_entry_amb' not in syms: print('entry_amb: no dc_entry_amb symbol in', path); return 1
    t, sz, _ = syms['_dc_entry_amb']; cap = sz // 4 - 1
    if len(amb) > cap: print(f'entry_amb: {len(amb)} ambiguous entries exceed dc_entry_amb capacity {cap}'); return 1
    o = off(secs, t, sz)
    if o is None: print('entry_amb: dc_entry_amb is not in a loaded PROGBITS section'); return 1
    struct.pack_into(f'<I{len(amb)}I', b, o, len(amb), *amb)
    struct.pack_into(f'<{cap - len(amb)}I', b, o + 4 + 4 * len(amb), *([0] * (cap - len(amb))))
    open(path, 'r+b').write(b)
    print(f'entry_amb: {len(amb)} of {inr} SH-4 game entries need the table ({4 + 4 * len(amb)} of {sz} B used; '
          f'heap copy was {4 * n} B)')
    return 0

if __name__ == '__main__': sys.exit(main())
