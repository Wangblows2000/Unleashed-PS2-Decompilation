#!/usr/bin/env python3
"""Apply overlay function names (analysis/naming/rtti_overlay_names.csv) module by module, then re-verify.

Overlay addresses are reused by different overlays, so a token func_<ADDR> is renamed only where it refers to that
module's function: in single-function sources whose match evidence is for that module, and inside the instance
blocks of generated family files whose header names that module (`/* PS2ROOT/BIN/X.BIN 0xADDR (n bytes) */`).
Names are module-qualified (..._ENM_DAY), never used elsewhere in the code, and recorded in config/symbols.txt as
`NAME = 0xADDR; // overlay naming (<MODULE>) ...` so the matcher verifies them at their address. Templates keep
address names (a regenerated family falls back to address names and still verifies).
Every changed source/family is re-verified (match_function.py --record / famverify.py); names present in a failing
file are reverted everywhere and the files re-verified. Rerunnable.
Usage: python3 tools/naming/apply_overlays.py [--dry-run] [--jobs N]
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
HDR = re.compile(r'^/\* (\S+) 0x([0-9A-F]{8}) \(\d+ bytes\) \*/$', re.M)


def strip_comments(t):
    return re.sub(r'//[^\n]*', ' ', re.sub(r'/\*.*?\*/', ' ', t, flags=re.S))


def main():
    rows = list(csv.DictReader(open(R / 'analysis/naming/rtti_overlay_names.csv')))
    mn = R / 'analysis/naming/model_names.csv'             # S6 overlay proposals: module-qualified on the fly
    if mn.exists():
        taken = {(r['module'], r['addr']) for r in rows}
        for r in csv.DictReader(open(mn)):
            if r.get('module') not in (None, '', 'MAIN') and r['confidence'].strip() == 'STRONG HYPOTHESIS' \
                    and (r['module'], r['addr']) not in taken:
                if not r['proposed_name'].endswith('_' + r['module']):
                    r['proposed_name'] += '_' + r['module']
                rows.append(r)
    tn = R / 'analysis/naming/template_names.csv'          # S8 overlay instances (module-qualified names)
    if tn.exists():
        taken = {(r['module'], r['addr']) for r in rows}
        rows += [r for r in csv.DictReader(open(tn)) if r['module'] != 'MAIN' and r['confidence'] != 'TENTATIVE'
                 and (r['module'], r['addr']) not in taken]
    sym_text = SYMS.read_text()
    have = set(re.findall(r'^\s*([A-Za-z_]\w*)\s*=', sym_text, re.M))
    done = {(m.group(3), 'func_' + m.group(2).upper()) for m in re.finditer(
        r'^\s*([A-Za-z_]\w*)\s*=\s*0x([0-9A-Fa-f]{8});.*overlay naming \((\w+)\)', sym_text, re.M)}
    # module of each source: single evidence -> its module; families -> per instance block
    single_mod, fam_files = {}, {}
    ev_by_src = defaultdict(list)
    for p in sorted((R / 'analysis/matches').glob('*.json')):
        e = json.load(open(p))
        if 'generated_source' in e:
            fam_files[e['generated_source']] = p
            ev_by_src[e['generated_source']].append(('family', p, None))
            continue
        src = e.get('inputs', {}).get('source')
        if src and e.get('counts_as_match'):
            single_mod[src] = Path(e.get('module', 'SLUS_218.46')).stem
            ev_by_src[src].append(('single', p, e))
    files = {}
    for rel in set(single_mod) | set(fam_files):
        p = R / rel
        if p.exists():
            files[p] = p.read_text(errors='replace')

    def blocks(p, t):
        """[(module stem or None, start, end)] spans of the file."""
        rel = str(p.relative_to(R))
        if rel in single_mod:
            return [(single_mod[rel], 0, len(t))]
        hs = list(HDR.finditer(t))
        out = [(None, 0, hs[0].start() if hs else len(t))]
        for i, h in enumerate(hs):
            out.append((Path(h.group(1)).stem, h.start(), hs[i + 1].start() if i + 1 < len(hs) else len(t)))
        return out
    use = defaultdict(set)              # (stem, tok) -> files
    mangled = set()
    for p, t in files.items():
        for stem, a, b in blocks(p, t):
            if stem in (None, 'SLUS_218'):
                continue
            seg = t[a:b]
            for x in TOK.findall(seg):
                use[(stem, 'func_' + x)].add(p)
            mangled |= {(stem, 'func_' + x) for x in re.findall(r'func_([0-9A-F]{8})\w', seg)}
    code_ids = set()
    for t in files.values():
        code_ids |= set(re.findall(r'\b[A-Za-z_]\w*\b', strip_comments(t)))
    sel, report = {}, []
    ncount = Counter((r['module'], r['proposed_name']) for r in rows)
    for r in rows:
        key = (r['module'], 'func_' + r['addr'][2:])
        why = ''
        if key in done:
            why = 'already applied'
        elif ncount[(r['module'], r['proposed_name'])] > 1:
            why = 'name proposed for several addresses'
        elif r['proposed_name'] in have or r['proposed_name'] in code_ids:
            why = 'collides with an existing identifier'
        elif key in mangled:
            why = 'used inside a C++-mangled symbol'
        elif key not in use:
            why = 'no source references it'
        if why:
            report.append((r['module'], r['addr'], r['proposed_name'], 'skipped', why))
        else:
            sel[key] = r
    if DRY:
        print('would apply %d; %s' % (len(sel), dict(Counter(x[4] for x in report))))
        return 0
    text = dict(files)
    bymod = defaultdict(dict)
    for (stem, tok), r in sel.items():
        bymod[stem][tok] = r['proposed_name']

    def rename(p, active):
        t = text[p]
        parts, last = [], 0
        for stem, a, b in blocks(p, t):
            seg = t[a:b]
            if stem in active:
                seg = TOK.sub(lambda m: active[stem].get(m.group(0), m.group(0)), seg)
            parts.append(seg)
        return ''.join(parts)
    active = {k: dict(v) for k, v in bymod.items()}
    changed = {p for key in sel for p in use[key]}
    for p in changed:
        text[p] = rename(p, active)
        p.write_text(text[p])

    def write_syms():
        mine = {r['proposed_name'] for r in sel.values()}
        st = '\n'.join(l for l in SYMS.read_text().splitlines() if l.split(' = ')[0].strip() not in mine)
        st += '\n' + '\n'.join('%s = 0x%s; // overlay naming (%s) session 12, %s' % (
            n, t[5:], stem, sel[(stem, t)]['evidence'][:110]) for stem in sorted(active) for t, n in sorted(active[stem].items())) + '\n'
        SYMS.write_text(st)
    write_syms()
    print('renamed %d overlay functions in %d files; verifying' % (len(sel), len(changed)), flush=True)
    ovl = lambda: {(s, t): n for s in active for t, n in active[s].items()}

    def verify(p):
        rel = str(p.relative_to(R))
        fails, om = [], ovl()
        for kind, evp, e in ev_by_src.get(rel, []):
            if kind == 'family':
                try:
                    ok, msg = famverify.reverify(evp)
                except Exception as ex:      # noqa: BLE001
                    ok, msg = False, repr(ex)[:200]
                if not ok:
                    fails.append('%s: %s' % (evp.name, msg))
                continue
            i = e['inputs']
            sym = e.get('symbol') or ''
            sym = om.get((Path(e.get('module', 'SLUS_218.46')).stem, sym), sym)
            out = subprocess.run([sys.executable, 'tools/scripts/match_function.py', rel, e['function'], str(e['size']),
                                  '--module', e.get('module', 'SLUS_218.46'), '--compiler', i['compiler'],
                                  '--flags=' + i['flags'], '--record'] + (['--symbol', sym] if sym else []),
                                 cwd=R, capture_output=True, text=True)
            if out.returncode:
                fails.append('%s %s' % (e['function'], (out.stdout + out.stderr).strip().splitlines()[-1:]))
        return p, fails

    todo, reverted, rounds = changed, {}, 0
    while todo and rounds < 6:
        rounds += 1
        with ThreadPoolExecutor(JOBS) as ex:
            res = list(ex.map(verify, sorted(todo)))
        bad = {p: f for p, f in res if f}
        print('round %d: %d files, %d failing' % (rounds, len(todo), len(bad)), flush=True)
        for p, f in sorted(bad.items())[:5]:
            print('  FAIL %s: %s' % (p.relative_to(R), f[0][:180]), flush=True)
        if not bad:
            break
        drop = {(s, t) for p in bad for s in active for t, n in active[s].items() if re.search(r'\b%s\b' % n, text[p])}
        if not drop:
            break
        for s, t in drop:
            reverted[(s, t)] = 'reverted with a failing file'
        todo = set()
        for s, t in drop:
            n = active[s].pop(t)
            for p in use[(s, t)]:
                text[p] = re.sub(r'\b%s\b' % n, t, text[p])
                p.write_text(text[p])
                todo.add(p)
        write_syms()
    for key, r in sorted(sel.items()):
        report.append((key[0], r['addr'], r['proposed_name'], 'reverted' if key in reverted else 'applied', ''))
    with open(R / 'analysis/naming/apply_overlays_report.csv', 'w', newline='') as fh:
        w = csv.writer(fh)
        w.writerow(['module', 'addr', 'name', 'result', 'detail'])
        w.writerows(sorted(report))
    print('applied %d, reverted %d; skipped %s' % (sum(len(v) for v in active.values()), len(reverted),
          dict(Counter(x[4] for x in report if x[3] == 'skipped'))))


if __name__ == '__main__':
    sys.exit(main())
