import sys,json,glob,subprocess
from pathlib import Path
R=Path('/home/claude/unleashed-ps2-decompilation'); n=ok=0; bad=[]
# only new or changed evidence: committed evidence was verified when committed
UNT=set(subprocess.run(['git','ls-files','--others','--modified','--exclude-standard','analysis/matches'],capture_output=True,text=True,cwd=R).stdout.split())
for p in sorted(glob.glob(str(R/'analysis/matches/*.json'))):
    if str(Path(p).relative_to(R)) not in UNT: continue
    if Path(p).name.startswith('family_'): continue
    e=json.load(open(p))
    if not e.get('counts_as_match'): continue
    n+=1; i=e['inputs']
    r=subprocess.run([sys.executable,str(R/'tools/scripts/match_function.py'),i['source'],e['function'],str(e['size']),'--module',e.get('module','SLUS_218.46'),f"--flags={i.get('flags',e.get('flags'))}",'--compiler',i['compiler']]+(['--symbol',e['symbol']] if e.get('symbol') and e['symbol'] != 'func_'+e['function'][2:] else []),capture_output=True,text=True,cwd=R)
    if r.returncode==0: ok+=1
    else: bad.append((Path(p).name,(r.stdout or r.stderr).splitlines()[:2]))
print('singles verified',ok,'/',n); [print(b) for b in bad[:20]]
