#!/usr/bin/env python3
"""Data-only entry points vs the link closure (docs/ABI_AUDIT.md section 19, tools/audit/patches/pmf_entries.patch).
usage: ~/src/venv/bin/python tools/audit/pmf_census.py [--gamelink FILE] FNPTR_C [BASE]
  FNPTR_C: build/game/fnptr.c of a link (game_funcs: every linked PS2 function, named or func_X)
  BASE: a discovery set WITHOUT the patch's rule (funcaddrs.txt of a pre-patch link; default build/game/funcaddrs.txt):
        the class is every entry point data_entries finds outside it
  --gamelink FILE: a gamelink.py with the patch applied (run as tools/gamelink.py), for data_entries / data_addrs

Class: a function reached only through a data word, placed after a tail call `j` or computed `jr` (so neither the
jal-target, after-`jr ra` nor lui+addiu discovery rule sees it):
  pmf   MW non-virtual pointer-to-member {s32 delta, -1, f} (member thunks `j T`, virtual-call thunks
        `lw t9, 0x1C(a0); lw t9, N(t9); jr t9`, this-adjusting thunks, ordinary members after a tail call)
  table frame-opening (addiu sp, sp, -N) function in a function-pointer table (task tables 0x7C0xxx, Squirrel
        class tables 0x75Axxx, library tables)
Reports per kind: targets, linked, reachable, and REACHABLE-UNLINKED: targets not linked although a linked function
forms an address within the 32 bytes before the data word (the closure's own window) -> a runtime
'computed call to PS2 code ... not linked'. Exit status 1 when any target is reachable and unlinked."""
import os, sys, struct, subprocess, types, bisect, collections
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(PORT))


def load_gamelink(path):
    sys.path.insert(0, os.path.join(PORT, 'tools'))
    if not path:
        import gamelink; return gamelink
    G = types.ModuleType('gamelink'); G.__file__ = os.path.join(PORT, 'tools', 'gamelink.py'); sys.modules['gamelink'] = G
    exec(compile(open(path).read(), G.__file__, 'exec'), G.__dict__)
    return G


def main():
    a = sys.argv[1:]; glp = None
    if a[:1] == ['--gamelink']: glp = a[1]; a = a[2:]
    elfp = a[0]; fap = a[1] if len(a) > 1 else os.path.join(PORT, 'build', 'game', 'funcaddrs.txt')
    G = load_gamelink(glp)
    if not hasattr(G, 'data_entries'): raise SystemExit('pmf_census: gamelink has no data_entries (apply tools/audit/patches/pmf_entries.patch or pass --gamelink)')
    elf = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read(); img = G.psdata_img()
    w32 = lambda x: struct.unpack_from('<I', elf, 0x200 + x - 0xD0000)[0]
    d32 = lambda x: struct.unpack_from('<I', img, x - 0x00600000)[0]
    import re
    tab = open(elfp).read().split('game_funcs[] = {', 1)[1]
    linked = {int(m.group(1), 16) for m in re.finditer(r'\{0x([0-9A-F]{8})u, (\w+)\}', tab)}
    fa = {int(l, 16) for l in open(fap) if l.strip()}
    ents = G.data_entries(img, w32, fa)                          # data-only entry points the base discovery misses
    # data words holding each entry; kind from the word's shape
    refs = collections.defaultdict(list); kind = {}
    n = len(img) // 4; W = struct.unpack_from(f'<{n}I', img)
    for k in range(n):
        v = W[k]
        if v in ents:
            o = 0x00600000 + 4 * k; refs[v].append(o)
            d = W[k - 2] - (1 << 32) if k >= 2 and W[k - 2] & 0x80000000 else (W[k - 2] if k >= 2 else 1)
            if k >= 2 and W[k - 1] == 0xFFFFFFFF and -0x10000 < d < 0x10000 and not d & 3: kind[v] = 'pmf'
            else: kind.setdefault(v, 'table')
    # closure window: linked functions' formed addresses c reach data words in [c, c + 32)
    inv_sorted = sorted(fa | linked); cache = {}; formed = []
    for f in sorted(linked):
        if G.in_code(f): formed += G.data_addrs(elf, inv_sorted, f, cache)
    formed.sort()
    def reached(o):
        k = bisect.bisect_right(formed, o)
        return k > 0 and formed[k - 1] > o - 32
    tot = collections.Counter(); miss = []
    for v in sorted(ents):
        r = any(reached(o) for o in refs[v])
        k = kind[v]
        tot[(k, 'targets')] += 1; tot[(k, 'linked')] += v in linked
        tot[(k, 'reachable')] += r
        if r and v not in linked: tot[(k, 'REACHABLE-UNLINKED')] += 1; miss.append((v, k, refs[v][0]))
    for k in ('pmf', 'table'):
        print(f'{k:5s} ' + '  '.join(f'{c} {tot[(k, c)]}' for c in ('targets', 'linked', 'reachable', 'REACHABLE-UNLINKED')))
    shape = collections.Counter()
    for v in ents:
        f = w32(v)
        shape['j thunk' if f >> 26 == 2 else 'frame' if f >> 16 == 0x27BD else 'virtual-call thunk' if f >> 16 == 0x8C99 else 'other'] += 1
    print('shapes: ' + ', '.join(f'{k} {c}' for k, c in shape.most_common()))
    for v, k, o in miss: print(f'  REACHABLE-UNLINKED {k} func_{v:08X} (data word {o:08X})')
    print(f'pmf_census: {len(ents)} data-only entry points outside the base discovery, {len(miss)} reachable and not linked')
    return 1 if miss else 0


if __name__ == '__main__':
    sys.exit(main())
