import os,re,sys,collections
SRC='/home/wobbles/Desktop/unleashedps2/repo/.claude/worktrees/ws-stab/src'
SZ={'u8':1,'s8':1,'char':1,'bool':1,'u16':2,'s16':2,'short':2,'u32':4,'s32':4,'int':4,'f32':4,'float':4,'long':4,'u64':8,'s64':8,'f64':8,'double':8,'unsigned':4}
DECL=re.compile(r'extern\s+(?:"C"\s+)?(?:const\s+|volatile\s+)*([\w\s\*:]+?)\s*\b(D_([0-9A-F]{8}))\s*(\[[^\]]*\])?\s*;')
t1=[];t2=[];nfiles=0;withD=0
for root,dirs,files in os.walk(SRC):
    top=os.path.relpath(root,SRC).split(os.sep)[0]
    if top in('asm','templates'): continue
    for fn in files:
        if not fn.endswith('.cpp'): continue
        p=os.path.join(root,fn); raw=open(p,errors='replace').read()
        if re.search(r'^(?:extern "C" )?asm ',raw,re.M): continue
        nfiles+=1
        # split family instances
        blocks=re.split(r'^#if FAMILY_INSTANCE == \d+',raw,flags=re.M) if 'FAMILY_INSTANCE' in raw else [raw]
        for bi,b in enumerate(blocks):
            decl={}
            for m in DECL.finditer(b):
                ty=m.group(1).strip(); name=m.group(2); arr=m.group(4)
                es=4 if '*' in ty else SZ.get(ty.split()[-1])
                decl[name]=(int(m.group(3),16),es,arr,ty)
            if len(decl)<2: continue
            withD+=1
            addrs=sorted((a,n) for n,(a,es,arr,ty) in decl.items())
            for n,(a,es,arr,ty) in decl.items():
                # constant index uses
                for m in re.finditer(re.escape(n)+r'\s*\[\s*(0x[0-9A-Fa-f]+|\d+)\s*\]',b):
                    if b[max(0,m.start()-40):m.start()].rstrip().endswith('extern') : continue
                    k=int(m.group(1),0)
                    if es is None: continue
                    lo=a+k*es
                    for a2,n2 in addrs:
                        if n2!=n and lo<=a2<lo+es or (n2!=n and a2<=lo<a2+4 and a2>a):
                            t1.append((os.path.relpath(p,SRC),bi,n,k,n2)); break
                # variable index / pointer arithmetic
                var=re.search(re.escape(n)+r'\s*\[\s*[A-Za-z_(]',b) or re.search(re.escape(n)+r'\s*\+\s*[A-Za-z_(]',b)
                if var:
                    near=[n2 for a2,n2 in addrs if a<a2<=a+0x100]
                    if near: t2.append((os.path.relpath(p,SRC),bi,n,near[:3]))
print(nfiles,'files;',withD,'blocks with >=2 D_ symbols')
print('T1 constant index of one symbol lands on another declared symbol:',len(t1),'in',len({(x[0],x[1]) for x in t1}),'blocks')
for x in t1[:25]: print('  ',x)
print('T2 variable index with another symbol within 0x100 above:',len(t2),'in',len({(x[0],x[1]) for x in t2}),'blocks')
for x in t2[:25]: print('  ',x)
