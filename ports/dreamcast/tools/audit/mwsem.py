#!/usr/bin/env python3
"""MW-vs-GCC semantics audit (docs/COMPATIBILITY.md "MW semantics" rows; tools/gccplugin/mwret.cc, tools/mips2c.py).

GCC -Os exploits undefined behaviour the MW-compiled original never did. Covered by flags (gamelink DECOMP_FLAGS),
by the mwret plugin (variable shift counts, bool bytes) and by mips2c (polling loads). The two classes that need a
per-function decision are checked here:

  mwsem.py poll [GAME_DIR]     polling loops in the ORIGINAL binary: a backward branch whose loop has no store / call
                               / jump out and whose condition depends only on loads from addresses the loop does not
                               change (waits for an interrupt handler, thread or device). The EE re-reads every
                               iteration; GCC hoists a plain load. Translated units: mips2c.poll_loads() must mark
                               the loop's loads volatile. Decomp-compiled units (no such rewrite): listed, exit 1.
                               GAME_DIR (default build/game) gives units.list (linked units); without it every
                               polling loop is listed.
  mwsem.py uninit [GAME_DIR]   decomp units whose compile reported a DEFINITE read of an uninitialised scalar local
                               (mwret plugin `mwret-uninit:` lines kept in <obj>.uninit by gamelink). MW read the
                               register's leftover value, GCC an undefined one it folds at will: such units belong in
                               src/game/force_bin.txt (`uninit` rows: translated from the binary, original register
                               semantics). Prints `ADDRESS path var(s)`; exit 1 if one is not in force_bin.txt.
                               `maybe` reads (only some paths, PHI) are counted, not flagged.
"""
import os, re, sys, struct, bisect
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(PORT))
sys.path.insert(0, os.path.join(PORT, 'tools'))
SLUS = os.path.join(REPO, 'orig', 'SLUS_218.46'); TEXT_END = 0x6FF1E0
STORE = {0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x39, 0x3D, 0x3E, 0x3F, 0x1F}   # sb sh swl sw sdl sdr swr swc1 sdc1 sq sd sqc2
LOAD = {0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x37, 0x1A, 0x1B, 0x22, 0x26}           # lb lh lw lbu lhu lwu ld ldl ldr lwl lwr
ALU_I = {0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x18, 0x19}               # addi addiu slti sltiu andi ori xori lui daddi daddiu
ALU_R = {0x00, 0x02, 0x03, 0x04, 0x06, 0x07, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x2A, 0x2B, 0x2D, 0x2F,
         0x38, 0x3A, 0x3B, 0x3C, 0x3E, 0x3F, 0x14, 0x16, 0x17}                     # shifts, add/sub/logic, slt, 64-bit forms


def inventory():
    inv = {}
    for l in open(os.path.join(REPO, 'analysis', 'functions', 'inventory.tsv')):
        p = l.rstrip('\n').split('\t')
        if len(p) > 10 and p[1].startswith('0x'): inv[int(p[1], 16)] = (int(p[2]), p[9], p[10])
    return inv


def text_words():
    d = open(SLUS, 'rb').read()
    phoff, = struct.unpack_from('<I', d, 0x1C); phnum, = struct.unpack_from('<H', d, 0x2C)
    seg = [struct.unpack_from('<8I', d, phoff + 32 * i) for i in range(phnum) if struct.unpack_from('<I', d, phoff + 32 * i)[0] == 1][0]
    off, va = seg[1], seg[2]; n = (TEXT_END - va) // 4
    return va, struct.unpack_from(f'<{n}I', d, off)


def poll_sites():
    """-> [(branch address, loop start)] polling loops of the original text (see module doc)."""
    va, w = text_words(); out = []
    def branch(x):   # -> (target, source registers) for a conditional branch, else None
        op = x >> 26; rs = (x >> 21) & 31; rt = (x >> 16) & 31; imm = x & 0xFFFF
        if op in (4, 5, 0x14, 0x15): return imm, {rs, rt} - {0}
        if op in (6, 7, 0x16, 0x17): return imm, {rs} - {0}
        if op == 1 and rt in (0, 1, 2, 3): return imm, {rs} - {0}
        return None
    for i, x in enumerate(w):
        b = branch(x)
        if not b: continue
        imm, bsrc = b; disp = (imm - 0x10000 if imm & 0x8000 else imm)
        j = i + 1 + disp
        if disp >= 0 or i - j > 16 or j < 0 or i + 1 >= len(w): continue
        ok = True; wr = set(); ins = []
        for k in range(j, i + 2):
            y = w[k]; op = y >> 26; rs = (y >> 21) & 31; rt = (y >> 16) & 31; rd = (y >> 11) & 31; fn = y & 63
            if k == i: ins.append(('br', 0, bsrc)); continue
            if not y: continue
            bb = branch(y)
            if bb:
                d2 = bb[0] - 0x10000 if bb[0] & 0x8000 else bb[0]
                if k + 1 + d2 < j or (op in (4, 0x14) and rs == 0 and rt == 0): ok = False; break   # b / beq zero, zero
                continue
            if op in LOAD: ins.append(('ld', rt, {rs})); wr.add(rt)
            elif op in ALU_I: ins.append(('alu', rt, set() if op == 0x0F else {rs})); wr.add(rt)
            elif op == 0 and fn in ALU_R: ins.append(('alu', rd, {rs, rt} if fn not in (0, 2, 3, 0x38, 0x3A, 0x3B, 0x3C, 0x3E, 0x3F) else {rt})); wr.add(rd)
            else: ok = False; break   # store, call, jump, COP / MMI op: not a plain polling loop
        if not ok: continue
        wr.discard(0); carried = {}   # register -> its last write in the loop is a polled load (value read back next time)
        for _ in range(2):
            st = {}; dn = set(); bst = set()   # register -> 'c' loop-constant, 't' from a polled load, 'v' varies
            def rs_(r): return st[r] if r in dn else 'c' if r not in wr else 't' if carried.get(r) else 'v'
            for kind, d, src in ins:
                ss = {rs_(r) for r in src - {0}}
                if kind == 'br': bst = ss; continue   # the branch reads before its delay slot
                v = ('v' if 'v' in ss else 't') if kind == 'ld' else 'v' if 'v' in ss else 't' if 't' in ss else 'c'
                st[d] = v; dn.add(d); carried[d] = kind == 'ld' and v == 't'
        if 't' in bst and 'v' not in bst: out.append((va + 4 * i, va + 4 * j))
    return out


def units(game):
    ul = os.path.join(game, 'units.list')
    if not os.path.exists(ul): return None
    r = {}
    for l in open(ul):
        p = l.rstrip('\n').split('\t')
        if len(p) == 3 and re.fullmatch(r'[0-9A-F]{8}', p[2]): r.setdefault(int(p[2], 16), (p[0], p[1]))
    return r


def cmd_poll(game):
    import mips2c
    inv = inventory(); fa = sorted(inv); U = units(game)
    def fof(a):
        i = bisect.bisect_right(fa, a) - 1
        return fa[i] if i >= 0 and a < fa[i] + inv[fa[i]][0] else None
    bad = 0; seen = set(); nl = 0
    for br, st in poll_sites():
        f = fof(br)
        if f is None or f in seen: continue
        seen.add(f)
        u = U.get(f) if U is not None else None
        if U is None: print(f'{f:08X} {inv[f][1] or inv[f][2]} branch {br:08X} (no units.list: link state unknown)'); continue
        if u is None: continue   # not linked
        nl += 1
        path = u[0] if u else inv[f][1]
        tr = '/bin2asm/' in path or '/src/asm/' in path or path.startswith('src/asm/') or '/mips2c/' in path
        if tr:
            src = path if os.path.isabs(path) else os.path.join(REPO, path)
            marked = None
            if os.path.exists(src):
                fs = mips2c.parse(open(src, errors='replace').read())
                marked = sum(len(mips2c.poll_loads(b)) for _, b in fs)
            print(f'{f:08X} translated {os.path.relpath(path, REPO) if os.path.isabs(path) else path} branch {br:08X} '
                  f'volatile loads {marked if marked is not None else "?(source not built)"}')
            if marked == 0: bad += 1
        else:
            print(f'{f:08X} DECOMP {path} branch {br:08X} (compiled from source: hoistable)'); bad += 1
    print(f'poll: {len(seen)} functions with polling loops in the original, {nl} linked, {bad} not covered')
    return 1 if bad else 0


def force_bin():
    fb = set()
    for l in open(os.path.join(PORT, 'src', 'game', 'force_bin.txt')):
        m = re.match(r'([0-9A-F]{8})\b', l)
        if m: fb.add(int(m.group(1), 16))
    return fb


def cmd_uninit(game):
    U = os.path.join(game, 'units.list'); O = os.path.join(game, 'objs.list')
    pairs = list(zip((l.rstrip('\n').split('\t') for l in open(U)), (l.strip() for l in open(O))))
    fb = force_bin(); flagged = {}; nmaybe = 0; nrep = 0; nos = 0
    for (src, inst, a), obj in pairs:
        nos += os.path.exists(obj + '.noside')   # object-store hit without stored reports (gamelink OBJ_SIDE)
        if not os.path.exists(obj + '.uninit'): continue
        nrep += 1
        for l in open(obj + '.uninit'):
            m = re.match(r"mwret-uninit: (.*?): (\S+): '([^']*)' (definite|maybe)", l)
            if not m: continue
            if m.group(4) == 'maybe': nmaybe += 1; continue
            flagged.setdefault(int(a, 16), [os.path.relpath(src, REPO), set()])[1].add(f'{m.group(2)}:{m.group(3)}')
    miss = 0
    for a in sorted(flagged):
        p, v = flagged[a]; st = 'forced' if a in fb else 'MISSING'
        miss += a not in fb
        print(f'{a:08X} {st} {p} {" ".join(sorted(v))}')
    print(f'uninit: {nrep} units reported, {len(flagged)} with a definite read ({miss} not in force_bin.txt), {nmaybe} maybe reads; '
          f'{nos} objects from the object store without reports (not covered: rebuild them or re-run the compile)')
    return 1 if miss else 0


if __name__ == '__main__':
    if len(sys.argv) < 2 or sys.argv[1] not in ('poll', 'uninit'): print(__doc__); sys.exit(2)
    g = sys.argv[2] if len(sys.argv) > 2 else os.path.join(PORT, 'build', 'game')
    sys.exit(cmd_poll(g) if sys.argv[1] == 'poll' else cmd_uninit(g))
