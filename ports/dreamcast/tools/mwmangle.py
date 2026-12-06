#!/usr/bin/env python3
"""Convert GCC (Itanium) mangled names of decomp class members to Metrowerks (CodeWarrior PS2) mangling,
so references emitted by GCC resolve to the original functions named in config/symbols.txt.
Subset: ctors (C1/C2), dtors (D0/D1/D2), plain methods, nested names, builtin/pointer/ref/const params,
substitutions S_/S<n>_. Returns (mw_name, kind) or None. kind: 'ctor', 'dtor0' (deleting), 'dtor', 'method'."""
import re

BUILTIN = {'v': 'v', 'i': 'i', 'j': 'Ui', 's': 's', 't': 'Us', 'c': 'c', 'h': 'Uc', 'a': 'Sc', 'f': 'f', 'd': 'd',
           'l': 'l', 'm': 'Ul', 'x': 'x', 'y': 'Ux', 'b': 'b', 'w': 'w', 'z': 'e'}

class P:
    def __init__(s, t): s.t = t; s.i = 0; s.subs = []
    def peek(s): return s.t[s.i] if s.i < len(s.t) else ''
    def num(s):
        m = re.match(r'\d+', s.t[s.i:]); s.i += len(m.group(0)); return int(m.group(0))
    def source(s):
        n = s.num(); r = s.t[s.i:s.i + n]; s.i += n; return r

def mw_class(names): return ''.join(f'{len(n)}{n}' for n in names) if len(names) == 1 else 'Q' + str(len(names)) + ''.join(f'{len(n)}{n}' for n in names)

def ptype(p):
    c = p.peek()
    if c in BUILTIN: p.i += 1; return BUILTIN[c]
    if c in 'PRK':
        p.i += 1; inner = ptype(p); r = {'P': 'P', 'R': 'R', 'K': 'C'}[c] + inner; p.subs.append(r); return r
    if c.isdigit():
        n = p.source(); r = f'{len(n)}{n}'; p.subs.append(r); return r
    if c == 'N':
        p.i += 1; names = []
        while p.peek() != 'E': names.append(p.source())
        p.i += 1; r = mw_class(names); p.subs.append(r); return r
    if c == 'S':
        m = re.match(r'S([0-9A-Z]*)_', p.t[p.i:]); p.i += len(m.group(0))
        k = 0 if not m.group(1) else int(m.group(1), 36) + 1
        return p.subs[k]
    raise ValueError('type ' + p.t[p.i:])

def convert(g):
    if not g.startswith('_Z'): return None
    try:
        p = P(g[2:])
        if p.peek() != 'N': return None
        p.i += 1; names = []
        while p.peek().isdigit(): names.append(p.source())
        kind = None
        m = re.match(r'(C[12]|D[012])', p.t[p.i:])
        if m:
            p.i += 2; kind = {'C1': 'ctor', 'C2': 'ctor', 'D0': 'dtor0', 'D1': 'dtor', 'D2': 'dtor'}[m.group(1)]
            cls = names
        else:
            kind = 'method'; cls = names[:-1]; meth = names[-1]
        if p.peek() != 'E': return None
        p.i += 1
        for n in range(1, len(cls) + 1): p.subs.append(mw_class(cls[:n]))
        params = ''
        while p.i < len(p.t): params += ptype(p)
        if params == '': params = 'v'
        c = mw_class(cls)
        if kind == 'ctor': return f'__ct__{c}F{params}', kind
        if kind.startswith('dtor'): return f'__dt__{c}Fv', kind
        return f'{meth}__{c}F{params}', kind
    except (ValueError, AttributeError, IndexError):
        return None

if __name__ == '__main__':
    for t in ['_ZN10CC_TObjectC1EPv', '_ZN10CD_TObjectD2Ev', '_ZN10CC_SQTableC1EP13SQSharedStatei', '_ZN10CC_SQTableC1EPvi']:
        print(t, convert(t))
