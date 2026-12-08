#!/usr/bin/env python3
"""Minimal DWARF version 1 reader for mwccps2 objects (`-g`: one or more .debug sections, SHT_MIPS_DEBUG, little-endian).
records(elf_bytes) -> {name: {'kind', 'size', 'members': [(name, off, bit_off, bit_size, type)], 'bases': [(type, off, virtual)]}}
Nested records are named `Outer::Inner`; anonymous ones `Outer::<anon>` + member path is left to the caller (key '@anonN').
DWARF 1.1 (UNIX International, 1993): DIE = u32 length, u16 tag, attributes (u16 name<<4|form); length < 8 = padding;
an entry's children run to its AT_sibling. Member offset = location block OP_CONST n, OP_ADD. References between .debug
sections go through .rel.debug (R_MIPS_32 against the target section's symbol). MW bit offsets count from the LSB of the
storage unit (bf{u3,u7}: 0, 3), the allocation mw_probe.py verified equal to GCC's."""
import struct, sys
import elfo

TAG = {0x01: 'array', 0x02: 'class', 0x04: 'enum', 0x0d: 'member', 0x0f: 'pointer', 0x10: 'ref', 0x11: 'cu', 0x13: 'struct',
       0x16: 'typedef', 0x17: 'union', 0x1c: 'inheritance', 0x1f: 'ptm', 0x15: 'subroutine_type'}
FUND = {0x01: 'char', 0x02: 'signed char', 0x03: 'unsigned char', 0x04: 'short', 0x05: 'signed short', 0x06: 'unsigned short',
        0x07: 'int', 0x08: 'signed int', 0x09: 'unsigned int', 0x0a: 'long', 0x0b: 'signed long', 0x0c: 'unsigned long',
        0x0d: 'pointer', 0x0e: 'float', 0x0f: 'double', 0x10: 'long double', 0x14: 'void', 0x15: 'bool',
        0x8008: 'long long', 0x8108: 'signed long long', 0x8208: 'unsigned long long'}
SIZE_FORM = {1: 4, 2: 4, 5: 2, 6: 4, 7: 8}


def dies(d):
    """-> list of (offset, tag, {attr: value}, {attr: value position})"""
    out = []; i = 0; n = len(d)
    while i + 6 <= n:
        ln = struct.unpack_from('<I', d, i)[0]
        if ln < 8:
            i += max(ln, 4); continue
        tag = struct.unpack_from('<H', d, i + 4)[0]; j = i + 6; end = min(i + ln, n); at = {}; pos = {}
        while j + 2 <= end:
            an = struct.unpack_from('<H', d, j)[0]; j += 2; form = an & 0xF; name = an >> 4; pos[name] = j
            if form in SIZE_FORM:
                sz = SIZE_FORM[form]; v = int.from_bytes(d[j:j + sz], 'little'); j += sz
            elif form == 3:
                sz = struct.unpack_from('<H', d, j)[0]; v = d[j + 2:j + 2 + sz]; j += 2 + sz
            elif form == 4:
                sz = struct.unpack_from('<I', d, j)[0]; v = d[j + 4:j + 4 + sz]; j += 4 + sz
            elif form == 8:
                k = d.index(b'\0', j); v = d[j:k].decode('latin1'); j = k + 1
            else: break
            at[name] = v
        out.append((i, tag, at, pos)); i = i + ln
    return out


def loc_const(b):
    if isinstance(b, (bytes, bytearray)) and len(b) >= 5 and b[0] == 4: return struct.unpack_from('<i', b, 1)[0]
    return None


def records(data):
    secs = elfo.sections(data); syms = []
    for s in secs:
        if s[2] == 2:
            for j in range(s[6] // 16):
                n, val, sz, info, oth, shn = struct.unpack_from('<IIIBBH', data, s[5] + 16 * j); syms.append((shn, val))
    dbg = [k for k, s in enumerate(secs) if s[0] == '.debug']
    rel = {}   # (section, offset) -> (target section, symbol value)
    for s in secs:
        if s[2] == 9 and s[8] in dbg:
            for j in range(s[6] // 8):
                off, info = struct.unpack_from('<II', data, s[5] + 8 * j)
                if info >> 8 < len(syms): rel[(s[8], off)] = syms[info >> 8]
    allD = {}; per = {}
    for k in dbg:
        d = elfo.section(data, k); L = dies(d); per[k] = L
        for o, t, a, p in L: allD[(k, o)] = (t, a, p)
    def ref(k, a, p, attr):
        v = a[attr]; r = rel.get((k, p[attr]))
        return (r[0], v + r[1]) if r else (k, v)
    def tname(k, a, p, depth=0):
        if 0x5 in a: return FUND.get(a[0x5], 'fund%x' % a[0x5])
        if 0x7 in a:
            t = allD.get(ref(k, a, p, 0x7))
            if not t: return '?'
            tt, ta, tp = t
            if TAG.get(tt) == 'enum': return 'enum ' + ta.get(0x3, '')
            return ta.get(0x3, TAG.get(tt, '?'))
        if 0x6 in a: return 'pointer' if a[0x6][:1] == b'\x01' else 'mod_fund'
        if 0x8 in a: return 'pointer' if a[0x8][:1] == b'\x01' else 'mod_udt'
        return '?'
    recs = {}
    for k in dbg:
        stack = []   # (end, record name or None, record dict or None)
        for o, tag, at, pos in per[k]:
            while stack and o >= stack[-1][0]: stack.pop()
            tn = TAG.get(tag); name = at.get(0x3)
            ctx = [nm for _, nm, _ in stack if nm]
            if tn in ('struct', 'union', 'class'):
                full = '::'.join(ctx + [name or f'@anon{k}_{o:x}'])
                r = {'kind': tn, 'size': at.get(0xb), 'members': [], 'bases': [], 'key': (k, o)}
                if full not in recs or (recs[full]['size'] is None and at.get(0xb) is not None): recs[full] = r   # definition wins over a declaration
                elif at.get(0xb) is not None and recs[full]['size'] is not None and 0x1 in at:
                    # another definition under the same name: template instances (MW drops the arguments) -> full#2, #3, ...
                    n = 2
                    while f'{full}#{n}' in recs: n += 1
                    recs[f'{full}#{n}'] = r
                else: r = None
                if 0x1 in at: stack.append((at[0x1], full.split('::')[-1] if name else f'@anon{k}_{o:x}', r))
            elif tn in ('member', 'inheritance') and stack and stack[-1][1]:
                r = stack[-1][2]
                if r is None: continue
                off = loc_const(at.get(0x2)); off = 0 if off is None else off
                if tn == 'member': r['members'].append((name, off, at.get(0xc), at.get(0xd), tname(k, at, pos)))
                else: r['bases'].append((tname(k, at, pos), off, 0x30 in at))
            elif 0x1 in at:
                stack.append((at[0x1], None, None))
    return recs


if __name__ == '__main__':
    d = open(sys.argv[1], 'rb').read()
    for k, r in records(d).items():
        if not k.startswith('@anon') or r['members']: print(k, {x: y for x, y in r.items() if x != 'key'})
