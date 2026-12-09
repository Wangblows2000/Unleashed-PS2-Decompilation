#!/usr/bin/env python3
"""Stack-argument callees called by another name (docs/ABI_AUDIT.md section 26; tools/audit/patches/xargs_named.patch).

A translated function reads its arguments 9+ from the MIPS slots at dc_mips_argsp. Decomp (GCC) callers reach it
through a GCC-ABI entry in src/platform/dc_xargs.c that rebuilds those slots. xargs.h routes a call there by
#define-renaming the callee name to NAME__gcc, but it listed func_XXXXXXXX names only. A unit linked under another
symbol is called by that name and bypassed the entry. Found: std_exception_Destruct7_0022D050 passes 10 integer
arguments to CForwardPathControllerSingleOffset_Construct 0x22D450 (asm unit, translated); arguments 9-10 (Mtx*, void*)
were read from a stale dc_mips_argsp.
  1 patch applies / integrated
  2 original evidence: 0x22D1A4 / 0x22D1AC store args 9-10 at 0(sp) / 8(sp) before jal 0x22D450; 0x22D450 has a 0xB0
    frame and reads 0xB0(sp) / 0xB8(sp)
  3 sweep: every translated callee (argmask_exact ni = 8, stack column 1, reads its caller's outgoing area) with a jal
    from a natively linked decomp unit is routed: each name the caller's source calls it by is #defined to
    func_X__gcc in xargs.h, and dc_xargs.c defines XARGS(func_X)
  4 the patched gamelink XARGS_NAMES takes every `#define NAME NAME2__gcc`; the patched dc_xargs.c compiles
    (kos-cc -Wall -Werror) and defines _func_0022D450__gcc
Exit status 0 = all checks pass."""
import os, sys, re, struct, subprocess, tempfile, shutil, bisect, collections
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
PATCH = os.path.join('tools', 'audit', 'patches', 'xargs_named.patch')
RELS = ('src/game/include/xargs.h', 'src/platform/dc_xargs.c', 'tools/gamelink.py')
# 1
integ = PS.integrated(PATCH)[0]
td = tempfile.mkdtemp(prefix='xargs', dir=os.environ.get('TMPDIR'))
for rel in RELS:
    dst = os.path.join(td, 'ports', 'dreamcast', rel); os.makedirs(os.path.dirname(dst), exist_ok=True); shutil.copy(rel, dst)
if integ: check('xargs_named.patch integrated', True)
else:
    r = subprocess.run(['patch', '-p1', '-s', '-d', td, '-i', os.path.abspath(PATCH)], capture_output=True, text=True)
    check('xargs_named.patch applies to the current tree', r.returncode == 0, r.stdout + r.stderr)
XH, XC, GL = (open(os.path.join(td, 'ports', 'dreamcast', rel)).read() for rel in RELS)
# 2
check('0x22D1A4 sd v0,0(sp) / 0x22D1AC sd s7,8(sp) / 0x22D1C4 jal 0x22D450; 0x22D450 addiu sp,-0xB0, lw a1,0xB0(sp), lw a1,0xB8(sp)',
      w(0x22D1A4) == 0xFFA20000 and w(0x22D1AC) == 0xFFB70008 and w(0x22D1C4) == 0x0C000000 | (0x22D450 >> 2)
      and w(0x22D450) == 0x27BDFF50 and w(0x22D598) == 0x8FA500B0 and w(0x22D59C) == 0x8FA500B8,
      [hex(w(x)) for x in (0x22D1A4, 0x22D1AC, 0x22D1C4, 0x22D450, 0x22D598, 0x22D59C)])
# 3
units = {}
for l in open(os.path.join('build', 'game', 'units.list')):
    p = l.rstrip('\n').split('\t')
    if len(p) >= 3 and p[2] != '-': units.setdefault(int(p[2], 16), p[0])
fa = sorted(int(l.split()[0][5:], 16) if l.startswith('func_') else int(l.split()[0], 16)
            for l in open(os.path.join('build', 'game', 'funcaddrs.txt')) if l.strip())
def native(a): p = units.get(a, ''); return '/repo/src/' in p and '/asm/' not in p
def reads_caller_area(a):   # lw/ld/lq/lwc1.. off(sp) at or past the function's own frame, before its jr ra
    k = bisect.bisect_right(fa, a); end = fa[k] if k < len(fa) else a + 4; fr = None
    for pc in range(a, min(end, a + 0x4000), 4):
        y = w(pc); op = y >> 26
        if fr is None and op == 9 and (y >> 21) & 31 == 29 and (y >> 16) & 31 == 29 and y & 0x8000: fr = 0x10000 - (y & 0xFFFF); continue
        if op in (0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x37, 0x1E, 0x31) and (y >> 21) & 31 == 29 and (y & 0xFFFF) < 0x8000 and (y & 0xFFFF) >= (fr or 0):
            return True
        if y == 0x03E00008: return False
    return False
EX = {int(p[0][5:], 16): p for p in (l.split() for l in open(os.path.join('build-abi', 'argmask_exact.txt'))) if len(p) >= 4 and p[0].startswith('func_')}
SA = {a for a, p in EX.items() if p[1] == '8' and p[3] == '1' and 0xD0000 <= a < 0x6FF1E4 and not native(a) and reads_caller_area(a)}
callers = collections.defaultdict(set)
for pc in range(0xD0000, 0x6FF1E4, 4):
    y = w(pc)
    if y >> 26 in (2, 3) and (y & 0x3FFFFFF) << 2 in SA:
        f = fa[bisect.bisect_right(fa, pc) - 1]
        if native(f): callers[(y & 0x3FFFFFF) << 2].add(f)
XD = dict(re.findall(r'^#define (\w+) (\w+)__gcc\b', XH, re.M)); XE = set(re.findall(r'^XARGS\((func_[0-9A-F]{8})\)', XC, re.M))
bad = []
for t, fs in sorted(callers.items()):
    try: ut = open(units[t], errors='replace').read()
    except (KeyError, OSError): ut = ''
    names = {f'func_{t:08X}'} | set(re.findall(r'extern\s+"C"\s+(?:asm\s+)?[\w\s\*&]*?\b(\w+)\s*\([^()]*\)\s*\{', ut))   # its definitions
    for f in fs:
        src = open(units[f], errors='replace').read()
        used = {n for n in names if re.search(r'\b%s\s*\(' % re.escape(n), src)}
        if not used or any(XD.get(n) != f'func_{t:08X}' for n in used) or f'func_{t:08X}' not in XE:
            bad.append((f'{t:06X}', f'{f:06X}', units[f].split('/src/')[-1], sorted(used)))
check(f'{len(SA)} translated stack-arg callees; {len(callers)} called from native decomp units: every call name routed through xargs.h / dc_xargs.c',
      not bad and 0x22D450 in callers, bad)
# 4
XN = re.findall(r"XARGS_NAMES = re\.findall\(r'(.*?)', open\(XARGS_H\)", GL)
check('gamelink XARGS_NAMES takes every #define NAME X__gcc (named callees force-include xargs.h)',
      len(XN) == 1 and set(re.findall(XN[0], XH, re.M)) >= set(XD), XN)
obj = os.path.join(td, 'x.o')
r = subprocess.run(['kos-cc', '-Wall', '-Werror', '-c', os.path.join(td, 'ports', 'dreamcast', 'src', 'platform', 'dc_xargs.c'), '-o', obj], capture_output=True, text=True)
nm = subprocess.run(['sh-elf-nm', obj], capture_output=True, text=True).stdout if r.returncode == 0 else ''
check('patched dc_xargs.c compiles (kos-cc -Wall -Werror) and defines _func_0022D450__gcc', ' T _func_0022D450__gcc' in nm, r.stderr[-300:])
shutil.rmtree(td, ignore_errors=True)
print(f'xargs test: {len(FAILS)} failures')
sys.exit(1 if FAILS else 0)
