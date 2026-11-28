import sys,json,tempfile,glob
from pathlib import Path
REPO=Path('/home/claude/unleashed-ps2-decompilation'); sys.path.insert(0,str(REPO/'tools/scripts'))
import mwmatch as M, match_function as mf
symmap=M.load_symbol_map(REPO/'config/symbols.txt')
tot=ok_n=0; bad=[]
for ev in sorted(glob.glob(str(REPO/'analysis/matches'/sys.argv[1]))):
    e=json.load(open(ev)); src=REPO/e['generated_source']
    if not src.exists() or M.sha256(src.read_bytes())!=e['generated_source_sha256']: bad.append((ev,'src missing/changed')); continue
    with tempfile.TemporaryDirectory() as td:
        obj=Path(td)/'f.o'
        if not e.get('separate_tu'): assert mf.compile_to_object(src,e['compiler'],e['flags'],obj)[0]
        for it in e['results']:
            if not it['counts_as_match']: continue
            tot+=1
            if e.get('separate_tu'): mf.compile_to_object(src,e['compiler'],f"{e['flags']} -DFAMILY_INSTANCE={it['instance']}",obj)
            a=int(it['function'],16); img=REPO/'orig'/it['module']
            orig=M.original_bytes(img,a,it['size'])
            r=M.compare(orig,M.read_object(obj,it['symbol']),a,symmap,read_mem=lambda x,n:M.read_image(img,x,n))
            if r.is_match: ok_n+=1
            else: bad.append((ev,it['function'],r.category))
print('verified',ok_n,'/',tot,'bad',len(bad)); [print(b) for b in bad]
