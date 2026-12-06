#!/usr/bin/env python3
"""Rename single-function source files after the verified name of the function they are named for.

A source file src/<dir>/[...]<prefix>_<ADDR>.<ext> (the last 8-hex-digit group of the stem is its address) is
renamed to src/<dir>/[...]<Name>_<ADDR>.<ext> when the recorded evidence (analysis/matches/*.json, inputs.source)
for that address in that file has a verified, evidence-backed symbol (plain name or C++ member of a named class).
Address-based symbols (func_/C_/CD_/CC_/CO_/Unk_<ADDR>, __sinit_*) keep their file names. Family sources
(src/families, src/templates) are generated per family and are not renamed. Files that hold several functions keep
the name of the function in their file name; the others stay listed in the evidence.

Steps (rerunnable; a file already carrying its derived name is left alone, a later name change renames again):
  1. plan old -> new, deterministic; collisions get _2, _3 ... in sorted order of the old path;
  2. rename, then recompile and byte-compare every evidence entry of each renamed file (match_function.py, same
     compiler/flags/symbol; no re-record, the content is unchanged); a failing file is renamed back;
  3. rewrite references to the old paths: evidence inputs.source, and full paths or unique basenames in tracked
     text files (docs, tools, near_miss, README, build.sh, analysis/*.md|csv|tsv|txt) plus any extra files given
     with --also FILE (e.g. work queues outside the repo);
  4. append the mapping to analysis/naming/file_renames.tsv (old, new, module, address, name).
Usage: python3 tools/naming/rename_files.py [--dry-run] [--jobs N] [--limit N] [--also FILE ...]
"""
import csv, json, os, re, subprocess, sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

R = Path(__file__).resolve().parents[2]
DRY = '--dry-run' in sys.argv
JOBS = int(sys.argv[sys.argv.index('--jobs') + 1]) if '--jobs' in sys.argv else (os.cpu_count() or 2)
LIMIT = int(sys.argv[sys.argv.index('--limit') + 1]) if '--limit' in sys.argv else None
ALSO = [Path(sys.argv[i + 1]) for i, a in enumerate(sys.argv) if a == '--also']
MAPF = R / 'analysis/naming/file_renames.tsv'
ADDR = re.compile(r'(?:func|sym|C|CC|CD|CO|Unk|UnkVirt|D)_[0-9A-Fa-f]{8}')
HEX = re.compile(r'([0-9A-F]{8})')
EXTS = ('.cpp', '.c', '.cc', '.cp')
MAXLEN = 110


def mangled_classes(s, i):
    """parse a MW class name at s[i:] (<len><name> or Q<n>_<len><name>...) -> (parts, next index) or None"""
    parts = []
    if s[i:i + 1] == 'Q' and s[i + 1:i + 2].isdigit():
        n, i = int(s[i + 1]), i + 2
        if s[i:i + 1] == '_':
            i += 1
    else:
        n = 1
    for _ in range(n):
        m = re.match(r'\d+', s[i:])
        if not m:
            return None
        ln, i = int(m.group(0)), i + len(m.group(0))
        if len(s) < i + ln:
            return None
        parts.append(s[i:i + ln])
        i += ln
    return parts, i


OPS = {'__ct': 'Construct', '__dt': 'Destruct'}


def readable(sym):
    """verified symbol -> file-name stem, or None when it is address-based"""
    if not sym or sym.startswith('__sinit_') or not re.fullmatch(r'[A-Za-z_]\w*', sym):
        return None
    m = re.match(r'(.+?)__(?=Q\d|\d)', sym[2:] if sym.startswith('__') else sym)
    name = None
    if m:
        fn = ('__' if sym.startswith('__') else '') + m.group(1)
        pc = mangled_classes(sym, len(fn) + 2)
        if pc and sym[pc[1]:pc[1] + 1] in ('F', 'C'):
            op = OPS.get(fn) or (('operator_' + fn.strip('_')) if fn.startswith('__') else fn)
            name = '_'.join(pc[0] + [op])
    if name is None:
        name = sym
    if ADDR.search(name) or re.search(r'(?<![0-9A-Za-z])[0-9A-Fa-f]{8}(?![0-9A-Za-z])', name):
        return None
    if name != sym:
        name = re.sub(r'_+', '_', name).strip('_') or None
    if name and len(name) > MAXLEN:
        name = name[:MAXLEN].rstrip('_')
    return name


def load_evidence():
    by_src = defaultdict(list)          # source -> [(evidence path, entry)]
    for p in sorted((R / 'analysis/matches').glob('*.json')):
        e = json.load(open(p))
        if 'generated_source' in e:
            continue
        for it in e.get('results', [e]):
            src = (it.get('inputs') or e.get('inputs') or {}).get('source')
            if src and it.get('counts_as_match'):
                by_src[src].append((p, it, it.get('inputs') or e.get('inputs')))
    return by_src


def plan(by_src):
    out, taken = {}, set()
    existing = {str(p.relative_to(R)) for p in (R / 'src').rglob('*') if p.is_file()}
    for src in sorted(by_src):
        p = Path(src)
        if p.parts[:2] in (('src', 'families'), ('src', 'templates')) or p.suffix not in EXTS:
            continue
        hx = HEX.findall(p.stem)
        if not hx or not (R / src).exists():
            continue
        a = hx[-1]
        ents = [it for _, it, _ in by_src[src] if it['function'][2:].upper() == a]
        names = {readable(it.get('symbol')) for it in ents}
        if len(names) != 1 or None in names:
            continue
        name = names.pop()
        stem = '%s_%s' % (name, a)
        if p.stem == stem or re.fullmatch(re.escape(stem) + r'_\d+', p.stem):
            continue
        new = str(p.with_name(stem + p.suffix))
        k = 2
        while new in taken or (new in existing and new != src):
            new = str(p.with_name('%s_%d%s' % (stem, k, p.suffix)))
            k += 1
        taken.add(new)
        out[src] = (new, ents[0].get('module', 'SLUS_218.46'), a, name)
    return out


def verify(src, by_src):
    fails = []
    for _, it, inp in by_src:
        sym = it.get('symbol') or ''
        cmd = [sys.executable, 'tools/scripts/match_function.py', src, it['function'], str(it['size']),
               '--module', it.get('module', 'SLUS_218.46'), '--compiler', inp['compiler'], '--flags=' + inp['flags']]
        if sym:
            cmd += ['--symbol', sym]
        r = subprocess.run(cmd, cwd=R, capture_output=True, text=True)
        if r.returncode != 0:
            fails.append('%s %s' % (it['function'], (r.stdout + r.stderr).strip().splitlines()[-1:]))
    return fails


def main():
    by_src = load_evidence()
    mp = plan(by_src)
    if LIMIT:
        mp = dict(list(mp.items())[:LIMIT])
    if DRY:
        for o, (n, *_x) in list(mp.items())[:15]:
            print(o, '->', n)
        print('would rename %d files' % len(mp))
        return 0
    for o, (n, *_x) in mp.items():
        os.rename(R / o, R / n)

    def job(o):
        return o, verify(mp[o][0], by_src[o])
    bad = {}
    with ThreadPoolExecutor(JOBS) as ex:
        for i, (o, fl) in enumerate(ex.map(job, sorted(mp))):
            if fl:
                bad[o] = fl
            if i % 1000 == 999:
                print('verified %d/%d, failing %d' % (i + 1, len(mp), len(bad)), flush=True)
    for o, fl in sorted(bad.items()):
        print('  FAIL %s: %s' % (o, fl[0][:200]))
        os.rename(R / mp[o][0], R / o)
        del mp[o]
    print('renamed %d files, %d renamed back (verification failed)' % (len(mp), len(bad)), flush=True)
    if not mp:
        return 1 if bad else 0

    paths = {o: n for o, (n, *_x) in mp.items()}
    bnc = defaultdict(set)
    for p in (R / 'src').rglob('*'):
        if p.is_file():
            bnc[p.name].add(p)
    oldc = defaultdict(set)
    for o, n in paths.items():
        oldc[Path(o).name].add(Path(n).name)
    base = {b: ns.pop() for b, ns in oldc.items() if len(ns) == 1 and not bnc.get(b)}
    rx_p = re.compile(r'src/[\w/.\-]+\.(?:cpp|c|cc|cp)\b')
    rx_b = re.compile(r'(?<![\w/.\-])[\w\-]+\.(?:cpp|c|cc|cp)\b')

    def fix(t):
        t2 = rx_p.sub(lambda m: paths.get(m.group(0), m.group(0)), t)
        return rx_b.sub(lambda m: base.get(m.group(0), m.group(0)), t2)
    tracked = subprocess.run(['git', 'ls-files'], cwd=R, capture_output=True, text=True).stdout.split()
    targets = [R / f for f in tracked if not f.startswith(('src/', 'include/', 'orig/'))
               and Path(f).suffix in ('.json', '.md', '.txt', '.csv', '.tsv', '.py', '.sh', '')] + ALSO
    nfix = 0
    for f in targets:
        if not f.is_file() or f == MAPF:
            continue
        t = f.read_text(errors='replace')
        if '.c' not in t:
            continue
        t2 = fix(t)
        if t2 != t:
            f.write_text(t2)
            nfix += 1
    new = not MAPF.exists()
    with open(MAPF, 'a', newline='') as fh:
        w = csv.writer(fh, delimiter='\t')
        if new:
            w.writerow(['old', 'new', 'module', 'address', 'name'])
        for o in sorted(mp):
            n, mod, a, name = mp[o]
            w.writerow([o, n, mod, '0x' + a, name])
    print('references updated in %d files' % nfix)
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
