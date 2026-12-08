#!/usr/bin/env python3
"""Write the return-value ABI patches (docs/ABI_AUDIT.md section 11) against the CURRENT lead files:
  ret_abi.patch          tools/mips2c.py: FRET (src/game/fret.txt) -> f32 definitions; an f32 function assigns f0 from
                         a callee whose f0 it hands back (`j X`, `jal X .. jr ra` with f0 intact: f0_pass_after).
                         tools/gamelink.py: asm units depend on fret.txt; argmask 'w' kept for a C/C++ callee whose
                         definition returns a 64-bit integer (native_ret64: GCC r0:r1).
                         new src/game/fret.txt = build-abi/fret.txt (tools/audit/ret_abi.py).
  ret_abi_forcebin.patch src/game/force_bin.txt += build-abi/ret_abi_forcebin.txt rows not already listed.
usage: python3 tools/audit/ret_patch.py   (after tools/audit/ret_abi.py)"""
import os, sys, difflib
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
ABI = os.path.join(PORT, 'build-abi'); OUT = os.path.join(HERE, 'patches')


def rep(s, a, b):
    if s.count(a) != 1: raise SystemExit(f'ret_patch: anchor found {s.count(a)}x: {a[:80]!r}')
    return s.replace(a, b)


def mips2c(s):
    s = rep(s, '''    """True if f0 is read after the call at body[i] before being written (float return)."""
    for kind, mn, ops in body[i + 2:i + 40]:
        if kind != 'ins': return False
''', '''    """True if f0 is read after the call at body[i] before being written (float return). Labels do not end the
    scan (docs/ABI_AUDIT.md section 11): MW keeps nothing in f0 across a call, so an f0 read after a join point on
    the call's path is its result; a jump-table function labels every instruction, its delay slots included."""
    k = i + 1
    while k < len(body) and body[k][0] == 'label': k += 1   # delay slot
    for kind, mn, ops in body[k + 1:k + 40]:
        if kind == 'label': continue
        if kind != 'ins': return False
''')
    s = rep(s, '''SRC_ADDR = None
''', '''def f0_pass_after(body, i):
    """The call at body[i] reaches `jr ra` with f0 untouched on the straight-line path (labels pass, unconditional
    `b` followed): the function returns the callee's f0 (MW keeps nothing in f0 across a call, so an f0 returned
    after it is the callee's result). docs/ABI_AUDIT.md section 11."""
    lab = {b[1]: k for k, b in enumerate(body) if b[0] == 'label'}
    k = i + 1
    while k < len(body) and body[k][0] == 'label': k += 1   # delay slot (labelled in a jump-table function)
    k += 1; hops = 0; n = 0
    def fw(mn, ops):
        if mn == 'c1' and ops: return (num(ops[0]) >> 6) & 31 == 0
        fo = [o for o in ops if re.fullmatch(r'\\$?f\\d+', o)]
        return bool(fo) and mn not in ('swc1', 'mfc1') and not mn.startswith('c.') and not mn.endswith('a.s') and F(fo[0]) == 'f0'
    while k < len(body) and n < 80:
        n += 1; kind, mn, ops = body[k]
        if kind != 'ins': k += 1; continue
        d = k + 1
        while d < len(body) and body[d][0] == 'label': d += 1
        ds = body[d] if d < len(body) and body[d][0] == 'ins' else None
        if mn == 'jr' and ops and ops[0] == 'ra': return not (ds and fw(ds[1], ds[2]))
        if mn == 'b' and ops and ops[-1] in lab and hops < 4:
            if ds and fw(ds[1], ds[2]): return False
            k = lab[ops[-1]] + 1; hops += 1; continue
        if mn in BRANCH or fw(mn, ops): return False
        k += 1
    return False

SRC_ADDR = None
''')
    s = rep(s, '''    def call(tgt, i, indirect=False):
        fl = f0_read_after(body, i)
''', '''    def call(tgt, i, indirect=False):
        # f0 result: read after the call, or handed back by an f32 function (tail `j`, `jal .. jr ra` with f0 intact)
        tail = body[i][1] == 'j'
        fl = (ret_float if tail else f0_read_after(body, i)) or (ret_float and f0_pass_after(body, i))
''')
    s = rep(s, '''WRET = set()     # functions returning a 64-bit v0 (argmask.py column 6 'w'; fp-bit doubles, src/prof/patches/softfp_abi.md)
''', '''WRET = set()     # functions returning a 64-bit v0 (argmask.py column 6 'w'; fp-bit doubles, src/prof/patches/softfp_abi.md)
FRET = set()     # functions returning float in f0 (src/game/fret.txt, tools/audit/ret_abi.py): defined with an f32 return
''')
    s = rep(s, '''    mf = os.environ.get('MIPS2C_MASKS')
    if mf and os.path.exists(mf):''', '''    FRET.clear()
    fr = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'src', 'game', 'fret.txt')
    if os.path.exists(fr):   # original callers read f0 after the call / the return block leaves f0 (docs/ABI_AUDIT.md 11)
        FRET.update(p[0] for p in (l.split('#')[0].split() for l in open(fr)) if p)
        sy = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'config', 'symbols.txt')
        if os.path.exists(sy):
            for l in open(sy):
                m = re.match(r'\\s*(\\w+)\\s*=\\s*0x([0-9A-Fa-f]+)\\s*;', l)
                if m and f'func_{int(m.group(2), 16):08X}' in FRET: FRET.add(m.group(1))
    mf = os.environ.get('MIPS2C_MASKS')
    if mf and os.path.exists(mf):''')
    s = rep(s, '''        b, calls = translate_func(name, body, None, name in float_ret or name in DECL_FLOAT_RET)''',
            '''        b, calls = translate_func(name, body, None, name in float_ret or name in DECL_FLOAT_RET or name in FRET)''')
    return s


def gamelink(s):
    s = rep(s, '''                        os.path.join(PORT, 'src', 'game', 'wide_indirect.txt')]   # jalr sites -> mips_resolve_w (ABI audit class 2)''',
            '''                        os.path.join(PORT, 'src', 'game', 'wide_indirect.txt'),   # jalr sites -> mips_resolve_w (ABI audit class 2)
                        os.path.join(PORT, 'src', 'game', 'fret.txt')]   # f32 returns (ABI audit section 11)''')
    s = rep(s, '''def unit_class(path):''', '''RET64_RX = r'\\b(?:s64|u64|(?:unsigned\\s+|signed\\s+)?long\\s+long(?:\\s+int)?|u?int64_t)\\s+'
def native_ret64(src, a, names):
    """The decomp definition of the function at `a` (unit src = (path, family instance)) returns a 64-bit integer:
    GCC SH-4 returns it in r0:r1, so argmask's 64-bit-v0 flag stays valid for it (docs/ABI_AUDIT.md section 11).
    `long` is not one: long64() leaves function return types 32-bit."""
    path, inst = src
    try: t = open(path, errors='replace').read()
    except OSError: return False
    if inst is not None:
        ms = list(MARK_RE.finditer(t))
        if inst < len(ms): t = t[ms[inst].start():ms[inst + 1].start() if inst + 1 < len(ms) else len(t)]
    nm = {f'func_{a:08X}'} | {n for n, v in names.items() if v == a}
    return any(re.search(RET64_RX + r'(?:\\w+::)*' + re.escape(n) + r'\\s*\\(', t) for n in nm)
def unit_class(path):''')
    s = rep(s, '''            if ss and not ss[0][0].startswith(os.path.join(OUT, 'bin2asm')) and not unit_class(ss[0][0])[0]:''',
            '''            if ss and not ss[0][0].startswith(os.path.join(OUT, 'bin2asm')) and not unit_class(ss[0][0])[0] \\
                    and not native_ret64(ss[0], int(p[0][5:], 16), names):   # a 64-bit native return keeps r0:r1''')
    return s


def diff(rel, old, new):
    return ''.join(difflib.unified_diff(old.splitlines(True), new.splitlines(True), 'a/ports/dreamcast/' + rel, 'b/ports/dreamcast/' + rel))


def main():
    d = ''; done = []
    for rel, fn, mark in (('tools/mips2c.py', mips2c, 'def f0_pass_after('), ('tools/gamelink.py', gamelink, 'def native_ret64(')):
        old = open(os.path.join(PORT, rel)).read()
        if mark in old: done.append(rel); continue   # integrated by the lead (b13+): nothing to patch
        d += diff(rel, old, fn(old))
    fr = open(os.path.join(ABI, 'fret.txt')).read().splitlines(True)
    frp = os.path.join(PORT, 'src', 'game', 'fret.txt')
    if os.path.exists(frp):   # integrated table: refresh only when the audit's table differs
        d += diff('src/game/fret.txt', open(frp).read(), ''.join(fr))
    else:
        d += '--- /dev/null\n+++ b/ports/dreamcast/src/game/fret.txt\n' + f'@@ -0,0 +1,{len(fr)} @@\n' + ''.join('+' + l for l in fr)
    os.makedirs(OUT, exist_ok=True)
    if d: open(os.path.join(OUT, 'ret_abi.patch'), 'w').write(d)
    print(f'ret_abi.patch: {"integrated: " + ", ".join(done) + "; " if done else ""}'
          f'{"fret.txt unchanged" if not d else "written"}')
    fbp = os.path.join(PORT, 'src', 'game', 'force_bin.txt'); old = open(fbp).read().splitlines(True)
    have = {l.split()[0].upper() for l in old if l.strip() and not l.startswith('#')}
    add = [l for l in open(os.path.join(ABI, 'ret_abi_forcebin.txt')) if l.startswith('#') or (l.split() and l.split()[0] not in have)]
    if any(not l.startswith('#') for l in add):
        open(os.path.join(OUT, 'ret_abi_forcebin.patch'), 'w').write(diff('src/game/force_bin.txt', ''.join(old), ''.join(old + add)))
    print(f'ret_abi: fret.txt {sum(1 for l in fr if not l.startswith("#"))} functions; '
          f'ret_abi_forcebin.patch: +{sum(1 for l in add if not l.startswith("#"))} addresses')


if __name__ == '__main__':
    main()
