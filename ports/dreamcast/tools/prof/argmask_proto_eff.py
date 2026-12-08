#!/usr/bin/env python3
"""argmask_proto_eff.py GAMELINK_PY ARGMASK_IN ARGMASK_OUT -- offline application of the native-prototype mask rule
(src/prof/patches/argmask_proto.patch: decomp callees and SDK alias rows) to an argmask file, against the LAST link (build/game/objs.list, read only):
  * the rule itself is GAMELINK_PY's native_proto() (the patched tools/gamelink.py copy), loaded as a module;
  * a row is narrowed only where the link used the native decomp unit for the address: its object is in objs.list and
    holds the first strong definition of func_<addr> (and of every symbols.txt name of the address), i.e. what
    gamelink's proto_guard checks after the closure.
Prints per-reason counts; ARGMASK_OUT feeds tools/prof/csz_m2c.py (MIPS2C_MASKS) for the code-size sample and the
differential harness (callee view: tests/asm_c/m2cdiff_gen.py M2CDIFF_VIEW=<ARGMASK_OUT>.view)."""
import collections, importlib.util, os, re, sys

gpy, ain, aout = sys.argv[1:4]
PORT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
sys.path.insert(0, os.path.join(PORT, 'tools'))
spec = importlib.util.spec_from_file_location('gamelink', gpy)
G = importlib.util.module_from_spec(spec); G.__file__ = os.path.join(PORT, 'tools', 'gamelink.py'); spec.loader.exec_module(G)
objs = [l.strip() for l in open(os.path.join(G.OUT, 'objs.list')) if l.strip()]
first = {}   # strong (T) definitions, first object in link order wins (gamelink weakens later duplicates)
for o in objs:
    for t, n in G.nm_all(o):
        if t == 'T': first.setdefault(n[1:], o)
by_addr, names, sdk = G.index()
rev = collections.defaultdict(set)
for n, v in names.items(): rev[v].add(n)
c = collections.Counter(); out = []; view = []
objset = set(objs)
for l in open(ain):
    p = l.split()
    if len(p) >= 5 and p[4] == '-' and (p[1] != '0' or p[2] != '0'):
        a = int(p[0][5:], 16); s = f'func_{a:08X}'; o = first.get(s, '')
        rel = o.split(os.path.join(G.OUT, 'obj') + os.sep, 1)[-1] if o else ''
        src = os.path.join(G.SRC, rel[:-2]) if rel.endswith('.cpp.o') else None
        if not o: c['no linked definition'] += 1
        elif src is None or rel.startswith(('bin2asm/', 'mips2c/', 'asm/', 'asm_c/', 'mwabi/', 'hw/', 'ti/')) or not os.path.exists(src): c['linked: translation / non-decomp'] += 1
        elif '/families/' in src or G.unit_class(src)[:2] != (False, False) or s in G.XARGS_NAMES: c['linked: decomp asm / MW / family / xargs'] += 1
        elif any(first.get(x, o) != o for x in rev[a]): c['linked: name defined elsewhere'] += 1
        elif (pr := G.native_proto(src, a)) is None: c['native: prototype not 32-bit scalar'] += 1
        else:
            ni, nf = min(int(p[1]), pr[0]), min(int(p[2]), pr[1])
            view.append(f'{s} {pr[0]} {pr[1]}\n')
            if (ni, nf) != (int(p[1]), int(p[2])):
                c['native: narrowed'] += 1; c[f'narrowed from {p[1]} {p[2]}'] += (p[1], p[2]) == ('8', '8')
                l = ' '.join([p[0], str(ni), str(nf)] + p[3:]) + '\n'
            else: c['native: unchanged'] += 1
    out.append(l)
have = {l.split()[0] for l in out if l.split()}
for a, n in sorted(sdk.items()):   # SDK aliases: rows from the replacement's prototype (gamelink sdk_proto)
    if f'func_{a:08X}' in have: continue
    pr = G.sdk_proto(n)
    if pr is None: c['SDK alias: prototype not 32-bit scalar'] += 1; continue
    out.append(f'func_{a:08X} {pr[0]} {pr[1]} 1 -\n'); view.append(f'func_{a:08X} {pr[0]} {pr[1]}\n'); c['SDK alias rows added'] += 1
open(aout, 'w').write(''.join(out)); open(aout + '.view', 'w').write(''.join(view))
print('argmask_proto_eff: ' + ', '.join(f'{k}: {v}' for k, v in sorted(c.items())))
