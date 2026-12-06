#!/usr/bin/env python3
"""Naming coverage of matched functions (deterministic). A function counts as named when its compiled symbol
carries an evidence-backed name: a plain name that is not func_/sym_<ADDR>, or a C++ member/ctor/dtor whose class
is a real (RTTI) class rather than C_/CC_/CD_/CO_<ADDR>. Writes analysis/naming/coverage.md."""
import glob, json, re
from collections import Counter
from pathlib import Path

R = Path(__file__).resolve().parents[2]
ADDR = re.compile(r'(?:func|sym|C|CC|CD|CO|Unk|UnkVirt)_[0-9A-F]{8}')
# CD_<Class>/CC_<Class> (tools/naming/cdcc.py) count as named
c, seen = Counter(), set()
for p in sorted(glob.glob(str(R / 'analysis/matches/*.json'))):
    e = json.load(open(p))
    for it in e.get('results', [e]):
        if not it.get('counts_as_match'):
            continue
        key = (it.get('module', 'SLUS_218.46'), it['function'])
        if key in seen:
            continue
        seen.add(key)
        s = it.get('symbol') or ''
        mod = 'main' if key[0] == 'SLUS_218.46' else 'overlay'
        if re.fullmatch(r'func_[0-9A-F]{8}', s):
            c[mod, 'address-based'] += 1
        elif '__' in s[1:] and not re.match(r'func_[0-9A-F]{8}__', s):
            cls = re.search(r'__(?:Q\d+_)?(\d+)([A-Za-z_]\w*)', s[2:] if s.startswith('__') else s)
            name = cls.group(2)[:int(cls.group(1))] if cls else ''
            if not cls and not ADDR.search(s):
                c[mod, 'named function'] += 1     # global operators / C names containing '__' (e.g. __nw__FUi, _blob__set)
            else:
                c[mod, 'member of named class' if name and not ADDR.fullmatch(name) and not ADDR.match(name) else 'member of address class'] += 1
        elif ADDR.search(s):
            c[mod, 'address-based'] += 1
        else:
            c[mod, 'named function'] += 1
lines = ['# Naming coverage (tools/naming/coverage.py)', '', '| module | kind | functions |', '|---|---|---|']
for k in sorted(c):
    lines.append('| %s | %s | %d |' % (k[0], k[1], c[k]))
named = sum(v for k, v in c.items() if k[1] in ('named function', 'member of named class'))
lines += ['', 'Named (plain name or member of an RTTI-named class): %d of %d matched functions.' % (named, sum(c.values()))]
(R / 'analysis/naming/coverage.md').write_text('\n'.join(lines) + '\n')
print('\n'.join(lines[4:]))
