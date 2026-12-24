#!/usr/bin/env python3
"""tools/overlays.py: calls of overlay code to a wrapped main function (GAME_WRAPS) reach the wrap.
usage: test_ovlwrap.py [MAIN_ELF OVL_OUT]   self test; with arguments also the linked images OVL_OUT/img/main_*.ld."""
import glob, os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'tools'))
import overlays as O
bad = 0
def check(n, ok):
    global bad; print(('ok   ' if ok else 'FAIL ') + n); bad += not ok
def table(): return {'_func_A': 0x100, '___wrap_func_A': 0x200, '_Alias_A': 0x100, '_func_B': 0x300, '___wrap_func_C': 0x400,
                     '___wrap_func_A.part.0': 0x500, '_func_D': 0x600, '___wrap_func_D': 0x600}
m = table(); o = O.wrap_redirect(m)
check('a wrapped name is the wrap', m['_func_A'] == 0x200)
check('others unchanged', m['_func_B'] == 0x300 and m['_func_D'] == 0x600 and '_func_C' not in m)
check('a name that ends in the original is reported', len(O.wrap_bypassed(['_func_A', '_func_B', '_Alias_A', '_func_D'], m, o)) == 1)
check('wrapped names only: nothing reported', not O.wrap_bypassed(['_func_A', '_func_B', '_func_D'], m, o))
O.OVL_REAL['func_A'] = 'test'; m = table(); o = O.wrap_redirect(m)
check('OVL_REAL keeps the original and is not reported', m['_func_A'] == 0x100 and not O.wrap_bypassed(['_func_A'], m, o))
O.OVL_REAL.clear()
if len(sys.argv) > 2:
    raw = {}
    for f in sorted(O.nm_syms(sys.argv[1]), key=lambda f: len(f) == 3 and f[1].islower()):
        if len(f) == 3: raw.setdefault(f[2], int(f[0], 16))
    orig = O.wrap_redirect(dict(raw)); n = 0
    for p in glob.glob(os.path.join(sys.argv[2], 'img', 'main_*.ld')):
        for l in open(p):
            s, _, v = l.rstrip(';\n').split(); n += 1
            if int(v, 16) in orig: check(f'{os.path.basename(p)}: {s} is the original of {orig[int(v, 16)]}', False)
    check(f'{n} references of the images', n > 0)
sys.exit(bad != 0)
