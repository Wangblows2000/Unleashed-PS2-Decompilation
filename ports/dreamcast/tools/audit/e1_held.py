#!/usr/bin/env python3
"""e1_held.py [UNIT_DIR] -- list the translated units whose own code reads an EE argument register (a0-a3 t0-t3
f12-f19) after a call without writing it first (mips2c E1X: hand-written asm relying on a callee that leaves the
register alone). mips2c keeps such a unit out of the E1 / E2 call-leftover rule automatically; this prints the list
for docs/ABI_AUDIT.md section 42. Units = every name in build/game/mips2c (UNIT_DIR), sources as gamelink translates
them (build/game/bin2asm/asm/<unit>, else the decomp asm fallback of that basename). Run from ports/dreamcast after a
game build, with gamelink's tables: MIPS2C_MASKS=build/game/argmask_eff.txt MIPS2C_MAYDEF=build/game/maydef.txt
MIPS2C_FUNCS=build/game/funcaddrs.txt MIPS2C_INLINE=build/game/inline.txt MIPS2C_ARGSP=sel MIPS2C_TRACE=0."""
import os, sys, tempfile
port = os.getcwd(); here = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(here, '..'))
import mips2c as M
ud = sys.argv[1] if len(sys.argv) > 1 else os.path.join(port, 'build', 'game', 'mips2c')
b2a = os.environ.get('E1_B2A', os.path.join(port, 'build', 'game', 'bin2asm', 'asm'))
idx = {}
for root, _, fs in os.walk(os.path.join(here, '..', '..', '..', '..', 'src')):
    for f in fs:
        if f.endswith('.cpp'): idx.setdefault(f, os.path.join(root, f))
M.load_tables(); tmp = tempfile.mkdtemp(); n = bad = 0
for u in sorted(os.listdir(ud)):
    if not u.endswith('.cpp'): continue
    s = os.path.join(b2a, u); s = s if os.path.exists(s) else idx.get(u)
    if not s: continue
    n += 1
    try: M.translate_file(s, os.path.join(tmp, 'o.cpp'))
    except BaseException: bad += 1
for f, h in sorted(M.E1X.items()):
    print(f, '; '.join(f'{t}: {",".join(r for r in M.ARGR if m & M.ABIT[r])}' for t, m in h))
print(f'e1_held: {n} units ({bad} not translated), {len(M.E1X)} hold an argument register across a call', file=sys.stderr)
