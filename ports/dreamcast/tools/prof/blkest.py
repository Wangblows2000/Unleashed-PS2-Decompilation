#!/usr/bin/env python3
"""Instruction-cache misses if the blocks of each function lay by how many of its calls run them (tools/gccplugin/blkpack.cc), from one trace, no build.

usage: blkest.py ELF TRACE.trc          sh-elf tools in PATH, ~1 minute; the figures of docs/SH4_PERF.md "Size of the native code"
Rows: as traced; blocks that never ran behind; blocks under .02 / .1 / .25 / .5 of the calls behind; several steps. Every function that starts 4 times
or more keeps its place and gets its blocks in the new order. Not counted: literal pools, longer branches, a new function order."""
import sys,bisect,collections,subprocess,numpy as np
elf,trc=sys.argv[1:3]; per='dc_nnmesh_run'
S=[]
for l in subprocess.run(['sh-elf-nm','-S',elf],capture_output=True,text=True).stdout.splitlines():
    p=l.split()
    if len(p)==4 and p[2] in 'tTwW': S.append((int(p[0],16),int(p[1],16),p[3].lstrip('_')))
S.sort(); A=[s[0] for s in S]
t=np.fromfile(trc,np.uint32); t=t[:len(t)&~1].reshape(-1,2).tolist()
uniq=collections.Counter(map(tuple,t))
def fn(pc):
    i=bisect.bisect_right(A,pc)-1
    return i if i>=0 and pc<A[i]+S[i][1] else -1
start=next(a for a,z,n in S if n.split('.')[0]==per)
# leaders
lead=collections.defaultdict(set)
for (a,n) in uniq:
    e=a+n
    f=fn(a)
    if f>=0: lead[f].add(a); 
    g=fn(e-2)
    if g>=0: lead[g].add(e)
bl={f:sorted(x|{A[f],A[f]+S[f][1]}) for f,x in lead.items()}
fof={a:fn(a) for a,_ in uniq}
split={}
for (a,n) in uniq:
    f=fof[a]
    if f<0: split[a,n]=[(a,n,-1,0)]; continue
    b=bl[f]; o=[]; x=a
    while x<a+n:
        i=bisect.bisect_right(b,x)-1; y=min(a+n,b[i+1] if i+1<len(b) else a+n); y=max(y,x+2); o.append((x,y-x,f,b[i])); x=y
    split[a,n]=o
inv=collections.Counter(); last={}; cnt=collections.Counter(); mset=collections.defaultdict(set); m=0
for a,n in t:
    if a==start: m+=1
    f=fof[a]
    if f>=0:
        if a==A[f]: inv[f]+=1
        if m: mset[f].add(m)
    for x,k,g,b in split[a,n]:
        if last.get((g,b))!=inv[g]: last[g,b]=inv[g]; cnt[g,b]+=1
hot={f for f in inv if inv[f]>=4}
def layout(th):
    mp={}
    for f in hot:
        b=bl[f]; c=[(cnt.get((f,b[i]),0)/max(1,inv[f]),b[i],b[i+1]-b[i]) for i in range(len(b)-1)]
        cl=lambda s:next(k for k,x in enumerate(th) if s>=x) if s>=th[-1] else len(th)
        o=sorted(range(len(c)),key=lambda i:(cl(c[i][0]) if i else 0,i)); at=A[f]
        for i in o: mp[c[i][1]]=at; at+=c[i][2]
    return mp
def replay(mp):
    tag=[-1]*256; mi=0; mh=0; use=set(); ln=0; m=0
    # per split piece moved
    mv={}
    for k,o in split.items():
        L=[]
        for x,z,f,b in o:
            y=mp[b]+x-b if f in hot and b in mp else x
            for l in range(y>>5,((y+z-1)>>5)+1):
                if not L or L[-1][0]!=l: L.append((l,f in hot))
        mv[k]=L
    for a,n in t:
        if a==start: ln+=len(use); use=set(); m+=1
        for l,h in mv[a,n]:
            if h: use.add(l)
            i=l&255
            if tag[i]!=l: tag[i]=l; mi+=1; mh+=h
    return ln/m,mi,mh
print(len(hot),'functions',m,'meshes')
for nm,th in (('as built',None),('never',(1e-9,)),('.02',(.02,1e-9)),('.1',(.1,1e-9)),('.25',(.25,1e-9)),('.5',(.5,1e-9)),('.5/.1',(.5,.1,1e-9)),('.8/.4/.1',(.8,.4,.1,1e-9))):
    l,mi,mh=replay({} if th is None else layout(th)); print('%-9s lines/mesh %.1f  misses %d (hot %d)  ms/upd at 3 upd %.2f'%(nm,l,mi,mh,mi*18.7/200e3/3))
