#!/usr/bin/env python3
"""Apply CONFIRMED / STRONG HYPOTHESIS names from analysis/naming/names.csv to the sources, then re-verify.

For each applicable main-ELF name NAME for func_ADDR:
  * every whole-token `func_ADDR` in src/ and include/ becomes NAME;
  * the defining source (from the match evidence) gets a trailing comment with the original address;
  * config/symbols.txt gets `NAME = 0xADDR;` so the matcher verifies the renamed symbol at its address;
  * every evidence entry whose source changed is recompiled and re-recorded; it must stay EXACT/NORMALIZED with
    symbols verified, or the whole name is reverted.
Skipped (kept as func_ADDR, reason written to analysis/naming/apply_report.csv): names from config/symbols.txt
(already used by the matcher), overlays, names that collide with an existing identifier (comments ignored), and
functions used inside C++-mangled symbols. Generated family sources (src/families) are renamed and re-verified with
tools/naming/famverify.py; templates keep their placeholders (match_family.py maps applied names when rendering).
Rerunnable: names already applied are detected and left alone.
Usage: python3 tools/naming/apply.py [--dry-run]
"""
import csv, json, re, subprocess, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import famverify                   # noqa: E402

R = Path(__file__).resolve().parents[2]
SYMS = R / 'config/symbols.txt'
DRY = '--dry-run' in sys.argv


def sh(*a):
    return subprocess.run(a, cwd=R, capture_output=True, text=True)


def strip_comments(t):
    t = re.sub(r'/\*.*?\*/', ' ', t, flags=re.S)
    return re.sub(r'//[^\n]*', ' ', t)


def collides(name, tok, code):
    """NAME already used in code (comments ignored). A file-local `static` helper of that name only collides in
    files that also reference the function being renamed."""
    rx = re.compile(r'\b%s\b' % re.escape(name))
    for p, c in code.items():
        if rx.search(c):
            local = re.search(r'\bstatic\b[^;{]*\b%s\s*\(' % re.escape(name), c)
            if not local or tok in c:
                return True
    return False


def evidence_by_source():
    by = {}
    for p in sorted((R / 'analysis/matches').glob('*.json')):
        e = json.load(open(p))
        for it in e.get('results', [e]):
            src = (it.get('inputs') or e.get('inputs') or {}).get('source')
            if src and it.get('counts_as_match'):
                by.setdefault(src, []).append((p, it, e))
    return by


def main():
    rows = list(csv.DictReader(open(R / 'analysis/naming/names.csv')))
    sym_text = SYMS.read_text()
    files = [p for d in ('src', 'include') for p in (R / d).rglob('*') if p.suffix in ('.c', '.cpp', '.h', '.inc')]
    text = {p: p.read_text(errors='replace') for p in files}
    alltext = '\n'.join(text.values())
    code = {p: strip_comments(t) for p, t in text.items()}
    ev = evidence_by_source()
    famev = {}
    for f in sorted((R / 'analysis/matches').glob('family_*.json')):
        famev[f] = json.load(open(f)).get('generated_source')
    report, applied = [], 0
    applied_map = {}
    for l in sym_text.splitlines():
        m = re.match(r'\s*([A-Za-z_]\w*)\s*=\s*0x([0-9A-Fa-f]{8});.*tools/naming', l)
        if m:
            applied_map['func_' + m.group(2).upper()] = m.group(1)
    for r in rows:
        a, name = r['addr'], r['proposed_name']
        tok = 'func_' + a[2:]
        why = ''
        if r['confidence'] not in ('CONFIRMED', 'STRONG HYPOTHESIS'):
            why = 'confidence ' + r['confidence']
        elif r['module'] != 'MAIN':
            why = 'overlay function'
        elif r['source'] == 'symbols':
            why = 'already in config/symbols.txt'
        elif re.search(r'^\s*%s\s*=' % re.escape(name), sym_text, re.M):
            why = 'already applied'
        elif not re.fullmatch(r'[A-Za-z_][A-Za-z0-9_]*', name):
            why = 'not a C identifier'
        elif collides(name, 'func_' + a[2:], code):
            why = 'collides with an existing identifier'
        if why:
            report.append((a, name, 'skipped', why)); continue
        pat = re.compile(r'\b%s\b' % tok)
        hit = [p for p in files if tok in text[p] and pat.search(text[p])]
        if not hit:
            report.append((a, name, 'skipped', 'no source references it (function outside the in-scope inventory)')); continue
        tpl_hit = [p for p in hit if p.relative_to(R).parts[:2] == ('src', 'templates')]
        hit = [p for p in hit if p not in tpl_hit]        # templates keep placeholders/addresses; render maps names
        if re.search(r'\b%s__' % tok, alltext) or re.search(r'%s\w' % tok, alltext):
            report.append((a, name, 'skipped', 'used inside a C++-mangled symbol')); continue
        evp = R / 'analysis/matches' / ('%s.json' % a)
        defsrc = json.load(open(evp)).get('inputs', {}).get('source') if evp.exists() else None
        if DRY:
            report.append((a, name, 'would apply', '%d files' % len(hit))); continue
        old = {p: text[p] for p in hit}
        for p in hit:
            text[p] = pat.sub(name, text[p])
            if defsrc and p == R / defsrc:
                text[p] = text[p].rstrip('\n') + '\n/* %s was func_%s (address %s); evidence: analysis/naming/names.csv */\n' % (name, a[2:], a)
            p.write_text(text[p])
        SYMS.write_text(SYMS.read_text().rstrip('\n') + '\n%s = %s; // %s, tools/naming (analysis/naming/names.csv): %s\n'
                        % (name, a, r['confidence'], r['evidence'][:120].replace('\n', ' ')))
        fails, saved = [], {}
        fams = [f for f in famev if famev[f] in {str(p.relative_to(R)) for p in hit}]
        for p in hit:
            for evfile, _, _ in ev.get(str(p.relative_to(R)), []):
                saved.setdefault(evfile, evfile.read_bytes())
        for f in fams:
            saved.setdefault(f, f.read_bytes())
        for p in hit:
            rel = str(p.relative_to(R))
            for evfile, it, e in ev.get(rel, []):
                inp = it.get('inputs') or e.get('inputs')
                sym = it.get('symbol') or ''
                sym = name if sym == tok else applied_map.get(sym, sym)
                cmd = [sys.executable, 'tools/scripts/match_function.py', rel, it['function'], str(it['size']),
                       '--module', it.get('module', 'SLUS_218.46'), '--compiler', inp['compiler'],
                       '--flags=' + inp['flags'], '--record'] + (['--symbol', sym] if sym else [])
                out = sh(*cmd)
                if out.returncode != 0:
                    fails.append('%s %s' % (it['function'], (out.stdout + out.stderr).strip().splitlines()[-1:]))
        if not fails:
            for f in fams:
                ok, msg = famverify.reverify(f)
                if not ok:
                    fails.append('%s: %s' % (f.name, msg))
        if fails:
            for p, t in old.items():
                p.write_text(t); text[p] = t
            SYMS.write_text(re.sub(r'\n%s = %s;[^\n]*' % (re.escape(name), a), '', SYMS.read_text()))
            for evfile, b in saved.items():     # restore the evidence of the reverted files
                evfile.write_bytes(b)
            report.append((a, name, 'reverted', '; '.join(fails)[:300]))
        else:
            applied += 1
            applied_map[tok] = name
            alltext += '\n' + name
            report.append((a, name, 'applied', '%d files re-verified' % len(hit)))
    with open(R / 'analysis/naming/apply_report.csv', 'w', newline='') as fh:
        w = csv.writer(fh); w.writerow(['addr', 'name', 'result', 'detail']); w.writerows(report)
    from collections import Counter
    print('applied %d; %s' % (applied, dict(Counter(x[2] for x in report))))
    for x in report:
        if x[2] == 'reverted':
            print('REVERTED', *x)


if __name__ == '__main__':
    sys.exit(main())
