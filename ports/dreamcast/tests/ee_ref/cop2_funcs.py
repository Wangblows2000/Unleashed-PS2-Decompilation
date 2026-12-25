import sys,os,re,subprocess,struct,glob
R=os.path.dirname(os.path.abspath(__file__)); D=os.path.abspath('m')
W=os.environ['EE_TREE']
sys.path[:0]=[R,W+'/tools']; import bin2asm as B, r59
MASK=W+'/build/game/argmask_eff.txt'; masks={l.split()[0]:l.split() for l in open(MASK) if l.strip()}
FR=set(re.findall(r'\b[0-9A-F]{8}\b',open(W+'/src/game/fret.txt').read()))
aff=open(R+'/cop2_funcs.txt').read().split()
ext={}
for f in glob.glob(W+'/build/game/bin2asm/asm/*.cpp'):
    m=re.search(r'0x([0-9A-F]{8}) \((\d+) b',open(f).readline()); ext[int(m[1],16)]=int(m[2])
def calls(a):
    s=set()
    for x in range(a,a+ext[a],4):
        w=B.word(x)
        if w>>26 in(2,3): 
            t=(w&0x3FFFFFF)<<2
            if not a<=t<a+ext[a]: s.add(t)
    return s
aff+=['0054D210','0059B4A0','00630DD0']
run=set(int(x,16) for x in aff); cop={0x5469F0,0x5AAAA8,0x5ACD10,0x5ACE28,0x5ACEC8,0x5AD3A0,0x5AD428,0x5AD480,0x5AE878,0x5AF1C0,0x5AF2A8,0x5AF990,0x5B0480,0x54C690,0x5AEA50,0x630FE0}
todo=set(run)
while todo:
    a=todo.pop()
    for t in calls(a):
        if t in run or t not in ext or t==0x62F5E0: continue
        leaf=not calls(t) and ext[t]<=1024 and not any(B.word(x)&0xFC00003F==0xC for x in range(t,t+ext[t],4))
        if t in cop or leaf: run.add(t); todo.add(t)
os.makedirs(D,exist_ok=True); rows=[]; stubs=set()
import concurrent.futures as cf
def one(a):
    n='%08X'%a
    if os.path.exists(f'{D}/{n}.o'): return a,''
    open(f'{D}/a_{n}.cpp','w').write(B.asm_text(a,ext[a]).replace('asm void func_'+n,'asm '+('f32' if n in FR else 'void')+' func_'+n))
    e=dict(os.environ,MIPS2C_TRACE='0',MIPS2C_MASKS=MASK)
    p=subprocess.run([sys.executable,W+'/tools/mips2c.py',f'{D}/a_{n}.cpp',f'{D}/m_{n}.cpp'],env=e,capture_output=True,text=True)
    if p.returncode or not os.path.exists(f'{D}/m_{n}.cpp'): return a,'mips2c: '+p.stderr[-200:]
    s=open(f'{D}/m_{n}.cpp').read()
    s=re.sub(r'u8 frame\[(\d+)\] __attribute__\(\(aligned\((\d+)\)\)\);',r'u8 *frame = h_frame(\1);','extern "C" unsigned char *h_frame(unsigned);\n'+s)
    open(f'{D}/m_{n}.cpp','w').write(s)
    p=subprocess.run(f'nice -n 10 g++ -ffp-contract=off -O1 -w -fno-pie -fno-strict-aliasing -frounding-math -I{D} -c -o {D}/{n}.o {D}/m_{n}.cpp',shell=True,capture_output=True,text=True)
    return a,p.stderr[:300]
open(f'{D}/common.h','w').write('typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;')
with cf.ThreadPoolExecutor(2) as ex:
    for a,e in ex.map(one,sorted(run)):
        if e: print('%08X'%a,e)
for a in sorted(run): stubs|=calls(a)-run
t=['struct fn{u32 a;int n,fn;const char*name;void*f;int test;u32 size;};']
t+=['extern void func_%08X();'%a for a in sorted(run)]
t.append('static const struct fn FN[]={'+','.join('{0x%X,%s,%s,"%08X",(void*)func_%08X,%d,%d}'%(a,masks['func_%08X'%a][1],masks['func_%08X'%a][2],a,a,'%08X'%a in aff,ext[a]) for a in sorted(run))+'};')
t.append('static const u32 RUN[]={'+','.join('0x%X'%a for a in sorted(run))+'};\n#define NFN %d\n#define NRUN %d'%(len(run),len(run)))
open('tab.h','w').write('\n'.join(t))
open(f'{D}/stubs.c','w').write('extern unsigned stub_call(void);\n'+'\n'.join('unsigned func_%08X(void){return stub_call();}'%a for a in sorted(stubs) if a!=0x62F5E0))
print(len(run),'run for real;',len(stubs),'stubs:',' '.join('%X'%a for a in sorted(stubs) if a!=0x62F5E0))
