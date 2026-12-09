#!/usr/bin/env python3
"""Overlay code addresses outside the overlay's function set (ABI audit section 30).

dc_overlay.c resolves an overlay code address (computed call, own_tab / main_tab patch) only through the overlay's
fn_tab, i.e. build/overlays/fn_<NAME>.txt, and mips2c folds a formed address to &func_X only when X is in that set.
b28 0x3C: `GAME: computed call to overlay code 008e6690, not resident`. ENM_NIGH 0x8E6690 is a function that its code
forms 170 times (lui/addiu), but it sits right behind an indirect tail-call stub (0x8E6680: `lw v0, 0(a1); jr v0`).
The discovery sweep ran through the stub's `jr v0` and took 0x8E6690 as part of the stub, so it never got an entry.

Per overlay (MWo3 BINs in $UNLEASHED_GAME/PS2ROOT/BIN, manifest build/overlays/manifest.json), every address into its
own text is classified when it is not a start in fn_<NAME>.txt:
  FAIL jal        target of a jal in the overlay's text
  FAIL formed     formed by the overlay's code (lui + addiu/ori, register-tracked; a write or a call (caller-saved)
                  drops the register)
  FAIL frame      code pointer in the overlay's data part or in the main data window whose target opens a frame
                  (`addiu sp, sp, -N`: a function, never a case label)
  WARN pointer    other data code pointer that does not lie inside a function dispatching through a register (`jr r`,
                  r != ra): not a switch case label
  note label      data code pointer inside a function with a register jr (switch case label, translated with it)
Main-window pointers are judged per overlay of their region (ENM_DAY / ENM_NIGH share 0x8CEA00): a FAIL frame only when
the target opens a frame in THIS overlay at a function end (after jr / j + delay slot, NULL padding skipped), as
tools/overlays.py boundary(). Output build-abi/ovl_fnset/report.txt; exit status 1 on a FAIL row.
usage: ~/src/venv/bin/python tools/audit/ovl_fnset.py [--ovl DIR (default build/overlays)]"""
import os, sys, json, struct, bisect, collections, importlib.util
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
REPO = os.path.dirname(os.path.dirname(PORT))
os.chdir(PORT)
sys.path.insert(0, os.path.join(PORT, 'tools'))
_argv = sys.argv; sys.argv = ['gamelink.py']
spec = importlib.util.spec_from_file_location('gamelink_audit', os.path.join('tools', 'gamelink.py'))
G = importlib.util.module_from_spec(spec); spec.loader.exec_module(G)
sys.argv = _argv
OD = sys.argv[sys.argv.index('--ovl') + 1] if '--ovl' in sys.argv else os.path.join('build', 'overlays')
BIN = os.path.join(os.path.expanduser(os.environ.get('UNLEASHED_GAME', '~/Desktop/game')), 'PS2ROOT', 'BIN')
ELF = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
def mw(a): return struct.unpack_from('<I', ELF, 0x200 + a - 0xD0000)[0]
MAIN_WIN = (0x006FF200, 0x000D0000 + 0x7A2C00)   # main data words (past the main text) in the SLUS file image
CALLEE_SAVED = {16, 17, 18, 19, 20, 21, 22, 23, 28, 29, 30}

def audit(name, o):
    b = open(os.path.join(BIN, name + '.BIN'), 'rb').read(); L = o['load']; cs = L + 0x40; ce = cs + o['text']; fe = L + len(b)
    def W(a): return struct.unpack_from('<I', b, a - L)[0]
    fs = sorted(int(l, 16) for l in open(os.path.join(OD, f'fn_{name}.txt')) if l.strip()); FS = set(fs)
    inside = lambda t: cs <= t < ce and not t & 3
    opens = lambda t: W(t) >> 16 == 0x27BD and W(t) & 0x8000
    def boundary(t):   # tools/overlays.py discover(): a function end right before t
        p = t - 4
        while p > t - 36 and p >= cs and W(p) == 0: p -= 4
        term = lambda x: x >> 26 == 2 or (x >> 26 == 0 and x & 0x3F == 8 and not (x >> 11) & 0x3FF)
        return p < cs or (term(W(p)) and t >= p + 8) or (p - 4 >= cs and term(W(p - 4)))
    jrfn = {}
    def has_jr(f):
        if f not in jrfn:
            k = bisect.bisect_right(fs, f); e = fs[k] if k < len(fs) else ce
            jrfn[f] = any((lambda w: w & 0xFC1FFFFF == 8 and (w >> 21) & 31 != 31)(W(a)) for a in range(f, min(e, ce), 4))
        return jrfn[f]
    rows = collections.defaultdict(list); hi = {}; formed = {}
    for a in range(cs, ce, 4):
        w = W(a); op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; imm = w & 0xFFFF
        if op == 0x03:
            t = ((a + 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
            if inside(t) and t not in FS: rows['FAIL jal'].append(f'{t:08X}  jal at {a:08X}')
        if op == 0x0F: hi[rt] = imm << 16; continue
        if op in (0x09, 0x0D) and rs in hi:
            c = (hi[rs] + (imm if op == 0x0D else (imm - 0x10000 if imm & 0x8000 else imm))) & 0xFFFFFFFF
            if inside(c) and c not in FS: formed.setdefault(c, []).append(a)
        if op == 0x03 or (op == 0 and w & 0x3F == 0x09): hi = {r: v for r, v in hi.items() if r in CALLEE_SAVED}
        hi.pop(G.mips_dest(w), None)
    for c, at in sorted(formed.items()):
        rows['FAIL formed'].append(f'{c:08X}  formed at {at[0]:08X}' + (f' (+{len(at) - 1} more sites)' if len(at) > 1 else ''))
    ptrs = [(a, W(a)) for a in range(ce, fe - 3, 4) if inside(W(a))]
    ptrs += [(a, mw(a)) for a in range(*MAIN_WIN, 4) if inside(mw(a)) and boundary(mw(a))]
    for a, t in ptrs:
        if t in FS: continue
        where = f'{"data" if a >= L else "main"} {a:08X}'
        if opens(t) and (a >= L or boundary(t)): rows['FAIL frame'].append(f'{t:08X}  pointer at {where}'); continue
        k = bisect.bisect_right(fs, t) - 1
        if k >= 0 and has_jr(fs[k]): rows['note label'].append(f'{t:08X}  pointer at {where}, in func_{fs[k]:08X}')
        else: rows['WARN pointer'].append(f'{t:08X}  pointer at {where}')
    return rows

if __name__ == '__main__':
    man = json.load(open(os.path.join(OD, 'manifest.json')))['overlays']
    out = []; tot = collections.Counter()
    for name in sorted(man):
        rows = audit(name, man[name])
        for k in ('FAIL jal', 'FAIL formed', 'FAIL frame', 'WARN pointer', 'note label'):
            rs = sorted(set(rows[k])); tot[k] += len(rs)
            out.append(f'# {name} {k}: {len(rs)}\n' + ''.join(f'{k.split()[0]} {name} {r}\n' for r in rs))
    os.makedirs(os.path.join('build-abi', 'ovl_fnset'), exist_ok=True)
    open(os.path.join('build-abi', 'ovl_fnset', 'report.txt'), 'w').write(''.join(out))
    nf = tot['FAIL jal'] + tot['FAIL formed'] + tot['FAIL frame']
    print(f'ovl_fnset: {len(man)} overlays; outside the function set: jal {tot["FAIL jal"]}, formed {tot["FAIL formed"]}, '
          f'frame {tot["FAIL frame"]} (FAIL), pointer {tot["WARN pointer"]} (WARN), case labels {tot["note label"]} '
          f'-> build-abi/ovl_fnset/report.txt')
    sys.exit(1 if nf else 0)
