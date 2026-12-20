import sys,os,re,subprocess,json,collections
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0,'tools'); import gamelink as G
SRC=os.path.join(G.REPO,'src'); S='/tmp/claude-1000/s/563347529753/scratchpad/ub'
jobs=[]
for root,dirs,files in os.walk(SRC):
    dirs.sort(); top=os.path.relpath(root,SRC).split(os.sep)[0]
    if top in('asm','templates'): continue
    for fn in sorted(files):
        if not fn.endswith(('.cpp','.c')): continue
        p=os.path.join(root,fn); raw=open(p,errors='replace').read()
        if re.search(r'^(?:extern "C" )?asm ',raw,re.M): continue
        if '/families' in root:
            m=re.search(r'(\d+) instances',raw); k=int(m.group(1)) if m else 1
            jobs+=[(p,i) for i in range(k)]
        else: jobs.append((p,None))
print(len(jobs),'units',flush=True)
inc=['-I'+os.path.dirname(G.COMMON_WRAP),'-I'+os.path.join(G.REPO,'include')]
fl=[f for f in G.FLAGS if f not in('-w','-c') and not f.startswith('-I')]+G.DECOMP_FLAGS
def one(j):
    p,i=j
    cmd=[G.CXX,'-S','-o','/dev/null','-fpermissive','-m4-single','-ml','-Wuninitialized','-Wmaybe-uninitialized','-Wreturn-type','-fdiagnostics-plain-output']+fl+inc+([f'-DFAMILY_INSTANCE={i}'] if i is not None else [])+(['-x','c'] if p.endswith('.c') else [])+[p]
    r=subprocess.run(['nice']+cmd,capture_output=True,text=True)
    out=[]; fn=None
    for l in r.stderr.splitlines():
        m=re.search(r"In (?:member |static member |)function '([^']+)'",l) or re.search(r"In (?:con|de)structor '([^']+)'",l)
        if m: fn=m.group(1); continue
        m=re.search(r"warning: (.*?) \[-W(uninitialized|maybe-uninitialized|return-type)\]",l)
        if m: out.append((m.group(2),fn,m.group(1)[:120]))
    return (os.path.relpath(p,SRC),i,r.returncode if 'error' in r.stderr else 0,out)
with ThreadPoolExecutor(3) as ex: res=list(ex.map(one,jobs))
json.dump(res,open(S+'/warn.json','w'))
c=collections.Counter(); u=collections.defaultdict(set)
for p,i,rc,out in res:
    if rc: c['compile-error']+=1
    for k,fn,msg in out: c[k]+=1; u[k].add((p,i))
print(c); print({k:len(v) for k,v in u.items()})
