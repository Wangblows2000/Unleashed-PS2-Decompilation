import re,struct,os,sys
H=os.path.dirname(os.path.abspath(__file__))
src=open(H+'/natives.py').read().split("run=set()")[0]; exec(src)
G=[int(l,16) for l in open(H+'/vflive.txt')]
W0=W; masks={l.split()[0]:l.split() for l in open(W0+'/build/game/argmask_eff.txt') if l.strip()}
def callers(t): return [a for a in range(0xD0000,0x6FF000,4) if w(a) in((3<<26)|t>>2,(2<<26)|t>>2)]
run=set(); todo=list(G)
while todo:
    a=todo.pop()
    if a in run or not(0x5AA000<=a<0x5B7000 or a in(0x518590,0x5364D0)): continue
    run.add(a)
    for x in range(a,end(a),4):
        if w(x)>>26==3: todo.append((w(x)&0x3FFFFFF)<<2)
import bisect
starts=sorted(int(m[5:],16) for m in masks if re.fullmatch('func_[0-9A-F]{8}',m))
own=lambda a:starts[bisect.bisect_right(starts,a)-1]
for g in G: print('%X called from'%g,sorted({'%X'%own(c) for c in callers(g)}))
k=lambda a:masks.get('func_%08X'%a,['','8','8'])
t=['struct fn{u32 a;int n,fn;const char*name;void*f;int test;u32 size;int ret;};']
t.append('static const struct fn FN[]={'+','.join('{0x%X,%s,%s,"%08X",0,1,%d,0}'%(g,k(g)[1],k(g)[2],g,end(g)-g) for g in G)+'};')
t.append('static const u32 RUN[]={'+','.join('0x%X'%a for a in sorted(run))+'};\n#define NFN %d\n#define NRUN %d'%(len(G),len(run))); open('tabf.h','w').write('\n'.join(t)); print(len(run),'run')
