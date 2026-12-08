#!/usr/bin/env python3
"""Compile every LINKED decomp unit again with the exact gamelink compile command plus the abidump plugin
(tools/audit/abidump.cc) and collect its call / definition / layout facts into build-abi/dump/<unit>.txt.

Inputs (read only): build-abi/objs.list (snapshot of build/game/objs.list), build/game/mwabi/** (mwabi output that the
build compiled), decomp sources. The source text is regenerated in memory exactly like gamelink.compile_one (hw
rewrite, W64, long64, sync, __int128 / TI); transformed text is written to build-abi/src/ only. Never writes build/.
Translated units (bin2asm, decomp asm fallbacks) are skipped: they follow the universal / argmask ABI.

usage: ~/src/venv/bin/python tools/audit/abi_sweep.py [-j N] [--limit N] [--only SUBSTR]   (needs . ./env.sh)
Output: build-abi/units.tsv  (obj  source  inst  dumpfile  status)"""
import os, re, sys, hashlib, subprocess, time
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(PORT, 'tools'))
import gamelink as G
G.subprocess.run = G._run   # no build-stat accounting
ABI = os.path.join(PORT, 'build-abi'); PLUGIN = os.path.join(ABI, 'abidump.so')
OBJROOT = os.path.join(G.OUT, 'obj') + os.sep


def unit_of(obj):
    """obj path -> (source path, family instance or None, rel tag path) following compile_one's naming."""
    rel = obj[len(OBJROOT):-2]   # strip .o
    inst = None
    m = re.search(r'\.(c|cpp)\.(\d+)$', rel)
    if m: inst = int(m.group(2)); rel0 = rel[:m.start(2) - 1]
    else: rel0 = rel
    src = os.path.join(G.SRC, rel0)
    if not os.path.exists(src): src = os.path.join(G.OUT, rel0)   # generated (bin2asm) units
    return src, inst, rel


def is_asm_unit(path):
    t = open(path, errors='replace').read()
    return '/asm/' in path or bool(re.search(r'^extern "C" asm ', t, re.M)), t


def gen_text(path, inst, txt0):
    """-> (text, is_mw) exactly as compile_one feeds the compiler (except the file location)."""
    is_mw = 'virtual' in txt0 or bool(G.PMF_RE.search(txt0))
    rel = os.path.relpath(path, G.SRC); tag = '' if inst is None else f'.{inst}'
    if is_mw:
        mw = os.path.join(G.OUT, 'mwabi', rel.replace('.cpp', tag + '.cpp'))
        if not os.path.exists(mw): return None, is_mw
        txt = open(mw, errors='replace').read()
    else: txt = txt0
    txt2, nhw = G.hw_rewrite(txt)
    if re.search(r'#\s*include\s*[<"]common\.h[">]', txt2):
        for rx, ty in G.W64: txt2, k = rx.subn(ty, txt2); nhw += k
        txt2, k = G.long64(txt2); nhw += k
    txt2, nsy = re.subn(G.SYNC_RE, '__sync_synchronize();', txt2); nhw += nsy
    if hasattr(G, 'tailpad') and path.endswith('.cpp'):   # mw_tailpad.patch integrated: MW base-class layout (section 13)
        txt2, ntp = G.tailpad(txt2); nhw += ntp
    if hasattr(G, 'reclayout'):   # mw_reclayout.patch integrated (section 14)
        txt2, nrl = G.reclayout(txt2); nhw += nrl
    if nhw: txt = txt2
    if '__int128' in txt:
        txt = ('struct __attribute__((aligned(16))) dc_q128 { unsigned long long lo, hi; dc_q128() {} '
               'dc_q128(long long v) : lo(v), hi(v < 0 ? ~0ull : 0) {} };\n'
               + re.sub(r'(?:unsigned\s+|signed\s+)?__int128(?:_t)?', 'dc_q128', txt))
    if 'mode(TI)' in txt:
        txt = re.sub(r'typedef\s+(?:unsigned\s+)?int\s+(\w+)\s+__attribute__\(\(mode\(TI\)\)\);',
                     lambda m: (f'struct __attribute__((aligned(16))) {m.group(1)} {{ unsigned long long lo, hi; '
                                f'{m.group(1)}() {{}} {m.group(1)}(long long v) : lo(v), hi(v < 0 ? ~0ull : 0) {{}} }};'), txt)
    return txt, is_mw


def one(obj):
    src, inst, rel = unit_of(obj)
    if not os.path.exists(src): return obj, src, inst, '', 'nosrc'
    if '/bin2asm/' in obj: return obj, src, inst, '', 'translated'
    asm, txt0 = is_asm_unit(src)
    if asm: return obj, src, inst, '', 'translated'
    txt, is_mw = gen_text(src, inst, txt0)
    if txt is None: return obj, src, inst, '', 'no-mwabi-output'
    ext = '.c' if src.endswith('.c') else '.cpp'
    gsrc = os.path.join(ABI, 'src', rel + ext); os.makedirs(os.path.dirname(gsrc), exist_ok=True)
    dump = os.path.join(ABI, 'dump', rel + '.txt'); os.makedirs(os.path.dirname(dump), exist_ok=True)
    flags = ['-S' if f == '-c' else '-O0' if f == '-Os' else f for f in G.FLAGS]
    abi = ['-fpcc-struct-return', '-fplugin=' + G.MWRET] + G.DECOMP_FLAGS
    xinc = ['-include', G.XARGS_H] if any(n in txt for n in G.XARGS_NAMES) else []
    defs = [] if inst is None else [f'-DFAMILY_INSTANCE={inst}']
    lang = ['-x', 'c'] if ext == '.c' else []
    cmd = [G.CXX] + flags + abi + xinc + defs + lang + ['-iquote', os.path.dirname(src), gsrc, '-o', '/dev/null',
           '-fplugin=' + PLUGIN, '-fplugin-arg-abidump-out=' + dump + '.tmp']
    key = hashlib.sha1(('\0'.join(cmd) + txt).encode(errors='surrogateescape') + open(PLUGIN, 'rb').read()).hexdigest()
    if os.path.exists(dump) and open(dump).readline().strip() == '#' + key: return obj, src, inst, dump, 'cached'
    if not os.path.exists(gsrc) or open(gsrc, errors='replace').read() != txt: open(gsrc, 'w').write(txt)
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode or not os.path.exists(dump + '.tmp'):
        e = [l for l in r.stderr.splitlines() if 'error' in l]
        return obj, src, inst, '', 'fail: ' + (e[0] if e else r.stderr[-200:]).replace('\t', ' ').replace('\n', ' ')
    body = open(dump + '.tmp').read(); os.remove(dump + '.tmp')
    open(dump, 'w').write('#' + key + '\n' + body)
    return obj, src, inst, dump, 'ok'


def main():
    a = sys.argv
    jobs = int(a[a.index('-j') + 1]) if '-j' in a else 2
    objs = [l.strip() for l in open(os.path.join(ABI, 'objs.list')) if l.strip().startswith(OBJROOT)]
    if '--only' in a: objs = [o for o in objs if a[a.index('--only') + 1] in o]
    if '--limit' in a: objs = objs[:int(a[a.index('--limit') + 1])]
    t = time.time(); rows = []; n = 0
    with ThreadPoolExecutor(jobs) as ex:
        for r in ex.map(one, objs):
            rows.append(r); n += 1
            if n % 500 == 0: print(f'{n}/{len(objs)} {time.time() - t:.0f}s', flush=True)
    with open(os.path.join(ABI, 'units.tsv'), 'w') as f:
        for obj, src, inst, dump, st in rows: f.write(f'{obj}\t{src}\t{"" if inst is None else inst}\t{dump}\t{st}\n')
    from collections import Counter
    c = Counter(r[4].split(':')[0] for r in rows)
    print(f'abi_sweep: {len(rows)} objects in {time.time() - t:.0f}s: ' + ', '.join(f'{k} {v}' for k, v in c.most_common()))


if __name__ == '__main__':
    main()
