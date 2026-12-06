#!/usr/bin/env python3
"""Mechanical source permuter for near-miss C (no model tokens): hill-climbs on words-equal.

    python3 tools/session/perm.py SRC ADDR SIZE [--module M] [--symbol S] [--flags "F"] [--func NAME]
                                  [--budget N] [--write]

Works on the body of the target function (NAME, default SYMBOL or func_<ADDR>; the first line that defines it,
i.e. NAME( ... with a `{` before the next `;`). Mutations, all line-local:
  D  swap two declaration lines in the same block (register allocation follows declaration order)
  S  swap two single-line statements (distance 1 or 2) at the same indentation
  C  swap the operands of one commutative operator (+ * & | ^ == !=) between simple operands
  T  toggle `signed/unsigned` style of one local declaration (s32<->u32, s16<->u16, s8<->u8, int<->unsigned)
Each round evaluates every single mutation of the current best and keeps the best improvement (score = equal
words, minus a penalty when the size differs). Stops on a match, on no improvement, or after --budget compiles
(default 200). The best variant is written to SRC.best (or over SRC with --write). The byte comparison is the
only judge, so any variant it accepts is a genuine match; still review it before keeping it.
"""
import argparse, itertools, re, shutil, sys, tempfile
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import cdiff  # noqa: E402

DECL = re.compile(r'^(\s*)(?:const\s+|volatile\s+|register\s+|static\s+)*'
                  r'[A-Za-z_][\w:<>]*(?:\s*\*+\s*|\s+)\**\s*[A-Za-z_]\w*(?:\[[^\]]*\])?(?:\s*=\s*[^;]*)?;\s*$')
STMT = re.compile(r'^(\s*)(?!return\b|break\b|continue\b|goto\b|case\b|default\b|if\b|for\b|while\b|do\b|else\b)'
                  r'[^{};]*;\s*$')
OPND = r'(?:[A-Za-z_][\w.\->\[\]]*|\d+[fFuU]?|0x[0-9A-Fa-f]+)'
COMM = re.compile(r'(%s)\s*(\+|\*|&|\||\^|==|!=)\s*(%s)' % (OPND, OPND))
TOG = [('s32', 'u32'), ('s16', 'u16'), ('s8', 'u8'), ('int', 'unsigned int')]


def body_range(lines, name):
    for i, l in enumerate(lines):
        if re.search(r'\b%s\s*\(' % re.escape(name), l) and not l.strip().startswith(('//', '/*', '*')):
            j, depth, started = i, 0, False
            while j < len(lines):
                if ';' in lines[j] and not started and '{' not in lines[j]:
                    break
                depth += lines[j].count('{') - lines[j].count('}')
                if '{' in lines[j]:
                    started = True
                if started and depth == 0:
                    return i + 1, j
                j += 1
    return None


def mutations(lines, lo, hi):
    idx = range(lo, hi)
    decl = [i for i in idx if DECL.match(lines[i])]
    for a, b in itertools.combinations(decl, 2):
        if b - a <= 12 and lines[a][:len(lines[a]) - len(lines[a].lstrip())] == lines[b][:len(lines[b]) - len(lines[b].lstrip())]:
            m = list(lines); m[a], m[b] = m[b], m[a]; yield 'D%d/%d' % (a, b), m
    for i in idx:
        for d in (1, 2):
            j = i + d
            if j < hi and STMT.match(lines[i]) and STMT.match(lines[j]) and all(STMT.match(lines[k]) for k in range(i, j + 1)):
                ia = len(lines[i]) - len(lines[i].lstrip()); ib = len(lines[j]) - len(lines[j].lstrip())
                if ia == ib:
                    m = list(lines); m[i], m[j] = m[j], m[i]; yield 'S%d/%d' % (i, j), m
    for i in idx:
        for k, mt in enumerate(COMM.finditer(lines[i])):
            if mt.group(1) == mt.group(3):
                continue
            s = lines[i][:mt.start()] + '%s %s %s' % (mt.group(3), mt.group(2), mt.group(1)) + lines[i][mt.end():]
            m = list(lines); m[i] = s; yield 'C%d.%d' % (i, k), m
    for i in decl:
        for a, b in TOG:
            for x, y in ((a, b), (b, a)):
                if re.match(r'^\s*%s\b' % re.escape(x), lines[i]):
                    m = list(lines); m[i] = re.sub(r'^(\s*)%s\b' % re.escape(x), r'\g<1>' + y, lines[i], 1)
                    yield 'T%d' % i, m


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('src'); ap.add_argument('addr'); ap.add_argument('size')
    ap.add_argument('--module', default='SLUS_218.46'); ap.add_argument('--symbol'); ap.add_argument('--flags')
    ap.add_argument('--func'); ap.add_argument('--budget', type=int, default=200); ap.add_argument('--write', action='store_true')
    a = ap.parse_args()
    addr, size = int(a.addr, 0), int(a.size, 0)
    src = Path(a.src)
    name = a.func or a.symbol or 'func_%08X' % addr
    if '__' in name and not a.func:
        name = re.sub(r'__.*', '', name.lstrip('_')) or name
    lines = src.read_text().split('\n')
    rng = body_range(lines, name)
    if not rng:
        print('function %s not found in %s' % (name, src)); return 2
    tmpd = Path(tempfile.mkdtemp())
    work = tmpd / src.name

    def score(ls):
        work.write_text('\n'.join(ls))
        res, orig, code, _ = cdiff.run(work, addr, size, a.module, a.symbol, a.flags)
        if res is None:
            return -1, False
        return res.words_equal - (0 if len(code) == len(orig) else 2), res.is_match
    best, ok = score(lines)
    print('start score %d' % best, flush=True)
    used = 1
    while not ok and used < a.budget:
        cand = None
        for tag, m in mutations(lines, *rng):
            if used >= a.budget:
                break
            s, okm = score(m); used += 1
            if s > best and (cand is None or s > cand[0]):
                cand = (s, tag, m, okm)
                if okm:
                    break
        if not cand:
            break
        best, tag, lines, ok = cand
        rng = body_range(lines, name) or rng
        print('  %s -> %d%s' % (tag, best, ' MATCH' if ok else ''), flush=True)
    out = src if a.write else Path(str(src) + '.best')
    out.write_text('\n'.join(lines))
    shutil.rmtree(tmpd, ignore_errors=True)
    print('%s score %d after %d compiles -> %s' % ('MATCH' if ok else 'best', best, used, out))
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
