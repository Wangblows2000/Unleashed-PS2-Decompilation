#!/usr/bin/env python3
"""Focused test for the gamelink family-file binding (docs/MEMORY_FIT.md section 7).

usage: test_family_index.py [GAMELINK.py]   (default tools/gamelink.py; a patched copy can be given: it is executed
       as if it were tools/gamelink.py, so its paths resolve to this checkout)
Checks on index() + first-candidate selection (srcs_for()[:1] without the force_bin/passthru overrides):
  1. no unit comes from src/templates (generator inputs with @A0@ placeholders)
  2. no multi-instance family file (#if FAMILY_INSTANCE) is selected without an instance number
  3. the static initialisers that the snapshot mis-bound construct their own globals:
     0x008473F0 -> D_00828280 (hkClass 'hkpConstrainedSystemFilter'), 0x008428F0 -> D_0081FD20 (hkClass 'hkpShape')
  4. the mis-bound function seeds no longer select an instance-0 body:
     0x0040D5D0 (calls func_0040D690), 0x0051E680 (jumps func_00536A60), 0x00693520 (own branch targets)
Exit status 0 = all PASS."""
import os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
PORT = os.path.abspath(os.path.join(HERE, '..', '..'))
REAL = os.path.join(PORT, 'tools', 'gamelink.py')
MARK_RE = re.compile(r'^/\* SLUS_218\.46 0x([0-9A-F]{8})', re.M)

def load(path):
    sys.path.insert(0, os.path.dirname(REAL))
    g = {'__name__': 'gamelink_under_test', '__file__': REAL}
    exec(compile(open(path).read(), REAL, 'exec'), g)
    return g

def unit_text(p, inst):
    t = open(p, errors='replace').read()
    if inst is None:
        if '#if FAMILY_INSTANCE' not in t: return t
        inst = 0   # compiled without -DFAMILY_INSTANCE: the undefined macro is 0 in #if -> the instance-0 block
    blocks = re.split(r'(?m)^#if FAMILY_INSTANCE == ', t)
    for b in blocks[1:]:
        if b.split(None, 1)[0] == str(inst): return b
    return ''

def main():
    g = load(sys.argv[1] if len(sys.argv) > 1 else REAL)
    by_addr, _names, _sdk = g['index']()
    SRC = g['SRC']
    fails = 0
    def check(name, cond, detail=''):
        nonlocal fails
        print('TEST %s %s%s' % (name, 'PASS' if cond else 'FAIL', '' if cond else ' ' + detail))
        fails += 0 if cond else 1
    first = {a: lst[0] for a, lst in by_addr.items()}
    tmpl = [a for a, (p, i) in first.items() if os.path.relpath(p, SRC).startswith('templates' + os.sep)]
    check('no_template_units', not tmpl, '%d addresses select src/templates, e.g. %s' % (len(tmpl), ['%08X' % a for a in tmpl[:4]]))
    noinst = [a for a, (p, i) in first.items() if '/families/' in p and i is None and '#if FAMILY_INSTANCE' in open(p, errors='replace').read()]
    check('family_units_have_instance', not noinst, '%d, e.g. %s' % (len(noinst), ['%08X' % a for a in noinst[:6]]))
    for a, want in ((0x008473F0, 'D_00828280'), (0x008428F0, 'D_0081FD20')):
        p, i = first.get(a, (None, None))
        check('sinit_%08X_builds_%s' % (a, want), p is not None and want in unit_text(p, i),
              'selected %s inst %s' % (p and os.path.relpath(p, SRC), i))
    for a, bad in ((0x0040D5D0, 'func_00216120'), (0x0051E680, 'func_005182E0'), (0x00693520, None)):
        p, i = first.get(a, (None, None))
        t = unit_text(p, i) if p else ''
        inst0 = p is not None and '/families/' in p and i is None
        ok = p is None or (not inst0 and (bad is None or bad not in t))   # None -> translated from the binary
        check('func_%08X_not_instance0' % a, ok, 'selected %s inst %s' % (p and os.path.relpath(p, SRC), i))
    print('FAMILY_INDEX DONE %d' % fails)
    sys.exit(1 if fails else 0)

if __name__ == '__main__':
    main()
