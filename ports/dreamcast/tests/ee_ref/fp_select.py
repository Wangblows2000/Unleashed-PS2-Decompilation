# NOT FINISHED (README open 2), no test in run.sh: functions worth a run for their FPU compares, from fpscan.py's fp.pkl -> fpsel.txt
import sys,pickle,struct,re,os; sys.path[:0]=[os.path.dirname(os.path.abspath(__file__))]
import r59
b=open(os.environ['EE_ELF'],'rb').read(); w=lambda a:struct.unpack_from('<I',b,0x200+a-0xD0000)[0]
ff,_=pickle.load(open('fp.pkl','rb')); sel=[]; slot=[]; c255=[]
for a,n in ff:
    I=[r59.d(w(x),x) or ('?',[]) for x in range(a,a+n,4)]; m=[i[0] for i in I]; W=[w(x) for x in range(a,a+n,4)]
    s=[a+4*i for i in range(1,len(m)) if m[i-1][0]=='b' and m[i-1]!='break' and (m[i][:2]=='c.' or m[i] in('adda.s','mula.s','suba.s','madda.s'))]
    if s: slot+=s
    lui={}
    for i,v in enumerate(W):
        op=v>>26; rs,rt=v>>21&31,v>>16&31; im=((v&0xFFFF)^0x8000)-0x8000
        if op==15: lui[rt]=(v&0xFFFF)<<16
        elif op==9 and rs in lui: lui[rt]=lui[rs]+im
        elif op==49:
            base=lui.get(rs) if rs!=28 else 0x877F70
            if base is not None:
                t=base+im
                if 0xD0000<=t<0xD0000+len(b)-0x204 and t%4==0 and (w(t)>>23&255)==255: c255.append((hex(a+4*i),hex(t),hex(w(t)),hex(a)))
        elif op in(8,10,11,12,13,14,24,25,32,33,35,36,37,39,55): lui.pop(rt,None)
        elif op==0 and v: lui.pop(v>>11&31,None)
    cop2=any(x>>26 in(18,54,62) for x in W); ncalls=sum(x>>26==3 or (x>>26==0 and x&63==9) for x in W)
    if cop2 or n>1600: continue
    sc=(4*bool(s)+3*('cvt.w.s' in m)+2*('bc1tl' in m or 'bc1fl' in m)+('c.eq.s' in m)+('msub.s' in m)+any(x[:3]=='bc1' for x in m))
    if sc: sel.append((-sc,ncalls,n,a))
print('compare or ACC write in a branch delay slot:',len(slot),[hex(x) for x in slot[:10]]); print('exponent 255 constants loaded:',len(c255),c255[:12])
sel.sort(); print(len(sel),'candidates'); open('fpsel.txt','w').write('\n'.join('%08X'%x[3] for x in sel))
