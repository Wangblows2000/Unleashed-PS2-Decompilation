#!/usr/bin/env python3
"""Compact compile-and-compare for one function (token-saving replacement for match_function.py --side).

    python3 tools/session/cdiff.py SRC ADDR SIZE [--module M] [--symbol S] [--flags "F"] [--ctx N] [--max N]

Prints one verdict line (category, words equal, symbol verification) and only the differing rows of the
side-by-side listing (original | compiled) with N context rows (default 1), at most --max rows (default 40).
Unverified symbols and relocation-only differences are listed briefly. Does not record evidence: use
match_function.py --record once this prints EXACT or NORMALIZED (symbols verified).
Exit status 0 = counts as a match, 1 = mismatch, 2 = compile error.
"""
import argparse, struct, sys, tempfile
from pathlib import Path

R = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(R / 'tools/scripts'))
import mwmatch                    # noqa: E402
import match_function as mf       # noqa: E402


def run(src, addr, size, module='SLUS_218.46', symbol=None, flags=None, build=None):
    """-> (CompareResult | None, orig bytes, compiled code | None, compile log)"""
    build = build or mf.CONFIG['default_compiler']
    flags = flags or mf.CONFIG['default_flags']
    image = R / 'orig' / module
    orig = mwmatch.original_bytes(image, addr, size)
    with tempfile.TemporaryDirectory() as td:
        obj = Path(td) / 'out.o'
        ok, log = mf.compile_to_object(Path(src).resolve(), build, flags, obj)
        if not ok:
            return None, orig, None, log
        try:
            comp = mwmatch.read_object(obj, mf.pick_symbol(obj, addr, symbol))
        except ValueError as e:
            return None, orig, None, str(e)
        res = mwmatch.compare(orig, comp, addr, mwmatch.load_symbol_map(mf.SYMBOLS),
                              read_mem=lambda a, n: mwmatch.read_image(image, a, n))
        return res, orig, comp.code, log


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('src'); ap.add_argument('addr'); ap.add_argument('size')
    ap.add_argument('--module', default='SLUS_218.46'); ap.add_argument('--symbol'); ap.add_argument('--flags')
    ap.add_argument('--ctx', type=int, default=1); ap.add_argument('--max', type=int, default=40)
    a = ap.parse_args()
    addr, size = int(a.addr, 0), int(a.size, 0)
    res, orig, code, log = run(a.src, addr, size, a.module, a.symbol, a.flags)
    if res is None:
        print('COMPILE_ERROR\n' + '\n'.join(log.splitlines()[:12]))
        return 2
    ver = ' (symbols verified)' if res.symbols_verified else ''
    print('%s%s  words %d/%d  size orig %d comp %d' % (res.category, ver, res.words_equal, res.words_total,
                                                      len(orig), len(code)))
    for r in res.reasons[:4]:
        print('  reason:', r[:160])
    if res.unverified_symbols:
        print('  unverified:', ', '.join(res.unverified_symbols[:6]))
    reloc_only = {w.offset for w in res.word_diffs if w.verdict == 'relocated field only'}
    n = max(len(orig), len(code)) // 4
    diff = []
    for i in range(n):
        o = struct.unpack_from('<I', orig, i * 4)[0] if i * 4 < len(orig) else None
        c = struct.unpack_from('<I', code, i * 4)[0] if i * 4 < len(code) else None
        diff.append(o != c and i * 4 not in reloc_only)
    show = set()
    for i, d in enumerate(diff):
        if d:
            show |= set(range(max(0, i - a.ctx), min(n, i + a.ctx + 1)))
    rows, last = 0, -2
    for i in sorted(show):
        if rows >= a.max:
            print('  ... %d more differing rows' % sum(diff[i:]))
            break
        if i != last + 1:
            print('  --')
        o = struct.unpack_from('<I', orig, i * 4)[0] if i * 4 < len(orig) else None
        c = struct.unpack_from('<I', code, i * 4)[0] if i * 4 < len(code) else None
        ls = mwmatch.disasm(o, addr + 4 * i) if o is not None else ''
        rs = mwmatch.disasm(c, addr + 4 * i) if c is not None else ''
        print('%s%03x %-34s| %s' % ('*' if diff[i] else ' ', 4 * i, ls, rs))
        rows, last = rows + 1, i
    return 0 if res.is_match else 1


if __name__ == '__main__':
    sys.exit(main())
