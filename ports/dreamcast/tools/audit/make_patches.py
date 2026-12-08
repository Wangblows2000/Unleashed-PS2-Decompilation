#!/usr/bin/env python3
"""Write the proposed lead-owned changes as unified diffs (tools/audit/patches/*.patch) from the audit results.
  force_bin_abi.patch : appends to src/game/force_bin.txt every owner address of build-abi/passthru_exact.txt that is
                        not already routed (definite pass-through / shape rows after the fixed point) and the
                        data-member-pointer unit 0x003051A0. gamelink then translates those functions from the binary.
                        Left untouched once applied (nothing new to add).
  force_bin_1b7.patch : appends build-abi/sig_short_forcebin.txt (class 1b: decomp signatures dropping argument registers
                        the original passes on, tools/audit/sig_short.py) and every one-function decomp unit that keeps
                        GCC vtables (class 7, build-abi/dshadow.tsv 'BUG gcc-vtable').
  (dshadow_rule.patch, the gamelink data-shadow routing rule, is written by hand: tests/audit/dshadow_link checks it.)
usage: python3 tools/audit/make_patches.py   (apply from repo root: git apply ports/dreamcast/tools/audit/patches/X.patch)"""
import os, re, sys, difflib
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
ABI = os.path.join(PORT, 'build-abi'); FB = os.path.join(PORT, 'src', 'game', 'force_bin.txt')
REL = 'ports/dreamcast/src/game/force_bin.txt'


def main():
    old = open(FB).read().splitlines(keepends=True)
    have = {l.split()[0].upper() for l in old if l.strip() and not l.startswith('#')}
    rows = {}
    for l in open(os.path.join(ABI, 'passthru_exact.tsv')).read().splitlines()[1:]:
        r = l.split('\t')
        if r[0] and (r[12] == '1' or r[13] == '1'):
            rows.setdefault(r[0], []).append(r)
    add = ['# ABI audit (tools/audit/passthru_exact.py, docs/ABI_AUDIT.md class 1): decomp callers that pass fewer argument\n',
           '# registers than the linked callee reads (MIPS register pass-through) or a 64-bit / 8-byte-aggregate / double\n',
           '# argument in a different slot layout. Translated from the binary they keep the original register semantics.\n']
    for a in sorted(rows):
        if a in have: continue
        r = rows[a][0]
        why = f'{r[2]} -> {r[3]}' + (f' ({r[4]})' if r[4] else '') + f' passes {r[6]}, callee reads {r[7]}'
        if len(rows[a]) > 1: why += f' (+{len(rows[a]) - 1} more sites)'
        add.append(f'{a}  {why}\n')
    if '003051A0' not in have:
        add.append('003051A0  MW data-member pointers hold offset+1 (decomp subtracts 1): GCC encoding gives -1/3 instead of 0/4 '
                   '(Squirrel CameraControlParameter instance variable offsets; docs/ABI_AUDIT.md class 5)\n')
    os.makedirs(os.path.join(HERE, 'patches'), exist_ok=True)
    if len(add) == 3 and add[0] in old:
        print('force_bin_abi.patch: applied, nothing new (patch file kept)')
    else:
        new = old + add
        d = ''.join(difflib.unified_diff(old, new, 'a/' + REL, 'b/' + REL))
        open(os.path.join(HERE, 'patches', 'force_bin_abi.patch'), 'w').write(d)
        print(f'force_bin_abi.patch: +{len(add) - 3} addresses')
    have |= set(rows)
    if '003051A0' not in have: have.add('003051A0')
    add2 = []
    ss = os.path.join(ABI, 'sig_short_forcebin.txt')
    for l in (open(ss).read().splitlines() if os.path.exists(ss) else []):
        if l.strip() and not l.startswith('#') and l.split()[0] not in have: add2.append(l + '\n'); have.add(l.split()[0])
    ds = os.path.join(ABI, 'dshadow.tsv'); vt = {}
    for l in (open(ds).read().splitlines()[1:] if os.path.exists(ds) else []):
        r = l.split('\t')
        m = re.search(r'unit addrs ([0-9A-F]{8})(?:;|$)', r[5]) if len(r) > 5 else None
        if r[4] == 'BUG gcc-vtable' and m: vt.setdefault(m.group(1), []).append(r[1].lstrip('_'))
    for a, zs in sorted(vt.items()):
        if a in have: continue
        add2.append(f'{a}  ABI 7: decomp unit keeps GCC vtables ({len(zs)}: {zs[0][:48]}...; virtual base): its D1 stores a GCC vptr '
                    f'over the MW vbase pointer and the MW-flag wrapper always destroys the virtual base (MW flag 0 = keep it)\n')
    if add2:
        add2 = ['# ABI audit classes 1b / 7 (tools/audit/sig_short.py, tools/audit/dshadow.py; docs/ABI_AUDIT.md): decomp signatures\n',
                '# dropping argument registers the original passes on, decomp units keeping GCC vtables. Translated from the binary.\n'] + add2
        d = ''.join(difflib.unified_diff(old, old + add2, 'a/' + REL, 'b/' + REL))
        open(os.path.join(HERE, 'patches', 'force_bin_1b7.patch'), 'w').write(d)
    print(f'force_bin_1b7.patch: +{max(len(add2) - 2, 0)} addresses' + ('' if add2 else ' (nothing to add, patch file kept)'))


if __name__ == '__main__':
    main()
