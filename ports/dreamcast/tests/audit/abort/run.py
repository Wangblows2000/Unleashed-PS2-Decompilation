#!/usr/bin/env python3
"""Game termination paths (docs/ABI_AUDIT.md section 22; tools/audit/patches/game_abort.patch).

stg031 (0x12) halted at `GAME: PS2 instruction 'mtc0' in func_00661F40`: InitTLB, reached only through the kernel Exit
wrapper 0x662B58, i.e. the game called abort() / _exit(). The patch aliases abort 0x67B560 and Exit 0x662B58 to
platform functions that print the caller + stack code words and halt.
  1 patch applies to the current tree, or is integrated
  2 original evidence: abort = raise(6) + _exit(1); _exit 0xD0218 = j Exit; Exit = TLB-reset chain (0x662A98 -> 0x661F00
    -> InitTLB 0x661F40, which holds mtc0) + syscall 4; the only callers of 0x662A98 are Exit and the uncalled
    ExecPS2-family wrappers; abort has >= 100 callers
  3 the patched dc_heapcfg.c compiles (kos-cc) and defines dc_game_abort / dc_game_exit; sdk_map rows parse (gamelink format)
  4 integrated + linked ELF newer than the patch: the aliases resolve (no translated func_0067B560 / func_00662B58 body)
Exit status 0 = all checks pass."""
import os, sys, re, struct, subprocess, tempfile, shutil, collections
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))); os.chdir(PORT)
REPO = os.path.dirname(os.path.dirname(PORT))
sys.path.insert(0, os.path.join(PORT, 'tests', 'audit'))
import patchstate as PS
FAILS = []
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + (f'  ({str(detail)[:300]})' if detail and not ok else ''))
    if not ok: FAILS.append(name)
B = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
w = lambda a: struct.unpack_from('<I', B, 0x200 + a - 0xD0000)[0]
JAL = lambda t: 0x0C000000 | (t >> 2); J = lambda t: 0x08000000 | (t >> 2)
ADDIU = lambda rt, imm: 0x24000000 | (rt << 16) | (imm & 0xFFFF)   # addiu rt, zero, imm
PATCH = os.path.join('tools', 'audit', 'patches', 'game_abort.patch')

# 1
integ = PS.integrated(PATCH)[0]
td = tempfile.mkdtemp(prefix='abortp')
for rel in ('src/game/sdk_map.txt', 'src/platform/dc_heapcfg.c'):
    dst = os.path.join(td, 'ports', 'dreamcast', rel); os.makedirs(os.path.dirname(dst), exist_ok=True); shutil.copy(rel, dst)
if integ: check('game_abort.patch integrated', True)
else:
    r = subprocess.run(['patch', '-p1', '-s', '-d', td, '-i', os.path.abspath(PATCH)], capture_output=True, text=True)
    check('game_abort.patch applies to the current tree', r.returncode == 0, r.stdout + r.stderr)
HC = os.path.join(td, 'ports', 'dreamcast', 'src', 'platform', 'dc_heapcfg.c')
SM = open(os.path.join(td, 'ports', 'dreamcast', 'src', 'game', 'sdk_map.txt')).read()

# 2
check('abort 0x67B560 = jal raise 0x680FD0 (a0 = 6 SIGABRT); jal _exit 0xD0218 (a0 = 1)',
      [w(0x67B568), w(0x67B56C), w(0x67B570), w(0x67B574)] == [JAL(0x680FD0), ADDIU(4, 6), JAL(0xD0218), ADDIU(4, 1)])
check('_exit 0xD0218 = j Exit 0x662B58', w(0xD0218) == J(0x662B58))
check('Exit 0x662B58 = jal 0x662A98; j 0x657E80 (addiu v1, zero, 4; syscall)',
      w(0x662B64) == JAL(0x662A98) and w(0x662B78) == J(0x657E80) and w(0x657E80) == ADDIU(3, 4) and w(0x657E84) == 0x0000000C)
check('0x662A98 = j 0x661F00; 0x661F00 calls InitTLB 0x661F40 when memory size is 32 MiB', w(0x662A98) == J(0x661F00) and w(0x661F1C) == JAL(0x661F40))
mtc0 = [hex(a) for a in range(0x661F40, 0x662100, 4) if w(a) >> 21 == 0x204]
check('InitTLB 0x661F40 holds mtc0 (the DC trap)', bool(mtc0))
jals = {}
for pc in range(0xD0000, 0x6FF000, 4):
    x = w(pc)
    if x >> 26 in (2, 3): jals.setdefault((x & 0x3FFFFFF) << 2, []).append(pc)
ptr = lambda t: B.find(struct.pack('<I', t)) >= 0
c98 = sorted(jals.get(0x662A98, []))
wrappers = [0x662AA0, 0x662B10, 0x662B80]
check('callers of 0x662A98: Exit + the ExecPS2-family wrappers 0x662AA0 / 0x662B10 / 0x662B80, which nothing calls or points to',
      [p for p in c98 if not (0x662AA0 <= p < 0x662BCC)] == [] and all(not jals.get(t) and not ptr(t) for t in wrappers), [hex(p) for p in c98])
na = len(jals.get(0x67B560, []))
check(f'abort 0x67B560 has {na} call sites (game termination path)', na >= 100)

# 3
rows = {int(l.split('#')[0].split()[0], 16): l.split('#')[0].split()[1] for l in SM.splitlines() if len(l.split('#')[0].split()) == 2}
check('sdk_map: 0x0067B560 -> dc_game_abort, 0x00662B58 -> dc_game_exit', rows.get(0x67B560) == 'dc_game_abort' and rows.get(0x662B58) == 'dc_game_exit')
obj = os.path.join(td, 'h.o')
r = subprocess.run(['kos-cc', '-Isrc', '-Wall', '-Werror', '-c', HC, '-o', obj], capture_output=True, text=True)
nm = subprocess.run(['sh-elf-nm', obj], capture_output=True, text=True).stdout if r.returncode == 0 else ''
check('patched dc_heapcfg.c compiles (kos-cc -Wall -Werror) and defines _dc_game_abort / _dc_game_exit',
      r.returncode == 0 and ' T _dc_game_abort' in nm and ' T _dc_game_exit' in nm, r.stderr[-300:])
shutil.rmtree(td, ignore_errors=True)

# 4
E = 'build/unleashed.elf'
if integ and os.path.exists(E) and os.path.getmtime(E) > os.path.getmtime(PATCH):
    s = subprocess.run(['sh-elf-nm', E], capture_output=True, text=True).stdout
    sym = {p[2]: p[0] for p in (l.split() for l in s.splitlines()) if len(p) == 3}
    # gamelink links only referenced functions and defines each sdk_map row as an alias (`_func_X = _dc_...`, syms.ld):
    # a linked abort / Exit must sit at its replacement's address (no translated body)
    ok = all(sym.get(f) == sym.get(d) for f, d in (('_func_0067B560', '_dc_game_abort'), ('_func_00662B58', '_dc_game_exit')) if f in sym)
    check('linked ELF: abort / Exit (where linked) are aliases of dc_game_abort / dc_game_exit, no translated body',
          ok and '_func_0067B560' in sym, {k: sym.get(k) for k in ('_func_0067B560', '_dc_game_abort', '_func_00662B58', '_dc_game_exit')})
else: print('info: section 4 skipped (patch not integrated or ELF older than the patch)')
# 5 abort_msg.patch: --wrap fprintf 0x67D008 keeps the last stderr / stdout message for dc_game_abort
P2 = os.path.join('tools', 'audit', 'patches', 'abort_msg.patch')
integ2 = PS.integrated(P2)[0]
td = tempfile.mkdtemp(prefix='abortm')
for rel in ('Makefile', 'src/platform/dc_heapcfg.c'):
    dst = os.path.join(td, 'ports', 'dreamcast', rel); os.makedirs(os.path.dirname(dst), exist_ok=True); shutil.copy(rel, dst)
if integ2: check('abort_msg.patch integrated', True)
else:
    r = subprocess.run(['patch', '-p1', '-s', '-d', td, '-i', os.path.abspath(P2)], capture_output=True, text=True)
    check('abort_msg.patch applies to the current tree', r.returncode == 0, r.stdout + r.stderr)
pre = collections.Counter()
for pc in jals.get(0x67B560, []):
    prev = next((((w(q) & 0x3FFFFFF) << 2) for q in range(pc - 4, pc - 40, -4) if w(q) >> 26 == 3), None)
    pre[prev] += 1
check(f'abort call sites preceded by fprintf 0x67D008: {pre[0x67D008]} of {na}', pre[0x67D008] >= na - 2)
S = B[0x200 + 0x7C3180 - 0xD0000:][:40].split(b'\0')[0]
check(f'0x7C3180 = {S!r} (the func_001FF6F0 vector::at message)', S == b'vector::at index out of range')
obj = os.path.join(td, 'h.o')
r = subprocess.run(['kos-cc', '-Isrc', '-Wall', '-Werror', '-c', os.path.join(td, 'ports', 'dreamcast', 'src', 'platform', 'dc_heapcfg.c'), '-o', obj], capture_output=True, text=True)
nm = subprocess.run(['sh-elf-nm', obj], capture_output=True, text=True).stdout if r.returncode == 0 else ''
mk = open(os.path.join(td, 'ports', 'dreamcast', 'Makefile')).read()
check('patched dc_heapcfg.c compiles and defines __wrap_func_0067D008; Makefile GAME_WRAPS has func_0067D008',
      r.returncode == 0 and ' T ___wrap_func_0067D008' in nm and re.search(r'(?m)^GAME_WRAPS \+= func_0067D008\b', mk) is not None, r.stderr[-300:])
shutil.rmtree(td, ignore_errors=True)
print(f'abort test: {len(FAILS)} failures')
sys.exit(1 if FAILS else 0)
