#!/usr/bin/env python3
"""MW base-class tail padding (docs/ABI_AUDIT.md section 13). GCC's Itanium C++ ABI lays a derived class's first own
field at the base subobject's DATA size (dsize: end of its last field) when the base is not POD-for-layout (has a
constructor, private members, a vptr ...); mwccps2 always starts it at sizeof(base). boost sp_counted_impl_p<T>:
base {s64 use_count_ @0, s64 weak_count_ @8, __mwvp @0x10} has dsize 0x14, sizeof 0x18 -> GCC px_ @0x14 / new(0x18),
MW px_ @0x18 / new(0x20); the original dispose (0xFBE30) then deletes the word past the GCC block.

tailpad(txt) -> (txt, n): every `struct|class NAME [<args>] [final] : BASES {` (not enum, not packed, no virtual base)
gets, right after its `{`,
    typedef char __attribute__((aligned(MAXALIGN(BASES)))) __mw_tpt; __mw_tpt : 0;
An unnamed zero-width bit-field is not a member (aggregate init, emptiness, standard-layout unchanged) but aligns the
next field to alignof(base) = sizeof(base) rounded: exactly MW's placement. Empty bases: alignment 1, no-op.
Dependent bases (templates) are evaluated at instantiation.

usage (measurement, snapshot only; needs . ./env.sh):
  ~/src/venv/bin/python tools/audit/tailpad.py [-j 2]
  compiles every linked decomp unit's generated text (build-abi/msrc, from layout_sweep) with and without the rewrite
  (-S, exact decomp command) -> build-abi/tailpad.tsv (unit, symbol, address, status) and a summary."""
import os, re, sys, subprocess, hashlib, time
from concurrent.futures import ThreadPoolExecutor

TP_HEAD = re.compile(r'\b(struct|class)\s+((?:__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)\s*|alignas\s*\([^()]*\)\s*)*)'
                     r'([A-Za-z_]\w*)\s*(<(?:[^<>{};]|<(?:[^<>{};]|<[^<>{};]*>)*>)*>)?\s*(?:final\s*)?:(?!:)([^{};]*)\{')
TP_STRIP = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)


def tp_bases(clause):
    """base-clause text -> list of base type names, or None (virtual base / unparseable)."""
    out = []; d = 0; cur = ''
    for c in clause + ',':
        if c in '<(': d += 1
        elif c in '>)': d -= 1
        if c == ',' and d == 0:
            b = re.sub(r'\b(public|private|protected)\b', ' ', cur).strip()
            if not b or re.search(r'\bvirtual\b', b) or '...' in b: return None
            out.append(b); cur = ''
        else: cur += c
    return out if d == 0 else None


def tailpad(txt):
    """MW layout: a derived class's first own field at sizeof(base) (no Itanium tail-padding reuse); see module doc."""
    clean = TP_STRIP.sub(lambda m: ' ' * len(m.group(0)), txt)
    out = []; last = 0; n = 0
    for m in TP_HEAD.finditer(clean):
        if re.search(r'\benum\s*$', clean[max(0, m.start() - 12):m.start()]): continue
        if 'packed' in m.group(2) or 'packed' in m.group(5): continue
        bases = tp_bases(m.group(5))
        if not bases: continue
        al = [f'__alignof__({b})' for b in bases]
        ex = al[0]
        for a in al[1:]: ex = f'({ex} > {a} ? {ex} : {a})'
        out.append(txt[last:m.end()])
        out.append(f' typedef char __attribute__((aligned({ex}))) __mw_tpt; __mw_tpt : 0; ')
        last = m.end(); n += 1
    out.append(txt[last:])
    return ''.join(out), n


# ---------------------------------------------------------------- measurement
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
ABI = os.path.join(PORT, 'build-abi')


def norm_asm(s):
    """.s text -> {symbol: normalised body}: .file/.ident dropped, local labels renumbered per function."""
    funcs = {}; cur = None; body = []
    for l in s.splitlines():
        if l.startswith('\t.file') or l.startswith('\t.ident'): continue
        m = re.match(r'^([A-Za-z_$][\w$.]*):$', l)
        if m and not m.group(1).startswith('.L'):
            if cur: funcs[cur] = body
            cur = m.group(1); body = []; continue
        body.append(l)
    if cur: funcs[cur] = body
    out = {}
    for k, b in funcs.items():
        lab = {}
        out[k] = '\n'.join(re.sub(r'\.L\w+', lambda q: lab.setdefault(q.group(0), f'.L{len(lab)}'), l) for l in b)
    return out


TP_INS = re.compile(r' typedef char __attribute__\(\(aligned\(.*?\)\)\) __mw_tpt; __mw_tpt : 0; ')   # tailpad()'s insertion


def measure(obj):
    import abi_sweep as W
    G = W.G
    src, inst, rel = W.unit_of(obj)
    ext = '.c' if src.endswith('.c') else '.cpp'
    gsrc = os.path.join(ABI, 'msrc', rel + ext)
    if ext == '.c' or not os.path.exists(gsrc): return obj, [], 'skip'
    txt = open(gsrc, errors='replace').read()
    if '__mw_tpt' in txt:   # mw_tailpad integrated in gamelink: msrc is rewritten; the baseline strips the inserted bit-fields
        txt2 = txt; txt, n = TP_INS.subn('', txt); st = 'integrated'
    else:
        txt2, n = tailpad(txt); st = 'rewrites'
    if not n: return obj, [], 'none'
    d = os.path.join(ABI, 'tpsrc', rel); os.makedirs(d, exist_ok=True)
    res = []
    for tag, t in (('a', txt), ('b', txt2)):
        p = os.path.join(d, tag, os.path.basename(gsrc)); os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, 'w').write(t)
        flags = ['-S' if f == '-c' else f for f in G.FLAGS]
        abi = ['-fpcc-struct-return', '-fplugin=' + G.MWRET] + G.DECOMP_FLAGS
        xinc = ['-include', G.XARGS_H] if any(nm in t for nm in G.XARGS_NAMES) else []
        defs = [] if inst is None else [f'-DFAMILY_INSTANCE={inst}']
        cmd = [G.CXX] + flags + abi + xinc + defs + ['-iquote', os.path.dirname(src), p, '-o', p + '.s']
        key = hashlib.sha1(('\0'.join(cmd) + t).encode(errors='surrogateescape')).hexdigest()
        if not (os.path.exists(p + '.key') and open(p + '.key').read() == key and os.path.exists(p + '.s')):
            r = subprocess.run(cmd, capture_output=True, text=True)
            if r.returncode:
                e = [l for l in r.stderr.splitlines() if 'error' in l]
                return obj, [], f'fail-{tag}: ' + (e[0] if e else r.stderr[-200:]).replace('\t', ' ').replace('\n', ' ')
            open(p + '.key', 'w').write(key)
        res.append(norm_asm(open(p + '.s').read()))
    a, b = res
    ch = sorted(k for k in set(a) | set(b) if a.get(k) != b.get(k))
    return obj, ch, f'{st} {n}'


_FAM = {}
def unit_addr(obj):
    """original address of a unit: family instance header (/* SLUS_218.46 0x... */ before #if FAMILY_INSTANCE == N) or
    the _XXXXXXXX file-name suffix; None otherwise"""
    import abi_sweep as W
    src, inst, rel = W.unit_of(obj)
    if inst is not None:
        if src not in _FAM:
            m = {}; a = None
            for l in open(src, errors='replace'):
                q = re.match(r'/\* SLUS_218\.46 0x([0-9A-Fa-f]{8})', l)
                if q: a = int(q.group(1), 16)
                q = re.match(r'#if FAMILY_INSTANCE == (\d+)', l)
                if q and a is not None: m[int(q.group(1))] = a
            _FAM[src] = m
        return _FAM[src].get(inst)
    q = re.search(r'_([0-9A-F]{8})\.(?:cpp|c)$', src)
    return int(q.group(1), 16) if q else None


def main():
    sys.path.insert(0, os.path.join(PORT, 'tools')); sys.path.insert(0, HERE)
    import abi_link as L
    a = sys.argv; jobs = int(a[a.index('-j') + 1]) if '-j' in a else 2
    objs = [l.split('\t')[0] for l in open(os.path.join(ABI, 'mdump.tsv')) if l.split('\t')[4].strip() in ('ok', 'cached')]
    if '--only' in a: objs = [o for o in objs if a[a.index('--only') + 1] in o]
    names = L.load_names(); t = time.time(); rows = []
    from collections import Counter
    st = Counter(); nun = 0
    with ThreadPoolExecutor(jobs) as ex:
        for k, (obj, ch, s) in enumerate(ex.map(measure, objs)):
            st[s.split(':')[0].split(' ')[0]] += 1
            if s.startswith('fail'): rows.append((obj, '-', '-', s))
            if ch: nun += 1
            for sym in ch:
                x = L.addr_of(sym[1:] if sym.startswith('_') else sym, names)
                if x is None:   # unmapped GCC symbol (e.g. a family's C2 constructor): the unit's own original function
                    ua = unit_addr(obj); rows.append((obj, sym, f'{ua:08X}' if ua is not None else '-', 'changed-unit')); continue
                rows.append((obj, sym, f'{x:08X}', 'changed'))
            if (k + 1) % 2000 == 0: print(f'{k + 1}/{len(objs)} {time.time() - t:.0f}s', flush=True)
    out = os.path.join(ABI, 'tailpad.tsv' if '--only' not in a else 'tailpad_only.tsv')
    with open(out, 'w') as f:
        f.write('unit\tsymbol\taddress\tstatus\n')
        for r in rows: f.write('\t'.join(r) + '\n')
    fn = {r[2] for r in rows if r[3] == 'changed' and r[2] != '-'}; fu = {r[2] for r in rows if r[3] == 'changed-unit' and r[2] != '-'} - fn
    print(f'tailpad: {len(objs)} units: {dict(st)}; {nun} units change code: {len(fn)} original functions by symbol + {len(fu)} by unit '
          f'address ({sum(1 for r in rows if r[2] == "-")} unmapped) -> {out} ({time.time() - t:.0f}s)')


if __name__ == '__main__':
    main()
