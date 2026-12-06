#!/usr/bin/env python3
"""Compiler/flag sweep for a C draft (no model tokens).

    python3 tools/session/csweep.py SRC ADDR SIZE [--module M] [--symbol S] [--all-flags]
    python3 tools/session/csweep.py --near-miss [--apply]     # every near_miss/ draft

Tries every mwcps2 build in tools/local/mwcps2 with the default flags, -Cpp_exceptions on, and (--all-flags or
library addresses 0x0051xxxx-0x0053xxxx) -O4,p / -O1 variants. Prints the best (build, flags, words). Some
"compiler blocks" of build b210 (movz, beqz+nop instead of beql) disappear with other builds. With --near-miss
--apply, a draft that matches is copied to src/gameplay/p5_func_<ADDR>.cpp (overlays: src/overlays/p5_<MOD>_...),
recorded with match_function.py (same build/flags), its asm source git-rm'd and the draft deleted.
"""
import argparse, json, re, subprocess, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import cdiff  # noqa: E402

R = Path(__file__).resolve().parents[2]
BUILDS = sorted(p.name for p in (R / 'tools/local/mwcps2').iterdir() if p.is_dir() and p.name.startswith('mwcps2-'))
BASE = '-O4,s -inline level=8 -Cpp_exceptions off'
FLAGS = [BASE, '-O4,s -inline level=8 -Cpp_exceptions on']
EXTRA = ['-O4,p -inline level=8 -Cpp_exceptions off', '-O1 -inline level=8 -Cpp_exceptions off',
         '-O2,p -inline level=8 -Cpp_exceptions off', '-O3,s -inline level=8 -Cpp_exceptions off']


def sweep(src, addr, size, module='SLUS_218.46', symbol=None, all_flags=False):
    flags = FLAGS + (EXTRA if all_flags or 0x00510000 <= addr < 0x00540000 else [])
    best = None
    for b in BUILDS:
        for f in flags:
            try:
                res, orig, code, _ = cdiff.run(src, addr, size, module, symbol, f, b)
            except Exception:            # noqa: BLE001  (a build that cannot run here)
                continue
            if res is None:
                continue
            key = (res.is_match, res.words_equal - (0 if len(code) == len(orig) else 2))
            if best is None or key > best[0]:
                best = (key, b, f, res)
            if res.is_match:
                return best
    return best


def evidence_for(stem):
    m = re.match(r'(?:(\w+?)_)?func_([0-9A-F]{8})$', stem)
    mod, a = m.group(1), m.group(2)
    p = R / 'analysis/matches' / ('%s0x%s.json' % ((mod + '_') if mod else '', a))
    return json.loads(p.read_text()) if p.exists() else None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('src', nargs='?'); ap.add_argument('addr', nargs='?'); ap.add_argument('size', nargs='?')
    ap.add_argument('--module', default='SLUS_218.46'); ap.add_argument('--symbol')
    ap.add_argument('--all-flags', action='store_true'); ap.add_argument('--near-miss', action='store_true')
    ap.add_argument('--apply', action='store_true')
    a = ap.parse_args()
    if not a.near_miss:
        b = sweep(a.src, int(a.addr, 0), int(a.size, 0), a.module, a.symbol, a.all_flags)
        if not b:
            print('no build compiled it'); return 2
        print('%s best %s | %s | words %d/%d %s' % ('MATCH' if b[3].is_match else 'no match', b[1], b[2],
              b[3].words_equal, b[3].words_total, b[3].category))
        return 0 if b[3].is_match else 1
    hits = 0
    for d in sorted((R / 'near_miss').glob('*func_*.cpp')):
        e = evidence_for(d.stem)
        if not e or 'ASM FALLBACK' not in (R / e['inputs']['source']).read_text()[:400]:
            continue
        mod = e.get('module', 'SLUS_218.46')
        sym = e.get('symbol') if not re.fullmatch(r'func_[0-9A-F]{8}', e.get('symbol') or '') else None
        b = sweep(d, int(e['function'], 16), e['size'], mod, sym)
        if not b or not b[3].is_match:
            continue
        hits += 1
        print('MATCH %s %s | %s' % (d.name, b[1], b[2]), flush=True)
        if a.apply:
            stem = Path(mod).stem
            out = R / ('src/gameplay/p5_func_%s.cpp' % e['function'][2:] if mod == 'SLUS_218.46'
                       else 'src/overlays/p5_%s_func_%s.cpp' % (stem, e['function'][2:]))
            text = d.read_text().split('\n')
            out.write_text('\n'.join(l for i, l in enumerate(text) if not (i == 0 and l.startswith('// near miss'))))
            cmd = [sys.executable, 'tools/scripts/match_function.py', str(out.relative_to(R)), e['function'],
                   str(e['size']), '--module', mod, '--compiler', b[1], '--flags=' + b[2], '--record']
            if sym:
                cmd += ['--symbol', sym]
            r = subprocess.run(cmd, cwd=R, capture_output=True, text=True)
            if r.returncode == 0:
                subprocess.run(['git', 'rm', '-q', e['inputs']['source']], cwd=R)
                d.unlink()
            else:
                out.unlink()
                print('  record failed:', (r.stdout + r.stderr).strip().splitlines()[-1:])
    print('near-miss matches: %d' % hits)
    return 0


if __name__ == '__main__':
    sys.exit(main())
