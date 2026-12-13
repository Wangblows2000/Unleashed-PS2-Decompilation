#!/usr/bin/env python3
"""Ahead-of-time translation of a PS2 IOP module (IRX: relocatable MIPS-I ELF) into C for the Dreamcast SH-4.
usage: irx2c.py IN.IRX OUT.c PREFIX

The original IOP code is retained instruction for instruction; only its environment is native (see iop_rt.h):
  * The module image (text+data+bss, original bytes) is a C array `PREFIX_img`; B (its address minus PREFIX_lo, the
    leading code bytes that are only translated, never read, and not stored) replaces the IOP load address. HI16 relocations become `(imm << 16) + B` (valid for any B, also when one lui feeds several
    LO16 users); R_MIPS_32 words are rebased once by PREFIX_relocate(). Pointers are host pointers.
  * Each function becomes `u32 F(a0, a1, a2, a3, sp)`; GPRs are C locals, the MIPS stack is real memory
    (per IOP thread), stack arguments are read at the caller's sp + 0x10 as on the IOP (o32).
    v1 travels in the global iop_v1. Callee-saved registers need no preservation (C locals).
  * Branch delay slots run after the condition is evaluated and before the jump, as on MIPS.
  * MIPS-I load delay slots: a use of a load's target in the next instruction is reported (none expected).
  * Calls to import stubs (`module_ordinal`) call IMP_module_ordinal() in the platform layer.
  * jr through a jump table becomes a switch over the table's targets; code pointers handed to imports
    (thread entries, RPC handlers, timer handler) are dispatched by PREFIX_call(addr, ...).
Only code reachable from the entry point, jal targets and relocated code pointers is translated (data embedded
in .text is left alone)."""
import struct, sys

REG = ['0', 'R1', 'R2', 'R3', 'R4', 'R5', 'R6', 'R7', 'R8', 'R9', 'R10', 'R11', 'R12', 'R13', 'R14', 'R15', 'R16',
       'R17', 'R18', 'R19', 'R20', 'R21', 'R22', 'R23', 'R24', 'R25', 'R26', 'R27', 'R28', 'R29', 'R30', 'R31']

def rd_elf(path):
    b = open(path, 'rb').read()
    shoff, = struct.unpack_from('<I', b, 0x20)
    shnum, shstrndx = struct.unpack_from('<HH', b, 0x30)
    sh = [struct.unpack_from('<IIIIIIIIII', b, shoff + i * 40) for i in range(shnum)]
    st = sh[shstrndx][4]
    nm = lambda o: b[st + o:b.index(0, st + o)].decode()
    secs = {nm(s[0]): s for s in sh}
    phoff, = struct.unpack_from('<I', b, 0x1C)
    phnum, = struct.unpack_from('<H', b, 0x2C)
    memsz = 0
    for i in range(phnum):
        p = struct.unpack_from('<IIIIIIII', b, phoff + i * 32)
        if p[0] == 1: memsz = max(memsz, p[2] + p[5])
    t, d = secs['.text'], secs['.data']
    img = bytearray(max(memsz, d[3] + d[5]))
    img[t[3]:t[3] + t[5]] = b[t[4]:t[4] + t[5]]
    img[d[3]:d[3] + d[5]] = b[d[4]:d[4] + d[5]]
    rel = []
    for rs in ('.rel.text', '.rel.data'):
        if rs in secs:
            s = secs[rs]
            rel += [struct.unpack_from('<II', b, s[4] + i * 8) for i in range(s[5] // 8)]
    entry, = struct.unpack_from('<I', b, 0x18)
    return img, t[3], t[3] + t[5], rel, entry

def imports(img, lo, hi):
    names, i = {}, lo
    while i < hi:
        if struct.unpack_from('<I', img, i)[0] == 0x41E00000:
            mod = img[i + 12:i + 20].split(b'\0')[0].decode()
            j = i + 20
            while struct.unpack_from('<I', img, j)[0] == 0x03E00008:
                names[j] = f'IMP_{mod}_{struct.unpack_from("<I", img, j + 4)[0] & 0xFFFF}'
                j += 8
            i = j
        else: i += 4
    return names

def sx16(x): return x - 0x10000 if x & 0x8000 else x

class Ins:
    __slots__ = ('a', 'w', 'op', 'rs', 'rt', 'rd', 'sa', 'fn', 'imm', 'simm', 'tgt')
    def __init__(s, a, w):
        s.a, s.w = a, w
        s.op, s.rs, s.rt, s.rd, s.sa, s.fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, w & 63
        s.imm = w & 0xFFFF; s.simm = sx16(s.imm); s.tgt = (w & 0x3FFFFFF) << 2

def kind(i):
    """'br' conditional/unconditional branch, 'j', 'jal', 'jr', 'jalr', None"""
    if i.op == 0 and i.fn == 8: return 'jr'
    if i.op == 0 and i.fn == 9: return 'jalr'
    if i.op == 1 and i.rt in (0, 1): return 'br'
    if i.op == 1 and i.rt in (16, 17): return 'bal'
    if i.op in (4, 5, 6, 7): return 'br'
    if i.op == 2: return 'j'
    if i.op == 3: return 'jal'
    return None

def btarget(i): return i.a + 4 + (i.simm << 2)

def srcs(i):
    """registers read by an instruction (for the load-delay check)"""
    op, fn = i.op, i.fn
    if op == 0:
        if fn in (0, 2, 3): return {i.rt}
        if fn in (16, 18): return set()
        if fn in (8, 9, 17, 19): return {i.rs}
        return {i.rs, i.rt}
    if op == 1: return {i.rs}
    if op in (4, 5): return {i.rs, i.rt}
    if op in (6, 7): return {i.rs}
    if op in (2, 3, 15): return set()
    if op >= 40: return {i.rs, i.rt}
    if op in (34, 38): return {i.rs, i.rt}
    return {i.rs}

def is_load(i): return i.op in (32, 33, 34, 35, 36, 37, 38)

class Tr:
    def __init__(s, path, prefix):
        s.img, s.tlo, s.thi, rel, s.entry = rd_elf(path)
        s.prefix = prefix
        s.imp = imports(s.img, s.tlo, s.thi)
        s.hi16 = set(); s.r32 = []
        pend = []
        s.ptrs = set()            # code addresses formed by HI16/LO16 pairs (function pointers)
        s.drefs = set()           # every address formed by a HI16/LO16 pair (data references, function pointers)
        for off, info in rel:
            t = info & 0xFF
            if t == 5: pend.append(off)
            elif t == 6:
                lo = sx16(struct.unpack_from('<I', s.img, off)[0] & 0xFFFF)
                for h in pend:
                    s.hi16.add(h)
                    v = ((struct.unpack_from('<I', s.img, h)[0] & 0xFFFF) << 16) + lo
                    s.drefs.add(v)
                    if s.tlo <= v < s.thi and v not in s.imp: s.ptrs.add(v)
                pend = []
            elif t == 2: s.r32.append(off)
            elif t in (4, 0): pass
            else: raise SystemExit(f'reloc type {t}')
        s.r32set = set(s.r32)
        s.word = lambda a: struct.unpack_from('<I', s.img, a)[0]
        s.ptrs = {a for a in s.ptrs if s.word(a) != 0x41C00000}     # export table (no IOP importers on DC)
        s.funcs = {}              # entry -> sorted list of instruction addresses
        s.tables = {}             # jr address -> list of targets
        s.warn = []

    def jtable(s, a, fstart):
        """find `lui r,hi; addiu r,r,lo` and `sltiu at, x, N` before a jr through a table"""
        base = n = None
        for k in range(a - 4, max(fstart, a - 64) - 4, -4):
            i = Ins(k, s.word(k))
            if n is None and i.op == 11: n = i.imm
            if base is None and i.op == 9 and k - 4 >= fstart:
                for m in range(k - 4, max(fstart, k - 32) - 4, -4):     # the lui feeding this addiu
                    q = Ins(m, s.word(m))
                    if q.op == 15 and q.rt == i.rs and m in s.hi16:
                        base = (q.imm << 16) + i.simm; break
            if base is not None and n is not None: break
        if base is None or n is None: raise SystemExit(f'jump table at {a:#x} not understood')
        tg = []
        for e in range(n):
            if base + 4 * e not in s.r32set: raise SystemExit(f'jump table {base:#x} entry {e} not relocated')
            tg.append(s.word(base + 4 * e))
        return tg

    def discover(s):
        work = [s.entry] + sorted(s.ptrs)
        seen_f = set()
        while work:
            f = work.pop()
            if f in seen_f or f in s.imp: continue
            seen_f.add(f)
            body, todo = set(), [f]
            while todo:
                a = todo.pop()
                while a not in body:
                    if not (s.tlo <= a < s.thi): raise SystemExit(f'flow leaves text at {a:#x} (func {f:#x})')
                    body.add(a)
                    i = Ins(a, s.word(a))
                    k = kind(i)
                    if k == 'br':
                        body.add(a + 4); todo.append(btarget(i))
                        if i.op == 4 and i.rs == 0 and i.rt == 0: break        # b: unconditional
                        if i.op == 1 and i.rt == 1 and i.rs == 0: break        # bgez zero (bal-less) = b
                        a += 8; continue
                    if k == 'jal':
                        body.add(a + 4); work.append(i.tgt); a += 8; continue
                    if k == 'j':
                        body.add(a + 4)
                        if i.tgt in seen_f or i.tgt in s.ptrs or i.tgt == s.entry: work.append(i.tgt)
                        else: todo.append(i.tgt)
                        break
                    if k == 'jr':
                        body.add(a + 4)
                        if i.rs != 31:
                            tg = s.jtable(a, f); s.tables[a] = tg; todo += tg
                        break
                    if k in ('jalr', 'bal'): raise SystemExit(f'{k} at {a:#x} unsupported')
                    a += 4
            s.funcs[f] = sorted(body)
        # a `j` to an address that later turned out to be a function entry is a tail call: fine either way

    def labels(s, body):
        L = set(); body = set(body)
        for a in body:
            i = Ins(a, s.word(a))
            k = kind(i)
            if k == 'br': L.add(btarget(i))
            if k == 'j' and i.tgt in body: L.add(i.tgt)
            if a in s.tables: L.update(s.tables[a])
        # fall-through gaps: every instruction whose predecessor is not in the body needs no label unless targeted
        return L

    def ins(s, i):
        """C for one non-control instruction"""
        r = lambda n: REG[n]
        op, fn = i.op, i.fn
        def setr(d, e): return '' if d == 0 else f'{r(d)} = {e};'
        if op == 0:
            if fn == 0: return setr(i.rd, f'{r(i.rt)} << {i.sa}') if i.w else ''
            if fn == 2: return setr(i.rd, f'{r(i.rt)} >> {i.sa}')
            if fn == 3: return setr(i.rd, f'(u32)((s32){r(i.rt)} >> {i.sa})')
            if fn == 4: return setr(i.rd, f'{r(i.rt)} << ({r(i.rs)} & 31)')
            if fn == 6: return setr(i.rd, f'{r(i.rt)} >> ({r(i.rs)} & 31)')
            if fn == 7: return setr(i.rd, f'(u32)((s32){r(i.rt)} >> ({r(i.rs)} & 31))')
            if fn == 12: return f'iop_syscall({i.a:#x});'
            if fn == 13: return f'iop_break({i.a:#x});'
            if fn == 16: return setr(i.rd, 'HI')
            if fn == 17: return f'HI = {r(i.rs)};'
            if fn == 18: return setr(i.rd, 'LO')
            if fn == 19: return f'LO = {r(i.rs)};'
            if fn == 24: return f'{{ s64 p = (s64)(s32){r(i.rs)} * (s32){r(i.rt)}; LO = (u32)p; HI = (u32)((u64)p >> 32); }}'
            if fn == 25: return f'{{ u64 p = (u64){r(i.rs)} * {r(i.rt)}; LO = (u32)p; HI = (u32)(p >> 32); }}'
            if fn == 26: return f'IOP_DIV({r(i.rs)}, {r(i.rt)});'
            if fn == 27: return f'IOP_DIVU({r(i.rs)}, {r(i.rt)});'
            if fn in (32, 33): return setr(i.rd, f'{r(i.rs)} + {r(i.rt)}')
            if fn in (34, 35): return setr(i.rd, f'{r(i.rs)} - {r(i.rt)}')
            if fn == 36: return setr(i.rd, f'{r(i.rs)} & {r(i.rt)}')
            if fn == 37: return setr(i.rd, f'{r(i.rs)} | {r(i.rt)}')
            if fn == 38: return setr(i.rd, f'{r(i.rs)} ^ {r(i.rt)}')
            if fn == 39: return setr(i.rd, f'~({r(i.rs)} | {r(i.rt)})')
            if fn == 42: return setr(i.rd, f'(s32){r(i.rs)} < (s32){r(i.rt)}')
            if fn == 43: return setr(i.rd, f'{r(i.rs)} < {r(i.rt)}')
            if 0x30 <= fn <= 0x36:
                c = {0x30: '(s32)a >= (s32)b', 0x31: 'a >= b', 0x32: '(s32)a < (s32)b', 0x33: 'a < b', 0x34: 'a == b', 0x36: 'a != b'}[fn]
                c = c.replace('a', r(i.rs)).replace('b', r(i.rt))
                return f'if ({c}) iop_trap({i.a:#x}, {(i.w >> 6) & 0x3FF});'
            raise SystemExit(f'special fn {fn} at {i.a:#x}')
        if op in (8, 9):
            if i.rs == 0: return setr(i.rt, f'{i.simm & 0xFFFFFFFF:#x}u')
            return setr(i.rt, f'{r(i.rs)} + {i.simm}')
        if op == 10: return setr(i.rt, f'(s32){r(i.rs)} < {i.simm}')
        if op == 11: return setr(i.rt, f'{r(i.rs)} < {i.simm & 0xFFFFFFFF:#x}u')
        if op == 12: return setr(i.rt, f'{r(i.rs)} & {i.imm:#x}')
        if op == 13: return setr(i.rt, f'{r(i.rs)} | {i.imm:#x}' if i.rs else f'{i.imm:#x}')
        if op == 14: return setr(i.rt, f'{r(i.rs)} ^ {i.imm:#x}')
        if op == 15:
            if i.a in s.hi16: return setr(i.rt, f'{i.imm << 16:#x}u + B')
            return setr(i.rt, f'{i.imm << 16:#x}u')
        ea = f'{r(i.rs)} + {i.simm}' if i.rs else f'{i.simm & 0xFFFFFFFF:#x}u'
        if op == 32: return setr(i.rt, f'(u32)(s32)(s8)MB({ea})')
        if op == 33: return setr(i.rt, f'(u32)(s32)(s16)MH({ea})')
        if op == 35: return setr(i.rt, f'MW({ea})')
        if op == 36: return setr(i.rt, f'MB({ea})')
        if op == 37: return setr(i.rt, f'MH({ea})')
        if op == 34: return f'{r(i.rt)} = iop_lwl({r(i.rt)}, {ea});' if i.rt else ''
        if op == 38: return f'{r(i.rt)} = iop_lwr({r(i.rt)}, {ea});' if i.rt else ''
        if op == 40: return f'MB({ea}) = (u8){r(i.rt)};'
        if op == 41: return f'MH({ea}) = (u16){r(i.rt)};'
        if op == 43: return f'MW({ea}) = {r(i.rt)};'
        if op == 42: return f'iop_swl({r(i.rt)}, {ea});'
        if op == 46: return f'iop_swr({r(i.rt)}, {ea});'
        raise SystemExit(f'opcode {op} at {i.a:#x}')

    def call(s, t):
        if t in s.imp: return f'R2 = {s.imp[t]}(R4, R5, R6, R7, R29); R3 = iop_v1;'
        return f'R2 = F_{t:05x}(R4, R5, R6, R7, R29); R3 = iop_v1;'

    def cond(s, i):
        r = lambda n: REG[n]
        if i.op == 4: return f'{r(i.rs)} == {r(i.rt)}'
        if i.op == 5: return f'{r(i.rs)} != {r(i.rt)}'
        if i.op == 6: return f'(s32){r(i.rs)} <= 0'
        if i.op == 7: return f'(s32){r(i.rs)} > 0'
        if i.op == 1 and i.rt == 0: return f'(s32){r(i.rs)} < 0'
        if i.op == 1 and i.rt == 1: return f'(s32){r(i.rs)} >= 0'
        raise SystemExit(f'branch at {i.a:#x}')

    def func(s, f):
        body = s.funcs[f]
        bset = set(body)
        L = s.labels(body)
        out = [f'static u32 F_{f:05x}(u32 R4, u32 R5, u32 R6, u32 R7, u32 R29) {{',
               '    u32 R1 = 0, R2 = 0, R3 = 0, R8 = 0, R9 = 0, R10 = 0, R11 = 0, R12 = 0, R13 = 0, R14 = 0, R15 = 0;',
               '    u32 R16 = 0, R17 = 0, R18 = 0, R19 = 0, R20 = 0, R21 = 0, R22 = 0, R23 = 0, R24 = 0, R25 = 0;',
               '    u32 R26 = 0, R27 = 0, R28 = 0, R30 = 0, R31 = 0, HI = 0, LO = 0, T = 0;',
               '    (void)R1; (void)R8; (void)R9; (void)R10; (void)R11; (void)R12; (void)R13; (void)R14; (void)R15; (void)R16;',
               '    (void)R17; (void)R18; (void)R19; (void)R20; (void)R21; (void)R22; (void)R23; (void)R24; (void)R25; (void)R26;',
               '    (void)R27; (void)R28; (void)R30; (void)R31; (void)HI; (void)LO; (void)T;']
        if f not in L: pass
        idx = 0
        prev_fall = True
        skip = set()
        for n, a in enumerate(body):
            if a in skip: continue
            if a in L: out.append(f'L_{a:05x}:;')
            elif n and body[n - 1] != a - 4 and a != f:
                # unreachable-by-fallthrough start that is not a branch target cannot happen
                raise SystemExit(f'orphan block at {a:#x} in {f:#x}')
            i = Ins(a, s.word(a))
            k = kind(i)
            if is_load(i) and i.rt and a + 4 in bset:
                nx = Ins(a + 4, s.word(a + 4))
                if i.rt in srcs(nx) and kind(nx) is None: s.warn.append(f'load-delay use at {a:#x}')
            if k is None:
                c = s.ins(i)
                if c: out.append('    ' + c)
                continue
            ds = Ins(a + 4, s.word(a + 4))
            if kind(ds) is not None: raise SystemExit(f'branch in delay slot at {a:#x}')
            dsc = s.ins(ds); skip.add(a + 4)
            if a + 4 in L: raise SystemExit(f'label on delay slot at {a + 4:#x}')
            if k == 'br':
                t = btarget(i)
                if (i.op == 4 and i.rs == 0 and i.rt == 0) or (i.op == 1 and i.rt == 1 and i.rs == 0):
                    out.append(f'    {dsc} goto L_{t:05x};')
                else:
                    out.append(f'    T = {s.cond(i)}; {dsc} if (T) goto L_{t:05x};')
            elif k == 'jal':
                out.append(f'    {dsc} {s.call(i.tgt)}')
            elif k == 'j':
                if i.tgt in bset: out.append(f'    {dsc} goto L_{i.tgt:05x};')
                else: out.append(f'    {dsc} {s.call(i.tgt)} goto ret;')
            elif k == 'jr':
                if i.rs == 31: out.append(f'    {dsc} goto ret;')
                else:
                    out.append(f'    T = {REG[i.rs]}; {dsc} switch (T - B) {{')
                    for t in sorted(set(s.tables[a])): out.append(f'    case {t:#x}: goto L_{t:05x};')
                    out.append(f'    default: iop_badjump({a:#x}, T); }}')
        out.append('ret:\n    iop_v1 = R3; return R2;\n}\n')
        return '\n'.join(out)

    def kept_lo(s):
        """Start of the image bytes the translated module can read: the leading MIPS code is never executed (every
        function is translated) and never read as data, so the stored image starts at the lowest data reference into
        the text (an address formed by HI16/LO16 that is no function entry), R_MIPS_32 location in the text, or the
        end of the text, rounded down to 64 bytes (B keeps its 64-byte alignment). The bytes below are not stored."""
        lo = min([v for v in s.drefs if s.tlo <= v < s.thi and v not in s.funcs] + [o for o in s.r32 if o < s.thi] + [s.thi])
        return max(0, lo & ~63)
    def emit(s, path):
        p = s.prefix
        lo = s.kept_lo()
        assert all(o >= lo for o in s.r32) and all(v >= lo or v in s.funcs or v in s.imp for v in s.drefs if v < s.thi)
        o = [f'/* Generated by src/aica/tools/irx2c.py from the original IOP module. Do not edit; do not commit. */',
             '#include "iop_rt.h"',
             f'/* module image [{lo:#x}, {len(s.img):#x}); [0, {lo:#x}) is translated code only and is not stored */',
             f'u8 {p}_img[{len(s.img) - lo:#x}] __attribute__((aligned(64))) = {{']
        data = bytes(s.img[lo:]).rstrip(b'\0')
        for k in range(0, len(data), 32):
            o.append(''.join(f'{x},' for x in data[k:k + 32]))
        o.append('};')
        o.append(f'#define B ((u32)(uintptr_t){p}_img - {lo:#x}u)')
        o.append(f'const u32 {p}_size = {len(s.img):#x}, {p}_lo = {lo:#x};')
        for f in sorted(s.funcs): o.append(f'static u32 F_{f:05x}(u32, u32, u32, u32, u32);')
        for f in sorted(s.funcs): o.append(s.func(f))
        o.append(f'u32 {p}_call(u32 addr, u32 a0, u32 a1, u32 a2, u32 a3, u32 sp) {{\n    switch (addr - B) {{')
        for f in sorted(s.funcs): o.append(f'    case {f:#x}: return F_{f:05x}(a0, a1, a2, a3, sp);')
        o.append('    default: iop_badjump(0, addr); return 0;\n    }\n}')
        o.append(f'static const u32 {p}_r32[] = {{' + ','.join(f'{x:#x}' for x in s.r32) + '};')
        o.append(f'void {p}_relocate(void) {{ for (unsigned i = 0; i < sizeof {p}_r32 / 4; i++) MW(B + {p}_r32[i]) += B; }}')
        o.append(f'u32 {p}_entry(void) {{ return B + {s.entry:#x}; }}')
        open(path, 'w').write('\n'.join(o) + '\n')

def main():
    t = Tr(sys.argv[1], sys.argv[3])
    t.discover()
    t.emit(sys.argv[2])
    n = sum(len(v) for v in t.funcs.values())
    print(f'irx2c: {len(t.funcs)} functions, {n} instructions, {len(t.tables)} jump tables, '
          f'{len(t.hi16)} HI16, {len(t.r32)} R32, {len(t.imp)} imports; image {len(t.img)} B, '
          f'{t.kept_lo()} B of leading code not stored', file=sys.stderr)
    for w in t.warn: print('irx2c: WARNING', w, file=sys.stderr)

if __name__ == '__main__':
    main()
