#!/usr/bin/env python3
"""Who can read dc_mips_argsp? Proof input for skipping the store before decomp C/C++ callees
(src/prof/patches/argsp_native.patch). Read only.

dc_mips_argsp is the caller sp a translated call publishes so that the callee can find EE stack args 9+. Skipping the
store before a callee is safe when the code linked for that callee cannot read it. This script checks two things.
  1. Sources gamelink compiles natively: the decomp tree ../../src and src/game/** (asm_c replacements, the port
     game headers). The token dc_mips_argsp must not appear outside comments, except in the readers gamelink keeps
     forcing.
  2. Every object the game link uses: build/game/objs.list, build/game/{stubs,fnptr,wide_ind}.o, build/obj/**/*.o
     (platform, main, VU). It lists each object that references symbol _dc_mips_argsp and classifies it:
       translated  mips2c output (its stores and its entry copy follow argmask column 4, guarded in mips2c)
       platform    src/platform etc. (roles listed below; reached from translated code only through SDK aliases,
                   whose rows gamelink forces, or through indirect / runtime paths, which always publish)
       decomp      a native decomp / asm_c unit: a VIOLATION (exit 1)
usage: argsp_readers.py [BUILD_DIR=build]"""
import os, re, subprocess, sys
port = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
B = os.path.join(port, sys.argv[1] if len(sys.argv) > 1 else 'build'); G = os.path.join(B, 'game')
ROLES = {'dc_mips_rt.o': 'defines it',
         'dc_xargs.o': 'GCC-ABI entries for decomp callers: publishes a slot of its own, restores',
         'dc_sifrpc.o': 'reads arg 9 (sceSifCallRpc end_func): SDK alias, row forced to publish',
         'dc_ps2k_intc.o': 'saves / restores around interrupt handlers',
         'dc_ps2k_thread.o': 'MIPS_CALL_ (dc_ps2k.h): saves / restores around calls into translated code from threads',
         'wide_ind.o': 'universal-signature adapters, reached only through mips_resolve_w (indirect: always published)'}
def strip_comments(t):
    t = re.sub(r'/\*.*?\*/', ' ', t, flags=re.S)
    return re.sub(r'//[^\n]*', ' ', t)
# 1. sources
src_hits = []
for root in (os.path.join(port, '..', '..', 'src'), os.path.join(port, 'src', 'game')):
    for d, _, fs in os.walk(root):
        for f in fs:
            if not f.endswith(('.c', '.cpp', '.h', '.inc')): continue
            p = os.path.join(d, f)
            t = open(p, errors='replace').read()
            if 'dc_mips_argsp' in t and 'dc_mips_argsp' in strip_comments(t): src_hits.append(os.path.relpath(p, port))
# 2. objects
objs = [l.strip() for l in open(os.path.join(G, 'objs.list')) if l.strip()]
objs += [os.path.join(G, x) for x in ('stubs.o', 'fnptr.o', 'wide_ind.o') if os.path.exists(os.path.join(G, x))]
for d, _, fs in os.walk(os.path.join(B, 'obj')):
    objs += [os.path.join(d, f) for f in fs if f.endswith('.o')]
m2c = set(os.listdir(os.path.join(G, 'mips2c'))) if os.path.isdir(os.path.join(G, 'mips2c')) else set()
refs = set()
for k in range(0, len(objs), 400):
    r = subprocess.run(['sh-elf-nm', '-A'] + objs[k:k + 400], capture_output=True, text=True)
    for l in r.stdout.splitlines():
        if l.endswith(' _dc_mips_argsp'): refs.add(l.split(':')[0])
cls = {'translated': [], 'platform': [], 'decomp': []}
for o in sorted(refs):
    b = os.path.basename(o)
    if b[:-2] in m2c and '/game/obj/' in o: cls['translated'].append(o)
    elif not o.startswith(os.path.join(G, 'obj') + os.sep): cls['platform'].append(o)
    else: cls['decomp'].append(o)
print(f'argsp_readers: {len(objs)} linked objects scanned; reference _dc_mips_argsp: {len(cls["translated"])} translated, '
      f'{len(cls["platform"])} platform/generated, {len(cls["decomp"])} native decomp/asm_c')
for o in cls['platform']: print(f'  platform  {os.path.relpath(o, port)}: {ROLES.get(os.path.basename(o), "UNLISTED: check its role")}')
for o in cls['decomp']: print(f'  VIOLATION {os.path.relpath(o, port)}')
print(f'argsp_readers: decomp / port game sources naming dc_mips_argsp outside comments: {len(src_hits)}')
for p in src_hits: print(f'  VIOLATION {p}')
unlisted = [o for o in cls['platform'] if os.path.basename(o) not in ROLES]
ok = not cls['decomp'] and not src_hits and not unlisted
print('argsp_readers: PASS (no GCC-compiled decomp or asm_c unit can read dc_mips_argsp)' if ok else 'argsp_readers: FAIL')
sys.exit(0 if ok else 1)
