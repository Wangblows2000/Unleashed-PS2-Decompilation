"""Rebuild per-module pools of unmatched in-scope singles never assigned in this session's prompts
(/home/claude/vtool/h/*.txt). Writes tools/session/fresh_<MOD>.txt sorted by size. Usage: python3 -I tools/session/build_fresh.py"""
import csv, glob, json, re, collections
tried = set()
for p in glob.glob('/home/claude/vtool/h/t*.txt'):
    t = open(p).read(); m = re.search(r'overlay module (\S+):', t); mod = m.group(1) if m else 'SLUS_218.46'
    tl = re.search(r'Targets \(address size\): (.*)', t).group(1)
    for a in re.findall(r'0x([0-9A-F]{8})', tl): tried.add((mod, '0x' + a))
s = set()
for p in glob.glob('analysis/matches/*.json'):
    e = json.load(open(p))
    for it in e.get('results', [e]):
        if it.get('counts_as_match'): s.add((it.get('module', 'SLUS_218.46'), it['function']))
out = collections.defaultdict(list)
for r in csv.DictReader(open('analysis/functions/inventory.tsv'), delimiter='\t'):
    k = (r['module'], r['address'])
    if r['category'] in ('GAME', 'STATIC_INIT') and r['ranges'] == '1' and k not in s and k not in tried:
        out[r['module'].split('/')[-1].split('.')[0]].append((int(r['size']), r['module'], r['address']))
for m, v in out.items():
    v.sort()
    open('tools/session/fresh_%s.txt' % m, 'w').write('\n'.join(('%s %s %d' % (mod, a, n)) if mod != 'SLUS_218.46' else ('%s %d' % (a, n)) for n, mod, a in v))
    print(m, len(v), end='; ')
