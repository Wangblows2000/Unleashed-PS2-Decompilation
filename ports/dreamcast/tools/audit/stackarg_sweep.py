#!/usr/bin/env python3
"""Compile every LINKED decomp unit with the exact gamelink decomp command (-Os, mwret plugin, decomp flags) plus the
stack-argument audit plugin (tools/audit/stackarg.cc) -> build-abi/stackarg/dump/<unit>.txt: per definition the
emulated SH-4 incoming stack bytes and parameter slots (D), crtl->args.size / outgoing_args_size / frame (R), stores
into parameters (W), per call the stack bytes the caller passes and the call kind (C). Source text regenerated like
gamelink (abi_sweep.gen_text); translated units skipped. Never writes build/. Cached on command + text + plugin bytes.
usage: ~/src/venv/bin/python tools/audit/stackarg_sweep.py [-j N] [--list UNITS] [--only SUBSTR] [--mwret SO]
  --list: object list (default build-abi/stackarg/b11/units.lst, snapshot of the linked build's object list)
  --mwret: plugin to load instead of the build's mwret.so (the stack-arg pass: build-abi/stackarg/mwret_fix.so ->
           dump_fix/, plus `.o` objects for the binary scanner)
Output: build-abi/stackarg/sweep.tsv (obj  source  inst  dumpfile  status)   (sweep_fix.tsv with --mwret)"""
import os, re, sys, hashlib, subprocess, time
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(PORT, 'tools')); sys.path.insert(0, HERE)
import abi_sweep as W
G = W.G
SA = os.path.join(PORT, 'build-abi', 'stackarg'); PLUGIN = os.path.join(SA, 'stackarg.so')
A = sys.argv
MWRET = A[A.index('--mwret') + 1] if '--mwret' in A else None
SUB = '_fix' if MWRET else ''


def compile_unit(src, inst, rel):
    if not os.path.exists(src): return '', 'nosrc'
    asm, txt0 = W.is_asm_unit(src)
    if asm: return '', 'translated'
    txt, is_mw = W.gen_text(src, inst, txt0)
    if txt is None: return '', 'no-mwabi-output'
    ext = '.c' if src.endswith('.c') else '.cpp'
    gsrc = os.path.join(SA, 'src', rel + ext); os.makedirs(os.path.dirname(gsrc), exist_ok=True)
    dump = os.path.join(SA, 'dump' + SUB, rel + '.txt'); os.makedirs(os.path.dirname(dump), exist_ok=True)
    flags = ['-S' if f == '-c' else f for f in G.FLAGS] if not MWRET else list(G.FLAGS)
    abi = ['-fpcc-struct-return', '-fplugin=' + (MWRET or G.MWRET)] + G.DECOMP_FLAGS
    xinc = ['-include', G.XARGS_H] if any(n in txt for n in G.XARGS_NAMES) else []
    defs = [] if inst is None else [f'-DFAMILY_INSTANCE={inst}']
    lang = ['-x', 'c'] if ext == '.c' else []
    obj = dump[:-4] + '.o' if MWRET else '/dev/null'
    cmd = [G.CXX] + flags + abi + xinc + defs + lang + ['-iquote', os.path.dirname(src), gsrc, '-o', obj,
           '-fplugin=' + PLUGIN, '-fplugin-arg-stackarg-out=' + dump + '.tmp']
    key = hashlib.sha1(('\0'.join(cmd) + txt).encode(errors='surrogateescape') + open(PLUGIN, 'rb').read()
                       + (open(MWRET, 'rb').read() if MWRET else b'')).hexdigest()
    if os.path.exists(dump) and open(dump).readline().strip() == '#' + key: return dump, 'cached'
    if not os.path.exists(gsrc) or open(gsrc, errors='replace').read() != txt: open(gsrc, 'w').write(txt)
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode or not os.path.exists(dump + '.tmp'):
        e = [l for l in r.stderr.splitlines() if 'error' in l]
        return '', 'fail: ' + (e[0] if e else r.stderr[-200:]).replace('\t', ' ').replace('\n', ' ')
    body = open(dump + '.tmp').read(); os.remove(dump + '.tmp')
    open(dump, 'w').write('#' + key + '\n' + body)
    return dump, 'ok'


def one(obj):
    src, inst, rel = W.unit_of(obj)
    if '/bin2asm/' in obj or '/obj/asm/' in obj: return obj, src, inst, '', 'translated'
    d, st = compile_unit(src, inst, rel)
    return obj, src, inst, d, st


def main():
    jobs = int(A[A.index('-j') + 1]) if '-j' in A else 2
    lst = A[A.index('--list') + 1] if '--list' in A else os.path.join(SA, 'b11', 'units.lst')
    objs = [l.strip() for l in open(lst) if l.strip().startswith(W.OBJROOT)]
    if '--only' in A: objs = [o for o in objs if A[A.index('--only') + 1] in o]
    t = time.time(); rows = []; n = 0
    with ThreadPoolExecutor(jobs) as ex:
        for r in ex.map(one, objs):
            rows.append(r); n += 1
            if n % 1000 == 0: print(f'{n}/{len(objs)} {time.time() - t:.0f}s', flush=True)
    out = os.path.join(SA, 'sweep' + SUB + ('_only' if '--only' in A else '') + '.tsv')
    with open(out, 'w') as f:
        for obj, src, inst, dump, st in rows: f.write(f'{obj}\t{src}\t{"" if inst is None else inst}\t{dump}\t{st}\n')
    from collections import Counter
    c = Counter(r[4].split(':')[0] for r in rows)
    print(f'stackarg_sweep: {len(rows)} objects in {time.time() - t:.0f}s: ' + ', '.join(f'{k} {v}' for k, v in c.most_common()))


if __name__ == '__main__':
    main()
