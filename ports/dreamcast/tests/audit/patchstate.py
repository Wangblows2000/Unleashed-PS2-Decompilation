"""Patch state from the code content (tests/audit): is a proposed patch (tools/audit/patches/*.patch) integrated in the
current lead files?  Decided by what the files contain, not by whether patch(1) applies: the lead integrates patches
together (several touch the same mwret.cc), so hunk context goes stale while the code is in.
integrated(patch) -> (bool, frac, detail): True when >= THRESH of the patch's significant added lines (stripped, at least
MINLEN characters, so lone braces do not count) occur verbatim in the target files under the port root, for every
target file; a new file (--- /dev/null) must exist. Patch paths a/ports/dreamcast/<rel> resolve to PORT/<rel>."""
import os

PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
THRESH = 0.9
MINLEN = 4


def targets(patch):
    """{rel path: [added lines (stripped, significant)]} of a unified diff."""
    out = {}; cur = None; lines = open(patch, errors='replace').read().splitlines()
    for i, l in enumerate(lines):
        if l.startswith('--- ') and i + 1 < len(lines) and lines[i + 1].startswith('+++ '):
            cur = None; continue
        if l.startswith('+++ ') and i and lines[i - 1].startswith('--- '):
            p = l[4:].split('\t')[0].strip()
            p = p.split('ports/dreamcast/', 1)[1] if 'ports/dreamcast/' in p else p.split('/', 1)[-1]
            cur = out.setdefault(p, []); continue
        if l.startswith('@@'): continue
        if cur is not None and l.startswith('+'):
            s = l[1:].strip()
            if len(s) >= MINLEN: cur.append(s)
    return out


def integrated(patch, root=PORT):
    detail = []; fr = []
    for rel, add in targets(patch).items():
        f = os.path.join(root, rel)
        if not os.path.exists(f):
            detail.append(f'{rel}: missing'); fr.append(0.0); continue
        have = {l.strip() for l in open(f, errors='replace').read().splitlines()}
        n = sum(1 for a in add if a in have); x = n / len(add) if add else 1.0
        fr.append(x); detail.append(f'{rel}: {n}/{len(add)} added lines present')
    frac = min(fr) if fr else 0.0
    return frac >= THRESH, frac, '; '.join(detail)
