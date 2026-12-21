#!/usr/bin/env python3
"""Host check before the final link: every game function the native objects call by name is defined by the game link
(the tools/gamelink.py closure), and none of the names they use would be a trap stub.
usage: native_closure.py build/game/closure.txt [--wrap "NAMES"] NATIVE.o ...   (Makefile $(TARGET), before GAME_LINK)

closure.txt (written by gamelink): `D name` for every name the game link defines (linked objects, aliases incl. SDK
ones, MW ctor / dtor wrappers, overlay thunks, absolute data names), `T name` for every name only a trap stub defines.
A native object's undefined func_XXXXXXXX (also as __real_func_XXXXXXXX: ld --wrap resolves __real_X to X) must be a
D name; any undefined name of a native object that is a T name fails too (the call would print GAME: MISSING and halt).
The closure follows references between game units only, so a function that native code calls stays in it only while a
translated caller references it or it is a root (tex-b57: thunk func_005363B0, called by dc_nnmat.c, dropped out when
its translated callers inlined it: an undefined reference at the link, after the whole game build).
Names defined by another native object are fine, and so is X of --wrap (GAME_WRAPS) when a native object defines
__wrap_X (ld --wrap sends every reference to X there). NATIVE_CLOSURE_NM / NATIVE_CLOSURE_PREFIX: nm and the C symbol
prefix (default sh-elf-nm, `_`; the host test uses nm and an empty prefix)."""
import os, re, subprocess, sys

FUNC = re.compile(r'func_[0-9A-F]{8}')


def check(closure, objs, nm='sh-elf-nm', pfx='_', wraps=()):
    """-> (number of game functions named, sorted list of failures as 'name (reason)')"""
    D, T = set(), set()
    for l in open(closure):
        p = l.split()
        if len(p) == 2: (D if p[0] == 'D' else T).add(p[1])
    und, dfn = set(), set()
    out = subprocess.run([nm, '-A'] + list(objs), capture_output=True, text=True, check=True).stdout if objs else ''
    for l in out.splitlines():
        p = l.split()
        if len(p) < 2 or not p[-1].startswith(pfx): continue
        t, n = p[-2], p[-1][len(pfx):]
        if t == 'U': und.add(n)
        elif t.isupper(): dfn.add(n)
    need, bad = set(), set()
    for n in und - dfn:
        m = n[len('__real_'):] if n.startswith('__real_') else n
        if n == m and m in wraps and '__wrap_' + m in dfn: continue   # resolved by the native wrapper
        if FUNC.fullmatch(m):
            need.add(m)
            if m not in D: bad.add(f'{m} (trap stub)' if m in T else f'{m} (not in the game link)')
        elif m in T: bad.add(f'{m} (trap stub)')
    return len(need), sorted(bad)


if __name__ == '__main__':
    a = sys.argv[2:]; wraps = set()
    if a[:1] == ['--wrap']: wraps = set(a[1].split()); a = a[2:]
    n, bad = check(sys.argv[1], a, os.environ.get('NATIVE_CLOSURE_NM', 'sh-elf-nm'), os.environ.get('NATIVE_CLOSURE_PREFIX', '_'),
                   wraps)
    if bad:
        print(f'native_closure: {len(bad)} name(s) native code calls are outside the game link: {" ".join(bad)}\n'
              '  root them for tools/gamelink.py (Makefile GAME_ROOTS; tools/platform_roots.py where present)', file=sys.stderr)
        sys.exit(1)
    print(f'native_closure: {n} game functions named by native code, all in the game link')
