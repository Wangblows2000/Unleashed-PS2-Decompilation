"""PS2 VU1 instruction decoder (shared by vu1c.py and the test reference interpreter)."""

BC = 'xyzw'
# upper opcode tables: name -> (op, acc_write, src2); op in add sub mul madd msub max mini
_UP6 = {}
for _i, _n in enumerate(['add', 'sub', 'madd', 'msub', 'max', 'mini', 'mul']):
    for _b in range(4): _UP6[_i * 4 + _b] = (_n, False, 'bc' + BC[_b])
_UP6.update({0x1C: ('mul', False, 'q'), 0x1D: ('max', False, 'i'), 0x1E: ('mul', False, 'i'), 0x1F: ('mini', False, 'i'),
             0x20: ('add', False, 'q'), 0x21: ('madd', False, 'q'), 0x22: ('add', False, 'i'), 0x23: ('madd', False, 'i'),
             0x24: ('sub', False, 'q'), 0x25: ('msub', False, 'q'), 0x26: ('sub', False, 'i'), 0x27: ('msub', False, 'i'),
             0x28: ('add', False, 'ft'), 0x29: ('madd', False, 'ft'), 0x2A: ('mul', False, 'ft'), 0x2B: ('max', False, 'ft'),
             0x2C: ('sub', False, 'ft'), 0x2D: ('msub', False, 'ft'), 0x2E: ('opmsub', False, 'ft'), 0x2F: ('mini', False, 'ft')})
_UPS = {}   # (idx, sub) -> (op, acc, src2) | special names
for _b in range(4):
    for _idx, _n in enumerate(['add', 'sub', 'madd', 'msub']): _UPS[(_idx, _b)] = (_n, True, 'bc' + BC[_b])
    _UPS[(6, _b)] = ('mul', True, 'bc' + BC[_b])
    _UPS[(4, _b)] = ('itof', _b, None)
    _UPS[(5, _b)] = ('ftoi', _b, None)
_UPS.update({(7, 0): ('mul', True, 'q'), (7, 1): ('abs', False, None), (7, 2): ('mul', True, 'i'), (7, 3): ('clip', False, None),
             (8, 0): ('add', True, 'q'), (8, 1): ('madd', True, 'q'), (8, 2): ('add', True, 'i'), (8, 3): ('madd', True, 'i'),
             (9, 0): ('sub', True, 'q'), (9, 1): ('msub', True, 'q'), (9, 2): ('sub', True, 'i'), (9, 3): ('msub', True, 'i'),
             (10, 0): ('add', True, 'ft'), (10, 1): ('madd', True, 'ft'), (10, 2): ('mul', True, 'ft'),
             (11, 0): ('sub', True, 'ft'), (11, 1): ('msub', True, 'ft'), (11, 2): ('opmula', True, 'ft'), (11, 3): ('nop', False, None)})

_LS = {  # lower special (bit31=1, low6 in 3C..3F): (idx, sub) -> name
    (12, 0): 'move', (12, 1): 'mr32', (13, 0): 'lqi', (13, 1): 'sqi', (13, 2): 'lqd', (13, 3): 'sqd',
    (14, 0): 'div', (14, 1): 'sqrt', (14, 2): 'rsqrt', (14, 3): 'waitq', (15, 0): 'mtir', (15, 1): 'mfir', (15, 2): 'ilwr', (15, 3): 'iswr',
    (16, 0): 'rnext', (16, 1): 'rget', (16, 2): 'rinit', (16, 3): 'rxor',
    (25, 0): 'mfp', (26, 0): 'xtop', (26, 1): 'xitop', (27, 0): 'xgkick',
    (28, 0): 'esadd', (28, 1): 'ersadd', (28, 2): 'eleng', (28, 3): 'erleng',
    (29, 0): 'eatanxy', (29, 1): 'eatanxz', (29, 2): 'esum',
    (30, 0): 'esqrt', (30, 1): 'ersqrt', (30, 2): 'ercpr', (30, 3): 'waitp',
    (31, 0): 'esin', (31, 1): 'eatan', (31, 2): 'eexp'}
_L7 = {0x00: 'lq', 0x01: 'sq', 0x04: 'ilw', 0x05: 'isw', 0x08: 'iaddiu', 0x09: 'isubiu',
       0x10: 'fceq', 0x11: 'fcset', 0x12: 'fcand', 0x13: 'fcor', 0x14: 'fseq', 0x15: 'fsset', 0x16: 'fsand', 0x17: 'fsor',
       0x18: 'fmeq', 0x1A: 'fmand', 0x1B: 'fmor', 0x1C: 'fcget',
       0x20: 'b', 0x21: 'bal', 0x24: 'jr', 0x25: 'jalr', 0x28: 'ibeq', 0x29: 'ibne', 0x2C: 'ibltz', 0x2D: 'ibgtz', 0x2E: 'iblez', 0x2F: 'ibgez'}
_L6 = {0x30: 'iadd', 0x31: 'isub', 0x32: 'iaddi', 0x34: 'iand', 0x35: 'ior'}


def s(v, bits):
    v &= (1 << bits) - 1
    return v - (1 << bits) if v >> (bits - 1) else v


def decode_upper(w):
    d = dict(w=w, ft=(w >> 16) & 31, fs=(w >> 11) & 31, fd=(w >> 6) & 31, dest=(w >> 21) & 15,
             ftf=(w >> 23) & 3, fsf=(w >> 21) & 3)
    lo6 = w & 63
    if lo6 & 0x3C == 0x3C:
        idx, sub = (w >> 6) & 31, w & 3
        e = _UPS.get((idx, sub))
        if e is None: d['op'] = '?'; return d
        if e[0] in ('itof', 'ftoi'): d.update(op=e[0], shift=(0, 4, 12, 15)[e[1]])
        elif e[0] in ('abs', 'clip', 'nop'): d['op'] = e[0]
        else: d.update(op=e[0], acc=e[1], src2=e[2])
        if e[0] in ('mul', 'add', 'sub', 'madd', 'msub', 'opmula'): d['acc'] = True
    else:
        e = _UP6.get(lo6)
        if e is None: d['op'] = '?'; return d
        d.update(op=e[0], acc=e[1], src2=e[2])
    return d


def decode_lower(w):
    d = dict(w=w, ft=(w >> 16) & 31, fs=(w >> 11) & 31, fd=(w >> 6) & 31, dest=(w >> 21) & 15, ftf=(w >> 23) & 3, fsf=(w >> 21) & 3)
    if w >> 31:
        lo6 = w & 63
        if lo6 & 0x3C == 0x3C:
            n = _LS.get(((w >> 6) & 31, w & 3))
            d['op'] = n or '?'
        else:
            n = _L6.get(lo6); d['op'] = n or '?'
            if n == 'iaddi': d['imm'] = s(w >> 6, 5)
        return d
    n = _L7.get((w >> 25) & 0x7F)
    d['op'] = n or '?'
    imm11 = s(w, 11)
    if n in ('lq', 'sq', 'ilw', 'isw'): d['imm'] = imm11
    elif n in ('iaddiu', 'isubiu'): d['imm'] = ((w >> 10) & 0x7800) | (w & 0x7FF)
    elif n in ('b', 'bal', 'ibeq', 'ibne', 'ibltz', 'ibgtz', 'iblez', 'ibgez'): d['imm'] = imm11
    elif n in ('fceq', 'fcset', 'fcand', 'fcor'): d['imm'] = w & 0xFFFFFF
    elif n in ('fseq', 'fsset', 'fsand', 'fsor'): d['imm'] = ((w >> 10) & 0x800) | (w & 0x7FF)
    return d


def decode_pair(lo, up):
    """-> dict(ibit, ebit, mbit, dbit, tbit, up, lo[, loi float word])"""
    p = dict(i=up >> 31, e=(up >> 30) & 1, m=(up >> 29) & 1, d=(up >> 28) & 1, t=(up >> 27) & 1, up=decode_upper(up))
    if p['i']: p['lo'] = dict(op='loi', w=lo)
    else: p['lo'] = decode_lower(lo)
    return p
