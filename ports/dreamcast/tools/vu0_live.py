#!/usr/bin/env python3
"""Does any game function read a VU0 vector register (vf1-vf31, ACC) that it has not written itself? Static check over SLUS_218.46 and
the code overlays (orig/PS2ROOT/BIN): natives of VU0 macro functions may leave the register file untouched only if nobody does.
usage: vu0_live.py   (exit 1: a function reads what its caller or a callee left; each is listed with the registers and fields)

Per function (a decomp unit's name or a call's target, in an overlay also the word after a return): forward flow over its branches, state = the fields surely written since the
entry or the last call; a call or an unknown jump empties it, code no branch reaches starts empty. So every doubt is listed, none is hidden."""
import glob, os, re, struct, sys
REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
ACC = 32
TEXT_END = 0x006FF000   # SLUS: data from here
LIST = '-v' in sys.argv      # -v: every such read
def fields(d): return [k for k in range(4) if d >> (3 - k) & 1]          # dest mask bit 3 = x
def op(w):
    """-> (reads, writes) as sets of (register, field), or None: no VU0 vector register"""
    o = w >> 26
    ft, fs, fd = w >> 16 & 31, w >> 11 & 31, w >> 6 & 31
    al = range(4)
    if o == 0x36: return set(), {(ft, k) for k in al}                     # lqc2
    if o == 0x3E: return {(ft, k) for k in al}, set()                     # sqc2
    if o != 0x12: return None
    if not w >> 25 & 1:
        rs = w >> 21 & 31
        if rs == 1: return {(fs, k) for k in al}, set()                   # qmfc2
        if rs == 5: return set(), {(fs, k) for k in al}                   # qmtc2
        return None
    D = fields(w >> 21 & 15); f = w & 63; R = lambda r, F: {(r, k) for k in F}
    if f < 0x3C:
        if f >= 0x38: return R(-1, [0]), set()                            # vcallms: a micro program, listed always
        if f >= 0x30: return None
        r = R(fs, D); acc = R(ACC, D)
        if f < 0x1C:
            r |= R(ft, [f & 3])
            if 0x08 <= f < 0x10: r |= acc
        elif f < 0x28:
            if f in (0x21, 0x23, 0x25, 0x27): r |= acc
        elif f == 0x2E: r = R(fs, [0, 1, 2]) | R(ft, [0, 1, 2]) | R(ACC, [0, 1, 2]); D = [0, 1, 2]
        else:
            r |= R(ft, D)
            if f in (0x29, 0x2D): r |= acc
        return r, R(fd, D)
    s = (w >> 6 & 31) << 2 | w & 3
    if s < 0x10 or 0x18 <= s < 0x1C:
        r = R(fs, D) | R(ft, [s & 3])
        if 0x08 <= s < 0x10: r |= R(ACC, D)
        return r, R(ACC, D)
    if s < 0x18 or s in (0x1D, 0x30): return R(fs, D), R(ft, D)           # vitof / vftoi / vabs / vmove
    if s == 0x1F: return R(fs, [0, 1, 2]) | R(ft, [3]), set()             # vclipw
    if s in (0x1C, 0x1E) or 0x20 <= s < 0x28: return R(fs, D) | (R(ACC, D) if s in (0x21, 0x23, 0x25, 0x27) else set()), R(ACC, D)
    if s in (0x28, 0x29, 0x2A, 0x2C, 0x2D): return R(fs, D) | R(ft, D) | (R(ACC, D) if s in (0x29, 0x2D) else set()), R(ACC, D)
    if s == 0x2E: return R(fs, [0, 1, 2]) | R(ft, [0, 1, 2]), R(ACC, [0, 1, 2])
    if s == 0x31: return R(fs, [(k + 1) & 3 for k in D]), R(ft, D)        # vmr32
    if s in (0x34, 0x36, 0x3D, 0x40, 0x41): return set(), R(ft, D)        # vlqi vlqd vmfir vrnext vrget
    if s in (0x35, 0x37): return R(fs, D), set()                          # vsqi vsqd
    fsf, ftf = w >> 21 & 3, w >> 23 & 3
    if s == 0x38 or s == 0x3A: return R(fs, [fsf]) | R(ft, [ftf]), set()
    if s == 0x39: return R(ft, [ftf]), set()
    if s in (0x3C, 0x42, 0x43): return R(fs, [fsf]), set()
    return None                                                          # vnop vwaitq vilwr viswr
def flow(a):
    """(kind, target) of the word at address a: '' none, 'b' branch, 'l' likely, 'j' jump in place, 'c' call, 'r' jr"""
    w = W[a]; o = w >> 26
    rel = a + 4 + (((w & 0xFFFF) ^ 0x8000) - 0x8000) * 4
    if o == 0:
        f = w & 63
        return ('r', 0) if f == 8 else ('c', 0) if f == 9 else ('', 0)
    if o == 1:
        r = w >> 16 & 31
        return ('c', 0) if r in (16, 17, 18, 19) else ('l' if r & 2 else 'b', rel) if r in (0, 1, 2, 3) else ('', 0)
    if o == 2: return 'j', (a & 0xF0000000) | (w & 0x3FFFFFF) << 2
    if o == 3: return 'c', 0
    if o == 4 and w >> 16 & 0x3FF == 0: return 'u', rel                   # b
    if 4 <= o <= 7: return 'b', rel
    if 20 <= o <= 23: return 'l', rel
    if o in (17, 18) and w >> 21 & 31 == 8: return ('l' if w >> 17 & 1 else 'b'), rel
    return '', 0
def func(lo, hi):
    st = {}; bad = {}
    def go(a0, s0):
        todo = [(a0, frozenset(s0))]
        while todo:
            a, s = todo.pop()
            while lo <= a < hi:
                if a in st:
                    n = st[a] & s
                    if n == st[a]: break
                    s = n
                st[a] = s
                def step(b, q):
                    x = op(W[b]) if b in W else None
                    if not x: return q
                    e = {(r, k) for r, k in x[0] if r != 0} - q
                    if e: bad.setdefault(b, set()).update(e)
                    return q | x[1]
                k, t = flow(a); s = frozenset(step(a, s))
                if not k: a += 4; continue
                d = frozenset(step(a + 4, s))
                if k in 'blu' or k == 'j':
                    if lo <= t < hi: todo.append((t, d))
                    if k == 'b': a += 8; s = d; continue
                    if k == 'l': a += 8; continue
                    break
                if k == 'r': break
                a += 8; s = frozenset()                                   # after a call: nothing is known
    go(lo, ())
    for a in range(lo, hi, 4):                                            # not reached (jump tables, tails): as an entry of its own
        if a not in st and a - 4 not in st and op(W[a]): go(a, ())
    return bad
def runs(ws, base, syms):
    end = base + 4 * len(ws); c = {x for x in syms if base <= x < end} | {(w & 0x3FFFFFF) << 2 for w in ws if w >> 26 == 3}
    if not syms: c |= {base} | {base + 4 * i + 8 for i, w in enumerate(ws) if w == 0x03E00008}
    c = sorted(x for x in c if base <= x < end)
    return [(a, b) for a, b in zip(c, c[1:] + [end])]
N = 'xyzw'; hits = total = 0
S = {}
for p in glob.glob(os.path.join(REPO, 'src', '**', '*.cpp'), recursive=True):
    m = re.search(r'_([0-9A-F]{8})\.cpp$', p)
    if m: S[int(m[1], 16)] = os.path.basename(p)[:-13]
d = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
ph, n = struct.unpack_from('<I', d, 28)[0], struct.unpack_from('<H', d, 44)[0]
mods = []
for i in range(n):
    t, off, va, _, fs, _, fl, _ = struct.unpack_from('<8I', d, ph + 32 * i)
    if t == 1 and fs: mods.append(('SLUS', va, struct.unpack_from('<%dI' % ((TEXT_END - va) // 4), d, off), S))
for p in sorted(glob.glob(os.path.join(REPO, 'orig', 'PS2ROOT', '**', '*'), recursive=True)):
    if not os.path.isfile(p) or os.path.getsize(p) > 32 << 20: continue
    with open(p, 'rb') as f:
        if f.read(4) != b'MWo3': continue
        b = f.read(28); va = struct.unpack_from('<I', b, 4)[0]; q = f.read(); sz = struct.unpack_from('<I', b, 8)[0]; mods.append((os.path.basename(p), va, struct.unpack('<%dI' % (sz // 4), q[32:32 + (sz & ~3)]), {}))   # its code; data follow
for name, base, ws, syms in mods:
    W = {base + 4 * i: w for i, w in enumerate(ws)}
    k = 0
    for lo, hi in runs(ws, base, syms):
        if not any(v >> 26 in (0x12, 0x36, 0x3E) and op(v) for v in ws[(lo - base) // 4:(hi - base) // 4]): continue
        k += 1; bad = func(lo, hi)
        if bad:
            hits += 1; r = {}
            for e in bad.values():
                for x, f in e: r.setdefault(x, set()).add(f)
            if LIST:
                for a, e in sorted(bad.items()): print('    %08X %08X' % (a, W[a]), ' '.join('%s%d.%s' % ('vf' if x >= 0 else 'micro', x, N[f]) for x, f in sorted(e)))
            print('%s %08X %s first %08X:' % (name, lo, syms.get(lo, ''), min(bad)), ' '.join('%s.%s' % ('micro' if x < 0 else 'ACC' if x == ACC else 'vf%d' % x, ''.join(N[f] for f in sorted(v))) for x, v in sorted(r.items())))
    print('%s: base %08X, %d words, %d functions with VU0 vector code' % (name, base, len(ws), k)); total += k
print('%d functions, %d read a register they have not written' % (total, hits)); sys.exit(hits != 0)
