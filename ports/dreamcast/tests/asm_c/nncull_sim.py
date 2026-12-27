#!/usr/bin/env python3
"""The assembly of nc_four / nc_box4 (src/platform/dc_nncull.c) run in a small model of its SH-4 instructions, against their C forms (which
test_nncull.sh checks against the originals). No emulator, ~1 minute. Not covered: the compiler's choice of registers, denormals, NaN (nncull_sh4.sh).
A version with one mov behind its branch must differ.   usage (from ports/dreamcast): python3 tests/asm_c/nncull_sim.py [CASES]"""
import re,sys,numpy as np
f32=np.float32; np.seterr(all='ignore'); N=int(sys.argv[1]) if len(sys.argv)>1 else 20000
SRC=open('src/platform/dc_nncull.c').read()
def prog(src,name):
    b=src[src.index('NC_INLINE uint32_t '+name):]; b=b[b.index('__volatile__('):]; txt=''; P=[]; L={}
    for l in b.split('\n')[1:]:
        if l.strip().startswith(':'): break
        txt+=''.join(re.findall(r'"([^"]*)"',l))
    for l in txt.replace('\\n','\n').split('\n'):
        l=l.strip(); m=re.match(r'(\d):\s*(.*)',l)
        if m: L.setdefault(m[1],[]).append(len(P)); l=m[2]
        if l: P.append((l.split(None,1)[0],[x.strip() for x in (l.split(None,1)+[''])[1].split(',')]))
    return P,L
def run(pl,mem,R):
    P,L=pl; pc=0; T=0
    def val(x): return int(x[1:]) if x[0]=='#' else R[x]
    def step(op,a):
        nonlocal T
        if op=='fmov.s': p=a[0][1:-1]; R[a[1]]=mem[R[p]]; R[p]+=1
        elif op in('fmov','mov'): R[a[1]]=val(a[0])
        elif op=='fmul': R[a[1]]=f32(R[a[1]]*R[a[0]])
        elif op=='fadd': R[a[1]]=f32(R[a[1]]+R[a[0]])
        elif op=='fabs': R[a[0]]=f32(abs(R[a[0]]))
        elif op=='fneg': R[a[0]]=f32(-R[a[0]])
        elif op=='fcmp/gt': T=int(R[a[1]]>R[a[0]])
        elif op=='dt': R[a[0]]-=1; T=int(R[a[0]]==0)
        elif op=='tst': T=int((val(a[0])&R[a[1]])==0)
        elif op!='nop': raise SystemExit('unknown instruction '+op)
    while pc<len(P):
        op,a=P[pc]
        if op in('bt','bf','bt/s','bf/s','bra'):
            c=L[a[0][0]]; t=min(i for i in c if i>pc) if a[0][1]=='f' else max(i for i in c if i<=pc)
            taken=op=='bra' or (T==1)==(op[1]=='t'); slot=op=='bra' or '/' in op
            if slot: step(*P[pc+1])
            pc=t if taken else pc+1+slot
        else: step(op,a); pc+=1
    return R['%[v]']
def c_four(pl,x,y,z,n,r):
    v=0
    for i in range(4):
        d=f32(f32(z*pl[2*i+1])+f32((y if i<2 else x)*pl[2*i]))
        if not d<=r: return 2
        if not d<=n: v=1
    return v
def c_box4(pl,k,az,bz,cz,z,outer):
    v=0
    for j in range(4):
        q=k[4*(j>>1):]; A,B=pl[2*j],pl[2*j+1]; t=lambda e,h: abs(f32(f32(e*B)+f32(h*A)))
        r=f32(f32(t(az,q[0])+t(bz,q[1]))+t(cz,q[2])); d=f32(f32(z*B)+f32(q[3]*A))
        if not d<=r: return 2
        if not d<=-r:
            v=1
            if outer: return 1
    return v
def check(src):
    g=np.random.default_rng(5); F=prog(src,'nc_four'); B=prog(src,'nc_box4'); bad=[0,0]; seen={}
    for i in range(N):
        t=g.uniform(-1.5,1.5,4); s=np.array([1,-1,1,-1])/np.sqrt(1+t*t); pl=np.stack([s,abs(t*s)],1).ravel().astype(f32)
        x,y,z=f32(g.uniform(-60,60)),f32(g.uniform(-60,60)),f32(-g.uniform(0,100)); m=40 if i&1 else 4; r=f32(g.uniform(0,m)); w=int(g.integers(4))
        if i%8==0: r=abs(f32(f32(z*pl[2*w+1])+f32((y if w<2 else x)*pl[2*w])))   # a distance that is just the radius
        n=f32(-r); junk=int(g.integers(7)); outer=i>>1&1
        if i%5==0: r=n                                                          # the outer planes
        a=run(F,pl,{'%[p]':0,'%[x]':x,'%[y]':y,'%[z]':z,'%[n]':n,'%[r]':r,'%[v]':junk}); b=c_four(pl,x,y,z,n,r)
        if i%5==0: a,b=int(a>0),int(b>0)
        seen['four',b]=seen.get(('four',b),0)+1; bad[0]+=a!=b
        k=g.uniform(-m,m,8).astype(f32); k[3]=y; k[7]=x; az,bz,cz=(f32(e) for e in g.uniform(-m,m,3))
        a=run(B,np.concatenate([pl,k]),{'%[p]':0,'%[k]':8,'%[az]':az,'%[bz]':bz,'%[cz]':cz,'%[z]':z,'%[w]':outer,'%[v]':junk,'%[n]':junk}); b=c_box4(pl,k,az,bz,cz,z,outer)
        if outer: a,b=int(a>0),int(b>0)
        seen['box',outer,b]=seen.get(('box',outer,b),0)+1; bad[1]+=a!=b
    return bad,seen
bad,seen=check(SRC); print('nncull_sim:',N,'cases, different: sphere',bad[0],'box',bad[1],'| results seen',seen)
OLD=r'%[b]\n mov #2,%[v]\n bt 9f'; assert SRC.count(OLD)==1
wrong,_=check(SRC.replace(OLD,r'%[b]\n bt 9f\n mov #2,%[v]')); print('nncull_sim: control (mov behind its branch):',wrong[0],'different')
ok=bad==[0,0] and wrong[0]>0 and len(seen)==8 and min(seen.values())>=N//100
print('nncull_sim:','PASS' if ok else 'FAIL'); sys.exit(not ok)
