import sys,os,re,subprocess,json,random
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0,'tools'); import gamelink as G
SRC=os.path.join(G.REPO,'src'); S='/tmp/claude-1000/s/563347529753/scratchpad/ub/val'; os.makedirs(S,exist_ok=True)
units=[]; tot=0; nsym=0
for root,dirs,files in os.walk(SRC):
    dirs.sort(); top=os.path.relpath(root,SRC).split(os.sep)[0]
    if top in('asm','templates'): continue
    for fn in sorted(files):
        if not fn.endswith(('.cpp','.c')): continue
        p=os.path.join(root,fn); raw=open(p,errors='replace').read()
        if re.search(r'^(?:extern "C" )?asm ',raw,re.M): continue
        tot+=1
        t,n=G.dsym_abs(raw)
        if not n: continue
        nsym+=n
        if '/families' in root:
            m=re.search(r'(\d+) instances',raw); k=int(m.group(1)) if m else 1
            insts=list(range(k))
        else: insts=[None]
        units.append((p,raw,t,insts))
print(tot,'decomp files;',len(units),'changed by dsym_abs;',nsym,'symbol rewrites;',sum(len(u[3]) for u in units),'compile units',flush=True)
mode=sys.argv[1] if len(sys.argv)>1 else 'count'
if mode=='count': sys.exit()
jobs=[(p,raw,t,i) for p,raw,t,insts in units for i in insts]
if mode.isdigit(): random.seed(1); random.shuffle(jobs); jobs=jobs[:int(mode)]
inc=['-I'+os.path.dirname(G.COMMON_WRAP),'-I'+os.path.join(G.REPO,'include')]
def comp(txt,name,i,ext):
    f=os.path.join(S,name+ext); open(f,'w').write(txt)
    cmd=[G.CXX,'-fsyntax-only','-w','-fno-exceptions','-fno-rtti','-m4-single','-ml','-fpermissive']+inc+([f'-DFAMILY_INSTANCE={i}'] if i is not None else [])+(['-x','c'] if ext=='.c' else [])+[f]
    r=subprocess.run(cmd,capture_output=True,text=True); os.remove(f)
    return r.returncode, ([l for l in r.stderr.splitlines() if 'error' in l] or [''])[0][-200:]
def one(j):
    p,raw,t,i=j; name=re.sub(r'\W','_',os.path.relpath(p,SRC))+('' if i is None else f'_{i}'); ext=os.path.splitext(p)[1]
    b,_=comp(raw,name+'_b',i,ext)
    if b: return (p,i,'pre-fail',None)
    a,err=comp(t,name+'_a',i,ext)
    return (p,i,'ok' if a==0 else 'REGRESS',err)
with ThreadPoolExecutor(3) as ex: res=list(ex.map(one,jobs))
import collections
print(collections.Counter(r[2] for r in res))
for r in res:
    if r[2]=='REGRESS': print(os.path.relpath(r[0],SRC),r[1],r[3])
