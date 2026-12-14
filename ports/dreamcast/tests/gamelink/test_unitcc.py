#!/usr/bin/env python3
"""tools/unitcc.py tests: PCH and compile-server objects are byte-identical to a plain compile.
Run: . ./env.sh && python3 tests/gamelink/test_unitcc.py   (needs sh-elf-g++; no Deck: the compile server runs here
through a local python3 instead of ssh, same code and protocol)."""
import os, sys, shutil, subprocess, tempfile, threading, time
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(PORT, 'tools'))
import unitcc, mips2c
CXX = os.environ.get('KOS_CCPLUS', 'sh-elf-g++')
FAILS = []
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + (f'  ({detail})' if detail and not ok else ''))
    if not ok: FAILS.append(name)

T = tempfile.mkdtemp(prefix='unitcc_'); inc = os.path.join(T, 'inc'); os.makedirs(inc); os.makedirs(os.path.join(T, 'mips2c'))
open(os.path.join(inc, 'common.h'), 'w').write('#error project header must not be read\n')
FL = ['-c', '-Os', '-fno-optimize-sibling-calls', '-ffp-contract=off', '-fno-exceptions', '-fno-rtti', '-fno-strict-aliasing', '-w',
      '-I' + inc, '-fno-math-errno', '-mno-ieee', '-fno-caller-saves', '-fira-loop-pressure']
P = mips2c.PRELUDE
BODIES = {
    'func_00100000.cpp': 'extern "C" u32 func_00100000(u32 a0, f32 f12) { return a0 * 3 + (u32)sqrtf(fabsf(f12)); }\n',
    'func_00100010.cpp': 'extern "C" void func_00100010(u32 a0, u32 a1) { memcpy((void *)a0, (void *)a1, 64); }\n',
    'func_00100020.cpp': 'static u32 t[4] = {1, 2, 3, 4};\nextern "C" u32 func_00100020(u32 a0) { return t[a0 & 3] + (u32)floorf((f32)a0); }\n',
}
check('sys_includes: the prelude\'s leading system includes',
      unitcc.sys_includes(P) == '#include <stdint.h>\n#include <string.h>\n#include <math.h>\n', repr(unitcc.sys_includes(P)))
check('sys_includes: None when an include follows code', unitcc.sys_includes('/* x */\n#include <a.h>\nint x;\n#include <b.h>\n') is None)
stat = {}
def st(k, dt=0.0): stat[k] = stat.get(k, 0) + 1
boot = [sys.executable, '-u', '-c', unitcc.Remote.BOOT]
u = unitcc.UnitCC(T, 1, CXX, [inc], P, st, remote_jobs=2, server_argv=boot)
for _ in range(100):
    if u.remote is not None or 'cc: Deck slots off' in ''.join(stat): break
    time.sleep(0.1)
check('server: connected, toolchain fingerprint matches', u.remote is not None and u.remote.alive, str(stat))
for name, body in BODIES.items():
    src = os.path.join(T, 'mips2c', name); txt = P + body; open(src, 'w').write(txt)
    objs = {}
    for mode in ('plain', 'pch', 'server'):
        obj = os.path.join(T, f'{mode}_{name}.o'); cmd = [CXX] + FL + [src, '-o', obj]
        if mode == 'plain': r = subprocess.run(cmd, capture_output=True, text=True)
        elif mode == 'pch': r = u.compile(cmd, txt)
        else: r = u._deck(u.remote, cmd, txt) if u.remote else None
        objs[mode] = open(obj, 'rb').read() if r is not None and r.returncode == 0 and os.path.exists(obj) else None
    check(f'{name}: plain == PCH == server object', objs['plain'] is not None and objs['plain'] == objs['pch'] == objs['server'],
          str({k: len(v) if v else v for k, v in objs.items()}))
check('PCH built once and used', stat.get('cc: PCH built') == 1 and stat.get('cc: local (PCH)') == len(BODIES), str(stat))
src = os.path.join(T, 'mips2c', 'func_00100030.cpp')
check('not eligible: an extra #include', not u.eligible([CXX, src, '-o', 'x'], P + '#include <stdlib.h>\n'))
check('not eligible: text without the prelude', not u.eligible([CXX, src, '-o', 'x'], '#include <math.h>\n' + P))
check('not eligible: not a mips2c unit', not u.eligible([CXX, os.path.join(T, 'hw', 'a.cpp'), '-o', 'x'], P))
# a project include dir that supplies a system header: never PCH / server (the -I dirs would matter)
inc2 = os.path.join(T, 'inc2'); os.makedirs(inc2); open(os.path.join(inc2, 'string.h'), 'w').write('#include_next <string.h>\n')
u2 = unitcc.UnitCC(os.path.join(T, 'o2'), 1, CXX, [inc2], P, st, remote_jobs=0)
check('shadowing header in an -I dir: no PCH', u2._local_pch(u2._flags([CXX] + FL[:8] + ['-I' + inc2] + FL[9:] + [src, '-o', 'x'])) is None)
# a dropped link: the unit compiles here
u.remote.p.kill(); time.sleep(0.5)
name = 'func_00100000.cpp'; src = os.path.join(T, 'mips2c', name); obj = os.path.join(T, 'after_kill.o')
r = u._deck(u.remote, [CXX] + FL + [src, '-o', obj], P + BODIES[name])
check('dropped link: _deck returns None (caller compiles here)', r is None)
r = u.compile([CXX] + FL + [src, '-o', obj], P + BODIES[name])
check('dropped link: compile() still produces the object', r.returncode == 0 and open(obj, 'rb').read() == open(os.path.join(T, 'plain_' + name + '.o'), 'rb').read())
u.close(); u2.close()
shutil.rmtree(T, ignore_errors=True)
print('test_unitcc:', 'FAIL ' + ', '.join(FAILS) if FAILS else 'OK')
sys.exit(1 if FAILS else 0)
