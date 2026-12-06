#!/usr/bin/env python3
"""Run mwabi.py over every non-asm decomp file containing 'virtual'; rewrite into build/mwabi/ and
compile with kos-c++. Prints counts. usage: mwabi_survey.py [jobs]"""
import os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
PORT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); SRC = os.path.join(PORT, '..', '..', 'src')
OUT = os.path.join(PORT, 'build', 'mwabi'); PY = os.path.expanduser('~/src/venv/bin/python')
files = []
for d, _, fs in os.walk(SRC):
    if '/asm' in d: continue
    for f in fs:
        p = os.path.join(d, f)
        if f.endswith('.cpp') and 'virtual' in open(p, errors='replace').read(): files.append(p)
def one(p):
    rel = os.path.relpath(p, SRC); o = os.path.join(OUT, rel); os.makedirs(os.path.dirname(o), exist_ok=True)
    defs = ['-DFAMILY_INSTANCE=0'] if '/families/' in p else []
    r = subprocess.run([PY, os.path.join(PORT, 'tools', 'mwabi.py'), p, o] + defs, capture_output=True, text=True)
    if r.returncode: return ('rewrite_fail', rel, r.stderr.strip()[-200:])
    nv = r.stderr.count('NEEDS_VTABLE')
    c = subprocess.run(['kos-c++', '-c', '-O2', '-fno-exceptions', '-fno-rtti', '-w', '-I' + os.path.join(SRC, '..', 'include')] + defs + [o, '-o', o + '.o'], capture_output=True, text=True)
    if c.returncode: return ('compile_fail', rel, (c.stderr.strip().splitlines() or [''])[-1][-200:])
    return ('ok_needs_vtable' if nv else 'ok', rel, '')
res = list(ThreadPoolExecutor(int(sys.argv[1]) if len(sys.argv) > 1 else 2).map(one, files))
from collections import Counter
print(len(files), Counter(r[0] for r in res))
with open(os.path.join(PORT, 'build', 'mwabi_survey.txt'), 'w') as f:
    for r in res: f.write('\t'.join(r) + '\n')
