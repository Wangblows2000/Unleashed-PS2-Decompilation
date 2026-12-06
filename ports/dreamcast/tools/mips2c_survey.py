#!/usr/bin/env python3
"""Translate + compile every asm fallback (src/asm) with mips2c.py; report counts and sizes."""
import os, subprocess, sys, re
from concurrent.futures import ThreadPoolExecutor
from collections import Counter
PORT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); SRC = os.path.join(PORT, '..', '..', 'src', 'asm')
OUT = os.path.join(PORT, 'build', 'mips2c'); os.makedirs(OUT, exist_ok=True)
def one(f):
    o = os.path.join(OUT, f)
    r = subprocess.run(['python3', os.path.join(PORT, 'tools', 'mips2c.py'), os.path.join(SRC, f), o], capture_output=True, text=True)
    if r.returncode: return ('translate_fail', f, r.stderr.strip()[-120:], 0, 0)
    c = subprocess.run(['kos-c++', '-c', '-O2', '-w', o, '-o', o + '.o'], capture_output=True, text=True)
    if c.returncode: return ('compile_fail', f, (c.stderr.strip().splitlines() or [''])[-1][-160:], 0, 0)
    sz = int(subprocess.run(['sh-elf-size', o + '.o'], capture_output=True, text=True).stdout.splitlines()[1].split()[0])
    mips = sum(1 for l in open(os.path.join(SRC, f), errors='replace') if re.match(r'^\s+[a-z][a-z0-9.]*(\s|$)', l)) * 4
    return ('ok', f, '', sz, mips)
files = sorted(f for f in os.listdir(SRC) if f.endswith('.cpp'))
res = list(ThreadPoolExecutor(int(sys.argv[1]) if len(sys.argv) > 1 else 2).map(one, files))
ok = [r for r in res if r[0] == 'ok']
print(len(files), Counter(r[0] for r in res), 'sh4 bytes', sum(r[3] for r in ok), 'mips bytes', sum(r[4] for r in ok))
print(Counter(r[2].split(':')[-1].strip()[:40] for r in res if r[0] != 'ok').most_common(12))
with open(os.path.join(PORT, 'build', 'mips2c_survey.txt'), 'w') as fh:
    for r in res: fh.write('\t'.join(map(str, r)) + '\n')
