"""Rebuild work pools of unmatched in-scope main-executable singles by size band (run from repo root).
Writes tools/session/pool_<lo>_<hi>.txt ('0xADDR size' per line, sorted by address); excludes matched
functions and multi-range rows. Usage: python3 -I tools/session/build_pools.py 97 160"""
import csv, glob, json, sys
lo, hi = int(sys.argv[1]), int(sys.argv[2])
rows = list(csv.DictReader(open('analysis/functions/inventory.tsv'), delimiter='\t'))
s = set()
for p in glob.glob('analysis/matches/*.json'):
    try: e = json.load(open(p))
    except ValueError: continue
    for it in e.get('results', [e]):
        if it.get('counts_as_match'): s.add((it.get('module', 'SLUS_218.46'), it['function']))
out = sorted((int(r['address'], 16), int(r['size'] or 0)) for r in rows
             if r['module'] == 'SLUS_218.46' and r['category'] in ('GAME', 'STATIC_INIT') and r['ranges'] == '1'
             and (r['module'], r['address']) not in s and lo <= int(r['size'] or 0) <= hi)
open(f'tools/session/pool_{lo}_{hi}.txt', 'w').write('\n'.join('0x%08X %d' % t for t in out))
print(len(out), 'unmatched in', lo, '-', hi)
