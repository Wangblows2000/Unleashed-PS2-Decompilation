# calls.py [CHECKED...] -- [CALLEES...]: any function against its words, its calls (target, order, register arguments) included.
# CHECKED are compared, CALLEES run for real on both sides, every other callee is a stub that returns v0 (pointer, 0, 1) AND f0.
# A function with a native src/game/asm_c/*_ADDR.cpp is tested as that native (TRANS=1: as the translation).
# Env: EE_TREE, EE_ELF, MIPS2C (another mips2c.py), MASKS (argmask_eff.txt), KEEP=1 (reuse the objects in the current directory)
import sys,os,re,subprocess,glob
H=os.path.dirname(os.path.abspath(__file__)); W=os.environ['EE_TREE']; mc=os.environ.get('MIPS2C',W+'/tools/mips2c.py'); MASK=os.environ.get('MASKS',W+'/build/game/argmask_eff.txt'); D=os.getcwd(); r=sys.argv[1:]; k=r.index('--') if '--' in r else len(r)
aff=[int(x,16) for x in r[:k]]; cal=[int(x,16) for x in r[k+1:]]
sys.path[:0]=[W+'/tools']
import bin2asm as B, bisect
w=B.word; masks={l.split()[0]:l.split() for l in open(MASK) if l.strip()}
st=sorted(int(n[5:],16) for n in masks if re.fullmatch('func_[0-9A-F]{8}',n)); size=lambda a:st[bisect.bisect_right(st,a)]-a
FR=set(re.findall(r'(?<![0-9A-F])[0-9A-F]{8}(?![0-9A-F])',open(W+'/src/game/fret.txt').read()))
run=sorted(set(aff+cal)); stubs=set(); ob=[]
for a in run:
    n='%08X'%a
    if os.environ.get('KEEP') and os.path.exists(f'{D}/{n}.o'):
        ob.append(n); continue
    nat=[] if os.environ.get('TRANS') else glob.glob(W+'/src/game/asm_c/*_'+n+'.cpp')
    if nat:   # locals whose address is handed on must lie below 4 GB
        s=re.sub(r'(?m)^( +)struct \{(.*)\} w __attr',r'\1static struct {\2} w __attr',open(nat[0]).read()); open(f'{D}/m_{n}.cpp','w').write(s); print(n,'native',os.path.basename(nat[0]))
        p=subprocess.run(f'nice g++ -ffp-contract=off -O1 -w -fno-pie -fno-strict-aliasing -frounding-math -I{W}/src/game/asm_c -c -o {D}/{n}.o {D}/m_{n}.cpp',shell=True,capture_output=True,text=True)
        if p.returncode: print(n,p.stderr[:900]); sys.exit(1)
    f='f32' if n in FR or n in os.environ.get('F32','').split() else 'void'
    if nat: ob.append(n)
    if nat: stubs|={t for x in range(a,a+size(a),4) if w(x)>>26 in(2,3) for t in [(w(x)&0x3FFFFFF)<<2] if not a<=t<a+size(a) and t not in run}; continue
    open(f'{D}/a_{n}.cpp','w').write(B.asm_text(a,size(a)).replace('asm void func_'+n,'asm '+f+' func_'+n))
    p=subprocess.run([sys.executable,mc,f'{D}/a_{n}.cpp',f'{D}/m_{n}.cpp'],env=dict(os.environ,MIPS2C_TRACE='0',MIPS2C_MASKS=MASK),capture_output=True,text=True)
    if p.returncode: print(n,'mips2c',p.stderr[-300:]); sys.exit(1)
    s=open(f'{D}/m_{n}.cpp').read()
    s=re.sub(r'u8 frame\[(\d+)\] __attribute__\(\(aligned\((\d+)\)\)\);',r'u8 *frame = h_frame2(\1,%s);'%re.search(r'\(frame \+ (\d+)\)',s)[1],'extern "C" unsigned char *h_frame2(unsigned,unsigned);\nstatic inline int ftrc_(float f){return f>=2147483648.0f?0x7FFFFFFF:f<=-2147483648.0f?(int)0x80000000:(int)f;}\n'+re.sub(r's32 t = \(s32\)(\w+);',r's32 t = ftrc_(\1);',s)); open(f'{D}/m_{n}.cpp','w').write(s)
    p=subprocess.run(f'nice g++ -ffp-contract=off -O1 -w -fno-pie -fno-strict-aliasing -frounding-math -c -o {D}/{n}.o {D}/m_{n}.cpp',shell=True,capture_output=True,text=True)
    if p.returncode: print(n,p.stderr[:500]); sys.exit(1)
    ob.append(n)
    for x in range(a,a+size(a),4):
        if w(x)>>26 in(2,3):
            t=(w(x)&0x3FFFFFF)<<2
            if not a<=t<a+size(a) and t not in run: stubs.add(t)
und=subprocess.run('nm -u '+' '.join(f'{D}/{n}.o' for n in ob),shell=True,capture_output=True,text=True).stdout
names=sorted({x for x in re.findall(r'U (\w+)',und) if (x.startswith('func_') and x[5:] not in ob)})
other=sorted({x for x in re.findall(r'U (\w+)',und) if not x.startswith('func_')})
t=['struct fn{u32 a;int n,fn;const char*name;void*f;int test;u32 size;int ret;};']+['extern void func_%08X();'%a for a in run]
def ar(a,i):
    m=masks.get('func_%08X'%a); return m[i] if m else '8'
t.append('static const struct fn FN[]={'+','.join('{0x%X,%s,%s,"%08X",(void*)func_%08X,%d,%d,%d}'%(a,min(int(ar(a,1)),8),min(int(ar(a,2)),8),a,a,a in aff,size(a),2 if '%08X'%a in FR else 0) for a in run)+'};')
t.append('static const u32 RUN[]={'+','.join('0x%X'%a for a in run)+'};\n#define NFN %d\n#define NRUN %d'%(len(run),len(run))); open(f'{D}/tabf.h','w').write('\n'.join(t))
open(f'{D}/stubs.c','w').write('typedef struct{unsigned long long v;float f;}SR; extern SR stub_call(void);\n'+'extern SR stub_x(unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,float,float,float);\n'+'\n'.join('SR %s(unsigned a,unsigned b,unsigned c,unsigned d,unsigned e,unsigned f,float x,float y,float z){return stub_x(0x%s,%s,%s,a,b,c,d,x,y,z);}'%(n,n[5:],ar(int(n[5:],16),1),ar(int(n[5:],16),2)) for n in names if n!='func_00167170')+'\nextern SR stub_167170(unsigned,unsigned,unsigned); SR func_00167170(unsigned a,unsigned b,unsigned c){return stub_167170(a,b,c);}\n')
print('other undefined:',' '.join(other))
C='-O1 -w -frounding-math -ffp-contract=off -fno-strict-aliasing -fno-pie -I'+H+' -I'+D
p=subprocess.run(f'cd {D} && gcc -DFP {C} -c -o emu.o {H}/emu.c && gcc -w -O1 -fno-pie -c -o st.o stubs.c && g++ -no-pie -Wl,-Ttext-segment=0x58000000 -o t emu.o st.o '+' '.join(n+'.o' for n in ob)+' -lm',shell=True,capture_output=True,text=True); print(p.stderr[-800:]); sys.exit(p.returncode)
