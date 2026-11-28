import json,glob,csv
inv={(r['module'],r['address']):r['category'] for r in csv.DictReader(open('analysis/functions/inventory.tsv'),delimiter='\t')}
s=set()
for p in glob.glob('analysis/matches/*.json'):
    try: e=json.load(open(p))
    except ValueError: continue
    for it in e.get('results',[e]):
        if it.get('counts_as_match'): s.add((it.get('module','SLUS_218.46'),it['function']))
ins=sum(1 for k in s if inv.get(k) in ('GAME','STATIC_INIT'))
print('unique',len(s),'in-scope',ins,'need',12305-ins)
