# static facts on the FPU words of all sourceless functions (own decoder)
import sys,re,glob,struct,collections,pickle,os; sys.path[:0]=[os.path.dirname(os.path.abspath(__file__))]
import r59
W=os.environ['EE_TREE']
b=open(os.environ['EE_ELF'],'rb').read(); w=lambda a:struct.unpack_from('<I',b,0x200+a-0xD0000)[0]
F=[]
for f in glob.glob(W+'/build/game/bin2asm/asm/func_*.cpp'):
    m=re.search(r'0x([0-9A-F]{8}) \((\d+) b',open(f).readline()); F.append((int(m[1],16),int(m[2])))
F.sort(); c=collections.Counter(); words={}; ff=[]; bcbad=[]; accbad=[]; big=[]
ACCW=('adda.s','suba.s','mula.s'); ACCR=('madd.s','msub.s','madda.s','msuba.s')
def flow(a,n,I,gen,use):   # is `use` reachable from the entry, or from a call, with no `gen` between
    todo=[(a,'entry')]; seen=set(); hit=set()
    while todo:
        x,src=todo.pop()
        while a<=x<a+n:
            if (x,src) in seen: break
            seen.add((x,src)); m,o=I[x]
            def one(y,src):
                m=I[y][0]
                if use(m) and src!='ok': hit.add((y,src))
                return 'ok' if gen(m) else src
            src=one(x,src)
            if m in('jr','j','jal','jalr') or (m[0]=='b' and m!='break'):
                lk=m[-1]=='l' and m not in('jal',); s2=src
                if x+4<a+n: s2=one(x+4,src)
                if m in('jal','jalr'): x+=8; src='call' if s2!='entry' or 1 else s2; continue
                if m=='jr': break
                t=int(o[-1][1:] if o[-1][0]=='L' else o[-1],16); todo.append((t,s2))
                if m=='j' or (m=='beq' and o[0]==o[1]): break
                x+=8; src=src if lk else s2; continue
            x+=4
    return hit
for a,n in F:
    I={}; fp=False
    for x in range(a,a+n,4):
        v=w(x); d=r59.d(v,x) or ('?',[]); I[x]=(d[0],d[1])
        if v>>26==17: c[d[0]]+=1; words.setdefault(v,x); fp|=d[0] not in('mtc1','mfc1','mov.s')
    if fp: ff.append((a,n))
    if any(m[:3]=='bc1' for m,_ in I.values()):
        h=flow(a,n,I,lambda m:m[:2]=='c.',lambda m:m[:3]=='bc1')
        if h: bcbad.append((a,sorted(h)))
    if any(m in ACCR for m,_ in I.values()):
        h=flow(a,n,I,lambda m:m in ACCW,lambda m:m in ACCR)
        if h: accbad.append((a,sorted(h)))
    lui={}
    for x in range(a,a+n,4):
        m,o=I[x]
        if m=='lui': lui[o[0]]=o[1]<<16
        elif m=='ori' and o[1] in lui: lui[o[0]]=lui[o[1]]|o[2]
        elif m=='mtc1':
            v=lui.get(o[0])
            if v is not None and (v&0x7F800000)==0x7F800000: big.append((hex(x),hex(v),hex(a)))
        elif o and isinstance(o[0],str) and m[0] not in 'sbj': lui.pop(o[0],None)
print(len(F),'functions,',len(ff),'with FPU arithmetic'); print(dict(c.most_common()))
print('branch on a compare from the caller or across a call:',len(bcbad),[(hex(a),[(hex(x),s) for x,s in h][:3]) for a,h in bcbad][:12])
print('ACC read without a write in the function / across a call:',len(accbad),[(hex(a),[(hex(x),s) for x,s in h][:3]) for a,h in accbad][:12])
print('constants with exponent 255 moved to the FPU:',len(big),collections.Counter(v for _,v,_ in big),big[:20])
pickle.dump((ff,words),open('fp.pkl','wb')); print(len(words),'distinct FPU words')
