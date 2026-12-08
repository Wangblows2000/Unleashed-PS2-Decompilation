"""Minimal little-endian ELF32 relocatable-object reader (MW mwccps2 MIPS objects and sh-elf objects).
symbols(d) -> {name: (shndx, value, size, type, bind)}; section(d, i) -> bytes; text_of(d, name) -> bytes of a FUNC."""
import struct


def sections(d):
    shoff, = struct.unpack_from('<I', d, 0x20); shnum, shstr = struct.unpack_from('<HH', d, 0x30)
    sh = [struct.unpack_from('<10I', d, shoff + 40 * i) for i in range(shnum)]
    def nm(off): b = sh[shstr][4] + off; return d[b:d.index(b'\0', b)].decode('latin1')
    return [(nm(s[0]),) + tuple(s) for s in sh]   # (name, name_off, type, flags, addr, offset, size, link, info, align, entsize)


def symbols(d):
    sh = sections(d); out = {}
    for s in sh:
        if s[2] != 2: continue
        strtab = sh[s[7]]
        for j in range(s[6] // 16):
            n, val, sz, info, oth, shn = struct.unpack_from('<IIIBBH', d, s[5] + 16 * j)
            b = strtab[5] + n; name = d[b:d.index(b'\0', b)].decode('latin1')
            if name: out[name] = (shn, val, sz, info & 15, info >> 4)
    return out


def section(d, i):
    s = sections(d)[i]
    return d[s[5]:s[5] + s[6]] if s[2] != 8 else bytes(s[6])   # NOBITS -> zeros


def data_of(d, name):
    sy = symbols(d)
    shn, val, sz, _, _ = sy[name] if name in sy else sy['_' + name]   # sh-elf: leading underscore
    return section(d, shn)[val:val + sz]


def words(d, name):
    b = data_of(d, name)
    return list(struct.unpack_from(f'<{len(b) // 4}i', b))
