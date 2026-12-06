#!/usr/bin/env python3
"""Rename address-based classes C_<VTABLE> to their RTTI class names, then re-verify (rerunnable).

Evidence: MW RTTI (vtable word 0 -> type_info -> name), tools/naming/rtti.py -> analysis/naming/rtti_classes.tsv.
Identifier = RTTI name (suffixed _<OVERLAY> when the same class has one vtable in each of several modules) with `::`, `<`, `>`, `,`, ` `, `*` turned into `_` (e.g. CSDLIB::RCPtr<CSDLIB::CNode>
-> CSDLIB_RCPtr_CSDLIB_CNode). Skipped: names shared by several vtables, names that collide with an identifier
already in the code (comments ignored), and anything already mapped.
Effects:
  * `C_<V>` tokens in src/ and include/ become the identifier; mangled `10C_<V>` becomes `<len><identifier>`
    (templates keep placeholders; match_family.py maps classes when rendering, from analysis/naming/class_map.tsv);
  * config/symbols.txt gets `__vt__<len><identifier> = 0xV;` so vtable references still verify at their address;
  * analysis/naming/class_map.tsv lists vtable, identifier, RTTI name;
  * every evidence entry whose source changed is recompiled and re-recorded (symbols mapped the same way) and every
    changed family is re-verified; classes present in a failing file are reverted and the files re-verified.
Usage: python3 tools/naming/classes.py [--dry-run] [--jobs N]
"""
import csv, json, os, re, subprocess, sys
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import famverify                   # noqa: E402

R = Path(__file__).resolve().parents[2]
SYMS = R / 'config/symbols.txt'
MAP = R / 'analysis/naming/class_map.tsv'
DRY = '--dry-run' in sys.argv
JOBS = int(sys.argv[sys.argv.index('--jobs') + 1]) if '--jobs' in sys.argv else (os.cpu_count() or 2)
TAG = 'RTTI class map (classes.py)'


def ident(cls):
    s = re.sub(r'[^A-Za-z0-9_]+', '_', cls.replace('::', '_')).strip('_')
    return re.sub(r'_+', '_', s)


def strip_comments(t):
    t = re.sub(r'/\*.*?\*/', ' ', t, flags=re.S)
    return re.sub(r'//[^\n]*', ' ', t)


def load_map():
    if not MAP.exists():
        return {}
    return {r['vtable'][2:].upper(): r['identifier'] for r in csv.DictReader(open(MAP), delimiter='\t')}


def mapper(cmap):
    tok = re.compile(r'\bC_([0-9A-F]{8})\b')
    mang = re.compile(r'(?<![0-9])10C_([0-9A-F]{8})()')      # mangled class reference, e.g. FRC10C_<V>, __dt__10C_<V>Fv

    def f(s):
        s = mang.sub(lambda m: (lambda v: '%d%s' % (len(cmap[v]), cmap[v]) if v in cmap else m.group(0))(
            m.group(1) or m.group(2)), s)
        return tok.sub(lambda m: cmap.get(m.group(1), m.group(0)), s)
    return f


def main():
    rt = list(csv.DictReader(open(R / 'analysis/naming/rtti_classes.tsv'), delimiter='\t'))
    names = Counter(ident(r['class_name']) for r in rt)
    old = load_map()
    files = [p for d in ('src', 'include') for p in (R / d).rglob('*') if p.suffix in ('.c', '.cpp', '.h', '.inc')]
    text = {p: p.read_text(errors='replace') for p in files}
    code_ids = set()
    for t in text.values():
        code_ids |= set(re.findall(r'\b[A-Za-z_]\w*\b', strip_comments(t)))
    sym_text = SYMS.read_text()
    new, skipped = {}, Counter()
    bymods = defaultdict(list)
    for r in rt:
        bymods[ident(r['class_name'])].append(r.get('module', 'SLUS_218.46'))
    for r in rt:
        v, n = r['vtable'][2:].upper(), ident(r['class_name'])
        mods = bymods[n]
        if len(mods) > 1 and len(set(mods)) == len(mods):
            # one vtable per module (overlay copies of a class): module-qualify all but the main-ELF one
            mod = r.get('module', 'SLUS_218.46')
            if mod != 'SLUS_218.46':
                n = '%s_%s' % (n, Path(mod).stem)
            names[n] = 1
        if v in old:
            continue
        if not re.fullmatch(r'[A-Za-z_]\w*', n) or (names[n] > 1 and not (len(mods) > 1 and len(set(mods)) == len(mods))):
            skipped['name shared by several vtables or not an identifier'] += 1
        elif n in set(old.values()) or (n in code_ids and any(
                re.search(r'\b%s\b' % n, t) and re.search(r'\bC_%s\b|(?<![0-9])10C_%s' % (v, v), t) for t in text.values())):
            # an identifier already used elsewhere is accepted only when no file uses both it and C_<V>
            skipped['collides with an existing identifier'] += 1
        elif 'C_' + v not in code_ids:
            skipped['class not used in the sources'] += 1
        else:
            new[v] = (n, r)
    if DRY:
        print('would rename %d classes; skipped %s' % (len(new), dict(skipped)))
        return 0
    cmap = dict(old)
    cmap.update({v: n for v, (n, _) in new.items()})
    f = mapper({v: n for v, (n, _) in new.items()})
    changed = set()
    tpl = lambda p: p.relative_to(R).parts[:2] == ('src', 'templates')
    for p, t in text.items():
        if tpl(p) or 'C_' not in t:
            continue
        s = f(t)
        if s != t:
            text[p] = s
            p.write_text(s)
            changed.add(p)

    def write_meta(active):
        with open(MAP, 'w', newline='') as fh:
            w = csv.writer(fh, delimiter='\t')
            w.writerow(['vtable', 'identifier', 'rtti_name', 'type_info'])
            rows = {v: (n, None) for v, n in old.items()}
            rows.update({v: new[v] for v in active})
            prev = {r['vtable'][2:].upper(): r for r in csv.DictReader(open(R / 'analysis/naming/rtti_classes.tsv'), delimiter='\t')}
            for v in sorted(rows):
                n = rows[v][0]
                w.writerow(['0x' + v, n, prev[v]['class_name'] if v in prev else '', prev[v]['type_info'] if v in prev else ''])
        # mangled references to newly renamed classes in other symbol lines (e.g. ctor parameters, RC10C_<V>)
        mm = mapper({v: new[v][0] for v in active})
        st = '\n'.join(l if '10C_' not in l else (lambda a, b: mm(a) + b)(*(l.split('//', 1)[0], ('//' + l.split('//', 1)[1]) if '//' in l else ''))
                       for l in SYMS_BASE.splitlines() if TAG not in l)
        st += '\n' + '\n'.join('__vt__%d%s = 0x%s; // %s: RTTI "%s" (type_info %s)' % (
            len(cmap_all[v]), cmap_all[v], v, TAG, rtti_name.get(v, ''), rtti_ti.get(v, '')) for v in sorted(cmap_all)) + '\n'
        SYMS.write_text(st)

    SYMS_BASE = SYMS.read_text()
    rtti_name = {r['vtable'][2:].upper(): r['class_name'] for r in rt}
    rtti_ti = {r['vtable'][2:].upper(): r['type_info'] for r in rt}
    active = set(new)
    cmap_all = dict(cmap)
    write_meta(active)
    print('renamed %d classes in %d files; verifying' % (len(new), len(changed)), flush=True)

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

    def verify(p):
        rel = str(p.relative_to(R))
        fm = mapper({v: cmap_all[v] for v in cmap_all})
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
            sym = fm(it.get('symbol') or '')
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
        bad = {p: fl for p, fl in res if fl}
        print('round %d: %d files, %d failing' % (rounds, len(todo), len(bad)), flush=True)
        for p_, fl in sorted(bad.items()):
            print('  FAIL %s: %s' % (p_.relative_to(R), fl[0][:200]), flush=True)
        if not bad:
            break
        drop = {v for p in bad for v in active if re.search(r'\b%s\b|\d%s' % (new[v][0], new[v][0]), text[p])}
        if not drop:
            break
        for v in drop:
            reverted[v] = '; '.join(bad[p][0] for p in bad if new[v][0] in text[p])[:300]
        inv = {new[v][0]: v for v in drop}
        alt = '|'.join(map(re.escape, sorted(inv, key=len, reverse=True)))
        rx_m = re.compile(r'(?<![0-9])(\d+)(%s)(?![0-9A-Za-z_])|(?<![0-9])(\d+)(%s)(?=[A-Z])' % (alt, alt))
        rx_t = re.compile(r'\b(%s)\b' % alt)
        todo = set()
        for p in changed:
            s = text[p]
            if not rx_t.search(s) and not rx_m.search(s):
                continue
            s = rx_m.sub(lambda m: (lambda n, nm: ('10C_' + inv[nm]) if int(n) == len(nm) else m.group(0))(
                m.group(1) or m.group(3), m.group(2) or m.group(4)), s)
            s = rx_t.sub(lambda m: 'C_' + inv[m.group(1)], s)
            text[p] = s
            p.write_text(s)
            todo.add(p)
        active -= drop
        for v in drop:
            cmap_all.pop(v, None)
        write_meta(active)
    with open(R / 'analysis/naming/class_report.csv', 'w', newline='') as fh:
        w = csv.writer(fh)
        w.writerow(['vtable', 'identifier', 'result', 'detail'])
        for v in sorted(new):
            w.writerow(['0x' + v, new[v][0], 'reverted' if v in reverted else 'applied', reverted.get(v, '')])
    print('classes applied %d, reverted %d; skipped %s' % (len(active), len(reverted), dict(skipped)))
    return 1 if todo and rounds >= 6 else 0


if __name__ == '__main__':
    sys.exit(main())
