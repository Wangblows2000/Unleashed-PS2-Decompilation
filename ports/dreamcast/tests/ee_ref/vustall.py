import os
# every MAC / clip flag reader of the VU programs: the operation whose flags it sees, with and without the VF stalls of the real pipeline
import json,sys
sys.path[:0]=[os.path.dirname(os.path.abspath(__file__))]
import dec
def info(lo,up):
    u=up&0x1FFFFFF; d=[i for i in range(4) if u>>(24-i)&1]; ft,fs,fd,fu=u>>16&31,u>>11&31,u>>6&31,u&63; ix=fd<<2|(u&3)
    rd=[];wr=[];mac=False;clip=False
    nop=fu>=60 and ix==47
    if not nop:
        if fu<60:
            rd=[(fs,l) for l in d]
            if fu<28: rd.append((ft,fu&3))
            elif fu>=40: rd+=[(ft,l) for l in d]
            if fu==46: rd=[(fs,l) for l in(0,1,2)]+[(ft,l) for l in(0,1,2)]
            wr=[(fd,l) for l in d]; mac=not(fu>>2 in(4,5) or fu in(29,31,43,47))
        else:
            if ix==31: rd=[(fs,0),(fs,1),(fs,2),(ft,3)]; clip=True
            elif 16<=ix<24 or ix==29: rd=[(fs,l) for l in d]; wr=[(ft,l) for l in d]
            else:
                rd=[(fs,l) for l in d]; mac=True
                if ix<16 or 24<=ix<28: rd.append((ft,ix&3))
                elif ix>=40: rd+=[(ft,l) for l in d]
                if ix==46: rd=[(fs,l) for l in(0,1,2)]+[(ft,l) for l in(0,1,2)]
    rdr=None
    if not up>>31:
        op=lo>>25; ld=[i for i in range(4) if lo>>(24-i)&1]; lt,ls=lo>>16&31,lo>>11&31; f=lo&63; ln=(lo>>6&31)<<2|(lo&3)
        if op==0x40 and f>=60:
            if ln==48: rd+=[(ls,l) for l in ld]; wr+=[(lt,l) for l in ld]
            elif ln==49: rd+=[(ls,(l+1)&3) for l in ld]; wr+=[(lt,l) for l in ld]
            elif ln in(52,54): wr+=[(lt,l) for l in ld]
            elif ln in(53,55): rd+=[(ls,l) for l in ld]
            elif ln in(56,58): rd+=[(ls,lo>>21&3),(lt,lo>>23&3)]
            elif ln==57: rd+=[(lt,lo>>23&3)]
            elif ln==60: rd+=[(ls,lo>>21&3)]
            elif ln in(61,64,65,100): wr+=[(lt,l) for l in ld]
        elif op==0: wr+=[(lt,l) for l in ld]
        elif op==1: rd+=[(ls,l) for l in ld]
        elif op in(0x18,0x1a,0x1b): rdr='mac'
        elif op in(0x10,0x12,0x13,0x1c): rdr='clip'
        elif op in(0x14,0x16,0x17): rdr='status'
    return [x for x in rd if x[0]],[x for x in wr if x[0]],mac,clip,rdr
def scan(W,name):
    I=[info(W[2*i],W[2*i+1]) for i in range(len(W)//2)]; out=[]; nr=0
    for r,x in enumerate(I):
        if not x[4]: continue
        nr+=1; s=max(0,r-14); t=0; rdy={}; T={}
        for i in range(s,r+1):
            t+=1
            for k in I[i][0]: t=max(t,rdy.get(k,0))
            for k in I[i][1]: rdy[k]=t+4
            T[i]=t
        sel=2 if x[4]!='clip' else 3
        a=[i for i in range(s,r) if I[i][sel]]
        real=[i for i in a if T[i]+4<=T[r]]; flat=[i for i in a if i+4<=r]
        if (real or [None])[-1]!=(flat or [None])[-1]: out.append((name,r,x[4],'real',(real or [None])[-1],'translated',(flat or [None])[-1]))
    return nr,out
if __name__=='__main__':
    for p in sys.argv[1:]:
        J=json.load(open(p)); n=0; o=[]
        for c in J['chunks']:
            a,b=scan(c['words'],c['id']); n+=a; o+=b
        print(p.split('/')[-2],len(J['chunks']),'chunks',n,'flag readers',len(o),'differ in a straight line;',len({x[0] for x in o}),'programs')
        for x in o[:14]: print(x)
