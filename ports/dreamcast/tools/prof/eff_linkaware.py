#!/usr/bin/env python3
"""Approximate gamelink's link-aware argmask_eff column 4 (src/prof/patches/mips2c_trace_argsp.patch) from an existing
build, read only: a row keeps 0 (callee reads no incoming stack args -> callers may skip dc_mips_argsp) only when the
function is linked as a translation (its unit's mips2c output is in build/game/mips2c and its object in objs.list) and
is not an SDK alias. Used for measurements and tests without running gamelink (which writes build/).
usage: eff_linkaware.py IN_MASKS OUT_MASKS [BUILD_GAME_DIR] [--sdk-only]
  --sdk-only: force only SDK aliases (measures the further step of also skipping the store before decomp C/C++ callees,
  which never read dc_mips_argsp; not what mips2c_trace_argsp.patch does)"""
import os, re, sys
src, dst = sys.argv[1], sys.argv[2]
SDK_ONLY = '--sdk-only' in sys.argv; sys.argv = [a for a in sys.argv if a != '--sdk-only']
G = sys.argv[3] if len(sys.argv) > 3 else 'build/game'
here = os.path.dirname(os.path.abspath(__file__)); port = os.path.join(here, '..', '..')
names = {}
for l in open(os.path.join(port, '..', '..', 'config', 'symbols.txt')):
    m = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)', l)
    if m: names[m.group(1)] = int(m.group(2), 16)
sdk = set()
for l in open(os.path.join(port, 'src', 'game', 'sdk_map.txt')):
    p = l.split('#')[0].split()
    if len(p) == 2: sdk.add(int(p[0], 16))
linked = {os.path.basename(l.strip())[:-2] for l in open(os.path.join(G, 'objs.list')) if l.strip()}
defre = re.compile(r'^extern "C" [a-z0-9]+ (\w+)\(.*\{$', re.M)   # definitions, not callee declarations
tr = set()
for f in os.listdir(os.path.join(G, 'mips2c')):
    if f not in linked: continue
    for m in defre.finditer(open(os.path.join(G, 'mips2c', f), errors='replace').read()):
        n = m.group(1); mm = re.fullmatch(r'func_([0-9A-F]{8})', n)
        a = int(mm.group(1), 16) if mm else names.get(n)
        if a is not None: tr.add(a)
out, pub = [], 0
for l in open(src):
    p = l.split()
    if len(p) >= 4 and p[3] == '0':
        a = int(p[0][5:], 16)
        if a in sdk or (a not in tr and not SDK_ONLY): l = ' '.join(p[:3] + ['1'] + p[4:]) + '\n'; pub += 1
    out.append(l)
open(dst, 'w').write(''.join(out))
print(f'eff_linkaware: {len(tr)} linked translations, {pub} rows forced to publish, '
      f'{sum(1 for l in out if l.split()[3:4] == ["0"])} rows may skip dc_mips_argsp')
