#!/usr/bin/env python3
"""Void-defined decomp functions whose original leaves a return value in v0: original v0 at `jr ra` vs r0 at `rts`.

Extends void_new_ret.py (docs/COMPATIBILITY.md "Void-defined decomp functions"). MWCC-matched decomp may define a
value-returning function as `void` because v0 already holds the value; GCC gives no such guarantee. Per void-defined
decomp function (asm fallbacks excluded), from the original instructions, every `jr ra`:
  C  v0 = the result of the last call, not rewritten since     (returned only if GCC keeps r0 after the last jsr)
  E  v0 written after the last call and never read afterwards   (a dead write unless it is the return value)
  -  v0 consumed / undefined: a real void return
Class E functions (every return E, or E mixed with C) are flagged outright. Class C functions (every return C) are
checked against the linked SH-4 code (ELF given): r0 is lost when some `rts` is reached with r0 written after the last
jsr/bsr (or without any call: the call was inlined). Of those, flagged are the ones whose v0 may have a consumer
(consumers()): a direct `jal` caller reads v0 before writing it; the address is stored in data (vtable slot, callback
table: indirect callers, not resolvable); no direct caller in SLUS (overlay or indirect); or it is tail-called (`j`) by
a function with such a consumer. Direct callers that never read v0 are proof of a real void. Flagged functions belong in
src/game/force_bin.txt (translated from the binary, exact v0); units already translated (objs.list bin2asm objects,
force_bin) are skipped (--all lists them too).

usage: void_ret.py [--all] [ELF [OBJS_LIST]]   without ELF: class E only (static). Prints `ADDRESS class path detail`;
       exit 1 if a flagged function is not in force_bin.txt
API:   classify() -> {address: (class 'C'|'E', path, [per-return states])};  sh_clobbered(elf, names) -> ({address: detail}, seen);
       consumers(addresses) -> {address: reason}"""
import os, re, sys, struct, bisect, subprocess
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import void_new_ret as V
RT_DEST = V.RT_DEST; STORES = V.STORES | {0x39, 0x3D, 0x3E}


def v0_written(x):
    op = x >> 26; rs = (x >> 21) & 31; rt = (x >> 16) & 31; rd = (x >> 11) & 31; fn = x & 63
    if not x: return False
    if op == 0: return rd == 2 and fn not in (8, 0x11, 0x13, 0x18, 0x19, 0x1A, 0x1B, 0x0C, 0x0D, 0x0F) or (fn in (0x18, 0x19) and rd == 2)
    if op == 0x1C: return rd == 2
    if op in (0x11, 0x12): return rt == 2 and rs in (0, 1, 2)
    return op in RT_DEST and rt == 2


def v0_read(x):
    op = x >> 26; rs = (x >> 21) & 31; rt = (x >> 16) & 31
    if not x: return False
    if op in (0, 0x1C, 4, 5, 20, 21): return 2 in (rs, rt)
    if op in (1, 6, 7, 22, 23, 8, 9, 10, 11, 12, 13, 14, 24, 25): return rs == 2
    if op in STORES: return 2 in (rs, rt)
    if op in (0x11, 0x12): return rt == 2 and rs in (4, 5, 6)
    return op >= 0x1A and rs == 2


def classify():
    img = open(V.ELF, 'rb').read()
    W = lambda a: struct.unpack_from('<I', img, 0x200 + a - V.TLO)[0]
    voids, starts = V.void_defs(); out = {}
    for a, (p, size) in sorted(voids.items()):
        if size is None:
            i = bisect.bisect_right(starts, a); size = min((starts[i] if i < len(starts) else a + 0x400) - a, 0x2000)
        st = '-'; rets = []
        def step(x):
            nonlocal st
            if v0_read(x) and st == 'E': st = '-'
            if v0_written(x): st = 'E'
        pc = a
        while pc < a + size:
            x = W(pc); op = x >> 26
            if op == 3 or (op == 0 and (x & 63) == 9): step(W(pc + 4)); st = 'C'; pc += 8
            elif x == 0x03E00008: step(W(pc + 4)); rets.append(st); pc += 8
            elif op == 2: step(W(pc + 4)); rets.append('T'); pc += 8
            elif op in (20, 21, 22, 23) or (op == 1 and ((x >> 16) & 31) in (2, 3, 18, 19)): step(x); pc += 8   # branch likely: the delay slot only runs when taken
            else: step(x); pc += 4
        r = [s for s in rets if s != 'T']
        if not r or '-' in r: continue
        out[a] = ('E' if 'E' in r else 'C', p, rets)
    return out


def consumers(cands):
    """{address: reason} for the candidates whose callers may use v0 (see the module text)."""
    import collections
    img = open(V.ELF, 'rb').read(); END = V.TLO + len(img) - 0x200
    W = lambda a: struct.unpack_from('<I', img, 0x200 + a - V.TLO)[0]
    starts = sorted(int(c[1], 16) for c in (l.split('\t') for l in open(os.path.join(V.REPO, 'analysis', 'functions', 'inventory.tsv')))
                    if c[0] == 'SLUS_218.46' and c[2].isdigit())
    sset = set(starts); owner = lambda a: starts[bisect.bisect_right(starts, a) - 1]
    def reads_after(a):
        for c in range(a + 8, a + 40, 4):
            z = W(c); op = z >> 26
            if v0_read(z): return True
            if v0_written(z) or op in (1, 2, 3, 4, 5, 6, 7, 20, 21, 22, 23) or (op == 0 and (z & 63) in (8, 9)): return False
        return False
    rd = set(); called = set(); tailers = collections.defaultdict(set)
    for a in range(V.TLO, V.THI, 4):
        x = W(a); op = x >> 26
        if op == 3:
            t = (x & 0x3FFFFFF) << 2; called.add(t)
            if reads_after(a): rd.add(t)
        elif op == 2:
            t = (x & 0x3FFFFFF) << 2; o = owner(a)
            if t != o and t in sset and not o <= t < a: tailers[t].add(o)
    dref = {W(a) for a in range(0x00700000, END - 4, 4)}
    need = {}
    def needs(f, seen=()):
        if f in need: return need[f]
        r = None
        if f in rd: r = 'direct caller reads v0'
        elif f in dref: r = 'address in data (indirect callers)'
        elif f not in called and not tailers.get(f): r = 'no direct caller in SLUS (overlay / indirect)'
        else:
            for g in sorted(tailers.get(f, ())):
                x = None if g in seen else needs(g, seen + (f,))
                if x: r = f'tail-called by {g:08X}: {x}'; break
        need[f] = r; return r
    return {a: needs(a) for a in cands if needs(a)}


NOWR = re.compile(r'^(cmp/|tst|jsr|jmp|bsr|bra|bt|bf|rts|nop|lds|ldc|fcmp|pref|ocbi|movca)')


def sh_clobbered(elf, names):
    """names {symbol: address} -> {address: detail} of functions with an rts reached with r0 not being the last call's."""
    od = next(os.path.join('/opt/toolchains/sh-elf/bin', f) for f in os.listdir('/opt/toolchains/sh-elf/bin') if f.endswith('objdump'))
    out = {}; cur = None; seen = set()
    p = subprocess.Popen([od, '-d', '--no-show-raw-insn', elf], stdout=subprocess.PIPE, text=True, errors='replace')
    pend = None   # ('call'|'rts') waiting for its delay slot
    for l in p.stdout:
        m = re.match(r'^[0-9a-f]+ <(\w+)>:', l)
        if m:
            cur = names.get(m.group(1)); st = 'none'; pend = None
            if cur is not None: seen.add(cur)
            continue
        if cur is None: continue
        m = re.match(r'^\s*[0-9a-f]+:\s+(\S+)\s*(.*?)\s*(?:!.*)?$', l)
        if not m: continue
        mn, ops = m.group(1), m.group(2).split('\t')[0].strip()
        if mn.startswith('.'): continue
        wr = (not NOWR.match(mn)) and re.search(r'(?:^|,)r0$', ops) is not None
        if pend:
            if pend == 'call': st = 'call'
            else:
                if wr: st = 'write'
                if st != 'call': out.setdefault(cur, f'rts with r0 {st}')
            pend = None; continue
        if mn in ('jsr', 'bsr', 'bsrf'): pend = 'call'; continue   # delay slot runs before the callee: its r0 write is not the result
        if mn == 'rts': pend = 'rts'; continue
        if wr: st = 'write'
    p.wait()
    return out, seen


def main():
    args = [x for x in sys.argv[1:] if x != '--all']; allf = '--all' in sys.argv
    elf = args[0] if args else None
    objs = args[1] if len(args) > 1 else None
    forced = {int(l.split()[0], 16) for l in open(os.path.join(PORT, 'src', 'game', 'force_bin.txt')) if l.strip() and not l.startswith('#')}
    cl = classify(); flagged = {a: 'explicit v0 at return' for a, (c, p, r) in cl.items() if c == 'E'}
    if elf:
        syms = {}
        for l in open(os.path.join(V.REPO, 'config', 'symbols.txt')):
            m = re.match(r'(\w+) = 0x([0-9A-Fa-f]{8});', l)
            if m: syms.setdefault(int(m.group(2), 16), m.group(1))
        translated = set()
        if objs:
            for l in open(objs):
                m = re.search(r'/obj/(?:bin2asm|asm)/.*?([0-9A-F]{8})\.cpp', l)
                if m: translated.add(int(m.group(1), 16))
        names = {}
        for a, (c, p, r) in cl.items():
            if c != 'C' or a in translated or (a in forced and not allf): continue
            names[f'_func_{a:08X}'] = a
            if a in syms: names['_' + syms[a]] = a
        clob, seen = sh_clobbered(elf, names)
        cons = consumers(clob)
        flagged.update({a: f'{clob[a]}; {cons[a]}' for a in clob if a in cons})
        print(f'# class C {sum(1 for v in cl.values() if v[0] == "C")} (checked in the ELF {len(seen)}, r0 lost {len(clob)}, with a possible consumer {len(cons)}), class E {sum(1 for v in cl.values() if v[0] == "E")}')
    miss = 0
    for a in sorted(flagged):
        c, p, r = cl[a]; ok = a in forced; miss += not ok
        print(f'{a:08X} {c} {p} {"".join(r)} {flagged[a]}{"" if ok else "  MISSING from force_bin"}')
    return 1 if miss else 0


if __name__ == '__main__': sys.exit(main())
