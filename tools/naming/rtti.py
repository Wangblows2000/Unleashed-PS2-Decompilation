#!/usr/bin/env python3
"""Resolve MW RTTI class names for vtables used in the sources (deterministic).
MW layout (found in session 12, Phase 3): vtable word 0 -> type_info; type_info word 0 -> NUL-terminated class
name. Every `C_<VTABLE>` class name in src/ is resolved; output analysis/naming/rtti_classes.tsv
(vtable, class_name, type_info). Rows whose pointers do not lead to a printable identifier are omitted.
"""
import re, struct
from pathlib import Path

R = Path(__file__).resolve().parents[2]
elf = (R / 'orig/SLUS_218.46').read_bytes()
ph = struct.unpack_from('<I', elf, 0x1C)[0]
segs = [struct.unpack_from('<IIIII', elf, ph + 32 * i) for i in range(struct.unpack_from('<H', elf, 0x2C)[0])]
segs = [(va, off, fs) for t, off, va, _, fs in segs if t == 1]


def off(va):
    for v, o, n in segs:
        if v <= va < v + n:
            return o + va - v
    return None


def word(va):
    o = off(va)
    return struct.unpack_from('<I', elf, o)[0] if o is not None else None


vts = set()
for p in (R / 'src').rglob('*.c*'):
    vts |= {int(x, 16) for x in re.findall(r'\bC_([0-9A-F]{8})\b', p.read_text(errors='replace'))}
out = []
for vt in sorted(vts):
    ti = word(vt)
    np = word(ti) if ti else None
    o = off(np) if np else None
    if o is None:
        continue
    s = elf[o:o + 128].split(b'\0')[0]
    if re.fullmatch(rb'[A-Za-z_][A-Za-z0-9_:<>, *]{1,126}', s or b'-'):
        out.append('0x%08X\t%s\t0x%08X\n' % (vt, s.decode(), ti))
(R / 'analysis/naming/rtti_classes.tsv').write_text('vtable\tclass_name\ttype_info\n' + ''.join(out))
print('rtti classes %d of %d vtables' % (len(out), len(vts)))
