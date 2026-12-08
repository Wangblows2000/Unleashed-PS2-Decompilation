#!/usr/bin/env python3
"""Compile every LINKED decomp unit with the exact gamelink compile command (-Os, mwret plugin, decomp flags) plus the
memdump plugin (tools/audit/memdump.cc) -> build-abi/mdump/<unit>.txt: GCC's memory accesses per function (base +
constant offset, size, read/write), mem* call sizes and local aggregates. Source text regenerated like gamelink
(abi_sweep.gen_text); translated units skipped. Never writes build/. Cached on command + text + plugin bytes.
usage: ~/src/venv/bin/python tools/audit/layout_sweep.py [-j N] [--only SUBSTR] [--addrs A,B]   (needs . ./env.sh)
  --addrs: compile these decomp functions' units as well (by address, even when routed to bin2asm: calibration)
  --objs FILE: only these objects (-> build-abi/mdump_only.tsv)
  --tailpad: the text after tools/audit/tailpad.py's rewrite (mw_tailpad.patch), units with a rewrite only ->
             build-abi/mdump_tp/, build-abi/mdump_tp.tsv (then: layout_audit.py --tsv build-abi/mdump_tp.tsv)
Output: build-abi/mdump.tsv (obj  source  inst  dumpfile  status)"""
import os, re, sys, hashlib, subprocess, time
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(PORT, 'tools')); sys.path.insert(0, HERE)
import abi_sweep as W
G = W.G
ABI = os.path.join(PORT, 'build-abi'); PLUGIN = os.path.join(ABI, 'memdump.so')
TAILPAD = '--tailpad' in sys.argv
import tailpad as TP


def compile_unit(src, inst, rel, plugin=PLUGIN, mwret=None):
    """-> (dumpfile, status). The gamelink decomp command with -S -o /dev/null and the memdump plugin."""
    if not os.path.exists(src): return '', 'nosrc'
    asm, txt0 = W.is_asm_unit(src)
    if asm: return '', 'translated'
    txt, is_mw = W.gen_text(src, inst, txt0)
    if txt is None: return '', 'no-mwabi-output'
    ext = '.c' if src.endswith('.c') else '.cpp'
    sub = ''
    if TAILPAD:
        if ext != '.cpp': return '', 'none'
        if hasattr(G, 'tailpad'): ntp = '__mw_tpt' in txt   # integrated: gen_text already rewrote it
        else: txt, ntp = TP.tailpad(txt)
        sub = '_tp'
        if not ntp: return '', 'none'
    gsrc = os.path.join(ABI, 'msrc' + sub, rel + ext); os.makedirs(os.path.dirname(gsrc), exist_ok=True)
    dump = os.path.join(ABI, 'mdump' + sub, rel + '.txt'); os.makedirs(os.path.dirname(dump), exist_ok=True)
    flags = ['-S' if f == '-c' else f for f in G.FLAGS]
    abi = ['-fpcc-struct-return', '-fplugin=' + (mwret or G.MWRET)] + G.DECOMP_FLAGS
    xinc = ['-include', G.XARGS_H] if any(n in txt for n in G.XARGS_NAMES) else []
    defs = [] if inst is None else [f'-DFAMILY_INSTANCE={inst}']
    lang = ['-x', 'c'] if ext == '.c' else []
    cmd = [G.CXX] + flags + abi + xinc + defs + lang + ['-iquote', os.path.dirname(src), gsrc, '-o', '/dev/null',
           '-fplugin=' + plugin, '-fplugin-arg-memdump-out=' + dump + '.tmp']
    al = os.environ.get('MEMDUMP_ALLOC', '')
    key = hashlib.sha1(('\0'.join(cmd) + txt).encode(errors='surrogateescape') + open(plugin, 'rb').read()
                       + (open(al, 'rb').read() if al and os.path.exists(al) else b'')).hexdigest()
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
    if '/bin2asm/' in obj: return obj, src, inst, '', 'translated'
    d, st = compile_unit(src, inst, rel)
    return obj, src, inst, d, st


def main():
    a = sys.argv
    jobs = int(a[a.index('-j') + 1]) if '-j' in a else 2
    objs = [l.strip() for l in open(os.path.join(ABI, 'objs.list')) if l.strip().startswith(W.OBJROOT)]
    if '--only' in a: objs = [o for o in objs if a[a.index('--only') + 1] in o]
    if '--objs' in a:   # explicit object list (one path per line, e.g. units with record-layout diffs, section 14)
        want = {l.strip() for l in open(a[a.index('--objs') + 1]) if l.strip()}
        objs = [o for o in objs if o in want]
    if TAILPAD:   # only units whose code the rewrite changes (build-abi/tailpad.tsv from tools/audit/tailpad.py)
        tpu = {l.split('\t')[0] for l in open(os.path.join(ABI, 'tailpad.tsv')) if l.rstrip('\n').endswith('\tchanged')}
        objs = [o for o in objs if o in tpu]
    if '--addrs' in a:   # extra units by address (routed ones included)
        by_addr, names, sdk = G.index()
        for x in a[a.index('--addrs') + 1].split(','):
            for p, inst in by_addr.get(int(x, 16), [])[:1]:
                if p.startswith(G.SRC):
                    rel = os.path.relpath(p, G.SRC) + ('' if inst is None else f'.{inst}')
                    o = W.OBJROOT + rel + '.o'
                    if o not in objs: objs.append(o)
    import layout_audit as LA   # allocator names for the H records (memdump reads $MEMDUMP_ALLOC)
    os.environ['MEMDUMP_ALLOC'] = LA.write_alloc_names()[0]
    t = time.time(); rows = []; n = 0
    with ThreadPoolExecutor(jobs) as ex:
        for r in ex.map(one, objs):
            rows.append(r); n += 1
            if n % 1000 == 0: print(f'{n}/{len(objs)} {time.time() - t:.0f}s', flush=True)
    out = os.path.join(ABI, 'mdump_tp.tsv' if TAILPAD else 'mdump.tsv' if '--only' not in a and '--objs' not in a else 'mdump_only.tsv')
    with open(out, 'w') as f:
        for obj, src, inst, dump, st in rows: f.write(f'{obj}\t{src}\t{"" if inst is None else inst}\t{dump}\t{st}\n')
    from collections import Counter
    c = Counter(r[4].split(':')[0] for r in rows)
    print(f'layout_sweep: {len(rows)} objects in {time.time() - t:.0f}s: ' + ', '.join(f'{k} {v}' for k, v in c.most_common()))


if __name__ == '__main__':
    main()
