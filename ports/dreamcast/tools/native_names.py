#!/usr/bin/env python3
"""native_names.py: before the game units are compiled, native sources must call a function by the name the link will
define. An address with a port unit (src/game/asm_c/*_ADDR.cpp) or in src/game/force_bin.txt is defined as func_ADDR
only, so its decomp name (config/symbols.txt) is an undefined reference at the final link, 50 minutes later
(NeParticle_Model_vfunc05 in dc_particle.c, 2026-12-27). tools/native_closure.py checks the func_ names there."""
import glob, os, re, sys
port = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); root = os.path.dirname(os.path.dirname(port))
units = {}
for f in glob.glob(port + '/src/game/asm_c/*.cpp'):
    m = re.search(r'_([0-9A-F]{8})\.cpp$', f)
    if m: units[int(m[1], 16)] = f
for l in open(port + '/src/game/force_bin.txt'):
    m = re.match(r'([0-9A-Fa-f]{8})\b', l)
    if m: units.setdefault(int(m[1], 16), 'src/game/force_bin.txt')
name = {}
for l in open(root + '/config/symbols.txt'):
    m = re.match(r'(\w+)\s*=\s*0x([0-9A-Fa-f]+)', l)
    if m and int(m[2], 16) in units and not m[1].startswith('func_'): name[m[1]] = int(m[2], 16)
for n in list(name):   # the unit defines the decomp name itself
    f = units[name[n]]
    if f.endswith('.cpp') and re.search(r'\b%s\b' % n, re.sub(r'/\*.*?\*/|//[^\n]*', '', open(f).read(), flags=re.S)): del name[n]
bad = []
for d, _, fs in os.walk(port + '/src'):
    if '/src/game' in d: continue
    for f in fs:
        if not f.endswith(('.c', '.h', '.cpp', '.cc', '.S')): continue
        p = os.path.join(d, f); t = open(p, errors='replace').read()
        t = re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"', lambda m: '\n' * m[0].count('\n'), t, flags=re.S)
        seen = set()
        for m in re.finditer(r'\b[A-Za-z_]\w*', t):
            if m[0] in name and m[0] not in seen:
                seen.add(m[0]); bad.append(f'{os.path.relpath(p, port)}:{t.count(chr(10), 0, m.start()) + 1}: {m[0]} is only defined as func_{name[m[0]]:08X} ({os.path.relpath(units[name[m[0]]], port) if units[name[m[0]]].startswith("/") else units[name[m[0]]]})')
if bad: sys.exit('native_names: the link will not find\n  ' + '\n  '.join(bad))
print(f'native_names: ok ({len(units)} addresses built as func_ADDR, {len(name)} of them with another name)')
