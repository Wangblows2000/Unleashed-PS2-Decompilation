"""Literal pools of the linked functions: which words of a function are code, which are read by mov.l @(disp,pc) or mova, and
which of those can lie elsewhere (tools/litpack.py, tools/prof/litprof.py). Host only, no other modules."""
import bisect, collections, struct
NOP = 0x0009
class Elf:
    def __init__(s, path):
        s.b = b = bytearray(open(path, 'rb').read()); assert b[:6] == b'\x7fELF\1\1'
        sh, = struct.unpack_from('<I', b, 32); n, _ = struct.unpack_from('<HH', b, 48)
        s.S = [struct.unpack_from('<10I', b, sh + 40 * i) for i in range(n)]
        names = s.S[_][4]; s.nm = [s.cstr(names + q[0]) for q in s.S]
        s.x = [(q[3], q[4], q[5]) for q, m in zip(s.S, s.nm) if q[1] == 1 and m in ('.text', '.cold')]
        s.sym = []; s.at = {}; s.mark = {}; f = {}; inner = []
        for q in s.S:
            if q[1] != 2: continue
            st = s.S[q[6]][4]
            for k in range(q[5] // 16):
                nm, v, z, i, _, sn = struct.unpack_from('<IIIBBH', b, q[4] + 16 * k); t = i & 15
                if t > 2 or not 0 < sn < 0xff00 or not nm: continue
                name = s.cstr(st + nm)
                if name.strip('_') in ('dc_gametext_begin', 'dc_gametext_end', 'cold_start', 'cold_game_end'): s.mark[name.strip('_')] = v
                if s.off(v) is None: continue
                if name.startswith('.L'): continue
                if t == 2: s.at.setdefault(v, name)
                if t == 2 and z: f[v] = max(f.get(v, 0), z)
                inner.append(v)
        inner.sort(); s.fn = []
        for v, z in sorted(f.items()):               # no symbol inside: nobody else points there by name
            k = bisect.bisect_right(inner, v)
            if k == len(inner) or inner[k] >= v + z: s.fn.append((v, z))
        s.fv = [v for v, z in s.fn]
        s.rel = {}                                   # address -> file offset of its R_SH_DIR32 entry
        for q in s.S:
            if q[1] == 4 and s.nm[q[7]] in ('.text', '.cold'):
                for k in range(q[5] // 12):
                    a, i = struct.unpack_from('<II', b, q[4] + 12 * k)
                    if i & 255 == 1: s.rel[a] = q[4] + 12 * k
        s.out = set()                                # words that code outside the functions taking part may load: they stay
    def game(s, v):
        """v in the text dc_ps2k_thread.c preempts at any instruction (ABI_AUDIT.md 34)? A native function is not, so what it loads, changes and stores is one step there"""
        m = s.mark; return m['dc_gametext_begin'] <= v < m['dc_gametext_end'] or m['cold_start'] <= v < m['cold_game_end']
    def entries(s):
        """addresses in linked code that relocated words of loaded sections name"""
        r = set()
        for q in s.S:
            if q[1] != 4: continue
            _, ty, fl, v, o, z, *_ = s.S[q[7]]
            if not fl & 2 or ty == 8: continue       # not loaded (debug), no bytes
            for k in range(q[5] // 12):
                a, i = struct.unpack_from('<II', s.b, q[4] + 12 * k)
                if i & 255 == 1 and v <= a <= v + z - 4: r.add(struct.unpack_from('<I', s.b, o + a - v)[0])
        return r
    def others(s, took):
        """words the code outside the functions `took` (address, size; sorted) reads, if what looks like a pc-relative load there is one"""
        r = set(); st = [v for v, z in took]
        for v, o, z in s.x:
            c = struct.unpack_from('<%dH' % (z // 2), s.b, o); i = 0
            while i < z // 2:
                pc = v + 2 * i; k = bisect.bisect_right(st, pc) - 1
                if k >= 0 and pc < took[k][0] + took[k][1]: i = (took[k][0] + took[k][1] - v + 1) // 2; continue
                w = c[i]
                if w >> 12 == 0xD or w >> 8 == 0xC7: r.add((pc & ~3) + 4 + 4 * (w & 255))
                elif w >> 12 == 9: r.add(pc + 4 + 2 * (w & 255) & ~3)
                i += 1
        return r
    def cstr(s, o): return s.b[o:s.b.index(0, o)].decode()
    def off(s, a):
        for v, o, z in s.x:
            if v <= a < v + z: return o + a - v
    def u32(s, a): return struct.unpack_from('<I', s.b, s.off(a))[0]
    def key(s, a):
        """the value of the word at a as a name that the next link still has"""
        v = s.u32(a)
        return s.at[v] if a in s.rel and v in s.at else '%x' % v if a not in s.rel else None

class Fn: pass
def cond(w): return w >> 8 in (0x89, 0x8B, 0x8D, 0x8F)
def s8(w): return (w & 255) - ((w & 128) << 1)
def s12(w): return (w & 0xFFF) - ((w & 0x800) << 1)
def parse(e, v, z):
    """-> Fn (L: load pc -> word, mova loads included; free / move: words nobody reads / that can move; code: labels) or a reason"""
    o = e.off(v); n = z // 2; c = struct.unpack_from('<%dH' % n, e.b, o); f = Fn(); f.v, f.z, f.c = v, z, c
    seen = bytearray(n); f.lab = lab = set(); st = [0]; tables = []; f.table = set(); braf = []
    def walk():
        while st:
            i = st.pop()
            while 0 <= i < n and not seen[i]:
                seen[i] = 1; w = c[i]
                if cond(w): t = i + 2 + s8(w); lab.add(t); st.append(t)
                elif w >> 12 == 0xA: t = i + 2 + s12(w); lab.add(t); st.append(t); mark(i + 1); break
                elif w & 0xF0FF == 0x0023: mark(i + 1); braf.append(i); break
                elif w & 0xF0FF == 0x402B or w in (0x000B, 0x002B): mark(i + 1); break
                i += 1
            if not 0 <= i < n and i != n: return False
            if i == n: return False                  # runs out of the function
        return True
    def mark(i):
        if i < n: seen[i] = 1
    if not walk(): return 'runs out'
    while braf:                                      # switch: mova table / mov.w @(r0,Rn) (or .b) / braf; entries count from braf + 4
        b = braf.pop(0); r = c[b] >> 8 & 15; w = c[b - 1] if b else 0
        if w >> 8 in (0x90 | r, 0xD0 | r):           # a jump too far for bra: mov.l offset,Rn / braf Rn
            a = 2 * (b - 1); a = a + 4 + 2 * (w & 255) if w >> 12 == 9 else (v + a & ~3) + 4 + 4 * (w & 255) - v
            if not 0 <= a < z - 2: return 'braf'
            x = c[a // 2] if w >> 12 == 9 else c[a // 2] | c[a // 2 + 1] << 16; k = 16 if w >> 12 == 9 else 32
            g = b + 2 + (x - (x >> k - 1 << k)) // 2
            if x & 1 or not 0 <= g < n: return 'braf'
            lab.add(g); st.append(g)
            if not walk(): return 'braf'
            continue
        m = next((i for i in range(b, max(b - 12, -1), -1) if c[i] >> 8 == 0xC7), None)
        if m is None: return 'braf'
        t = ((m * 2 + v & ~3) + 4 + 4 * (c[m] & 255) - v) // 2
        ld = [c[i] & 0xF00F for i in range(m, b)]
        if 0x000D in ld: size = 2
        elif 0x000C in ld: size = 1
        else: return 'braf'
        uns = any(c[i] & 0xF00F == (0x600D if size == 2 else 0x600C) for i in range(m, b)); k = 0; got = 0
        lim = n
        while True:
            a = 2 * t + k * size
            if a + size > 2 * lim or seen[a // 2]: break
            x = c[a // 2] if size == 2 else c[a // 2] >> 8 * (a & 1) & 255
            if not uns: x -= (x >> 8 * size - 1) << 8 * size
            g = b + 2 + x // 2
            if x & 1 or not 0 <= g < n or t <= g <= a // 2: break
            f.table.add(a // 2); lab.add(g); st.append(g); got += 1; k += 1
            if g > t: lim = min(lim, g)
        if not got or not walk(): return 'braf'
    f.L = L = {}; mv = {}; W = set(); sz = any(seen[i] and c[i] in (0xF3FD, 0xFBFD) or seen[i] and c[i] & 0xF0FF in (0x406A, 0x4066) for i in range(n))
    for i in range(n):
        if not seen[i]: continue
        w = c[i]; pc = v + 2 * i
        if w >> 12 == 0xD: L[pc] = (pc & ~3) + 4 + 4 * (w & 255)
        elif w >> 12 == 9: W.add(pc + 4 + 2 * (w & 255))
        elif w >> 8 == 0xC7: mv[pc] = (pc & ~3) + 4 + 4 * (w & 255)
    fix = {x & ~3 for x in W}; f.seen = seen; known = bytearray(seen)
    for i in f.table: known[i] = 1
    for x in W:
        if not v <= x < v + z or seen[(x - v) // 2]: return 'word'
        known[(x - v) // 2] = 1
    for pc, t in mv.items():
        if not v <= t < v + z: return 'mova'
        if (t - v) // 2 in f.table: continue
        if seen[(t - v) // 2]: return 'mova'
        # one float read through r0, r0 written again before any label or branch: the word can move
        i = (pc - v) // 2 + 1; reads = 0; ok = 0
        while i < n and seen[i] and i not in lab:
            w = c[i]
            if w & 0xF0FF in (0xF008, 0xF009): reads += 1
            elif w >> 8 in (0xC7, 0xE0, 0xD0, 0x90) or w & 0xFF0F in (0x6000, 0x6001, 0x6002, 0x6003) and w >> 4 & 15: ok = 1; break
            elif touches_r0(w): break
            i += 1
        if ok and reads == 1 and not sz: L[pc] = t
        else:
            k = 4 * reads if ok and reads and not sz else 64
            for a in range(t, min(t + k, v + z), 4): fix.add(a)
            for a in range(t, min(t + k, v + z), 2):
                if seen[(a - v) // 2]: break
                known[(a - v) // 2] = 1
    T = set(L.values())
    for t in T:
        k = (t - v) // 2
        if not 0 <= k <= n - 2 or seen[k] or seen[k + 1] or k in f.table or k + 1 in f.table: return 'pool'
        known[k] = known[k + 1] = 1
    for i in range(n):
        if not known[i] and c[i] not in (NOP, 0): return 'unknown'
    fix |= e.out & T
    f.move = sorted(T - fix); f.fixed = sorted((T | {x & ~3 for x in W}) & fix); f.W = W
    f.free = [v + 2 * i for i in range(v // 2 % 2, n - 1, 2) if not known[i] and not known[i + 1] and c[i] == c[i + 1] == NOP and v + 2 * i not in e.out]
    return f
def touches_r0(w):
    """may instruction w read or write r0 (besides what the caller looked at)? Branches count too."""
    h = w >> 12; a, b = w >> 8 & 15, w >> 4 & 15
    if h in (0xF,): return w & 15 in (6, 7, 8, 9, 10, 11) and (a == 0 or b == 0 or w & 15 in (6, 7))
    if h in (1, 2, 3, 5, 6): return a == 0 or b == 0
    if h in (7, 0xE, 0xD, 9): return a == 0
    if h == 4: return a == 0 or w & 0xF in (0xB,) or w & 15 in (0xC, 0xD) and b == 0
    return True                                      # 0xxx, 8xxx, A, B, C: r0 forms, branches
