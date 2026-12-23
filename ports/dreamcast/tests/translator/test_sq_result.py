#!/usr/bin/env python3
"""Script object results: a decomp function that hands out a SquirrelObject and can flow off its end leaves the caller's
object unwritten (stack garbage: docs/COMPATIBILITY.md "Script object results"). Compiles every unit that constructs such
an object with the game's flags and -Wreturn-type; each function reported must be in the Makefile's GAME_WRAPS and
have its wrapper in src/platform/dc_sqresult.c. Negative control: without the wraps both known functions are reported.
usage (from ports/dreamcast, KOS environment): python3 tests/translator/test_sq_result.py"""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
PORT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')); os.chdir(PORT)
sys.path.insert(0, 'tools'); import gamelink as G
SRC = os.path.join(G.REPO, 'src')
MAKES = re.compile(r'SquirrelObject_CopyConstruct|func_001F4770|D_0084F410')   # copy constructor / vtable: the result is built here
KNOWN = {'func_001F5A30', 'SquirrelObject_CompileScript'}
units = []
for d in ('gameplay', 'library', 'unsorted', 'overlays'):
    for r, _, fs in os.walk(os.path.join(SRC, d)):
        for f in fs:
            if not f.endswith(('.cpp', '.c')): continue
            t = open(os.path.join(r, f), errors='replace').read()
            if MAKES.search(t) and not re.search(r'^(?:extern "C" )?asm ', t, re.M): units.append(os.path.join(r, f))
flags = [f for f in G.FLAGS if f not in ('-w', '-c')] + G.DECOMP_FLAGS
def one(p):
    r = subprocess.run([G.CXX, '-S', '-o', '/dev/null', '-fpermissive', '-Wreturn-type', '-fdiagnostics-plain-output'] + flags + [p],
                       capture_output=True, text=True)
    if r.returncode: return p, None, r.stderr[-300:]
    lines = open(p, errors='replace').read().split('\n'); hit = []
    for m in re.finditer(r':(\d+):\d+: warning: (?:control reaches end|no return statement)', r.stderr):
        for l in reversed(lines[:int(m.group(1))]):   # the definition above the reported closing brace
            if (d := re.match(r'(?!\s)(?:extern "C" )?[\w*& :]*?(\w+)\s*\([^;]*\)\s*\{', l)): hit.append(d.group(1)); break
        else: hit.append('?')
    return p, hit, ''
with ThreadPoolExecutor(3) as ex: res = list(ex.map(one, units))
err = [(p, e) for p, h, e in res if h is None]
found = {f: os.path.relpath(p, SRC) for p, h, _ in res for f in h or ()}
wraps = set(re.findall(r'\w+', ' '.join(re.sub(r'#.*', '', l) for l in open('Makefile') if l.startswith('GAME_WRAPS'))))
code = open('src/platform/dc_sqresult.c').read()
bad = sorted(f for f in found if f not in wraps or f'__wrap_{f}(' not in code)
for p, e in err: print(f'test_sq_result: {p} does not compile: {e}')
for f in bad: print(f'test_sq_result: {f} ({found[f]}) can return without writing its SquirrelObject: wrap it (src/platform/dc_sqresult.c)')
if not KNOWN <= set(found): print('test_sq_result: negative control: not reported:', sorted(KNOWN - set(found)))
ok = not err and not bad and KNOWN <= set(found)
print(f'test_sq_result: {len(units)} units, {len(found)} functions without a result on some path, {len(bad)} not wrapped: ' + ('OK' if ok else 'FAIL'))
sys.exit(not ok)
