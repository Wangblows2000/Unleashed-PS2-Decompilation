#!/usr/bin/env python3
"""Classes 3 and 5 from the abidump records of every linked decomp unit.

Class 3: same-named records whose GCC layouts disagree between TUs that meet through a strong out-of-line member
symbol (method defined in TU A, called from TU B). Conflict = a field name both layouts declare at different bit
offsets (padding-style names ignored), or a different record size (weak: partial declarations).
Class 5 (MW vs GCC, rules measured by tools/audit/mw_probe.py):
  - 8-byte scalar members (long long / double / long double / MW long) at a bit offset that is not 8-byte aligned, or
    records holding them with < 8-byte alignment (PS2 EABI aligns them to 8; residual misses of the W64 / long64
    rewrite, e.g. `long double`, template arguments);
  - data-member pointers (MW: offset + 1, null 0; GCC: offset, null -1);
  - feature counts: float->int conversions, 64-bit multiply/divide/shift (libgcc helpers), va_start/va_arg,
    libm builtin calls (EE sqrt.s returns sqrt(|x|), newlib sqrtf(-x) = NaN), variadic definitions.
Output: build-abi/layout_conflicts.tsv, build-abi/layout_w64.tsv, build-abi/features.tsv; summary on stdout.
usage: python3 tools/audit/abi_layout.py"""
import os, sys, re, collections
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import abi_link as L
PADNAME = re.compile(r'^(_|pad|unk|field|m_pad|gap|p|x|reserved|dummy|__mwvp)\w*?\d*$|^_\w*$|^(pad|unk|field)_?[0-9A-Fa-fx]*$', re.I)


def parse_fields(s):
    out = []
    if s == '-': return out
    for f in s.split(','):
        p = f.split(':')
        if len(p) >= 4: out.append((p[0], int(p[1]), int(p[2]), p[3], len(p) > 4))
    return out


def sym_class(n):
    """mangled member symbol (no leading '_') -> qualified class name or None"""
    m = re.match(r'_ZN(?:K|V)?', n)
    if not m: return None
    i = m.end(); comps = []
    while i < len(n) and n[i].isdigit():
        j = i
        while n[j].isdigit(): j += 1
        k = int(n[i:j]); comps.append(n[j:j + k]); i = j + k
    if not comps: return None
    if n[i:i + 2] in ('C1', 'C2', 'D0', 'D1', 'D2'): return '::'.join(comps)
    return '::'.join(comps[:-1]) or None


def main():
    lk = L.Link()
    dec = [o for o in lk.objs if lk.kind(o) == 'decomp']
    lay = collections.defaultdict(dict)    # name -> {obj: (size, align, fields)}
    w64 = []; mptr = []; feat = collections.Counter(); featu = collections.defaultdict(set); math = collections.Counter()
    variadic = []
    for o in dec:
        d = lk.dump(o)
        for t in d['T']:
            name, size, align, fs = t[0], int(t[1]), int(t[2]), parse_fields(t[3])
            lay[name][o] = (size, align, fs)
            for fn, off, sz, kind, bf in fs:
                if kind in 'ld' and sz == 64 and off % 64:
                    w64.append((os.path.relpath(o, L.OBJROOT), name, fn, off // 8, 'member at offset not 8-aligned'))
                if kind == 'm': mptr.append((os.path.relpath(o, L.OBJROOT), name, fn))
            if any(k in 'ld' and sz == 64 for _, _, sz, k, _ in fs) and align < 64:
                w64.append((os.path.relpath(o, L.OBJROOT), name, '-', size, f'record align {align // 8} < 8'))
        for f, k, c in d['F']:
            feat[k] += int(c); featu[k].add(o)
        for f, b in d['M']: math[b] += 1
        for s, (pub, ret, params, va) in d['D'].items():
            if va and pub: variadic.append((os.path.relpath(o, L.OBJROOT), s, params))
    # class 3: conflicts
    def conflict(a, b):
        fa = {f[0]: f for f in a[2] if not PADNAME.match(f[0])}; fb = {f[0]: f for f in b[2] if not PADNAME.match(f[0])}
        offs = [(n, fa[n][1] // 8, fb[n][1] // 8) for n in fa.keys() & fb.keys() if fa[n][1] != fb[n][1]]
        return offs
    meets = collections.defaultdict(set)   # (class, defobj) -> referencing objs
    defs = {}
    for o in dec:
        for t, n in lk.nmc.get(o, (0, ()))[1]:
            if not n.startswith('__Z'): continue
            c = sym_class(n[1:])
            if not c or c not in lay: continue
            if t == 'T': defs.setdefault(n[1:], (c, o))
    for o in dec:
        for t, n in lk.nmc.get(o, (0, ()))[1]:
            if t == 'U' and n[1:] in defs:
                c, do = defs[n[1:]]
                s2, real = lk.resolve(n[1:])
                if real == do and do != o: meets[(c, do)].add((o, n[1:]))
    rows = []; ncls = set(); nsz = set()
    for (c, do), refs in meets.items():
        la = lay[c].get(do)
        if not la: continue
        for o, sym in refs:
            lb = lay[c].get(o)
            if not lb: continue
            offs = conflict(la, lb)
            if offs or la[0] != lb[0]:
                kind = 'field-offset' if offs else 'size'
                (ncls if offs else nsz).add(c)
                rows.append((c, kind, os.path.relpath(do, L.OBJROOT), la[0], os.path.relpath(o, L.OBJROOT), lb[0], sym,
                             ' '.join(f'{n}@{x:#x}/{y:#x}' for n, x, y in offs[:4]) or '-'))
    multi = sum(1 for c, v in lay.items() if len({(x[0], tuple(x[2])) for x in v.values()}) > 1)
    with open(os.path.join(L.ABI, 'layout_conflicts.tsv'), 'w') as f:
        f.write('class\tkind\tdefining_obj\tdef_size\tcalling_obj\tcall_size\tsymbol\tfield def_off/call_off\n')
        for r in sorted(rows, key=lambda r: (r[1] != 'field-offset', r[0])): f.write('\t'.join(map(str, r)) + '\n')
    with open(os.path.join(L.ABI, 'layout_w64.tsv'), 'w') as f:
        f.write('object\trecord\tfield\toffset_or_size\tproblem\n')
        for r in w64: f.write('\t'.join(map(str, r)) + '\n')
        for r in mptr: f.write('\t'.join(r) + '\t-\tdata-member pointer field (MW offset+1 encoding)\n')
    with open(os.path.join(L.ABI, 'features.tsv'), 'w') as f:
        f.write('feature\tcount\tunits\n')
        for k, v in sorted(feat.items()): f.write(f'{k}\t{v}\t{len(featu[k])}\n')
        for k, v in math.most_common(): f.write(f'builtin {k}\t{v}\t-\n')
        for r in variadic: f.write('variadic definition\t' + '\t'.join(r) + '\n')
    print(f'abi_layout: {len(dec)} decomp objects, {len(lay)} named records, {multi} with >1 distinct GCC layout')
    print(f'  class 3: strong member symbols crossing TUs with conflicting layouts: {len(rows)} references, '
          f'{len(ncls)} classes field-offset conflict, {len(nsz - ncls)} size-only')
    print(f'  class 5: misaligned 8-byte members/records {len(w64)}; data-member pointer fields {len(mptr)}; '
          f'features ' + ', '.join(f'{k} {v}/{len(featu[k])} units' for k, v in sorted(feat.items()))
          + f'; libm builtins ' + ', '.join(f'{k} {v}' for k, v in math.most_common(8)) + f'; variadic defs {len(variadic)}')


if __name__ == '__main__':
    main()
