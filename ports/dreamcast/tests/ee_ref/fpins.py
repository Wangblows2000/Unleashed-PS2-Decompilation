import sys,os,re,pickle
R=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[R,os.environ['EE_TREE']+'/tools']
import bin2asm as B, mips2c as M
ff,words=pickle.load(open('fp.pkl','rb')); out=[];skip={}
for w,x in sorted(words.items()):
    l=[y for y in B.asm_text(x,4).splitlines() if y.startswith('    ')]
    if (w>>21&31)==8 or not l: skip['bc1']=skip.get('bc1',0)+1; continue
    l=l[0].split(None,1); ops=[o.strip() for o in l[1].split(',')]
    if l[0] in('mtc1','mfc1'): skip[l[0]]=skip.get(l[0],0)+1; continue
    out.append((w,x,' '.join(l),M.simple_raw(l[0],ops)))
print(len(words),'words,',len(out),'tested, skipped',skip,file=sys.stderr)
print('#include "emu.h"\nstatic f32 '+','.join('f%d'%i for i in range(32))+',acc; static int fcc; static f32*L[]={'+','.join('&f%d'%i for i in range(32))+'};')
print('''static int32_t FT(f32 f){ if(f!=f)return (s32)0x80000000; if(f>=2147483648.0f)return 0x7FFFFFFF; if(f<=-2147483648.0f)return (s32)0x80000000; return (s32)f; }
static f32 dc_ee_f(u32 u){return wf(u);} static u32 dc_ee_u(f32 f){return fw(f);}
static f32 dc_ee_sat(f32 q){u32 u=fw(q);return (u&0x7F800000u)==0x7F800000u?wf((u&0x80000000u)|0x7F7FFFFFu):q;}
static f32 dc_ee_divf(f32 a,f32 b){u32 ub=fw(b); if(!(ub&0x7F800000u))return wf(((fw(a)^ub)&0x80000000u)|0x7F7FFFFFu); return dc_ee_sat(a/b);}
static f32 dc_ee_rsqrtf(f32 a,f32 b){ if(!(fw(b)&0x7F800000u))return wf((fw(a)&0x80000000u)|0x7F7FFFFFu); return dc_ee_sat(a/sqrtf(fabsf(b)));}''')
for k,(w,x,t,c) in enumerate(out): print('static void t%d(void){ %s }'%(k,c.replace('(s32)f','FT(f',1).replace('; memcpy','); memcpy',1) if t.startswith('cvt.w') else c))
print('static struct{u32 w,a;const char*t;void(*f)(void);}T[]={'+',\n'.join('{0x%08Xu,0x%X,"%s",t%d}'%(w,x,t,k) for k,(w,x,t,c) in enumerate(out))+'};')
print(open(R+'/fpins_main.c').read())
