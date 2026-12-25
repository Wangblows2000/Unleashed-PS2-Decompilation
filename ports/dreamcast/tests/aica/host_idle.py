"""Host test: the SNDFI sound thread's two search loops (48 voices, 48 channels) as src/aica/tools/irx2c.py writes them with the idle
entries passed in small loops, against the loops without that (irx2c.py before 96bcf3260): 400,000 random states, equal = every
register, all memory and the order of stores and calls. SNDFI_GEN = sndfi_gen.c of each generator (module from the game, not in the tree):
    python3 src/aica/tools/irx2c.py SNDFI.IRX new.c sndfi; git show 96bcf3260^:ports/dreamcast/src/aica/tools/irx2c.py > old.py; python3 old.py SNDFI.IRX old.c sndfi
    python3 tests/aica/host_idle.py old.c new.c t.c && cc -O1 -w -Isrc/aica t.c -o t && ./t
Control: a new.c whose first small loop ends one entry early must differ (289,122 states)."""
import re,sys
def body(f):
    s=open(f).read(); i=s.index('L_0ab1c:'); j=s.index('    R1 = 0x10000u + B;\n    R2 = MW(R1 + 27660);',i); return s[i:j].replace('X_0aba8:;','')
R=['R%d'%i for i in range(1,32)]+['HI','LO','T']
o='''#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "iop_rt.h"
#undef MB
#undef MH
#undef MW
static u8 *m; static u8 ma[40000],mb[40000]; static u32 lg[2][4000],ln[2]; static int w;
#define BASE 0x100000u
#define MB(a) (*(m+((a)-BASE)))
#define MW(a) (*(u32*)(m+((a)-BASE)))
#define B 0u
#define G_130c0 (BASE)
#define G_130c8 (BASE+22784)
static void L(u32 a,u32 b){ if(ln[w]<3990){lg[w][ln[w]++]=a;lg[w][ln[w]++]=b;} }
static void SB(u32 a,u32 v){MB(a)=(u8)v;L(a,v);} static void SW(u32 a,u32 v){MW(a)=v;L(a,v);}
u32 IMP_libsd_6(u32 a,u32 b,u32 c,u32 d,u32 e){(void)b;(void)c;(void)d;(void)e;L(0x5d,a);return a*2654435761u>>31;}
static u32 F_03688(u32 a,u32 b,u32 c,u32 d,u32 e){(void)b;(void)c;(void)d;(void)e;L(0x3688,a);return 7;}
u32 iop_v1; void iop_trap(u32 a,u32 b){}
'''
for k,f in enumerate(sys.argv[1:3]):
    o+='static void f%d(u32*r){ u32 '%k+','.join('%s=r[%d]'%(x,i) for i,x in enumerate(R))+', R0=0;(void)R0;\n R4=0;R6=0;\n'+body(f)+('X_0aba8:;\n' if 'goto X_0aba8' in body(f) else '')+''.join('r[%d]=%s;'%(i,x) for i,x in enumerate(R))+'}\n'
o+='''int main(void){ u32 bad=0,idle=0; for(u32 t=0;t<400000;t++){ srand(t); u32 r0[40],r1[40]; int d=rand()%4;
 if(t%64==0) for(u32 i=0;i<sizeof ma;i++) ma[i]=(u8)(rand()%256);
 for(int i=0;i<48;i++){ ma[22784+8972+44*i]= rand()%(d*d*8+1)? 0: rand()&255; int a=rand()%(d*d*8+1)==0; ma[20380+48*i]= a? (u8)(rand()%5):255; ma[20420+48*i]= rand()%(d*d*8+1)?0:rand()&63; }
 if(d==0) for(int i=0;i<48;i++){ ma[20380+48*i]=(u8)(rand()%5); }
 if(t%7==0) for(int i=0;i<48;i++){ ma[22784+8972+44*i]=0; ma[20380+48*i]=255; ma[20420+48*i]=0; idle++; }
 memcpy(mb,ma,sizeof ma); for(int i=0;i<40;i++) r0[i]=r1[i]=rand(); ln[0]=ln[1]=0;
 m=ma;w=0;f0(r0); m=mb;w=1;f1(r1);
 if(memcmp(r0,r1,34*4)||memcmp(ma,mb,sizeof ma)||ln[0]!=ln[1]||memcmp(lg[0],lg[1],ln[0]*4)){ if(bad++<5){ printf("DIFF %u:",t); for(int i=0;i<34;i++) if(r0[i]!=r1[i]) printf(" r%d %x %x",i+1,r0[i],r1[i]); puts(""); } } }
 printf("400000 states (%u all idle): %u differ\\n",idle/48,bad); return !!bad; }
'''
open(sys.argv[3],'w').write(o)
