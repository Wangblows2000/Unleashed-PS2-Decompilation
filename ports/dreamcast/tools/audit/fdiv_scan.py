#!/usr/bin/env python3
"""EE float semantics, static part: divisions / reciprocal square roots whose divisor can be zero.

EE div.s / rsqrt.s / vdiv / vrsqrt with a zero (or denormal) divisor give +-Fmax; SH-4 IEEE gives +-inf (0/0: NaN).
Every such instruction in the ORIGINAL binary (the decomp is matched to it, so this covers decomp and translated
code alike) is classified by a backward walk over the function's CFG from the instruction:
  divisor source  sqrt (normalisation: x / sqrt(dot)), rsqrt, const (nonzero constant), load (lwc1: data), arith,
                  arg (incoming register: depends on the caller),
  guard           guarded (every path crosses a bc1x / beq on a compare of the divisor or of its sqrt operand),
                  partial (some paths), unguarded (none). Heuristic: a compare against an epsilon counts as a guard.
Reachability: linked in the current build (build/game/fnptr.c game_funcs), static fan-in (jal sites + data words
naming the function), linked form (decomp / translated).
Output: build-abi/fdiv_sites.tsv (ranked), summary on stdout.
usage: ~/src/venv/bin/python tools/audit/fdiv_scan.py"""
import os, sys, re, bisect, collections
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
sys.path[:0] = [HERE, os.path.join(PORT, 'tools')]
import sitecls as S
import bin2asm as B

TEXT_END, DATA_END = 0x006FF1E4, 0x00872C00
SQRT_RAW = lambda w: (w & 0xFFE0003F) == 0x46000004   # EE sqrt.s fd, ft (rabbitizer leaves it undecoded)


def fregs(op):
    return re.findall(r'\$?(f\d+|vf\d+[xyzw]?)', op)


def decode(pc):
    w = B.word(pc)
    if SQRT_RAW(w): return 'sqrt.s', ['f%d' % ((w >> 6) & 31), 'f%d' % ((w >> 16) & 31)]
    mn, ops, t, d = S.dec(pc)
    return mn, ops


def classify(f, pc, reg):
    lo, hi, preds, calls = S.cfg(f)
    srcs = set(); res = set()
    # state: (node, tracked regs, seen_branch_on_tracked?)  -- walk predecessors of pc
    st = [(p, frozenset([reg]), False, frozenset()) for p, ret in preds.get(pc, ()) if not ret]
    if pc == lo or not preds.get(pc): st.append((None, frozenset([reg]), False, frozenset()))
    seen = set(); steps = 0
    while st and steps < 4000:
        x, tr, gd, br = st.pop(); steps += 1
        if x is None: srcs.add('arg'); res.add(gd); continue
        if (x, tr, gd) in seen: continue
        seen.add((x, tr, gd))
        mn, ops = decode(x)
        if mn.startswith('bc1') or mn in S.COND: br = br | {x}
        if mn.startswith('c.') and mn.endswith('.s') and any(r in tr for r in fregs(','.join(ops))) and br: gd = True
        if mn in ('beq', 'bne', 'beqz', 'bnez', 'beql', 'bnel') and br: pass
        if mn == 'mfc1' and len(ops) > 1 and ops[1] in tr and br: gd = True   # bit test of the divisor (beqz on mfc1)
        stop = False
        if ops and ops[0] in tr and mn not in ('swc1', 'sqc2', 'mfc1') and not mn.startswith('c.') and not mn.startswith('b'):
            if mn == 'sqrt.s': srcs.add('sqrt'); tr = (tr - {ops[0]}) | {ops[1]}
            elif mn == 'rsqrt.s': srcs.add('rsqrt'); stop = True
            elif mn == 'mov.s': tr = (tr - {ops[0]}) | {ops[1]}
            elif mn == 'lwc1': srcs.add('load'); stop = True
            elif mn == 'mtc1':
                k = const_before(x, ops[1])
                srcs.add('const' if k else 'arith'); stop = True
            else: srcs.add('arith'); stop = True
        if mn == 'mtc1' and len(ops) > 1 and ops[1] in tr:   # mtc1 rt, fs: the destination is the second operand
            k = const_before(x, ops[0]); srcs.add('const' if k else 'arith'); stop = True
        if stop or not tr: res.add(gd); continue
        nxt = [(p, ret) for p, ret in preds.get(x, ())]
        if x == lo or not nxt: srcs.add('arg'); res.add(gd); continue
        for p, ret in nxt:
            if ret: srcs.add('call'); res.add(gd); continue   # value comes back from a callee (f0 result)
            st.append((p, tr, gd, br))
    g = 'guarded' if res == {True} else 'partial' if True in res else 'unguarded'
    return g, srcs


def const_before(x, gpr):
    """lui/ori/addiu building a nonzero constant in gpr within 6 instructions before x"""
    for q in range(x - 4, x - 28, -4):
        mn, ops = decode(q)
        if ops and ops[0] == gpr:
            return mn in ('lui', 'ori', 'addiu', 'li') and not (len(ops) > 1 and ops[-1] in ('0', '0x0'))
    return False


def main():
    fa = S.funcs()
    linked = {}
    fp = os.path.join(PORT, 'build', 'game', 'fnptr.c')
    tab = open(fp).read().split('game_funcs[] = {', 1)[1]
    for m in re.finditer(r'\{0x([0-9A-F]{8})u, (\w+)\}', tab): linked[int(m.group(1), 16)] = m.group(2)
    names = {}
    sy = os.path.join(PORT, '..', '..', 'config', 'symbols.txt')
    for l in open(sy):
        m = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;', l)
        if m: names.setdefault(int(m.group(2), 16), m.group(1))
    fanin = collections.Counter(); w = B.word
    for a in range(0xD0000, TEXT_END, 4):
        x = w(a)
        if x >> 26 == 3: fanin[(x & 0x3FFFFFF) << 2] += 1
    fset = set(fa)
    for a in range(TEXT_END & ~3, DATA_END, 4):
        x = w(a)
        if x in fset: fanin[x] += 1
    src_path = {}; asm_text = {}
    asm_src = set(); dec_src = set()   # decomp file names carry the address; src/asm = MIPS fallbacks (translated)
    for root, _, files in os.walk(os.path.join(PORT, '..', '..', 'src')):
        for n in files:
            m = re.search(r'_([0-9A-F]{8})\.cpp$', n)
            if m: (asm_src if os.path.basename(root) == 'asm' else dec_src).add(int(m.group(1), 16)); src_path[int(m.group(1), 16)] = os.path.join(root, n)
    fb = {int(l.split()[0], 16) for l in open(os.path.join(PORT, 'src', 'game', 'force_bin.txt')) if l.strip() and not l.startswith('#')}
    rows = []
    for pc in range(0xD0000, TEXT_END, 4):
        x = w(pc)
        if x >> 26 not in (0x11, 0x12): continue
        mn, ops = decode(pc)
        if mn not in ('div.s', 'rsqrt.s', 'vdiv', 'vrsqrt'): continue
        k = bisect.bisect_right(fa, pc) - 1
        if k < 0: continue
        f = fa[k]
        if mn in ('div.s', 'rsqrt.s'): reg = fregs(ops[2])[0]
        else:
            fr = fregs(ops[2])[0]; reg = re.sub(r'[xyzw]$', '', fr)
        g, srcs = classify(f, pc, reg) if mn in ('div.s', 'rsqrt.s') else ('unguarded', {'vu0'})
        pat = 'rsqrt' if mn in ('rsqrt.s', 'vrsqrt') else 'normalise' if 'sqrt' in srcs else ''
        safe = srcs == {'const'}
        if f in dec_src and f not in asm_text:   # an `asm` function body inside a decomp file is a MIPS fallback (mips2c)
            asm_text[f] = bool(re.search(r'\basm\b', open(src_path[f], errors='replace').read()))
        form = 'decomp' if f in dec_src and f not in fb and f not in asm_src and not asm_text.get(f) else 'translated'
        rows.append(dict(func=f, name=names.get(f, linked.get(f, f'func_{f:08X}')), pc=pc, op=mn, guard='const' if safe else g,
                         src=','.join(sorted(srcs)), pattern=pat, linked=int(f in linked), fanin=fanin[f], form=form))
    def rank(r):
        return ({'unguarded': 0, 'partial': 1, 'guarded': 2, 'const': 3}[r['guard']], -r['linked'], 0 if r['pattern'] else 1, -r['fanin'], r['pc'])
    rows.sort(key=rank)
    out = os.path.join(PORT, 'build-abi', 'fdiv_sites.tsv')
    with open(out, 'w') as fh:
        fh.write('rank\tguard\tlinked\tfanin\tpattern\top\tpc\tfunc\tname\tform\tdivisor_src\n')
        for i, r in enumerate(rows):
            fh.write(f"{i + 1}\t{r['guard']}\t{r['linked']}\t{r['fanin']}\t{r['pattern'] or '-'}\t{r['op']}\t{r['pc']:08X}\t"
                     f"{r['func']:08X}\t{r['name']}\t{r['form']}\t{r['src']}\n")
    c = collections.Counter((r['guard'], r['linked']) for r in rows)
    print(f'fdiv_scan: {len(rows)} sites ({collections.Counter(r["op"] for r in rows)}) in {len({r["func"] for r in rows})} functions')
    print('  guard x linked:', dict(sorted(c.items())))
    ul = [r for r in rows if r['guard'] in ('unguarded', 'partial') and r['linked']]
    print(f'  linked & not fully guarded: {len(ul)} sites in {len({r["func"] for r in ul})} functions; '
          f'normalise/rsqrt {sum(1 for r in ul if r["pattern"])}; by form {dict(collections.Counter(r["form"] for r in ul))}')


if __name__ == '__main__':
    main()
