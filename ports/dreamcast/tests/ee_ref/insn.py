# every distinct COP2 word of all sourceless functions: mips2c's C for bin2asm's text against cop2() of emu.h
import sys,os,re,glob,struct
R=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[R,os.environ['EE_TREE']+'/tools']
import bin2asm as B, mips2c as M
words={}
for f in glob.glob(os.environ['EE_TREE']+'/build/game/bin2asm/asm/func_*.cpp'):
    m=re.search(r'0x([0-9A-F]{8}) \((\d+) b',open(f).readline()); a,n=int(m[1],16),int(m[2])
    for x in range(a,a+n,4):
        w=B.word(x)
        if w>>26==0x12: words.setdefault(w,x)
out=[]; skip=[]
for w,x in sorted(words.items()):
    l=[y for y in B.asm_text(x,4).splitlines() if y.startswith('    ')][0].split(None,1)
    ops=[o.strip() for o in l[1].split(',')] if len(l)>1 else []
    if l[0]=='vcallms' or l[0].startswith('cfc2') or l[0].startswith('ctc2'): skip.append(l[0]); continue
    c=M.simple_raw(l[0],ops)
    out.append((w,x,' '.join(l),c))
print(len(words),'distinct words,',len(out),'tested, skipped',len(skip),file=sys.stderr)
G='zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'.split()
print('#include "emu.h"\nf32 dc_vu0_vf[32][4],dc_vu0_acc[4],dc_vu0_q,dc_vu0_i,dc_vu0_sink[4]; u32 dc_vu0_vi[32]; u64 '+','.join('r_%s,q_%s'%(g,g) for g in G)+';')
print('static f32 dc_ee_divf(f32 a,f32 b){return vudiv(a,b);} static f32 dc_ee_rsqrtf(f32 a,f32 b){return vursq(a,b);}\n#define zero 0')
for k,(w,x,t,c) in enumerate(out): print('static void t%d(void){ %s }'%(k,re.sub(r'\bzero\b','0',re.sub(r'\(\(u64\)0\) = ','r_zero = ',c))))
print('static struct{u32 w,a;const char*t;void(*f)(void);}T[]={'+',\n'.join('{0x%08Xu,0x%X,"%s",t%d}'%(w,x,t,k) for k,(w,x,t,c) in enumerate(out))+'};')
print('static u64*L[32]={'+','.join('&r_'+g for g in G)+'};static u64*H[32]={'+','.join('&q_'+g for g in G)+'};')
print(open(R+'/insn_main.c').read())
