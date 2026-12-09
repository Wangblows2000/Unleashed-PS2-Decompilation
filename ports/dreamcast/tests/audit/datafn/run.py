#!/usr/bin/env python3
"""ABI audit section 28: data-window code pointers whose target the link closure misses.
  1 patch state: tools/audit/patches/gamelink_walked_tables.patch integrated in tools/gamelink.py or applies to it
  2 SLUS evidence (b25 Dragon Road FAULT pc 003fd670): func_001F84C0 walks the table 0x7BFE10 (lui v0,0x7C; addiu
    v0,v0,-0x1F0 ... addiu v0,v0,0x54; slti v1,a2,0x91); func_001F8480 calls through record +0x4C (lw v0,0x4C(v0);
    jalr v0); record GIM_SONIC_SPRING 0x7C0C80 holds 0x3FD5F0 / 0x3FD670 / 0x3FD6B0 at +0x48..+0x50
  3 the patched gamelink rule: walked_tables(0x1F84C0) has (0x7BFE10, 0x54); strided_run reaches 0x3FD670
  4 tools/audit/patches/gamelink_addr_map.patch (every linked SYMBOL-named instance gets its game_funcs entry)
    integrated or applies; b25 0x3C evidence: func_00243A80 stores vtable 0x8510F0 (lui v1,0x85; addiu v1,v1,0x10F0;
    sw v1,0(v0)) = {rtti 0x7C90D8, 0, 0x2547F0, 0x255A30}; 0x255A30 is the SYMBOL-named instance
    CMessageProcess_CMessageCallImp_CEvilSonic_Message_MsgResetForRestartStageBeforeSet_vfunc01 of ptmf_invoke_base20.cpp
  5 tools/audit/data_fnptr.py on the current build, per rule in effect in its fnptr.c: walked rule linked (0x3FD670 in
    game_funcs) -> no walked FAIL, else 0x7C0CCC -> 0x3FD670 among them; address map in effect (0x255A30 in game_funcs)
    -> no unmapped FAIL, else 0x8510FC -> 0x255A30 among them; never a chain FAIL (data-to-data, depth 1-3)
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
PATCH = os.path.join('tools', 'audit', 'patches', 'gamelink_walked_tables.patch')
integ = PS.integrated(PATCH)[0]
td = tempfile.mkdtemp(prefix='datafn')
dst = os.path.join(td, 'ports', 'dreamcast', 'tools', 'gamelink.py'); os.makedirs(os.path.dirname(dst))
shutil.copy(os.path.join('tools', 'gamelink.py'), dst)
if integ: check('gamelink_walked_tables.patch integrated (tools/gamelink.py)', True)
else:
    r = subprocess.run(['patch', '-p1', '-s', '-d', td, '-i', os.path.abspath(PATCH)], capture_output=True, text=True)
    check('gamelink_walked_tables.patch applies to the current tools/gamelink.py', r.returncode == 0, r.stdout + r.stderr)
PATCHED = open(dst).read() if not integ else open(os.path.join('tools', 'gamelink.py')).read()

# 2
check('func_001F84C0 walks 0x7BFE10 by 0x54 (lui v0,0x7C; addiu v0,v0,-0x1F0; addiu v0,v0,0x54; slti v1,a2,0x91); '
      'func_001F8480 calls record +0x4C (lw v0,0x4C(v0); jalr v0)',
      [w(0x1F84C0), w(0x1F84CC), w(0x1F84E4), w(0x1F84E8), w(0x1F849C), w(0x1F84A0)]
      == [0x3C02007C, 0x2442FE10, 0x24420054, 0x28C30091, 0x8C42004C, 0x0040F809])
check('record 0x7C0C80 "GIM_SONIC_SPRING": +0x48..+0x50 = 0x3FD5F0 / 0x3FD670 / 0x3FD6B0 (0x3FD670 = GimSonicSpring_Construct_New)',
      IMG[0x7C0C84 - 0x600000:0x7C0C94 - 0x600000] == b'GIM_SONIC_SPRING' and [d(0x7C0CC8), d(0x7C0CCC), d(0x7C0CD0)] == [0x3FD5F0, 0x3FD670, 0x3FD6B0]
      and 0x7C0C80 == 0x7BFE10 + 0x54 * 0x2C)

# 3
# the tree's gamelink module (its helpers, e.g. mips_dest), with the patched rule functions taken from the patched text
_argv = sys.argv; sys.argv = [os.path.join('tools', 'gamelink.py')]
import gamelink as G
sys.argv = _argv
m = re.search(r'(?ms)^def walked_tables\(.*?(?=^_INVSET = )', PATCHED)
if m: exec(compile(m.group(0), 'gamelink_walked_tables', 'exec'), G.__dict__)
starts = sorted({int(l.split()[0].replace('func_', ''), 16) for l in open(os.path.join('build', 'game', 'funcaddrs.txt')) if l.strip()})
wt = G.walked_tables(ELF, starts, 0x1F84C0, {}) if hasattr(G, 'walked_tables') else []
run = G.strided_run(IMG, 0x7BFE10, 0x54, set(starts)) if hasattr(G, 'strided_run') else []
check(f'gamelink rule: walked_tables(0x1F84C0) = {[(hex(c), hex(s)) for c, s in wt]}; strided_run(0x7BFE10, 0x54) holds 0x3FD670 '
      f'({len(run)} factory pointers)', (0x7BFE10, 0x54) in wt and 0x3FD670 in run and len(run) >= 100)
shutil.rmtree(td, ignore_errors=True)

# 4
PATCH2 = os.path.join('tools', 'audit', 'patches', 'gamelink_addr_map.patch')
integ2 = PS.integrated(PATCH2)[0]
if integ2: check('gamelink_addr_map.patch integrated (tools/gamelink.py)', True)
else:
    td2 = tempfile.mkdtemp(prefix='datafn2')
    dst2 = os.path.join(td2, 'ports', 'dreamcast', 'tools', 'gamelink.py'); os.makedirs(os.path.dirname(dst2))
    shutil.copy(os.path.join('tools', 'gamelink.py'), dst2)
    r = subprocess.run(['patch', '-p1', '-s', '-d', td2, '-i', os.path.abspath(PATCH2)], capture_output=True, text=True)
    check('gamelink_addr_map.patch applies to the current tools/gamelink.py', r.returncode == 0, r.stdout + r.stderr)
    shutil.rmtree(td2, ignore_errors=True)
FAM = open(os.path.join(REPO, 'src', 'families', 'ptmf_invoke_base20.cpp')).read()
check('func_00243A80 stores vtable 0x8510F0 = {0x7C90D8, 0, 0x2547F0, 0x255A30}; 0x255A30 = SYMBOL-named family instance',
      [w(0x244738), w(0x244740), w(0x244748)] == [0x3C030085, 0x246310F0, 0xAC430000]
      and [d(0x8510F0 + 4 * k) for k in range(4)] == [0x7C90D8, 0, 0x2547F0, 0x255A30]
      and re.search(r'SLUS_218\.46 0x00255A30 .*\n(?:.*\n){0,6}// SYMBOL: CMessageProcess_CMessageCallImp_CEvilSonic_Message_'
                    r'MsgResetForRestartStageBeforeSet_vfunc01', FAM) is not None)

# 5
r = subprocess.run([sys.executable, os.path.join('tools', 'audit', 'data_fnptr.py')], capture_output=True, text=True)
RP = os.path.join('build-abi', 'data_fnptr', 'report.txt')
rep = open(RP).read() if os.path.exists(RP) else ''
fnc = open(os.path.join('build', 'game', 'fnptr.c')).read().split('game_funcs[]')[-1]
walked_in, map_in = '{0x003FD670u,' in fnc, '{0x00255A30u,' in fnc
nw = len(re.findall(r'(?m)^FAIL 0\S+ -> \S+  table ', rep)); nu = len(re.findall(r'(?m)^FAIL \S+ -> \S+  linked as ', rep))
nc = len(re.findall(r'(?m)^FAIL \S+ -> \S+  depth ', rep))
check(f'data_fnptr ran ({r.stdout.strip()[:200]})', r.returncode in (0, 1) and rep != '', r.stderr[-300:])
check(f'walked tables ({"rule linked" if walked_in else "pre-rule build"}): {nw} FAIL rows',
      nw == 0 if walked_in else re.search(r'(?m)^FAIL 007C0CCC -> 003FD670 ', rep) is not None)
check(f'unmapped linked functions ({"address map in effect" if map_in else "pre-map build"}): {nu} FAIL rows',
      nu == 0 if map_in else re.search(r'(?m)^FAIL 008510FC -> 00255A30 ', rep) is not None)
check(f'data-to-data chains (depth 1-3 from linked-code addresses): {nc} FAIL rows', nc == 0,
      '\n'.join(l for l in rep.splitlines() if ' depth ' in l)[:400])
nt = len(re.findall(r'(?m)^FAIL \S+ -> \S+  in table ', rep))   # section 29 class, judged by tests/audit/fnaddr
check('exit status matches the FAIL rows', r.returncode == (1 if nw + nu + nc + nt else 0))
print(r.stdout.strip())
print(f'datafn test: {len(FAILS)} failures' + (': ' + '; '.join(FAILS) if FAILS else ''))
sys.exit(1 if FAILS else 0)
