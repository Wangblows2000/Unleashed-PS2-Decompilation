#!/usr/bin/env python3
"""Apply CONFIRMED / STRONG HYPOTHESIS names from analysis/naming/names.csv to the sources, then re-verify.

For each applicable main-ELF name NAME for func_ADDR:
  * every whole-token `func_ADDR` in src/ and include/ becomes NAME;
  * the defining source (from the match evidence) gets a trailing comment with the original address;
  * config/symbols.txt gets `NAME = 0xADDR;` so the matcher verifies the renamed symbol at its address;
  * every evidence entry whose source changed is recompiled and re-recorded; it must stay EXACT/NORMALIZED with
    symbols verified, or the whole name is reverted.
Skipped (kept as func_ADDR, reason written to analysis/naming/apply_report.csv): names from config/symbols.txt
(already used by the matcher), overlays, names that collide with an existing identifier, functions referenced from
family templates (src/templates, src/families) or only through C++-mangled symbols.
Rerunnable: names already applied are detected and left alone.
Usage: python3 tools/naming/apply.py [--dry-run]
"""
import csv, json, re, subprocess, sys
from pathlib import Path

R = Path(__file__).resolve().parents[2]
SYMS = R / 'config/symbols.txt'
DRY = '--dry-run' in sys.argv


def sh(*a):
    return subprocess.run(a, cwd=R, capture_output=True, text=True)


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
    ev = evidence_by_source()
    report, applied = [], 0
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
        elif re.search(r'\b%s\b' % re.escape(name), alltext):
            why = 'collides with an existing identifier'
        if why:
            report.append((a, name, 'skipped', why)); continue
        pat = re.compile(r'\b%s\b' % tok)
        hit = [p for p in files if tok in text[p] and pat.search(text[p])]
        if not hit:
            report.append((a, name, 'skipped', 'no source references it (function outside the in-scope inventory)')); continue
        if any(p.relative_to(R).parts[1] in ('templates', 'families') for p in hit if p.relative_to(R).parts[0] == 'src'):
            report.append((a, name, 'skipped', 'referenced from a family template')); continue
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
        for p in hit:
            for evfile, _, _ in ev.get(str(p.relative_to(R)), []):
                saved.setdefault(evfile, evfile.read_bytes())
        for p in hit:
            rel = str(p.relative_to(R))
            for evfile, it, e in ev.get(rel, []):
                inp = it.get('inputs') or e.get('inputs')
                sym = it.get('symbol') or ''
                sym = name if sym == tok else sym
                cmd = [sys.executable, 'tools/scripts/match_function.py', rel, it['function'], str(it['size']),
                       '--module', it.get('module', 'SLUS_218.46'), '--compiler', inp['compiler'],
                       '--flags=' + inp['flags'], '--record'] + (['--symbol', sym] if sym else [])
                out = sh(*cmd)
                if out.returncode != 0:
                    fails.append('%s %s' % (it['function'], (out.stdout + out.stderr).strip().splitlines()[-1:]))
        if fails:
            for p, t in old.items():
                p.write_text(t); text[p] = t
            SYMS.write_text(re.sub(r'\n%s = %s;[^\n]*' % (re.escape(name), a), '', SYMS.read_text()))
            for evfile, b in saved.items():     # restore the evidence of the reverted files
                evfile.write_bytes(b)
            report.append((a, name, 'reverted', '; '.join(fails)[:300]))
        else:
            applied += 1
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
