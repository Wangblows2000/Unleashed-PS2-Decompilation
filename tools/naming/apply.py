#!/usr/bin/env python3
"""Apply CONFIRMED / STRONG HYPOTHESIS names from analysis/naming/names.csv to the sources, then re-verify.

Batch procedure (rerunnable; names already applied are left alone):
  1. Select main-ELF names that are CONFIRMED or STRONG HYPOTHESIS, are C identifiers, do not collide with an
     identifier already in the code (comments ignored; a file-local `static` helper only collides in files that
     also use the function), and whose func_<ADDR> is never part of a C++-mangled symbol.
     Names from config/symbols.txt itself and functions no source references are skipped (kept in names.csv).
  2. Replace every whole-token func_<ADDR> in src/ and include/ (templates keep placeholders/addresses:
     match_family.py maps applied names when rendering). The defining source gets a trailing comment with the
     original address; generated family files already carry it in each instance header.
  3. config/symbols.txt gets `NAME = 0xADDR;` so the matcher verifies the renamed symbol at its address.
  4. Every evidence entry whose source changed is recompiled and re-recorded (match_function.py --record), and
     every family whose generated source changed is re-verified (tools/naming/famverify.py). Each must stay
     EXACT/NORMALIZED with symbols verified. Names present in a failing file are reverted everywhere and the
     affected files re-verified, until no failure remains.
Output: analysis/naming/apply_report.csv.  Usage: python3 tools/naming/apply.py [--dry-run] [--jobs N]
"""
import csv, json, os, re, subprocess, sys
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import famverify                   # noqa: E402

R = Path(__file__).resolve().parents[2]
SYMS = R / 'config/symbols.txt'
DRY = '--dry-run' in sys.argv
JOBS = int(sys.argv[sys.argv.index('--jobs') + 1]) if '--jobs' in sys.argv else (os.cpu_count() or 2)
TOK = re.compile(r'\bfunc_([0-9A-F]{8})\b')
TAGGED = re.compile(r'\s*([A-Za-z_]\w*)\s*=\s*0x([0-9A-Fa-f]{8});.*tools/naming')


def strip_comments(t):
    t = re.sub(r'/\*.*?\*/', ' ', t, flags=re.S)
    return re.sub(r'//[^\n]*', ' ', t)


def main():
    rows = list(csv.DictReader(open(R / 'analysis/naming/names.csv')))
    sym_text = SYMS.read_text()
    applied_map = {'func_' + m.group(2).upper(): m.group(1) for m in map(TAGGED.match, sym_text.splitlines()) if m}
    sym_names = set(re.findall(r'^\s*([A-Za-z_]\w*)\s*=', sym_text, re.M))
    files = [p for d in ('src', 'include') for p in (R / d).rglob('*') if p.suffix in ('.c', '.cpp', '.h', '.inc')]
    text = {p: p.read_text(errors='replace') for p in files}
    tokfiles, mangled = defaultdict(set), set()
    for p, t in text.items():
        for a in TOK.findall(t):
            tokfiles['func_' + a].add(p)
        mangled |= {'func_' + a for a in re.findall(r'func_([0-9A-F]{8})\w', t)}

    def tpl(p):
        return p.relative_to(R).parts[:2] == ('src', 'templates')
    cand = {r['proposed_name'] for r in rows}
    used = defaultdict(set)                     # identifier -> files whose code uses it
    statics = set()                             # (identifier, file) defined as file-local static
    for p, t in text.items():
        c = strip_comments(t)
        for w in set(re.findall(r'\b[A-Za-z_]\w*\b', c)) & cand:
            used[w].add(p)
            if re.search(r'\bstatic\b[^;{]*\b%s\s*\(' % re.escape(w), c):
                statics.add((w, p))
    report, sel, seen = [], {}, set()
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
        elif applied_map.get(tok) == name:
            why = 'already applied'
        elif tok in applied_map or name in sym_names:
            why = 'address or name already used in config/symbols.txt'
        elif not re.fullmatch(r'[A-Za-z_][A-Za-z0-9_]*', name):
            why = 'not a C identifier'
        elif name in seen or tok in sel:
            why = 'duplicate proposal'
        elif any(not ((name, p) in statics and tok not in text[p]) for p in used.get(name, ())):
            why = 'collides with an existing identifier'
        elif tok in mangled:
            why = 'used inside a C++-mangled symbol'
        elif not [p for p in tokfiles.get(tok, ()) if not tpl(p)]:
            why = 'no source references it (function outside the in-scope inventory or template only)'
        if why:
            report.append((a, name, 'skipped', why))
            continue
        sel[tok] = (name, r)
        seen.add(name)
    if DRY:
        print('would apply %d; %s' % (len(sel), dict(Counter(x[3].split(' (')[0] for x in report))))
        return 0

    defsrc = {}
    for tok in sel:
        evp = R / 'analysis/matches' / ('0x%s.json' % tok[5:])
        if evp.exists():
            defsrc[tok] = json.load(open(evp)).get('inputs', {}).get('source')
    active = {t: n for t, (n, _) in sel.items()}
    changed = set()
    for p in {p for t in active for p in tokfiles[t] if not tpl(p)}:
        t = TOK.sub(lambda m: active.get(m.group(0), m.group(0)), text[p])
        notes = ['/* %s was %s (address 0x%s); evidence: analysis/naming/names.csv */' % (active[k], k, k[5:])
                 for k in sorted(active) if defsrc.get(k) and R / defsrc[k] == p]
        if notes:
            t = t.rstrip('\n') + '\n' + '\n'.join(notes) + '\n'
        text[p] = t
        p.write_text(t)
        changed.add(p)
    lines = ['%s = 0x%s; // %s, tools/naming (analysis/naming/names.csv): %s' % (
        n, t[5:], r['confidence'], r['evidence'][:120].replace('\n', ' ')) for t, (n, r) in sorted(sel.items())]
    SYMS.write_text(sym_text.rstrip('\n') + '\n' + '\n'.join(lines) + '\n')
    print('renamed %d functions in %d files; verifying' % (len(active), len(changed)), flush=True)

    ev_by_src = defaultdict(list)
    for p in sorted((R / 'analysis/matches').glob('*.json')):
        e = json.load(open(p))
        if 'generated_source' in e:
            ev_by_src[e['generated_source']].append(('family', p, None))
            continue
        for it in e.get('results', [e]):
            src = (it.get('inputs') or e.get('inputs') or {}).get('source')
            if src and it.get('counts_as_match'):
                ev_by_src[src].append(('single', p, it))
    full_map = dict(applied_map)
    full_map.update(active)

    def verify(p):
        rel = str(p.relative_to(R))
        fails = []
        for kind, evp, it in ev_by_src.get(rel, []):
            if kind == 'family':
                try:
                    ok, msg = famverify.reverify(evp)
                except Exception as e:          # noqa: BLE001
                    ok, msg = False, repr(e)[:200]
                if not ok:
                    fails.append('%s: %s' % (evp.name, msg))
                continue
            inp = it.get('inputs')
            sym = it.get('symbol') or ''
            sym = full_map.get(sym, sym)
            cmd = [sys.executable, 'tools/scripts/match_function.py', rel, it['function'], str(it['size']),
                   '--module', it.get('module', 'SLUS_218.46'), '--compiler', inp['compiler'],
                   '--flags=' + inp['flags'], '--record'] + (['--symbol', sym] if sym else [])
            out = subprocess.run(cmd, cwd=R, capture_output=True, text=True)
            if out.returncode != 0:
                fails.append('%s %s' % (it['function'], (out.stdout + out.stderr).strip().splitlines()[-1:]))
        return p, fails

    todo, reverted, rounds = changed, {}, 0
    while todo and rounds < 6:
        rounds += 1
        with ThreadPoolExecutor(JOBS) as ex:
            res = list(ex.map(verify, sorted(todo)))
        bad = {p: f for p, f in res if f}
        print('round %d: %d files, %d failing' % (rounds, len(todo), len(bad)), flush=True)
        if not bad:
            break
        drop = {t for p in bad for t in active if re.search(r'\b%s\b' % re.escape(active[t]), text[p])}
        for t in drop:
            reverted[t] = '; '.join(bad[p][0] for p in bad if active[t] in text[p])[:300]
        inv = {active[t]: t for t in drop}
        if not inv:
            break
        rx = re.compile(r'\b(%s)\b' % '|'.join(map(re.escape, inv)))
        note = re.compile(r'\n/\* (%s) was func_[0-9A-F]{8} \(address[^\n]*\*/' % '|'.join(map(re.escape, inv)))
        todo = set()
        for t in drop:
            for p in tokfiles[t]:
                if tpl(p) or p in todo:
                    continue
                s = note.sub('', text[p])
                s = rx.sub(lambda m: inv[m.group(1)], s)
                text[p] = s
                p.write_text(s)
                todo.add(p)
        for t in drop:
            del active[t]
            full_map.pop(t, None)
        st = SYMS.read_text()
        for n in inv:
            st = re.sub(r'\n%s = 0x[0-9A-F]{8};[^\n]*' % re.escape(n), '', st)
        SYMS.write_text(st)
    for t, (n, r) in sorted(sel.items()):
        report.append((r['addr'], n, 'reverted' if t in reverted else 'applied', reverted.get(t, '')))
    with open(R / 'analysis/naming/apply_report.csv', 'w', newline='') as fh:
        w = csv.writer(fh)
        w.writerow(['addr', 'name', 'result', 'detail'])
        w.writerows(sorted(report))
    print('applied %d, reverted %d; skipped %s' % (len(active), len(reverted),
          dict(Counter(x[3].split(' (')[0] for x in report if x[2] == 'skipped'))))
    return 1 if todo and rounds >= 6 else 0


if __name__ == '__main__':
    sys.exit(main())
