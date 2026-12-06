#!/usr/bin/env python3
"""Name the address classes CD_<DTOR> / CC_<CTOR> (main ELF) after the RTTI-derived destructor/constructor names.

CD_<X> is the source convention for "the class whose out-of-line destructor is at X" (CC_<X>: constructor at X).
When tools/naming/rtti_funcs.py named X `<Class>_Destruct[n]` (rule R2) or `<Class>_Construct[n]` (R3), the class
becomes CD_<Class>[_n] / CC_<Class>[_n]. Tokens and mangled forms (`11CD_<X>` -> `<len>CD_<Class>`) are rewritten in
src/ and include/ (templates keep placeholders; match_family.py maps through analysis/naming/cdcc_map.tsv), and every
mangled CD_/CC_ symbol recorded in the match evidence gets a config/symbols.txt entry at its verified address.
Changed sources/families are re-verified; classes present in a failing file are reverted. Rerunnable.
Usage: python3 tools/naming/cdcc.py [--dry-run] [--jobs N]
"""
import csv, json, os, re, subprocess, sys
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import famverify                   # noqa: E402

R = Path(__file__).resolve().parents[2]
SYMS = R / 'config/symbols.txt'
MAP = R / 'analysis/naming/cdcc_map.tsv'
TAG = 'CD/CC class map (cdcc.py)'
DRY = '--dry-run' in sys.argv
JOBS = int(sys.argv[sys.argv.index('--jobs') + 1]) if '--jobs' in sys.argv else (os.cpu_count() or 2)


def strip_comments(t):
    return re.sub(r'//[^\n]*', ' ', re.sub(r'/\*.*?\*/', ' ', t, flags=re.S))


def mapper(m):
    """m: {'CD_0023A5B0': 'CD_Foo', ...}"""
    if not m:
        return lambda s: s
    mang = re.compile(r'(?<![0-9])11(C[DC]_[0-9A-F]{8})')
    tok = re.compile(r'\b(C[DC]_[0-9A-F]{8})\b')
    return lambda s: tok.sub(lambda x: m.get(x.group(1), x.group(0)),
                             mang.sub(lambda x: ('%d%s' % (len(m[x.group(1)]), m[x.group(1)])) if x.group(1) in m else x.group(0), s))


def main():
    old = {}
    if MAP.exists():
        old = {r['address_class']: r['identifier'] for r in csv.DictReader(open(MAP), delimiter='\t')}
    files = [p for d in ('src', 'include') for p in (R / d).rglob('*') if p.suffix in ('.c', '.cpp', '.h', '.inc')]
    text = {p: p.read_text(errors='replace') for p in files}
    used = set()
    code_ids = set()
    for t in text.values():
        used |= set(re.findall(r'C[DC]_[0-9A-F]{8}', t))
        code_ids |= set(re.findall(r'\b[A-Za-z_]\w*\b', strip_comments(t)))
    new, skipped = {}, Counter()
    for r in csv.DictReader(open(R / 'analysis/naming/rtti_names.csv')):
        if r['confidence'] == 'TENTATIVE':
            continue
        m = re.fullmatch(r'(\w+)_(Destruct|Construct)(\d*)', r['proposed_name'])
        if not m:
            continue
        ac = ('CD_' if m.group(2) == 'Destruct' else 'CC_') + r['addr'][2:]
        if ac in old:
            continue
        if ac not in used:
            skipped['address class not used'] += 1
            continue
        nm = '%s%s%s' % ('CD_' if m.group(2) == 'Destruct' else 'CC_', m.group(1), ('_' + m.group(3)) if m.group(3) else '')
        if nm in code_ids or nm in old.values():
            skipped['collides'] += 1
            continue
        new[ac] = (nm, r)
    if DRY:
        print('would rename %d address classes; skipped %s' % (len(new), dict(skipped)))
        return 0
    # mangled symbols with their verified addresses, from the evidence
    symaddr = {}
    ev_by_src = defaultdict(list)
    for p in sorted((R / 'analysis/matches').glob('*.json')):
        e = json.load(open(p))
        for it in e.get('results', [e]):
            for k, v in (it.get('symbols') or {}).items():
                if re.search(r'\d+C[DC]_[0-9A-F]{8}', k):
                    symaddr[k] = v
            s = it.get('symbol_addr') or it.get('symbol') or ''
            if re.search(r'\d+C[DC]_[0-9A-F]{8}', s):
                symaddr[s] = it['function']
        if 'generated_source' in e:
            ev_by_src[e['generated_source']].append(('family', p, None))
        else:
            src = e.get('inputs', {}).get('source')
            if src and e.get('counts_as_match'):
                ev_by_src[src].append(('single', p, e))
    active = dict(new)

    def cur_map():
        m = dict(old)
        m.update({k: v[0] for k, v in active.items()})
        return m

    def write_meta():
        m = cur_map()
        with open(MAP, 'w', newline='') as fh:
            w = csv.writer(fh, delimiter='\t')
            w.writerow(['address_class', 'identifier'])
            for k in sorted(m):
                w.writerow([k, m[k]])
        f = mapper(m)
        st = [l for l in SYMS.read_text().splitlines() if TAG not in l]
        for k, v in sorted(symaddr.items()):
            nk = f(k)
            if nk != k:
                st.append('%s = %s; // %s' % (nk, v, TAG))
        SYMS.write_text('\n'.join(st) + '\n')
    tpl = lambda p: p.relative_to(R).parts[:2] == ('src', 'templates')
    f = mapper({k: v[0] for k, v in active.items()})
    changed = set()
    for p, t in text.items():
        if tpl(p) or ('CD_' not in t and 'CC_' not in t):
            continue
        s = f(t)
        if s != t:
            text[p] = s
            p.write_text(s)
            changed.add(p)
    write_meta()
    print('renamed %d address classes in %d files; verifying' % (len(active), len(changed)), flush=True)

    def verify(p):
        rel = str(p.relative_to(R))
        fm = mapper(cur_map())
        fails = []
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
            sym = fm(e.get('symbol') or '')
            out = subprocess.run([sys.executable, 'tools/scripts/match_function.py', rel, e['function'], str(e['size']),
                                  '--module', e.get('module', 'SLUS_218.46'), '--compiler', i['compiler'],
                                  '--flags=' + i['flags'], '--record'] + (['--symbol', sym] if sym else []),
                                 cwd=R, capture_output=True, text=True)
            if out.returncode:
                fails.append('%s %s' % (e['function'], (out.stdout + out.stderr).strip().splitlines()[-1:]))
        return p, fails

    todo, reverted, rounds = changed, set(), 0
    while todo and rounds < 6:
        rounds += 1
        with ThreadPoolExecutor(JOBS) as ex:
            res = list(ex.map(verify, sorted(todo)))
        bad = {p: fl for p, fl in res if fl}
        print('round %d: %d files, %d failing' % (rounds, len(todo), len(bad)), flush=True)
        for p, fl in sorted(bad.items())[:4]:
            print('  FAIL %s: %s' % (p.relative_to(R), fl[0][:180]), flush=True)
        if not bad:
            break
        drop = {k for p in bad for k, (n, _) in active.items() if re.search(r'%s(?![0-9A-Za-z_])' % re.escape(n), text[p])}
        if not drop:
            break
        inv = {active[k][0]: k for k in drop}
        alt = '|'.join(map(re.escape, sorted(inv, key=len, reverse=True)))
        rxm = re.compile(r'(?<![0-9])(\d+)(%s)' % alt)
        rxt = re.compile(r'\b(%s)\b' % alt)
        todo = set()
        for p in changed:
            s = text[p]
            if not rxt.search(s):
                continue
            s = rxm.sub(lambda x: ('11' + inv[x.group(2)]) if int(x.group(1)) == len(x.group(2)) else x.group(0), s)
            s = rxt.sub(lambda x: inv[x.group(1)], s)
            text[p] = s
            p.write_text(s)
            todo.add(p)
        for k in drop:
            del active[k]
        reverted |= drop
        write_meta()
    print('address classes applied %d, reverted %d; skipped %s' % (len(active), len(reverted), dict(skipped)))
    return 1 if todo and rounds >= 6 else 0


if __name__ == '__main__':
    sys.exit(main())
