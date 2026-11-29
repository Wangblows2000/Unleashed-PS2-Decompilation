"""List unmatched in-scope functions whose masked code equals a matched single's (candidates for retarget.py).
Usage (repo root): python3 -I tools/session/find_twins.py OUT.json"""
import csv, glob, json, hashlib, sys, collections
from pathlib import Path
R = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(R / 'tools' / 'scripts'))
import mwmatch, find_duplicates as fd
rows = list(csv.DictReader(open(R / 'analysis/functions/inventory.tsv'), delimiter='\t'))
single = set(); fam = set()
for p in glob.glob(str(R / 'analysis/matches/*.json')):
    e = json.load(open(p))
    for it in e.get('results', [e]):
        if it.get('counts_as_match'):
            (fam if 'results' in e else single).add((it.get('module', 'SLUS_218.46'), it['function']))
g = collections.defaultdict(list)
for r in rows:
    if r['ranges'] != '1' or int(r['size'] or 0) < 8: continue
    try: c = mwmatch.original_bytes(R / 'orig' / r['module'], int(r['address'], 16), int(r['size']))
    except Exception: continue
    g[hashlib.sha1(fd.masked(c)).hexdigest()].append(r)
out = []
for v in g.values():
    src = [r for r in v if (r['module'], r['address']) in single]
    if not src: continue
    for r in v:
        k = (r['module'], r['address'])
        if k not in single and k not in fam and r['category'] in ('GAME', 'STATIC_INIT'):
            out.append([r['module'], r['address'], int(r['size']), src[0]['module'], src[0]['address']])
json.dump(out, open(sys.argv[1], 'w')); print(len(out), 'twin candidates')
