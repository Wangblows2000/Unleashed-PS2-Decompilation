# NOT FINISHED (README open 2), never run to its end: the functions of fpsel.txt from build/game/mips2c, natively compiled, and their tabf.h for emu.c -DFP
import re,os,glob,subprocess,concurrent.futures as cf
W=os.environ['EE_TREE']; G=W+'/build/game/mips2c'
masks={l.split()[0]:l.split() for l in open(W+'/build/game/argmask_eff.txt') if l.strip()}
size={}
os.makedirs('m_f',exist_ok=True); L=[]; skip={}
for n in open('fpsel.txt').read().split():
    if len(L)>=280: break
    p=f'{G}/func_{n}.cpp'
    if not os.path.exists(p): skip['no file']=skip.get('no file',0)+1; continue
    s=open(p).read(); i=s.rfind('extern "C" u32 func_'+n); r='u32'
    if i<0: i=s.rfind('extern "C" f32 func_'+n); r='f32'
    if i<0: i=s.rfind('extern "C" void func_'+n); r='void'
    b=s[i:]
    if i<0 or 'incoming stack args' in b or 'dc_vu0' in b or 'dc_hw_' in b or '_f_,' in b: skip['form']=skip.get('form',0)+1; continue
    if '_stk' in b.split('\n')[0]: skip['stk']=skip.get('stk',0)+1; continue
    m=re.search(r'0x([0-9A-F]{8}) \((\d+) b',open(f'{W}/build/game/bin2asm/asm/func_{n}.cpp').readline()); size[n]=int(m[2])
    b=re.sub(r'= \(s32\)(f\d+);',r'= FT(\1);',b); b=re.sub(r'u8 frame\[(\d+)\] __attribute__\(\(aligned\((\d+)\)\)\);',r'u8 *frame = h_frame(\1);',b)
    b=re.sub(r'\bstatic u8 __attribute__\(\(aligned\(16\)\)\) dummy;','static u8 dummy;',b)
    open(f'm_f/m_{n}.cpp','w').write(s[:i]+'extern "C" unsigned char *h_frame(unsigned);\nstatic s32 FT(f32 f){ if(f!=f)return (s32)0x80000000; if(f>=2147483648.0f)return 0x7FFFFFFF; if(f<=-2147483648.0f)return (s32)0x80000000; return (s32)f; }\n'+b); L.append((n,r))
print(len(L),'functions, skipped',skip,flush=True)
def one(x):
    n=x[0]
    if os.path.exists(f'm_f/{n}.o'): return n,''
    p=subprocess.run(f'nice -n 10 g++ -ffp-contract=off -O1 -w -fpermissive -fno-pie -fno-strict-aliasing -frounding-math -c -o m_f/{n}.o m_f/m_{n}.cpp',shell=True,capture_output=True,text=True); return n,p.stderr[:200] if p.returncode else ''
bad=set()
with cf.ThreadPoolExecutor(2) as ex:
    for n,e in ex.map(one,L):
        if e: bad.add(n); print(n,e)
L=[x for x in L if x[0] not in bad]; und=set(); have={'func_'+n for n,_ in L}
for q in subprocess.run('nm -u m_f/*.o',shell=True,capture_output=True,text=True).stdout.split('\n'):
    if ' U ' in q: und.add(q.split()[-1])
S=sorted(x for x in und-have if re.match(r'(asm_)?func_|sub_|loc_',x)); print('other undefined:',sorted(x for x in und-have if x not in S)[:40])
open('m_f/stubs.s','w').write('.text\n'+''.join(f'.globl {x}\n{x}:\n' for x in S)+' subq $8,%rsp\n call stub_call\n movl $0x3f800000,%ecx\n movd %ecx,%xmm0\n addq $8,%rsp\n ret\n')
k=lambda n:masks.get('func_'+n,['','8','8'])
t=['struct fn{u32 a;int n,fn;const char*name;void*f;int test;u32 size;int ret;};']+['extern void func_%s();'%n for n,_ in L]
t.append('static const struct fn FN[]={'+','.join('{0x%s,%s,%s,"%s",(void*)func_%s,1,%d,%d}'%(n,k(n)[1],k(n)[2],n,n,size[n],{'u32':1,'f32':2,'void':0}[r]) for n,r in L)+'};')
t.append('static const u32 RUN[]={'+','.join('0x'+n for n,_ in L)+'};\n#define NFN %d\n#define NRUN %d'%(len(L),len(L))); open('tabf.h','w').write('\n'.join(t))
