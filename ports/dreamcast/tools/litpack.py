#!/usr/bin/env python3
"""Post-link: the literal pool words a run reads lie next to each other, and calls to functions within 4 KiB need no literal.

usage: litpack.py ELF PROFILE.xz LITOPT          (LITOPT: tools/lit/litopt.c compiled; PROFILE: tools/prof/litprof.py)
A quarter of the operand cache misses of a frame were pc-relative loads (docs/SH4_PERF.md): GCC lays a pool out in the order of the
code, so the words of paths nobody takes lie between the others, and neighbours do not share a line. In place, no code address and no
size changes:
0. tools/lit/paste.py: callees of one or two instructions go into the call's own place, a callee that only passes the call on is left out.
1. mov.l word,Rn / jsr @Rn (jmp @Rn) in one straight run, Rn = r0..r3 that neither the target nor anything behind the call reads, target in reach -> nop / bsr (bra).
2. Two pool words change places, or equal words are read from one place, where litopt expects fewer missed lines. Only the
   displacement of mov.l @(disp,pc) / mova and the pool words change; in .cold a word stays in its 4 KiB page. Relocation entries
   (--emit-relocs) go with their words. Only functions elf_lit.parse understands completely take part.
Then every load is compared with the ELF as it came: same register, same value, same relocation. ELF is rewritten only after that."""
import bisect, collections, lzma, os, struct, subprocess, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'lit'))
from elf_lit import Elf, parse, cond, NOP
from paste import paste
A = {chr(c): i for i, c in enumerate([c for c in range(35, 127) if c != 92][:90])}
def uses(w, r):
    """can the instruction w read or write general register r? (yes when in doubt)"""
    h = w >> 12; a, b = w >> 8 & 15, w >> 4 & 15
    if h in (0xA, 0xB) or h == 8 and w >> 8 & 15 in (9, 11, 13, 15): return True
    if h in (8, 0xC): return r == 0 or h == 8 and b == r
    if h in (7, 0xE, 0xD, 9): return a == r
    if h == 0xF: return a == r or b == r or w & 15 in (6, 7) and r == 0
    return a == r or b == r or r == 0 and h in (0, 4)
def kills(w, r):
    """does w write all of register r without reading it? (no when in doubt)"""
    h = w >> 12; a, b, d = w >> 8 & 15, w >> 4 & 15, w & 15
    if h in (0xE, 0xD, 9): return a == r
    if w >> 8 == 0xC7 or w >> 8 in (0xC4, 0xC5, 0xC6): return r == 0
    if w >> 8 in (0x84, 0x85): return r == 0 and b != 0
    if h == 6 or h == 5: return a == r and b != r
    return h == 0 and (d in (0xC, 0xD, 0xE) and a == r and b != r and r != 0 or (w & 0xFF in (0x0A, 0x1A, 0x2A, 0x5A, 0x6A, 0x29) or d == 2) and a == r)
def dead(f, i, r):
    """no way from instruction i of f reads register r before it is written; calls are passed, what is not understood is a read"""
    c, n, st, was = f.c, len(f.c), [i], set()
    while st:
        i = st.pop()
        while i not in was:
            if not 0 <= i < n or not f.seen[i]: return False
            was.add(i); w = c[i]; m = w & 0xF0FF
            if w in (0x000B, 0x002B):
                if i + 1 >= n or uses(c[i + 1], r) and not kills(c[i + 1], r): return False
                break
            if m in (0x402B, 0x0023, 0x0003): return False
            call = m == 0x400B or w >> 12 == 0xB; to = []
            if m == 0x400B and w >> 8 & 15 == r: return False
            if call or w >> 12 == 0xA or w >> 8 in (0x8D, 0x8F):          # with a delay slot
                if i + 1 >= n: return False
                if kills(c[i + 1], r): break
                if uses(c[i + 1], r): return False
                if w >> 12 == 0xA: i += 2 + (w & 0xFFF) - ((w & 0x800) << 1); continue
                if not call: st.append(i + 2 + (w & 255) - ((w & 128) << 1))
                i += 2; continue
            if w >> 8 in (0x89, 0x8B): st.append(i + 2 + (w & 255) - ((w & 128) << 1)); i += 1; continue
            if kills(w, r): break
            if uses(w, r): return False
            i += 1
    return True
def spare(by, f, i, r, to, jump):
    """the call at i of f may leave r without the address. The callee must not read it (libgcc's helpers have their own conventions), and
    behind the call nobody may still count on it: ___moddi3 calls ___udiv_qrnnd_16 twice through one r3, GCC's -fipa-ra does the same.
    Whoever counts on it knows that the callee never writes r, so a callee that does write it settles the matter."""
    g = by.get(to)
    if not g or not dead(g, 0, r): return False
    return jump or any(g.seen[k] and kills(w, r) for k, w in enumerate(g.c)) or r != 0 and dead(f, i + 2, r)
def near(e, fs):
    """step 1 -> [(load pc, call pc, new call word)]"""
    out = []; by = {f.v: f for f in fs}
    for f in fs:
        c, v = f.c, f.v
        for i, w in enumerate(c):
            if not f.seen[i] or w & 0xF0FF not in (0x400B, 0x402B): continue
            r = w >> 8 & 15; j = i - 1
            if r > 3 or i + 1 >= len(c) or uses(c[i + 1], r) or i in f.lab: continue
            while j >= 0 and f.seen[j] and c[j] >> 8 != 0xD0 | r and not uses(c[j], r) and not cond(c[j]) and c[j] & 0xF0FF not in (0x400B, 0x402B, 0x0003, 0x0023) \
                  and c[j] not in (0x000B, 0x002B) and j not in f.lab: j -= 1
            if j < 0 or not f.seen[j] or c[j] >> 8 != 0xD0 | r: continue
            if j and f.seen[j - 1] and (c[j - 1] >> 8 in (0x8D, 0x8F) or c[j - 1] >> 12 in (0xA, 0xB) or c[j - 1] & 0xF0FF in (0x400B, 0x402B, 0x0003, 0x0023) or c[j - 1] in (0x000B, 0x002B)): continue   # in a delay slot
            t = f.L[v + 2 * j]; pc = v + 2 * i
            if t not in e.rel: continue
            to = e.u32(t); d = to - pc - 4
            if to not in e.at or d & 1 or not -4096 <= d <= 4094: continue
            if w & 0xFF == 0x2B and v <= to < v + f.z: continue
            if not spare(by, f, i, r, to, w & 0xFF == 0x2B): continue
            out.append((v + 2 * j, pc, (0xB000 if w & 0xFF == 0x0B else 0xA000) | d // 2 & 0xFFF))
    return out
def main():
    path, prof, opt = sys.argv[1:4]; e = Elf(path); fs = []; skip = collections.Counter()
    for v, z in e.fn:
        f = parse(e, v, z)
        if e.at[v] == '__vfprintf_r': f = 'too large for blkcheck.py'
        if isinstance(f, str): skip[f] += 1
        else: fs.append(f)
    # an address in the middle that some table or literal names: code the walk has not seen may start there
    st = [f.v for f in fs]; mid = set()
    for a in e.entries():
        k = bisect.bisect_right(st, a) - 1
        if k >= 0 and st[k] < a < st[k] + fs[k].z: mid.add(st[k])
    if mid: skip['entered in the middle'] = len(mid); fs = [f for f in fs if f.v not in mid]
    # code left alone keeps every word it may load from the others
    own = {t for f in fs for t in f.move + f.free}; e.out = e.others([(f.v, f.z) for f in fs]) & own
    if e.out: fs = [parse(e, f.v, f.z) if any(f.v <= t < f.v + f.z for t in e.out) else f for f in fs]
    cold = [(v, v + z) for q, m in zip(e.S, e.nm) if m == '.cold' for v, z in ((q[3], q[5]),)]
    val = lambda a: (struct.unpack_from('<I', old, e.off(a))[0], a in e.rel)
    # names of the profile, before anything moves
    txt = lzma.decompress(open(prof, 'rb').read()).decode().split('\n'); k = txt.index(''); names, runs = txt[:k], txt[k + 1:]
    fn = {}
    for f in fs: fn.setdefault(e.at[f.v], f)
    where = []; memo = {}
    for n in names:
        p = n.split(' '); f = fn.get(p[0]); t = None
        if f:
            if p[1][0] == 'w' and p[1][1:].isdigit(): t = f.v + 4 * int(p[1][1:]) & ~3; t = t if t in f.fixed else None
            else:
                if p[0] not in memo:
                    d = memo[p[0]] = collections.defaultdict(list)
                    for x in f.move: d[e.key(x)].append(x)
                l = memo[p[0]].get(p[1], ()); t = l[int(p[2])] if int(p[2]) < len(l) else l[0] if l else None
        where.append(t)
    # 0. very small callees; what follows takes the result as the ELF it got
    ch, sent, pasted = paste(e, fs); fs = [parse(e, f.v, f.z) if f.v in ch else f for f in fs]; old = bytes(e.b)
    for f in fs: assert not isinstance(f, str), 'a changed function reads as: ' + f
    keep = {t for f in fs for t in f.fixed + f.move}; where = [t if t in keep else None for t in where]
    # 1. calls
    calls = near(e, fs); code = {}
    for ld, pc, w in calls: code[ld] = NOP; code[pc] = w
    # 2. words
    loads = collections.defaultdict(list); words = {}; ids = {}
    for f in fs:
        for pc, t in f.L.items():
            if pc not in code: loads[t].append(pc)
    for f in fs:
        for t in f.free: words[t] = (0, 0xFFFFFFFF, 2, 0)
        for t in f.fixed: words[t] = (t, t, 0, ids.setdefault(val(t), len(ids) + 1))
        for t in f.move:
            l = loads.get(t)
            if not l: words[t] = (0, 0xFFFFFFFF, 2, 0); continue
            lo = max((pc & ~3) + 4 for pc in l); hi = min((pc & ~3) + 4 for pc in l) + 1020
            if any(a <= t < b for a, b in cold): lo = max(lo, t & ~4095); hi = min(hi, t | 4092)
            words[t] = (lo, hi, 1, ids.setdefault(val(t), len(ids) + 1))
    ad = sorted(words); ix = {t: i for i, t in enumerate(ad)}; ev = []; now = 0; got = lost = 0
    for s in runs:
        for i in range(0, len(s), 5):
            now += A[s[i]] * 90 + A[s[i + 1]]; t = where[(A[s[i + 2]] * 90 + A[s[i + 3]]) * 90 + A[s[i + 4]]]
            if t is None or words[t][2] == 2: lost += 1; continue
            got += 1; ev.append((now, ix[t]))
        now += 200000
    ev.sort(key=lambda x: x[0])
    inp = struct.pack('<I', len(ad)) + b''.join(struct.pack('<5I', t, *words[t]) for t in ad) + struct.pack('<I', len(ev)) + b''.join(struct.pack('<II', *x) for x in ev)
    r = subprocess.run([opt], input=inp, stdout=subprocess.PIPE, check=True).stdout; new = dict(zip(ad, struct.unpack('<%dI' % len(ad), r)))
    # write
    b = e.b; put = {}; frm = {}
    for t in ad:
        if words[t][2] != 1: assert new[t] == t or words[t][2] == 2, hex(t)
        elif new[t] != t: put[new[t]] = val(t)[0]; frm[new[t]] = t
    left = {t for t in ad if words[t][2] == 1 and new[t] != t and t not in put} | {t for t in ad if words[t][2] == 2 and t not in put}
    for t in left: put[t] = NOP << 16 | NOP
    relo = {t: struct.unpack_from('<II', old, e.rel[t]) for t in put if t in e.rel}     # entries of all words that change
    slots = [e.rel[t] for t in relo]; ent = []
    for t in put:
        if t in frm and frm[t] in e.rel: q = e.rel[frm[t]]; ent.append((t, struct.unpack_from('<I', old, q + 4)[0], struct.unpack_from('<I', old, q + 8)[0]))
    for t, x in put.items(): struct.pack_into('<I', b, e.off(t), x)
    have = {}
    for t, i, a in ent: have[t] = (i, a)
    need = sorted(have); assert len(need) <= len(slots), 'more relocations than entries'
    for k, q in enumerate(sorted(slots)):
        if k < len(need): struct.pack_into('<III', b, q, need[k], *have[need[k]])
        else: struct.pack_into('<III', b, q, struct.unpack_from('<I', old, q)[0], 0, 0)      # R_SH_NONE
    for pc, w in code.items(): struct.pack_into('<H', b, e.off(pc), w)
    moved = 0
    for t, l in loads.items():
        if t not in new or new[t] == t: continue
        for pc in l:
            o = e.off(pc); d = new[t] - (pc & ~3) - 4; assert not d & 3 and 0 <= d <= 1020
            struct.pack_into('<H', b, o, struct.unpack_from('<H', old, o)[0] & 0xFF00 | d >> 2); moved += 1
    check(e, old, fs, calls, set(put), left)
    open(path, 'wb').write(b)
    print('litpack: %d functions (%s left alone), %d small callees pasted, %d calls sent on, %d near calls, %d loads with a new place, %d of %d reads of the profile found, %d words kept for other code' %
          (len(fs), ', '.join('%d %s' % (n, k) for k, n in skip.items()) or 'none', pasted, sent, len(calls), moved, got, got + lost, len(e.out)))
def check(e, old, fs, calls, put, left):
    """the new image against the old one, from the bytes alone"""
    nw = Elf.__new__(Elf); nw.__dict__.update(e.__dict__); nw.rel = {}
    for q in e.S:
        if q[1] == 4 and e.nm[q[7]] in ('.text', '.cold'):
            for k in range(q[5] // 12):
                a, i = struct.unpack_from('<II', e.b, q[4] + 12 * k)
                if i & 255 == 1: assert a not in nw.rel, 'two relocations at %x' % a; nw.rel[a] = q[4] + 12 * k
    gone = {ld: (pc, w) for ld, pc, w in calls}; ends = {pc: ld for ld, pc, w in calls}; ok = set(put)
    H = lambda b, a: struct.unpack_from('<H', b, e.off(a))[0]
    word = lambda b, rel, t: (struct.unpack_from('<I', b, e.off(t))[0], t in rel)      # (equal words may name it by another symbol)
    for f in fs:
        for i in range(f.z // 2):
            pc = f.v + 2 * i; o, n = f.c[i], H(e.b, pc)
            if not f.seen[i]:
                assert o == n or pc & ~3 in ok, 'data changed at %x' % pc
                continue
            if pc in gone: assert n == NOP; continue
            if pc in ends:
                d = (n & 0xFFF) - ((n & 0x800) << 1); assert pc + 4 + 2 * d == word(old, e.rel, f.L[ends[pc]])[0] and n >> 12 == (0xB if o & 0xFF == 0x0B else 0xA), 'call at %x' % pc
                continue
            if pc in f.L:
                t = (pc & ~3) + 4 + 4 * (n & 255); assert o >> 8 == n >> 8 and t not in left and word(old, e.rel, f.L[pc]) == word(e.b, nw.rel, t), 'load at %x' % pc
            else:
                assert o == n, 'code changed at %x' % pc
            if n >> 12 == 9: t = e.off(pc + 4 + 2 * (n & 255)); assert old[t:t + 2] == e.b[t:t + 2], 'mov.w word of %x' % pc
    may = {t for f in fs for t in f.move + f.free}; put = {t for t in put - may if old[e.off(t):e.off(t) + 4] != e.b[e.off(t):e.off(t) + 4]}      # (an equal word may be read from a fixed one)
    assert not put, 'a word that had to stay: %x' % min(put)
    ch = [k for k in range(0, len(old), 4096) if old[k:k + 4096] != e.b[k:k + 4096]]          # nothing outside code and relocations
    area = sorted([(o, o + z) for v, o, z in e.x] + [(q[4], q[4] + q[5]) for q in e.S if q[1] == 4 and e.nm[q[7]] in ('.text', '.cold')])
    cov = sorted((e.off(f.v), e.off(f.v) + f.z) for f in fs) + [a for a in area if a not in [(o, o + z) for v, o, z in e.x]]; cov.sort(); st = [a for a, _ in cov]
    for k in ch:
        for j in range(k, min(k + 4096, len(old))):
            if old[j] != e.b[j]: p = bisect.bisect_right(st, j) - 1; assert p >= 0 and j < cov[p][1], 'byte %x changed' % j
if __name__ == '__main__': sys.modules['litpack'] = sys.modules['__main__']; main()
