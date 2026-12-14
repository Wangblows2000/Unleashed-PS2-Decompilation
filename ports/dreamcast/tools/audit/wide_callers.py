#!/usr/bin/env python3
"""ABI class 1 for 64-bit register arguments: decomp C/C++ callers of functions with a wide argmask row.

Translated callers pass a wide argument (argmask column 5) as two 32-bit slots (lo, hi; mips2c gcc_slots). A decomp
C/C++ caller passes what its own declaration of the callee says, so a parameter it declares 32-bit leaves the hi slot
(and every later slot) wrong. For every row with wide arguments, this tool finds the original call sites (`jal` / `j`)
that lie in units linked as decomp C/C++. Such a unit has a units.list path outside build/game/bin2asm and src/asm,
and no MW `asm` function body. The tool then reads the callee's declaration in that unit:
  ok        the wide parameters are declared 64-bit (u64 / s64 / long long / double).
  MISMATCH  a wide parameter is declared as a 32-bit scalar or a pointer, or the declaration has too few parameters.
  unknown   any other type (8-byte aggregates by value pass in two registers), or no declaration in the unit (the
            callee is called through a header or a symbol name, or not at all in a reimplementation).
A wide row is safe to add only if it has no MISMATCH site.
usage: tools/audit/wide_callers.py ARGMASK [UNITS_LIST] [FUNC ...]
  UNITS_LIST defaults to build/game/units.list; FUNC limits the check to these rows.
  Prints one line per decomp caller site; exit 1 on any MISMATCH.
"""
import bisect, os, re, struct, sys
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
REPO = os.path.dirname(os.path.dirname(PORT))
ELF = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
BASE, FOFF, TEXT_END = 0x000D0000, 0x200, 0x006FF1E4
ARGI = ['a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3']
WIDE_T = re.compile(r'\b(u64|s64|uint64_t|int64_t|long\s+long|double)\b')
NARROW_T = re.compile(r'^(const\s+)?(unsigned\s+|signed\s+)?(int|s32|u32|s16|u16|s8|u8|short|char|bool|float|f32|long|'
                      r'int32_t|uint32_t|size_t)\b|\*')
ASM_DEF = re.compile(r'^\s*(extern\s+"C"\s+)?(static\s+)?asm\s+[\w\s\*]*\w\s*\(', re.M)


def main():
    am = sys.argv[1]
    ul = sys.argv[2] if len(sys.argv) > 2 else os.path.join(PORT, 'build', 'game', 'units.list')
    only = set(sys.argv[3:])
    rows = {}
    for l in open(am):
        p = l.split()
        if len(p) >= 5 and p[0].startswith('func_') and p[4] != '-' and (not only or p[0] in only): rows[int(p[0][5:], 16)] = p
    unit = {}
    for l in open(ul):
        q = l.rstrip('\n').split('\t')
        if len(q) >= 3 and re.fullmatch(r'[0-9A-F]{8}', q[2]): unit[int(q[2], 16)] = q[0]
    starts = sorted(unit); text = {}
    cnt = {'ok': 0, 'MISMATCH': 0, 'unknown': 0}
    for a in range(BASE, TEXT_END, 4):
        w = struct.unpack_from('<I', ELF, FOFF + a - BASE)[0]
        if w >> 26 not in (2, 3): continue
        t = ((w & 0x3FFFFFF) << 2) | (a & 0xF0000000)
        if t not in rows: continue
        k = bisect.bisect_right(starts, a) - 1
        if k < 0: continue
        g = starts[k]; path = unit[g]
        if '/bin2asm/' in path or os.sep + os.path.join('src', 'asm') + os.sep in path: continue
        if path not in text:
            try: text[path] = open(path, errors='replace').read()
            except OSError: text[path] = ''
        src = text[path]
        if ASM_DEF.search(src): continue   # MW asm body: translated like bin2asm
        fn = f'func_{t:08X}'; wide = rows[t][4].split(',')
        m = re.search(r'^(?!\s*//)([^\n]*?)\b' + fn + r'\s*\(([^)]*)\)\s*;', src, re.M)
        verdict, why = 'unknown', 'no declaration in the unit'
        if m:
            ps = [x.strip() for x in m.group(2).split(',')]
            if ps in (['void'], ['']): ps = []
            rt = re.sub(r'extern\s+"C"|\bextern\b|\bstatic\b|\binline\b', '', m.group(1)).strip()
            if rt and rt != 'void' and '*' not in rt and not NARROW_T.search(rt) and not WIDE_T.search(rt):
                ps = ['<hidden return pointer>'] + ps   # an aggregate return: its address comes first (a0)
            why = m.group(0).strip()[:110]
            idx = [ARGI.index(r) for r in wide]
            if any(i >= len(ps) for i in idx): verdict = 'MISMATCH'
            elif all(WIDE_T.search(ps[i]) for i in idx): verdict = 'ok'
            elif any(NARROW_T.search(ps[i]) for i in idx): verdict = 'MISMATCH'
        cnt[verdict] += 1
        print(f'{verdict:8} {fn} wide {",".join(wide)} called at {a:08X} in func_{g:08X} '
              f'{os.path.relpath(path, REPO)}: {why}')
    print(f'wide_callers: {len(rows)} wide rows; decomp caller sites: {cnt["ok"]} ok, {cnt["MISMATCH"]} mismatched, '
          f'{cnt["unknown"]} unknown')
    return 1 if cnt['MISMATCH'] else 0


if __name__ == '__main__':
    sys.exit(main())
