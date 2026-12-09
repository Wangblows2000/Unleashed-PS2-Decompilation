#!/usr/bin/env python3
"""ABI audit section 29: function addresses the link closure misses behind a NULL hole (data) or a split lui/addiu
(code).
  1 patch state: tools/audit/patches/gamelink_fn_table_holes.patch and mips2c_fold_window.patch integrated in
    tools/gamelink.py / tools/mips2c.py, or apply to them (mips2c_fold_window.patch: superseded once
    mips2c_lui_flow.patch is integrated, section 33)
  2 SLUS evidence, tables: CRI DVCI interface 0x791278 (func_006B93D8: lui v0,0x79; addiu v0,v0,0x1278) holds 0x6B9F58
    at +0x60 after 7 NULL words; MFCI 0x796EA0 (func_006BDDB0) holds 0x6BE640 at +0x60 after 9 NULL words; the cvFs
    dispatcher func_006B6D98 calls handle->dev->+0x60 (lw v0,0(s1); lw v0,0x60(v0); jalr v0)
  3 the patched rule: fn_table_runs has one run over 0x791278..0x7912D8 and one over 0x796EA0..0x796F00; with no holes
    allowed (the old rule) neither +0x60 entry is in a run
  4 SLUS evidence, code: func_00583120 lui a1,0x58 @0x583124 .. addiu a1,a1,0x3450 @0x583164 (16 instructions)
  5 the patched mips2c translates func_00583120 (build/game/bin2asm/asm) with &func_00583450 and &func_00583480 and
    without &func_00580000 (the lone-lui misfold: SH-4 address + 0x3450)
  6 tools/audit/data_fnptr.py on the current build: table rule in effect (0x6B9F58 in game_funcs) -> no FAIL table
    row, else 0x7912D8 -> 0x6B9F58 among them
  7 tools/audit/code_fnaddr.py on the current build: fold rule in effect (0x583450 in game_funcs) -> no FAIL raw
    row, else func_00583450 among them
  8 section 33 (tools/audit/patches/mips2c_lui_flow.patch: lui values over the control flow, jump tables read):
    a SLUS evidence: func_00190900 lui a1,0x2C @0x190940 .. addiu a1,a1,0x2570 @0x19094C (A-labels between: the
      unit has a jump table, sltiu at,s2,0x36 @0x190978, jr v1 @0x190998, table 0x7B19B0 -> 0x1909A0..)
    b the patched mips2c translates asm_func_00190900 with &func_002C2570 and no &func_002C0000, func_006FEE60
      with no &func_00840000 (data at 0x839F40), func_005F23E0 (hkpWorld ctor, table base built before a loop)
      with &func_00582DD0 and no &func_00580000
    c code_fnaddr on those patched translations: 0 FAIL wild rows
    d the current build: rule in effect (build/game/mips2c/asm_func_00190900.cpp holds &func_002C2570) -> 0 FAIL
      wild rows in the report of 7, else the func_00190900 -> &func_002C0000 +0x2570 row among them
Exit status 0 = all checks pass."""
import os, sys, re, struct, subprocess, tempfile, shutil, importlib.util
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
REPO = os.path.dirname(os.path.dirname(PORT))
os.chdir(PORT)
sys.path.insert(0, os.path.join(PORT, 'tests', 'audit')); sys.path.insert(0, os.path.join(PORT, 'tools'))
import patchstate as PS
FAILS = []
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + (f'  ({str(detail)[:400]})' if detail and not ok else ''))
    if not ok: FAILS.append(name)
ELF = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
w = lambda a: struct.unpack_from('<I', ELF, 0x200 + a - 0xD0000)[0]
IMG = open(os.path.join('build', 'psdata.bin'), 'rb').read()
d = lambda a: struct.unpack_from('<I', IMG, a - 0x600000)[0]

# 1
def patched_text(patch, rel):
    """content of PORT/rel with the patch applied (the tree file itself when integrated)"""
    if PS.integrated(patch)[0]:
        check(f'{os.path.basename(patch)} integrated ({rel})', True)
        return open(rel).read()
    td = tempfile.mkdtemp(prefix='fnaddr')
    try:
        for f in PS.targets(patch):
            dst = os.path.join(td, 'ports', 'dreamcast', f); os.makedirs(os.path.dirname(dst), exist_ok=True)
            if os.path.exists(f): shutil.copy(f, dst)
        r = subprocess.run(['patch', '-p1', '-s', '-d', td, '-i', os.path.abspath(patch)], capture_output=True, text=True)
        check(f'{os.path.basename(patch)} applies to the current tree', r.returncode == 0, r.stdout + r.stderr)
        return open(os.path.join(td, 'ports', 'dreamcast', rel)).read()
    finally: shutil.rmtree(td, ignore_errors=True)
P_TAB = os.path.join('tools', 'audit', 'patches', 'gamelink_fn_table_holes.patch')
P_FOLD = os.path.join('tools', 'audit', 'patches', 'mips2c_fold_window.patch')
P_FLOW = os.path.join('tools', 'audit', 'patches', 'mips2c_lui_flow.patch')
GL_TXT = patched_text(P_TAB, os.path.join('tools', 'gamelink.py'))
M2C_FLOW = patched_text(P_FLOW, os.path.join('tools', 'mips2c.py'))
if PS.integrated(P_FLOW)[0]:   # section 33 replaces the FOLD_WIN walks of section 29: check 5 runs on that mips2c
    check(f'{os.path.basename(P_FOLD)} superseded by {os.path.basename(P_FLOW)} (integrated)', True); M2C_TXT = M2C_FLOW
else: M2C_TXT = patched_text(P_FOLD, os.path.join('tools', 'mips2c.py'))

# 2
check('func_006B93D8 forms DVCI 0x791278 (lui v0,0x79; addiu v0,v0,0x1278); func_006BDDB0 forms MFCI 0x796EA0 '
      '(lui v0,0x79; addiu v0,v0,0x6EA0); func_006B6D98 calls handle->dev->+0x60 (lw v0,0(s1); lw v0,0x60(v0); jalr v0)',
      [w(0x6B93F8), w(0x6B93FC), w(0x6BDDB4), w(0x6BDDBC), w(0x6B6DC8), w(0x6B6DD4), w(0x6B6DE8)]
      == [0x3C020079, 0x24421278, 0x3C020079, 0x24426EA0, 0x8E220000, 0x8C420060, 0x0040F809])
check('DVCI +0x60 = 0x6B9F58 after 7 NULL words; MFCI +0x60 = 0x6BE640 after 9 NULL words',
      d(0x7912D8) == 0x6B9F58 and all(d(a) == 0 for a in range(0x7912BC, 0x7912D8, 4)) and d(0x7912B8) == 0x6B96B0
      and d(0x796F00) == 0x6BE640 and all(d(a) == 0 for a in range(0x796EDC, 0x796F00, 4)) and d(0x796ED8) == 0x6BE580)

# 3
_argv = sys.argv; sys.argv = [os.path.join('tools', 'gamelink.py')]
import gamelink as G
sys.argv = _argv
m = re.search(r'(?ms)^FN_TABLE_HOLE = .*?(?=^_INVSET = )', GL_TXT)
if m: exec(compile(m.group(0), 'gamelink_fn_table_holes', 'exec'), G.__dict__)
S = {int(l.split()[0].replace('func_', ''), 16) for l in open(os.path.join('build', 'game', 'funcaddrs.txt')) if l.strip()}
def covered(runs, a): return any(lo <= a < hi for lo, hi in zip(*runs))
if hasattr(G, 'fn_table_runs'):
    holed = G.fn_table_runs(IMG, S)
    hole0 = G.FN_TABLE_HOLE; G.FN_TABLE_HOLE = 0; plain = G.fn_table_runs(IMG, S); G.FN_TABLE_HOLE = hole0
    run_of = lambda a: next(((lo, hi) for lo, hi in zip(*holed) if lo <= a < hi), None)
    check(f'gamelink rule: one table run holds DVCI 0x791278..+0x60 ({[hex(x) for x in run_of(0x7912D8) or ()]}) and MFCI 0x796EA0..+0x60 '
          f'({[hex(x) for x in run_of(0x796F00) or ()]})', run_of(0x7912D8) == run_of(0x791278) is not None and run_of(0x796F00) == run_of(0x796EA0) is not None)
    check('old rule (no NULL holes): neither +0x60 entry is in a table run',
          not covered(plain, 0x7912D8) and not covered(plain, 0x796F00))
else: check('gamelink rule fn_table_runs present in the patched text', False)

# 4
check('func_00583120: lui a1,0x58 @0x583124 .. addiu a1,a1,0x3450 @0x583164 (16 instructions apart)',
      w(0x583124) == 0x3C050058 and w(0x583164) == 0x24A53450)

# 5
ASM = os.path.join('build', 'game', 'bin2asm', 'asm', 'func_00583120.cpp')
if os.path.exists(ASM):
    td = tempfile.mkdtemp(prefix='fnaddr_m2c')
    try:
        mp = os.path.join(td, 'mips2c_patched.py'); open(mp, 'w').write(M2C_TXT)
        spec = importlib.util.spec_from_file_location('mips2c_patched', mp); M = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(M)
        if hasattr(M, '_SLUS'): M._SLUS[0] = ELF
        M.FUNCS = S; out = os.path.join(td, 'out.cpp'); M.translate_file(ASM, out); t = open(out).read()
        check('patched mips2c: func_00583120 folds &func_00583450 / &func_00583480, no lone &func_00580000',
              '&func_00583450;' in t and '&func_00583480;' in t and '&func_00580000;' not in t)
    finally: shutil.rmtree(td, ignore_errors=True)
else: print('skip func_00583120 translation (no build/game/bin2asm/asm)')

# 6
fnc = open(os.path.join('build', 'game', 'fnptr.c')).read().split('game_funcs[]')[-1]
tab_in, fold_in = '{0x006B9F58u,' in fnc, '{0x00583450u,' in fnc
r = subprocess.run([sys.executable, os.path.join('tools', 'audit', 'data_fnptr.py')], capture_output=True, text=True)
RP = os.path.join('build-abi', 'data_fnptr', 'report.txt'); rep = open(RP).read() if os.path.exists(RP) else ''
nt = len(re.findall(r'(?m)^FAIL \S+ -> \S+  in table ', rep))
check(f'data_fnptr ran ({r.stdout.strip()[:220]})', r.returncode in (0, 1) and rep != '', r.stderr[-300:])
check(f'holed tables ({"rule linked" if tab_in else "pre-rule build"}): {nt} FAIL table rows',
      nt == 0 if tab_in else re.search(r'(?m)^FAIL 007912D8 -> 006B9F58 ', rep) is not None,
      '\n'.join(l for l in rep.splitlines() if ' in table ' in l)[:400])

# 7
r = subprocess.run([sys.executable, os.path.join('tools', 'audit', 'code_fnaddr.py')], capture_output=True, text=True)
RP = os.path.join('build-abi', 'code_fnaddr', 'report.txt'); rep = open(RP).read() if os.path.exists(RP) else ''
nf = len(re.findall(r'(?m)^FAIL (raw )?func_', rep)); nall = len(re.findall(r'(?m)^FAIL ', rep))
check(f'code_fnaddr ran ({r.stdout.strip()[:220]})', r.returncode in (0, 1) and rep != '', r.stderr[-300:])
check(f'split lui/addiu function addresses ({"fold rule in effect" if fold_in else "pre-rule build"}): {nf} FAIL raw rows',
      nf == 0 if fold_in else re.search(r'(?m)^FAIL (raw )?func_00583120 .*-> func_00583450 UNLINKED', rep) is not None,
      '\n'.join(l for l in rep.splitlines() if l.startswith('FAIL'))[:400])
check('code_fnaddr exit status matches the FAIL rows', r.returncode == (1 if nall else 0))
REP7 = rep

# 8
check('func_00190900: lui a1,0x2C @0x190940 .. addiu a1,a1,0x2570 @0x19094C; sltiu at,s2,0x36; jr v1 @0x190998; '
      'table 0x7B19B0 -> 0x1909A0',
      [w(0x190940), w(0x19094C), w(0x190978), w(0x190998), w(0x7B19B0)] == [0x3C05002C, 0x24A52570, 0x2E410036, 0x00600008, 0x1909A0])
U8 = {os.path.join(REPO, 'src', 'asm', 'asm_func_00190900.cpp'): (['&func_002C2570;'], ['&func_002C0000;']),
      os.path.join('build', 'game', 'bin2asm', 'asm', 'func_006FEE60.cpp'): ([], ['&func_00840000;']),
      os.path.join('build', 'game', 'bin2asm', 'asm', 'func_005F23E0.cpp'): (['&func_00582DD0;'], ['&func_00580000;'])}
if all(os.path.exists(p) for p in U8):
    td = tempfile.mkdtemp(prefix='fnaddr_flow')
    try:
        mp = os.path.join(td, 'mips2c_flow.py'); open(mp, 'w').write(M2C_FLOW)
        spec = importlib.util.spec_from_file_location('mips2c_flow', mp); M = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(M)
        if hasattr(M, '_SLUS'): M._SLUS[0] = ELF   # the module copy cannot find orig/ from the temp dir
        M.FUNCS = S; od = os.path.join(td, 'out'); os.makedirs(od)
        for p, (want, never) in U8.items():
            out = os.path.join(od, os.path.basename(p)); M.translate_file(p, out); t = open(out).read()
            check(f'patched mips2c: {os.path.basename(p)} holds {want or "-"}, never {never}',
                  all(x in t for x in want) and not any(x in t for x in never))
        r = subprocess.run([sys.executable, os.path.join('tools', 'audit', 'code_fnaddr.py'), '--dir', od,
                            '--out', os.path.join(td, 'rep.txt')], capture_output=True, text=True)
        rp = open(os.path.join(td, 'rep.txt')).read() if os.path.exists(os.path.join(td, 'rep.txt')) else ''
        check(f'code_fnaddr on the patched translations: 0 FAIL wild ({r.stdout.strip()[:160]})',
              rp != '' and '# FAIL wild: 0' in rp, r.stderr[-300:] + rp[:300])
    finally: shutil.rmtree(td, ignore_errors=True)
else: print('skip section 33 translations (no build/game/bin2asm/asm)')
built = os.path.join('build', 'game', 'mips2c', 'asm_func_00190900.cpp')
flow_in = os.path.exists(built) and '&func_002C2570;' in open(built).read()
nw = len(re.findall(r'(?m)^FAIL wild ', REP7))
check(f'&func_X + offset ({"lui flow rule built" if flow_in else "pre-rule build"}): {nw} FAIL wild rows',
      nw == 0 if flow_in else re.search(r'(?m)^FAIL wild func_00190900 .*-> &func_002C0000 \+0x2570', REP7) is not None,
      '\n'.join(l for l in REP7.splitlines() if l.startswith('FAIL wild'))[:400])
print(f'fnaddr test: {len(FAILS)} failures' + (': ' + '; '.join(FAILS) if FAILS else ''))
sys.exit(1 if FAILS else 0)
