#!/usr/bin/env python3
"""Function addresses built in code by lui + addiu/ori that a translated unit left as raw MIPS values (ABI audit
section 29b).

mips2c folds `lui r, hi` .. `addiu/ori r', r, lo` forming a function start into `&func_X` (SH-4 address, and an extern
reference the link closure follows). Before docs/ABI_AUDIT.md section 29 the backward fold walk spanned 12 body
entries and the lone-lui test 9: EE scheduling hoists the lui of struct-init callbacks further than that
(func_00583120: lui a1 @0x583124, addiu a1, a1, 0x3450 @0x583164), so the lui became `&func_00580000` and the addiu
added 0x3450 to that SH-4 address (a wild callback pointer), and func_00583450 was never linked.

For every linked function that has a translated unit (build/game/mips2c), every lui/addiu|ori pair in its ORIGINAL
code (register-tracked over the body; the pair need not be adjacent) forming an inventory function start must appear
as `&func_X` in that unit:
  FAIL raw        the unit holds no &func_X and the target is NOT linked: a call through the value faults at the
                  raw MIPS address (nothing can resolve it)
  WARN raw        the unit holds no &func_X, the target is linked: a translated jalr resolves the raw address through
                  game_funcs, a native callee would not
  FAIL wild       (section 33) a value the unit emits as `&func_X` (SH-4 address) is, in the original code, the base of
                  a further offset: `lui r, hi` (hi<<16 a function start, emitted as the lone-lui &func_X) or a folded
                  lui+addiu function address, then addiu/ori/daddiu r', r, lo / a load or store off(r) with a non-zero
                  offset. The translated unit computes `&func_X + off`: a wild SH-4 pointer (func_00190900 passed
                  &func_002C0000 + 0x2570 as a dtor to __register_global_object; func_006FEE60 addressed data at
                  &func_00840000 - 0x60C0). mips2c (lui_states) emits &func_X only for a value that is the function
                  address on every use, so any row is a translator regression
Output build-abi/code_fnaddr/report.txt (--out: another file); exit status 1 when a FAIL row exists.
usage: ~/src/venv/bin/python tools/audit/code_fnaddr.py [--dir build/game/mips2c] [--out report.txt]"""
import os, sys, re, struct, bisect, importlib.util
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
REPO = os.path.dirname(os.path.dirname(PORT))
os.chdir(PORT)
sys.path.insert(0, os.path.join(PORT, 'tools'))
_argv = sys.argv; sys.argv = ['gamelink.py']
spec = importlib.util.spec_from_file_location('gamelink_audit', os.path.join('tools', 'gamelink.py'))
G = importlib.util.module_from_spec(spec); spec.loader.exec_module(G)
sys.argv = _argv
D = sys.argv[sys.argv.index('--dir') + 1] if '--dir' in sys.argv else os.path.join('build', 'game', 'mips2c')
OUT = sys.argv[sys.argv.index('--out') + 1] if '--out' in sys.argv else os.path.join('build-abi', 'code_fnaddr', 'report.txt')
ELF = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
def welf(a): return struct.unpack_from('<I', ELF, 0x200 + a - 0xD0000)[0]
starts = sorted({int(l.split()[0].replace('func_', ''), 16) for l in open(os.path.join('build', 'game', 'funcaddrs.txt')) if l.strip()})
S = set(starts)
fn = open(os.path.join('build', 'game', 'fnptr.c')).read()
linked = {int(x, 16) for x in re.findall(r'\{0x([0-9A-F]{8})u, \w+\},', fn.split('game_funcs[]')[1])}
DEF = re.compile(r'^extern "C" \w+ (\w+)\([^;\n]*\) \{$', re.M)   # mips2c definitions (not extern decls)
_, NAMES, _ = G.index()
def addr(name):   # func_X, or a SYMBOL / C++ name of a translated unit (config/symbols.txt, decomp index)
    return int(name[5:], 16) if re.fullmatch(r'func_[0-9A-F]{8}', name) else G.addr_of(name, NAMES)

def pairs(a):
    """(pc, target, lui pc) for lui/addiu|ori pairs in the original function at a forming a function start"""
    k = bisect.bisect_right(starts, a); end = min(starts[k] if k < len(starts) else a + 0x4000, a + 0x10000)
    hi = {}; out = []
    for pc in range(a, end, 4):
        if not 0xD0000 <= pc < 0x6FF200: break
        w = welf(pc); op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; imm = w & 0xFFFF
        if op == 0x0F: hi[rt] = (imm << 16, pc); continue
        if op in (0x09, 0x0D) and rs in hi:
            c = (hi[rs][0] + (imm if op == 0x0D else (imm - 0x10000 if imm & 0x8000 else imm))) & 0xFFFFFFFF
            if c in S and 0xD0000 <= c < 0x6FF200: out.append((pc, c, hi[rs][1]))
        hi.pop(G.mips_dest(w), None)
    return out

CALLEE_SAVED = set(range(16, 24)) | {28, 29, 30}
def wild(a):
    """(pc, base value, offset, origin pc) where a register holding a lui function start or a lui+addiu|ori folded
    function start is the base of a non-zero offset (linear register tracking over the original function)"""
    k = bisect.bisect_right(starts, a); end = min(starts[k] if k < len(starts) else a + 0x4000, a + 0x10000)
    val = {}; out = []; call = False
    for pc in range(a, end, 4):
        if not 0xD0000 <= pc < 0x6FF200: break
        if call:   # past a call's delay slot: only s0-s7, fp, gp, sp survive
            for r in list(val):
                if r not in CALLEE_SAVED: del val[r]
        w = welf(pc); op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; imm = w & 0xFFFF
        sim = imm - 0x10000 if imm & 0x8000 else imm
        call = op == 0x03 or (op == 0 and w & 0x3F == 0x09)   # jal / jalr
        if op == 0x0F:
            val[rt] = ((imm << 16), pc, True); continue
        if rs in val and rs:
            v, opc, is_lui = val[rs]
            lo = imm if op == 0x0D else sim
            if op in (0x09, 0x0D, 0x19) and lo:   # addiu / ori / daddiu
                c = (v + lo) & 0xFFFFFFFF
                if v in S: out.append((pc, v, lo, opc))
                d = G.mips_dest(w)
                if is_lui and op != 0x19 and c in S and d:   # a fold: d holds &func_c from here
                    val[d] = (c, pc, False); continue
            elif (0x20 <= op <= 0x3F) and sim and v in S:   # load / store off(rs)
                out.append((pc, v, sim, opc))
        d = G.mips_dest(w)
        if d is not None: val.pop(d, None)
    return out

if __name__ == '__main__':
    rows = []; n_units = n_pairs = 0
    for f in sorted(os.listdir(D)):
        if not f.endswith('.cpp'): continue
        txt = open(os.path.join(D, f)).read(); n_units += 1
        for m in DEF.finditer(txt):
            a = addr(m.group(1))
            if a is None or a not in linked or not 0xD0000 <= a < 0x6FF200: continue   # overlays: own images
            for pc, v, lo, opc in wild(a):
                n_pairs += 1
                if f'&func_{v:08X};' in txt:
                    rows.append(f'FAIL wild {m.group(1)} pc {pc:08X} (base from {opc:08X}) -> &func_{v:08X} {lo:+#x}  {f}')
            for pc, c, lpc in pairs(a):
                n_pairs += 1
                if f'&func_{c:08X};' not in txt:
                    rows.append(('WARN raw' if c in linked else 'FAIL raw') + ' ' + f'{m.group(1)} pc {pc:08X} (lui {lpc:08X}, {(pc - lpc) // 4} insns) -> func_{c:08X} '
                                f'{"linked" if c in linked else "UNLINKED"}  {f}')
    os.makedirs(os.path.dirname(os.path.abspath(OUT)), exist_ok=True)
    with open(OUT, 'w') as fo:
        for k in ('FAIL wild', 'FAIL raw', 'WARN raw'):
            sel = [r for r in rows if r.startswith(k)]
            fo.write(f'# {k}: {len(sel)}\n' + ''.join(r + '\n' for r in sel))
    nf = sum(r.startswith('FAIL') for r in rows); nw = sum(r.startswith('FAIL wild') for r in rows)
    print(f'code_fnaddr: {n_units} units, {n_pairs} function-address pairs, &func_X + offset: {nw} (FAIL), raw: unlinked '
          f'target {nf - nw} (FAIL), linked target {len(rows) - nf} (WARN) -> {OUT}')
    sys.exit(1 if nf else 0)
