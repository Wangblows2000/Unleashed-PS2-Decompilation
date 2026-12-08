#!/usr/bin/env python3
"""Disassemble a PS2 IOP module (IRX, relocatable MIPS-I ELF) for reverse engineering.
usage: irxdis.py IN.IRX OUT.s [base]
Applies .rel.text/.rel.data at `base` (default 0), names import stubs `module_ordinal`, marks jal targets as functions.
Output is a plain listing (address, word, disassembly) for reading; nothing here is compiled."""
import struct, sys
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN

def load(path, base=0):
    b = bytearray(open(path, 'rb').read())
    shoff, = struct.unpack_from('<I', b, 0x20)
    shnum, shstrndx = struct.unpack_from('<HH', b, 0x30)
    sh = [struct.unpack_from('<IIIIIIIIII', b, shoff + i * 40) for i in range(shnum)]
    strtab = sh[shstrndx][4]
    name = lambda o: b[strtab + o:b.index(0, strtab + o)].decode()
    secs = {name(s[0]): s for s in sh}
    text, data = secs['.text'], secs['.data']
    bss = secs.get('.bss')
    size = max(text[3] + text[5], data[3] + data[5], (bss[3] + bss[5]) if bss else 0)
    img = bytearray(size + 16)
    img[text[3]:text[3] + text[5]] = b[text[4]:text[4] + text[5]]
    img[data[3]:data[3] + data[5]] = b[data[4]:data[4] + data[5]]
    hi = []
    for rs in ('.rel.text', '.rel.data'):
        if rs not in secs: continue
        s = secs[rs]
        for i in range(s[5] // 8):
            off, info = struct.unpack_from('<II', b, s[4] + i * 8)
            t = info & 0xFF
            w, = struct.unpack_from('<I', img, off)
            if t == 2: w = (w + base) & 0xFFFFFFFF                                     # R_MIPS_32
            elif t == 4: w = (w & 0xFC000000) | ((((w & 0x3FFFFFF) << 2) + base) >> 2 & 0x3FFFFFF)  # R_MIPS_26
            elif t == 5: hi.append(off); continue                                       # R_MIPS_HI16 (pair with LO16)
            elif t == 6:                                                                # R_MIPS_LO16
                lo = w & 0xFFFF
                for h in hi:
                    hw, = struct.unpack_from('<I', img, h)
                    ahl = ((hw & 0xFFFF) << 16) + (lo - 0x10000 if lo & 0x8000 else lo) + base
                    hw = (hw & 0xFFFF0000) | (((ahl + 0x8000) >> 16) & 0xFFFF)
                    struct.pack_into('<I', img, h, hw)
                hi = []
                ahl_lo = (lo + base) & 0xFFFF
                w = (w & 0xFFFF0000) | ahl_lo
            elif t == 0: continue
            else: raise SystemExit(f'reloc type {t} at {off:#x}')
            struct.pack_into('<I', img, off, w)
    entry, = struct.unpack_from('<I', b, 0x18)
    return img, text[3], text[5], data[3], data[5], entry + base

def imports(img, tlo, tsz):
    """IOP import tables: 0x41E00000, 0, version, name[8], then stubs {jr ra; addiu zero,zero,ord}."""
    names = {}
    i = tlo
    while i < tlo + tsz:
        if struct.unpack_from('<I', img, i)[0] == 0x41E00000:
            mod = img[i + 12:i + 20].split(b'\0')[0].decode()
            j = i + 20
            while True:
                a, c = struct.unpack_from('<II', img, j)
                if a != 0x03E00008: break
                names[j] = f'{mod}_{c & 0xFFFF}'
                j += 8
            i = j
        else: i += 4
    return names

def main():
    path, out = sys.argv[1], sys.argv[2]
    base = int(sys.argv[3], 0) if len(sys.argv) > 3 else 0
    img, tlo, tsz, dlo, dsz, entry = load(path, base)
    imp = imports(img, tlo, tsz)
    md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 + CS_MODE_LITTLE_ENDIAN)
    funcs = {entry - base: 'entry'}
    for a in range(tlo, tlo + tsz, 4):
        w, = struct.unpack_from('<I', img, a)
        if w >> 26 == 3:
            t = ((w & 0x3FFFFFF) << 2) - base
            funcs.setdefault(t, imp.get(t, f'f_{t:05x}'))
    for k, v in imp.items(): funcs[k] = v
    with open(out, 'w') as f:
        for a in range(tlo, tlo + tsz, 4):
            if a in funcs: f.write(f'\n{funcs[a]}:\n')
            w, = struct.unpack_from('<I', img, a)
            ins = list(md.disasm(img[a:a + 4], a + base))
            s = f'{ins[0].mnemonic} {ins[0].op_str}' if ins else f'.word {w:#x}'
            if w >> 26 == 3:
                t = ((w & 0x3FFFFFF) << 2) - base
                s += f'   # {funcs.get(t, "?")}'
            f.write(f'{a + base:06x}: {w:08x}  {s}\n')
        f.write('\n.data\n')
        for a in range(dlo, dlo + dsz, 16):
            ws = struct.unpack_from('<4I', img, a)
            f.write(f'{a + base:06x}: ' + ' '.join(f'{x:08x}' for x in ws) + '\n')
    print(f'{len(funcs)} functions, {len(imp)} imports, entry {entry:#x}', file=sys.stderr)
    for k in sorted(imp): print(f'  {k:#06x} {imp[k]}', file=sys.stderr)

if __name__ == '__main__':
    main()
