"""Calls to very small functions (tools/litpack.py, first step). Works on elf_lit's functions, in place, no size or address changes.
- A callee that only passes the call on: the literal names the real target, when all loads of that word are calls.
- A callee of one or two instructions: `mov.l lit,Rn / ... / jsr @Rn / slot` has room for them: the slot's instruction, then the callee's. A callee that starts with
  a constant (mov.l / mov.w lit,Rk) takes over the load and its pool word. For jmp the rts comes along.
- Not pasted: a native callee that both loads and stores memory, into game text (step).
Nothing between the load and the call changes but its place (one up when all three places are needed)."""
import struct
from elf_lit import NOP, cond
RTS = 0x000B
def branch(w): return cond(w) or w >> 12 in (0xA, 0xB) or w & 0xF0FF in (0x400B, 0x402B, 0x0003, 0x0023) or w in (RTS, 0x002B)
def pcrel(w): return w >> 12 in (9, 0xD) or w >> 8 == 0xC7
def plain(w):
    """moves, integer and float arithmetic: no system or control registers, no cache instructions"""
    h = w >> 12; d = w & 15
    if h in (1, 5, 6, 7, 0xE) or h == 2 and d != 3 or h == 3: return True
    if h == 0: return d in (4, 5, 6, 7, 0xC, 0xD, 0xE) or w & 0xF0FF == 0x0029
    if h == 4: return w & 0xFF in (0x00, 0x01, 0x04, 0x05, 0x08, 0x09, 0x10, 0x11, 0x15, 0x18, 0x19, 0x20, 0x21, 0x24, 0x25, 0x28, 0x29) or d in (0xC, 0xD)
    if h == 8: return w >> 8 in (0x80, 0x81, 0x84, 0x85, 0x88)
    if h == 0xC: return w >> 8 in (0xC8, 0xC9, 0xCA, 0xCB)
    return h == 0xF and (d != 0xD or w & 0xFF in (0x0D, 0x1D, 0x2D, 0x3D, 0x4D, 0x5D, 0x8D, 0x9D))
def loads(w):
    h = w >> 12; d = w & 15
    return h == 5 or h in (0, 6) and d in ((0xC, 0xD, 0xE) if h == 0 else (0, 1, 2, 4, 5, 6)) or h == 8 and w >> 8 in (0x84, 0x85) or h == 0xF and d in (6, 8, 9)
def stores(w):
    h = w >> 12; d = w & 15
    return h == 1 or h in (0, 2) and d in ((4, 5, 6) if h == 0 else (0, 1, 2, 4, 5, 6)) or h == 8 and w >> 8 in (0x80, 0x81) or h == 0xF and d in (7, 0xA, 0xB)
def step(e, f, to, b):
    """a native callee that loads and stores memory, called from game text: in there another thread could come between the two"""
    return any(loads(w) for _, w in b) and any(stores(w) for _, w in b) and e.game(f.v) and not e.game(to)
def leaf(f):
    """what the function does until its rts, in order, without nops; None: not that simple"""
    o = []
    for i in range(min(len(f.c) - 1, 6)):
        w = f.c[i]
        if not f.seen[i]: return None
        if w == RTS:
            o.append((i + 1, f.c[i + 1])); o = [x for x in o if x[1] != NOP]
            if len(o) > 3 or any(pcrel(w) for _, w in o[1:]) or o and pcrel(o[0][1]) and o[0][1] >> 8 == 0xC7: return None
            return o if all(pcrel(w) or plain(w) for _, w in o) else None
        if branch(w): return None
        o.append((i, w))
def passes_on(e, f):
    """the function this one only calls (jsr with pr saved, or jmp), 0: none"""
    k = []; n = len(f.c)
    for i in range(n):
        w = f.c[i]
        if not f.seen[i] or w in (NOP, RTS) or w >> 8 in (0xD0, 0xD1, 0xD2, 0xD3): continue
        if w in (0x4F22, 0x4F26): continue                           # sts.l pr,@-r15 / lds.l @r15+,pr
        k.append((i, w))
    if len(k) != 1 or k[0][1] & 0xF0FF not in (0x400B, 0x402B) or len(f.L) != 1: return 0
    (pc, t), = f.L.items(); i, w = k[0]
    s = f.c.count(0x4F22), f.c.count(0x4F26)
    if s != ((1, 1) if w & 0xFF == 0x0B else (0, 0)) or t not in e.rel or f.c[(pc - f.v) // 2] >> 8 & 15 != w >> 8 & 15 or (pc - f.v) // 2 >= i: return 0
    return e.u32(t)
def sites(f):
    """(load, call) pairs in one straight run, the register used by nothing between"""
    from litpack import uses
    c = f.c
    for i, w in enumerate(c):
        if not f.seen[i] or w & 0xF0FF not in (0x400B, 0x402B): continue
        r = w >> 8 & 15; j = i - 1
        if r > 3 or i + 1 >= len(c) or uses(c[i + 1], r) or i in f.lab: continue
        while j >= 0 and f.seen[j] and c[j] >> 8 != 0xD0 | r and not uses(c[j], r) and not branch(c[j]) and j not in f.lab: j -= 1
        if j < 0 or not f.seen[j] or c[j] >> 8 != 0xD0 | r or j and f.seen[j - 1] and branch(c[j - 1]) and c[j - 1] >> 8 not in (0x89, 0x8B): continue
        yield j, i, r
def paste(e, fs):
    """-> (functions changed, calls sent on, callees pasted)"""
    from litpack import uses, spare
    by = {f.v: f for f in fs}; on = {f.v: passes_on(e, f) for f in fs if f.z <= 40}; lv = {f.v: leaf(f) for f in fs}
    old = bytes(e.b); val = lambda t: (struct.unpack_from('<I', old, e.off(t))[0], struct.unpack_from('<II', old, e.rel[t] + 4) if t in e.rel else None)
    changed = {}; sent = pasted = 0
    for f in fs:
        c = list(f.c); n = {}; words = {}
        for pc, t in f.L.items(): n[t] = n.get(t, 0) + 1
        S = [(j, i, r, f.L[f.v + 2 * j]) for j, i, r in sites(f)]; calls = {}
        for s in S: calls[s[3]] = calls.get(s[3], 0) + 1
        gone = {}
        for j, i, r, t in S:
            if t not in e.rel or t in f.fixed or not f.v <= t < f.v + f.z: continue
            a = to = val(t)[0]; last = t; hops = 0
            while on.get(to) and hops < 4:
                last, = by[to].L.values(); to = val(last)[0]; hops += 1
            if to not in by: to = a if a in by else to
            jump = c[i] & 0xFF == 0x2B; b = lv.get(to); slot = [w for w in (c[i + 1],) if w != NOP]
            if b is not None and i + 1 not in f.lab and not step(e, f, to, b) and spare(by, f, i, r, to, jump):
                lit = b[0] if b and pcrel(b[0][1]) else None; b = [w for _, w in b if not lit or w != lit[1] or _ != lit[0]]; g = by[to]
                q = slot + b; ok = True
                if jump:                                             # rts in front of the last one, which must not be what restores pr
                    q = q[:-1] + [RTS] + q[-1:] if q and (b or q[-1] & 0xF0FF not in (0x4026, 0x402A)) else q + [RTS, NOP]
                if lit:
                    k = lit[1] >> 8 & 15; ok = len(q) <= 2 and n[t] == 1 and not any(uses(w, k) for w in c[j + 1:i]) and not any(uses(w, k) for w in slot) and t not in words
                elif len(q) == 3: ok = not any(pcrel(w) for w in c[j + 1:i])
                if ok and len(q) <= 3:
                    if lit:
                        pc = to + 2 * lit[0]
                        if lit[1] >> 12 == 0xD: words[t] = val(g.L[pc])
                        else: x = struct.unpack_from('<H', old, e.off(pc + 4 + 2 * (lit[1] & 255)))[0]; words[t] = ((x ^ 0x8000) - 0x8000 & 0xFFFFFFFF, None)
                        c[j] = 0xD000 | k << 8 | c[j] & 255
                    else:
                        gone[t] = gone.get(t, 0) + 1
                        if len(q) == 3: c[j:i] = c[j + 1:i] + [q.pop(0)]
                        else: c[j] = NOP
                    q = [NOP] * (2 - len(q)) + q if not jump else q + [NOP] * (2 - len(q))
                    c[i:i + 2] = q; pasted += 1; continue
            if hops and to != a and calls[t] == n[t] and t not in words: words[t] = val(last); sent += 1
        for t, k in gone.items():
            if k == n[t]: words[t] = (NOP << 16 | NOP, None)
        if not words and tuple(c) == tuple(f.c): continue
        struct.pack_into('<%dH' % len(c), e.b, e.off(f.v), *[w if f.seen[i] else x for i, (w, x) in enumerate(zip(c, f.c))])
        for t, (x, r) in words.items():
            struct.pack_into('<I', e.b, e.off(t), x)
            if r: struct.pack_into('<II', e.b, e.rel[t] + 4, *r)
            else: struct.pack_into('<II', e.b, e.rel.pop(t) + 4, 0, 0)
        changed[f.v] = 1
    return changed, sent, pasted
