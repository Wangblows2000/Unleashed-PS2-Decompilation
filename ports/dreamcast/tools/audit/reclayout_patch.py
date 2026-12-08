#!/usr/bin/env python3
"""Write tools/audit/patches/mw_reclayout.patch (docs/ABI_AUDIT.md section 14): copies tools/audit/reclayout.py's
RL_* patterns and reclayout() into gamelink.py next to tailpad, adds them to the rewrite stamp and runs reclayout() on
every decomp C / C++ unit right after tailpad. Applies AFTER mw_tailpad.patch (generated against the current
gamelink.py with mw_tailpad applied in memory when it is not integrated yet). No-op when integrated.
usage: python3 tools/audit/reclayout_patch.py"""
import os, sys, difflib
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import tailpad_patch as TPP
GL = os.path.join(PORT, 'tools', 'gamelink.py'); OUT = os.path.join(HERE, 'patches', 'mw_reclayout.patch')
DOC = ('# MW record-layout rules besides tail padding (docs/ABI_AUDIT.md section 14; tools/audit/recdiff.py compares every\n'
       '# linked unit\'s records under both compilers): mwccps2 ignores #pragma pack(push/pop) and record-level packed, gives\n'
       '# a record of only zero-length arrays 1 byte, aligns long double to 8 and honours #pragma enumsalwaysint off.\n')


def patched(s):
    rl = open(os.path.join(HERE, 'reclayout.py')).read()
    blk = rl[rl.index('RL_STRIP = '):].rstrip() + '\n'
    def rep(s, a, b):
        if s.count(a) != 1: raise SystemExit(f'reclayout_patch: anchor not unique in gamelink.py: {a[:70]!r}')
        return s.replace(a, b)
    s = rep(s, "SYNC_RE = r'", DOC + blk + "SYNC_RE = r'")
    s = rep(s, 'inspect.getsource(tailpad) + ', 'inspect.getsource(tailpad) + inspect.getsource(reclayout) + RL_PACKED.pattern + RL_PRAGMA.pattern + RL_ZFIELD.pattern + RL_LDBL.pattern + RL_EAI.pattern + RL_ENUM.pattern + ')
    a = "                txt2, ntp = tailpad(txt2); nhw += ntp\n"
    s = rep(s, a, a + "            txt2, nrl = reclayout(txt2); nhw += nrl; ntp += nrl   # MW: pack(push) / record packed ignored, 1-byte zero-size records\n")
    return s


def main():
    cur = open(GL).read()
    if 'def reclayout(' in cur:
        print('mw_reclayout.patch: already integrated in tools/gamelink.py'); return
    base = cur if 'def tailpad(' in cur else TPP.patched(cur)
    new = patched(base)
    d = difflib.unified_diff(base.splitlines(True), new.splitlines(True), 'a/ports/dreamcast/tools/gamelink.py', 'b/ports/dreamcast/tools/gamelink.py')
    open(OUT, 'w').write(''.join(d))
    print(f'mw_reclayout.patch: gamelink.py +{len(new.splitlines()) - len(base.splitlines())} lines (after mw_tailpad.patch) -> {OUT}')


if __name__ == '__main__':
    main()
