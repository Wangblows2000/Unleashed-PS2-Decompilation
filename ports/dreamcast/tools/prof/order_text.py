#!/usr/bin/env python3
"""Placement order of the resident frame-loop functions and .bss objects for the SH-4's direct-mapped caches (8 KiB
instruction, 16 KiB operand cache).

usage: order_text.py ELF CACHESIM_PREFIX [PREFIX...] [-o src/gametext/text_order.txt] [--seconds N] [--seeds N] [--check]

ELF + PREFIX.trc / PREFIX.dtr of windows of that ELF (Flycast fork branch hw-cachesim, FLYCAST_CACHESIM trace=N;
docs/SH4_PERF.md "Cache simulator"), PREFIX e.g. build-cachesim/dr/cachesim_0. Every resident function the traces execute and every
.bss object they touch is placed (tests/mem/coldsplit.py --textorder makes the linker script from the list): native
functions, then the game objects between the gametext markers, and the .bss objects at the start of .bss. tools/prof/ilayout.cpp
searches the order (simulated annealing on the simulated misses of all windows; .cold code, stacks, heap and PS2
memory stay where they are and take part in the conflicts). --check: no search, costs of the ELF's layout and of the
current order file. A window of another ELF: OTHER_ELF:PREFIX (moved by symbol name, inside a function by instruction). Regenerate after a merge that changes many hot functions.
"""
import argparse, atexit, collections, os, re, shutil, struct, subprocess, sys, tempfile
import bisect
SLACK = 12                      # one free line behind every 12th item: a function that grew by a line shifts only its neighbours
COVER = (0.97, 0.97, 0.99)      # native, game, .bss
DCOVER = 0.998                  # .data / .rodata
# functions without a .text.NAME section of their own (libgcc / libsupc++ and assembler sources): the linker script cannot place
# them, and one listed name that places nothing shifts every item behind it
FIXED = re.compile(r'__(?!wrap_|ctzsi2)\w*(si|di)[234]\w*$|__udiv_qrnnd_16$|_Znwj$|_ZdlPv$|__wrap_memset$|str(cmp|len|cpy)$|mem(cpy|set)$')
# the profiler (PROF=1, the windows' ELF) is in no release: its functions and objects are not listed
PROF = lambda n, st: st == 'dc_prof' or n.startswith('dc_prof') or n == '__wrap_func_00681890'
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.join(HERE, '../..')


def sections(elf):
    r = {}
    for l in subprocess.run(['sh-elf-readelf', '-SW', elf], capture_output=True, text=True).stdout.splitlines():
        p = l.replace('[ ', '[').split()
        if len(p) > 6 and p[0][0] == '[' and p[1][0] == '.' and int(p[3], 16): r[p[1]] = (int(p[3], 16), int(p[3], 16) + int(p[5], 16))
    return r


def symbols(elf):
    """address -> [(size, name, source stem of a local symbol or '')] of functions and objects"""
    at, stem = {}, ''
    for l in subprocess.run(['sh-elf-readelf', '-sW', elf], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) < 8 or not p[0].endswith(':'): continue
        if p[3] == 'FILE': stem = os.path.splitext(os.path.basename(p[7]))[0]; continue
        if p[3] not in ('FUNC', 'OBJECT', 'NOTYPE') or p[6] in ('UND', 'ABS'): continue
        n = p[7][1:] if p[7][0] == '_' else p[7]
        z = int(p[2], 0)
        if z or n in ('dc_gametext_begin', 'dc_gametext_end'): at.setdefault(int(p[1], 16), []).append((z, n, stem if p[4] == 'LOCAL' else ''))
    return at


def norm(w):
    """an instruction without what another block order changes: displacements, the sense of a conditional branch"""
    h = w >> 12
    if h == 8 and w >> 8 & 15 in (9, 11, 13, 15): return w & 0xFD00
    if h in (10, 11): return w & 0xF000
    return w & 0xFF00 if h in (9, 13) or w >> 8 == 0xC7 else w


def follow(o, n):
    """halfword index in the function's old code -> index in its new code (tools/gccplugin/blkpack.cc puts rare blocks last, sources change): equal
    stretches are followed; what has no counterpart goes behind the instruction in front of it"""
    o = [norm(w) for w in o]; n = [norm(w) for w in n]; K = 4; g = {}; r = []; j = -1
    for k in range(len(n) - K + 1): g.setdefault(tuple(n[k:k + K]), []).append(k)
    def run(i, k):
        z = 0
        while i + z < len(o) and k + z < len(n) and z < 64 and o[i + z] == n[k + z]: z += 1
        return z
    for i in range(len(o)):
        if not (j + 1 < len(n) and o[i] == n[j + 1] and (run(i, j + 1) >= K or tuple(o[i:i + K]) not in g)):
            c = g.get(tuple(o[i:i + K]))
            if c: j = max(c, key=lambda k: (run(i, k), -abs(k - i))) - 1
        j = min(j + 1, len(n) - 1); r.append(j)
    return r


def code(elf):
    d = open(elf, 'rb').read(); r = []
    for l in subprocess.run(['sh-elf-readelf', '-SW', elf], capture_output=True, text=True).stdout.splitlines():
        p = l.replace('[ ', '[').split()
        if len(p) > 7 and p[0][0] == '[' and p[2] == 'PROGBITS' and 'X' in p[7]: r.append((int(p[3], 16), int(p[4], 16), int(p[5], 16)))
    def words(a, z):
        for s, o, n in r:
            if s <= a and a + z <= s + n: return struct.unpack_from('<%dH' % (z // 2), d, o + a - s)
    return words


def translate(win, frm, to, td):
    """traces of a window of another ELF, moved to ELF `to` by symbol (same name) and, in a function whose code differs, by instruction (follow)"""
    import numpy as np
    def table(elf):
        r = {(st + '.o:' if st else '') + n: (s, z) for s, v in symbols(elf).items() for z, n, st in v if z}; lo, hi = sections(elf)['.text']
        # assembler functions have no size: up to the next symbol
        g = sorted({(int(p[1], 16), p[7][1:]) for l in subprocess.run(['sh-elf-readelf', '-sW', elf], capture_output=True, text=True).stdout.splitlines()
                    for p in [l.split()] if len(p) > 7 and p[3] == 'NOTYPE' and p[4] == 'GLOBAL' and p[2] == '0' and lo <= int(p[1], 16) < hi and p[7][:4] == '_dc_'})
        q = sorted({s for s, _ in r.values()} | {s for s, _ in g}); have = {s for s, _ in r.values()}
        for s, n in g:
            i = bisect.bisect_right(q, s)
            if s not in have and i < len(q): r[n] = (s, q[i] - s)
        return r
    a, b = table(frm), table(to); a = sorted((s, z, n) for n, (s, z) in a.items())
    A = np.array([x[0] for x in a], np.int64); Z = np.array([x[1] for x in a], np.int64)
    D = np.array([b.get(x[2], (x[0], x[1]))[0] for x in a], np.int64); L = np.array([b.get(x[2], (x[0], x[1]))[1] for x in a], np.int64)
    old, new = code(frm), code(to); ways = {}
    def way(c):       # None: the same code, the offset stays
        if c not in ways:
            p, q = (old(int(A[c]), int(Z[c])), new(int(D[c]), int(L[c]))) if a[c][2] in b else (None, None)
            ways[c] = follow(p, q) if p and q and [norm(w) for w in p] != [norm(w) for w in q] else None
        return ways[c]
    out = os.path.join(td, re.sub(r'\W', '_', win))
    for e in ('.trc', '.dtr'):
        if not os.path.exists(win + e): continue
        d = np.fromfile(win + e, np.uint32); d = d[:len(d) & ~1] if e == '.trc' else d
        x = (d[0::2] if e == '.trc' else d & ~np.uint32(1)).astype(np.int64)
        i = np.searchsorted(A, x, 'right') - 1; off = x - A[i]; ok = (i >= 0) & (off < Z[i])
        y = (np.where(ok, D[i] + np.minimum(off, np.maximum(L[i] - 4, 0)), x) & ~1).astype(np.uint32)
        if e == '.dtr':
            u, f, w = np.unique(x, return_index=True, return_inverse=True); v = y[f].copy()      # a function's own constants
            for k, c in enumerate(np.searchsorted(A, u, 'right') - 1):
                m = way(int(c)) if c >= 0 and u[k] < A[c] + Z[c] else None
                if m: v[k] = D[c] + 2 * m[min(int(u[k] - A[c]) // 2, len(m) - 1)]
            d = v[w.reshape(-1)] | (d & 1)
        else:
            u, f, w = np.unique(d[0::2].astype(np.uint64) << np.uint64(32) | d[1::2], return_index=True, return_inverse=True); w = w.reshape(-1); parts = []
            fy = y[f]
            for k, q in enumerate(u.tolist()):
                s, n = q >> 32, q & 0xFFFFFFFF; c = int(np.searchsorted(A, s, 'right')) - 1; m = way(c) if c >= 0 and s < A[c] + Z[c] else None
                if not m: parts.append((int(fy[k]), n)); continue
                h = (s - int(A[c])) // 2; t = []
                for z in range(h, h + n // 2):
                    h = m[z] if z < len(m) else m[-1] + 1
                    if t and h == t[-1][0] + t[-1][1]: t[-1][1] += 1
                    elif not t or not t[-1][0] <= h < t[-1][0] + t[-1][1]: t.append([h, 1])
                parts.append(tuple(v for h, l in t for v in (int(D[c]) + 2 * h, 2 * l)))
            ln = np.array([len(t) for t in parts], np.int64); st = np.concatenate(([0], np.cumsum(ln)[:-1])); fl = np.array([v for t in parts for v in t], np.uint32)
            c = ln[w]; e0 = np.cumsum(c) - c; d = fl[np.repeat(st[w] - e0, c) + np.arange(int(c.sum()))]
        d.tofile(out + e)
    return out


def sized(secs_f):
    """names (NAME, FILE.o:NAME) -> section size of the native functions with a .text.NAME section in tools/place.py secs: anything else is a cold game function or
    has no section of its own, coldsplit.py knows no size for it and it is not listed"""
    r = {}
    for l in open(secs_f):
        o, x, z = l[4 if l.startswith('lib:') else 0:].split('\t')[:3]
        if x.startswith('.text.'): r[o + ':' + x[6:]] = int(z, 16); r[x[6:]] = 0 if x[6:] in r else int(z, 16)      # NAME in two objects: unknown
    return r


def fill(order, elf, only=None, known=()):
    """"+NAME" lines: small native functions that are not listed, into the alignment gaps behind the native items"""
    lines = [l for l in open(order).read().splitlines() if l[:1] != '+' or l[:5] == '+bss:']; at = symbols(elf); lo, hi = sections(elf)['.text']
    key = lambda n, st: (st + '.o:' if st else '') + n
    gb = next(s for s, v in at.items() if any(n == 'dc_gametext_begin' for _, n, _ in v)); ge = next(s for s, v in at.items() if any(n == 'dc_gametext_end' for _, n, _ in v))
    size = {}; small = {}; listed = {l.split()[0] for l in lines if l.strip()}
    for s, v in at.items():
        if not lo + 0xE0 <= s < hi or gb <= s < ge: continue
        for z, n, st in v: size[key(n, st)] = z
        z, n, st = max(v)
        if 0 < z <= 28 and (only is not None or len(v) == 1 and s & 15) and key(n, st) not in listed and not FIXED.match(n) and not PROF(n, st) and key(n, st) in known and (only is None or key(n, st) in only): small.setdefault((z + 3) & ~3, []).append(key(n, st))
    out = []; used = 0
    for l in lines:
        out.append(l); n = l.split()[0] if l.strip() and l[0] != '#' else ''
        if n not in size: continue
        gap = -size[n] % 32 & ~3
        while True:
            k = max((k for k, v in small.items() if v and k <= gap), default=0)
            if not k: break
            out.append('+' + small[k].pop()); gap -= k; used += k
    open(order, 'w').write('\n'.join(out) + '\n'); print('order_text: %d bytes of small functions in the alignment gaps' % used, flush=True)


# ---- .data / .rodata objects ("data:" lines, .hotdata right below .bss; "@" = operand cache index) ----
DMAX = 0x2100                   # a larger table (sound program, entry table) fills the cache anyway
DATA = ('.data.', '.rodata.', '.data.rel.ro.local.', '.data.rel.ro.'); BSS = ('.bss.',)
VIRT = 0x90000000               # the traces' references to the placed data are moved here, packs in one piece


def data_packs(at, rng, pre, zmax, cover, secs_f, wins):
    """the objects in the address ranges rng to place: packs of (address, size, name, object, alignment, section prefix), the hottest first;
    what is smaller than a line shares lines, by file"""
    import numpy as np
    own = {tuple(l[4 if l.startswith('lib:') else 0:].split('\t')[:2]) for l in open(secs_f)}
    lay = {}
    for l in open(secs_f): o, x, z, al = l[4 if l.startswith('lib:') else 0:].split('\t'); lay[o, x] = (int(z, 16), int(al))
    objs = []
    for s, v in at.items():
        if not any(lo <= s < hi for lo, hi in rng): continue
        z, n, st = max(v)
        if PROF(n, st): continue
        c = [(o, p) for p in pre for o in ([st + '.o'] if st else []) if (o, p + n) in own] or [(o, x[:-len(n)]) for o, x in own if x.endswith('.' + n) and x[:-len(n)] in pre and not st]
        if len(c) == 1 and z <= zmax: objs.append((s, max(z, lay[c[0][0], c[0][1] + n][0]), n, c[0][0], lay[c[0][0], c[0][1] + n][1], 'bss:' if pre == BSS else 'data:'))
    if not objs: return []
    objs.sort(); A = np.array([o[0] for o in objs]); Z = np.array([o[1] for o in objs]); refs = np.zeros(len(objs), np.int64)
    for w in wins:
        x = np.fromfile(w + '.dtr', np.uint32).astype(np.int64) & ~3; i = np.searchsorted(A, x, 'right') - 1
        refs += np.bincount(i[(i >= 0) & (x < A[i] + Z[i])], minlength=len(objs))
    hot = sorted((k for k in range(len(objs)) if refs[k]), key=lambda k: -refs[k]); tot = refs.sum(); c = 0; keep = []
    for k in hot:
        if c >= tot * cover: break
        c += refs[k]; keep.append(k)
    byfile = collections.Counter()
    for k in keep: byfile[objs[k][3]] += refs[k]
    big = [[objs[k]] for k in keep if objs[k][1] >= 32]; lines = []
    for k in sorted((k for k in keep if objs[k][1] < 32), key=lambda k: (-byfile[objs[k][3]], objs[k][3], -refs[k])):
        for l in lines:
            p = -(-sum_(l) // objs[k][4]) * objs[k][4]
            if p + objs[k][1] <= 32: l.append(objs[k]); break
        else: lines.append([objs[k]])
    return big + lines


def sum_(pack):
    x = 0
    for o in pack: x = -(-x // o[4]) * o[4] + o[1]
    return x


def room(pack): return (sum_(pack) + 31 & ~31) + (32 if pack[0][1] >= 0x80 else 0)      # a free line behind the large ones


def data_move(packs, wins, td, scratch=False):
    """copies of the windows with the references to the packs' objects moved to VIRT; -> windows, [old address of each pack]"""
    import numpy as np
    t = []; v = VIRT; olds = []
    for p in packs:
        x = 0; olds.append(v)
        for a, z, n, o, al, _ in p: x = -(-x // al) * al; t.append((a, z, v + x)); x += z
        v += (x + 63) & ~31
    t.sort(); A, Z, D = (np.array([y[k] for y in t], np.int64) for k in range(3)); out = []
    for w in wins:
        d = np.fromfile(w + '.dtr', np.uint32).astype(np.int64); x = d & ~3; i = np.searchsorted(A, x, 'right') - 1; ok = (i >= 0) & (x < A[i] + Z[i])
        q = os.path.join(td, 'v_' + re.sub(r'\W', '_', w)); np.where(ok, d - A[i] + D[i], d).astype(np.uint32).tofile(q + '.dtr'); os.path.exists(q + '.trc') or os.symlink(os.path.abspath(w + '.trc'), q + '.trc'); out.append(q)
        if scratch: os.remove(w + '.dtr')
    return out, olds


def data_file(order, at):
    """packs and offsets of the order file's "data:" lines and of its "bss:" lines of variables smaller than a line"""
    by = {}
    for s, v in at.items():
        for z, n, st in v: by.setdefault(n, []).append((s, z, st))
    packs, off = [], []
    for l in open(order):
        l = l.split('#')[0].strip()
        pre = next((p for p in ('data:', 'bss:') if l.lstrip('+').startswith(p)), None)
        if not pre: continue
        o, _, n = l.lstrip('+')[len(pre):].split()[0].rpartition('.o:'); m = re.match(r'(.+)\.\d+$', n)
        c = [(s, z) for s, z, st in by.get(n, []) if not st or st == o] or [(s, z) for k, v in by.items() if m and re.match(re.escape(m.group(1)) + r'\.\d+$', k) for s, z, st in v if st == o]
        if pre == 'bss:' and l[0] != '+' and (len(c) != 1 or c[0][1] >= 32): continue
        if len(c) != 1: print('order_text: %s: %d objects in the ELF' % (l, len(c))); continue
        x = (c[0][0], c[0][1], n, o + '.o', min(4, c[0][0] & -c[0][0]), pre)
        if l[0] == '+': packs[-1].append(x)
        else: packs.append([x]); off.append(int(l.split('@')[1], 16))
    return packs, off


def data_name(o): return '%s%s:%s' % (o[5], o[3], o[2])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('elf'); ap.add_argument('win', nargs='+'); ap.add_argument('-o', default=os.path.join(PORT, 'src/gametext/text_order.txt'))
    ap.add_argument('--seconds', type=int, default=120); ap.add_argument('--seeds', type=int, default=3); ap.add_argument('--check', action='store_true')
    ap.add_argument('--sample', type=int, default=3, help='search on every N-th slice of the traces (the result is checked on all of them)')
    ap.add_argument('--keep', action='store_true', help='ELF was linked with the order file: rearrange the same items, so that the unlisted functions stay where the traces saw them')
    ap.add_argument('--sections', default=os.path.join(PORT, 'build/native_secs.txt'), help='tools/place.py secs of the ELF\'s build')
    ap.add_argument('--scratch', action='store_true', help='the windows are temporary: each .dtr is deleted once read, no check at the end (half the space)')
    ap.add_argument('--start', help='an earlier batch\'s result: the search starts from its order and only repairs it (new items behind the list), so a tenth of the time does')
    ap.add_argument('--data', action='store_true', help='search the .data / .rodata objects only: everything else stays where the ELF has it, only the "data:" lines are written')
    a = ap.parse_args()
    tw = tempfile.mkdtemp(prefix="order_text"); atexit.register(shutil.rmtree, tw, True); spec = a.win
    a.win = [translate(w.split(':', 1)[1], w.split(':', 1)[0], a.elf, tw) if ':' in w else w for w in a.win]
    at = symbols(a.elf); sec = sections(a.elf); lo, hi = sec['.text']; blo, bhi = sec['.bss']; plo, phi = sec.get('.holebss', (blo, blo))     # .holebss: unlisted .bss objects in front of .hotdata (coldsplit.py)
    isb = lambda s: blo <= s < bhi or plo <= s < phi
    if a.check or a.keep: packs, doff = data_file(a.o, at)
    else:
        for k in range(20):                                                    # as many as the operand cache holds
            packs = data_packs(at, [sec[x] for x in ('.rodata', '.data', '.hotdata') if x in sec], DATA, DMAX, DCOVER - 0.002 * k, a.sections, a.win); doff = None
            if sum(room(p) for p in packs) <= 0x4000: break
        if not a.data: packs += data_packs(at, [(blo, bhi), (plo, phi)], BSS, 31, COVER[2], a.sections, a.win)      # variables smaller than a line
    dold = []
    if packs: a.win, dold = data_move(packs, a.win, tw, a.scratch)
    small = {data_name(p[0]): (p, dold[i], doff and doff[i]) for i, p in enumerate(packs) if p[0][5] == 'bss:'}      # a pack of small .bss variables is one unit of that group
    if doff: doff = [o for o, p in zip(doff, packs) if p[0][5] == 'data:']
    dold = [o for o, p in zip(dold, packs) if p[0][5] == 'data:']; packs = [p for p in packs if p[0][5] == 'data:']
    gb = next(s for s, v in at.items() if any(n == 'dc_gametext_begin' for _, n, _ in v)); ge = next(s for s, v in at.items() if any(n == 'dc_gametext_end' for _, n, _ in v))
    starts = sorted(s for s in at if lo <= s < hi or isb(s))
    count = collections.Counter()
    for w in a.win:
        d = open(w + '.trc', 'rb').read(); c = collections.Counter()
        for s, n in struct.iter_unpack('<II', d[:len(d) & ~7]): c[s] += n // 2
        if os.path.exists(w + '.dtr'):
            d = open(w + '.dtr', 'rb').read()
            for s, in struct.iter_unpack('<I', d[:len(d) & ~3]):
                if isb(s): c[s & ~3] += 1
        count += c
    ex = collections.Counter()
    for s, n in count.items():
        i = bisect.bisect_right(starts, s) - 1
        if i >= 0 and s < starts[i] + max(z for z, _, _ in at[starts[i]]): ex[starts[i]] += n
    at0 = {}; units = []; known = sized(a.sections); cold = []; bal = collections.defaultdict(list)
    for l in open(a.sections):
        o, x, _, al = l[4 if l.startswith('lib:') else 0:].split('\t')
        if x.startswith('.bss.'): bal[o, x[5:]].append(int(al)); bal[None, x[5:]].append(int(al))
    def whole(s, z):
        """a game object from its first byte: static functions in front of the listed one and behind it are placed with it"""
        i = bisect.bisect_left(starts, s); j = i; e = s + z
        loc = lambda k: gb < starts[k] < ge and max(at[starts[k]])[2] and max(at[starts[k]])[0]
        while i > 0 and loc(i - 1) and starts[i] - starts[i - 1] - loc(i - 1) < 4: i -= 1
        while j + 1 < len(starts) and loc(j + 1) and starts[j + 1] - e < 4: j += 1; e = starts[j] + loc(j)
        # static functions between two objects belong to the one behind them (GCC writes a helper before its caller)
        return starts[i], (s + z if j > i and j + 1 < len(starts) and starts[j + 1] - e < 4 else e) - starts[i]
    for s in ex:
        z, n, st = max(at[s], key=lambda t: (t[0], bool(re.match(r'func_|__wrap_', t[1])), t[1]))
        g = 2 if isb(s) else 1 if gb <= s < ge else 0
        if g == 1 and st: continue                                             # placed with its object
        name = {0: '', 1: '', 2: 'bss:'}[g] + (st + '.o:' if st and g != 1 else '') + n
        if g == 0 and FIXED.match(n) or PROF(n, st): continue
        if g == 0 and name not in known: cold.append((ex[s], name)); continue
        if g == 2 and (z >= 32 and not any(al <= 32 for al in bal.get((st + '.o' if st else None, n), ()))): continue      # no section of its own, or one that needs more than a line's alignment (a slot is one line's)
        if g == 0: z = max(z, known[name])                                     # a section may hold more than its function (two soft doubles: 264, 160)
        if g != 2 or 32 <= z and n != 'text_page_data' and n[:3] != 'spr': units.append((*(whole(s, z) if g == 1 else (s, z)), name, g)); at0[units[-1][0]] = s      # small .bss variables stay packed with their object's others
    if cold and not a.check: print('order_text: %d functions without a size (cold game functions) not listed, %.2f %% of the references: %s' % (len(cold), 100 * sum(c for c, _ in cold) / sum(ex.values()), ' '.join(n for _, n in sorted(cold, reverse=True)[:12])))
    units.sort(key=lambda u: (u[3], -ex[at0[u[0]]] / u[1]))
    # every placed item costs ~16 bytes of alignment: only those behind COVER of their group's references
    keep = []
    for k in (0, 1, 2):
        us = sorted((u for u in units if u[3] == k), key=lambda u: -ex[at0[u[0]]]); tot = sum(ex[at0[u[0]]] for u in us); c = 0
        for u in us:
            if c >= tot * COVER[k]: break
            c += ex[at0[u[0]]]; keep.append(u)
    keep = {u[0] for u in keep}
    units = [u for u in units if u[0] in keep]
    if a.check or a.keep:                                                    # the items of the order file at their offsets
        off = {l.split()[0]: int(l.split('@')[1], 16) for l in open(a.o) if ' @' in l and l[0] not in '#+'}
        units = sorted((*(whole(s, max(z for z, _, _ in v)) if gb <= s < ge else (s, max(z for z, _, _ in v))), nm, 2 if isb(s) else 1 if gb <= s < ge else 0) for s, v in at.items() if lo <= s < hi or isb(s)
                       for nm in [next((k for k in (p + (st + '.o:' if st else '') + n for _, n, st in v for p in (('bss:',) if isb(s) else ('',))) if k in off), None)] if nm)
        units = [u for u in units if u[2] not in small] + [(o, sum_(p), n, 2) for n, (p, o, _) in small.items()]; units.sort(key=lambda u: (u[3], off[u[2]]))
    else: units += [(o, sum_(p), n, 2) for n, (p, o, _) in small.items()]
    if a.start and not (a.check or a.keep):
        old = {}
        for l in open(a.start):
            if l[0] not in '#+' and ' @' in l and not l.startswith('data:'): old[l.split()[0]] = int(l.split('@')[1], 16)
        fresh = [u[2] for u in units if u[2] not in old]; units.sort(key=lambda u: (u[3], old.get(u[2], 1 << 40)))      # stable: the new ones stay in order of use
        print('order_text: start from %s: %d of %d items, new: %s' % (a.start, len(units) - len(fresh), len(units), ' '.join(fresh[:20])))
    if a.data: units = []
    r = []; x = lo + 0x100; g = 0                      # behind the startup object (0xE0 bytes)
    for i, (s, sz, n, k) in enumerate(units):
        if k != g: x = blo + 0x5000 if k == 2 else ((x + 31) & ~31) + 0x20; g = k   # 0x20: the marker object dc_gametext_begin; 0x5000: coldsplit.py's page-aligned objects
        if a.check or a.keep: x = off[n] + (blo if k == 2 else lo)
        x = (x + 31) & ~31; slack = i % SLACK == 0 if not a.keep else (off[units[i + 1][2]] - off[n] - sz) // 32 if i + 1 < len(units) and units[i + 1][3] == k else 0; r.append('%x %x %x %s %d %d' % (s, sz, x, n, k, slack)); x += sz + 32 * slack
    if packs:
        need = [room(p) for p in packs]; x = 0x4000 - sum(need)     # a free line behind the large ones
        if x < 0: sys.exit('order_text: %d bytes of data objects, more than the operand cache' % sum(need))
        for i, p in enumerate(packs):
            sl = need[i] // 32 - (sum_(p) + 31) // 32; r.append('%x %x %x %d 3 %d' % (dold[i], sum_(p), 0x8c000000 + (doff[i] if doff else x), i, sl)); x += need[i]
    td = tempfile.mkdtemp(prefix="ilayout"); atexit.register(shutil.rmtree, td, True); tool = os.path.join(td, 'ilayout'); uf = os.path.join(td, 'units'); open(uf, 'w').write('\n'.join(r) + '\n')
    subprocess.run(['g++', '-O3', '-march=native', '-o', tool, os.path.join(HERE, 'ilayout.cpp')], check=True)
    print('order_text: %d units; bytes: native %d, game %d, .bss %d, data %d in %d packs' % ((len(units) + len(packs),) + tuple(sum(u[1] for u in units if u[3] == k) for k in (0, 1, 2)) + (sum(map(sum_, packs)), len(packs))), flush=True)
    tr = [w + e for w in a.win for e in ('.trc', '.dtr')]
    if a.check: sys.exit(subprocess.run([tool, uf, '0', '1'] + tr, stdout=subprocess.DEVNULL).returncode)
    was = [l.strip()[1:] for l in open(a.o) if l[0] == '+'] if a.keep else None      # --keep: the same small functions in the gaps too
    env = dict(os.environ, ILAYOUT_SAMPLE=str(a.sample), **({'ILAYOUT_WARM': '1'} if a.start else {}))
    ps = [subprocess.Popen(['nice', '-n', '10', tool, uf, str(a.seconds), str(k + 1)] + tr, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, env=env) for k in range(a.seeds)]
    best = None
    for p in ps:
        out, err = p.communicate(); sys.stderr.write(err); m = float(re.search(r'cost \S+ -> (\d+)', err.split('seed')[1]).group(1))
        if best is None or m < best[0]: best = (m, out)
    was_f = [l for l in open(a.o).read().splitlines() if not l.lstrip('+').startswith('data:')] if a.data else []
    with open(a.o, 'w') as f:
        if a.data: f.write('\n'.join(was_f) + '\n')
        else: f.write('# Written by tools/prof/order_text.py: hot resident functions, .bss and .data / .rodata objects in cache placement order (read by\n'
                '# tests/mem/coldsplit.py --textorder). FILE.o:NAME = a static of that object, @ = offset in the section (data: operand cache index),\n'
                '# always kept: what outgrows its slot goes behind the list. + = small one that fills the gap in front of the next item. Regenerate: docs/SH4_PERF.md "Cache simulator".\n')
        dl = {}
        for l in best[1].splitlines():
            k, n, x = l.split()
            if k == '3': dl[int(n)] = int(x, 16) - 0x8c000000
            else: f.write('%s @%x\n' % (n, int(x, 16) - (blo if k == '2' else lo)) + ''.join('+%s\n' % data_name(o) for o in (small[n][0][1:] if n in small else [])))
    if not a.data: fill(a.o, a.elf, was, known)
    with open(a.o, 'a') as f:
        for i in sorted(dl, key=lambda i: dl[i]): f.write('%s @%x\n' % (data_name(packs[i][0]), dl[i]) + ''.join('+%s\n' % data_name(o) for o in packs[i][1:]))
    print('order_text: %s written; all windows, all slices:' % a.o, flush=True)
    if not a.scratch: subprocess.run([sys.executable, os.path.abspath(__file__), a.elf] + spec + ['-o', a.o, '--check', '--sections', a.sections])   # (--data: also against the file's functions, which the ELF may have elsewhere)


if __name__ == '__main__':
    main()
