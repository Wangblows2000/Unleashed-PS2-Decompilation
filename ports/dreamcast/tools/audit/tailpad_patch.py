#!/usr/bin/env python3
"""Write tools/audit/patches/mw_tailpad.patch against the CURRENT tools/gamelink.py (docs/ABI_AUDIT.md section 13).
The patch copies tools/audit/tailpad.py's TP_HEAD / TP_STRIP / tp_bases / tailpad verbatim into gamelink.py (before
SYNC_RE), adds them to the rewrite stamp and runs tailpad() on every decomp .cpp unit after the sync rewrite; tail-padded
units get a per-unit+instance hw/ file. Rerun after the lead edits gamelink.py. No-op when already integrated.
usage: python3 tools/audit/tailpad_patch.py"""
import os, sys, difflib
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
GL = os.path.join(PORT, 'tools', 'gamelink.py'); OUT = os.path.join(HERE, 'patches', 'mw_tailpad.patch')

DOC = ('# MW base-class tail padding (docs/ABI_AUDIT.md section 13; tools/audit/tailpad.py measures it): GCC (Itanium ABI) starts a\n'
       '# derived class\'s first own field at the non-POD base\'s data size (dsize), mwccps2 at sizeof(base). boost sp_counted_impl_p:\n'
       '# base {s64 use, s64 weak, __mwvp} dsize 0x14 / sizeof 0x18 -> GCC px_ @0x14 + new(0x18), MW px_ @0x18 + new(0x20); the original\n'
       '# dispose deletes the word past the GCC block. Each `struct|class N : B... {` gets an unnamed zero-width bit-field of a type\n'
       '# aligned to alignof(B) (not a member: aggregates, emptiness, standard-layout unchanged) -> next field at sizeof(B).\n')


def patched(s):
    tp = open(os.path.join(HERE, 'tailpad.py')).read()
    blk = tp[tp.index('TP_HEAD = '):tp.index('# ---------------------------------------------------------------- measurement')].rstrip() + '\n'
    def rep(s, a, b):
        if s.count(a) != 1: raise SystemExit(f'tailpad_patch: anchor not unique in gamelink.py: {a[:70]!r}')
        return s.replace(a, b)
    s = rep(s, "SYNC_RE = r'", DOC + blk + "SYNC_RE = r'")
    s = rep(s, 'inspect.getsource(long64) + ', 'inspect.getsource(long64) + inspect.getsource(tailpad) + inspect.getsource(tp_bases) + TP_HEAD.pattern + ')
    a = "            txt2, nsy = re.subn(SYNC_RE, '__sync_synchronize();', txt2)\n            nhw += nsy\n"
    s = rep(s, a, a + "            ntp = 0\n"
                      "            if src.endswith('.cpp'):   # MW layout: derived fields start at sizeof(base), no tail-padding reuse\n"
                      "                txt2, ntp = tailpad(txt2); nhw += ntp\n")
    a = "                src2 = os.path.join(OUT, 'hw', os.path.basename(src)); "
    if a not in s: return s   # the lead made hw/ paths per unit (relative): nothing to add
    s = rep(s, a, "                # tail-padded units: one file per unit + instance (basenames repeat across overlay directories)\n"
                  "                src2 = os.path.join(OUT, 'hw', rel + tag + '.cpp' if ntp else os.path.basename(src)); ")
    return s


def main():
    cur = open(GL).read()
    if 'def tailpad(' in cur:
        print('mw_tailpad.patch: already integrated in tools/gamelink.py'); return
    new = patched(cur)
    d = difflib.unified_diff(cur.splitlines(True), new.splitlines(True), 'a/ports/dreamcast/tools/gamelink.py', 'b/ports/dreamcast/tools/gamelink.py')
    open(OUT, 'w').write(''.join(d))
    print(f'mw_tailpad.patch: gamelink.py +{sum(1 for l in new.splitlines()) - sum(1 for l in cur.splitlines())} lines -> {OUT}')


if __name__ == '__main__':
    main()
