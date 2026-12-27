"""world_gen.py: emu.c's interpreter for the game's own memory, all functions run for real, writes journalled -> world_emu.c (+ world.c)"""
import os, re
H = os.path.dirname(os.path.abspath(__file__)); s = open(H + '/emu.c').read()
s = s[:s.index('static void begin(')]          # the random calls and the translation's side: not here
def r(a, b):
    global s
    assert a in s, a
    s = s.replace(a, b)
def line(a, b):
    global s
    i = s.index(a); s = s[:i] + b + s[s.index('\n', i):]
r('#include "tab.h"', 'struct fn{u32 a;int n,fn;const char*name;void*f;int test;u32 size;};\nstatic u8 MISS[0x2000];')
r('static int ok(u32 a){return (a>=LO&&a<imgend+0xF0000)||(a>=ARENA&&a<HI);}',   # the game's memory, the host's own (statics, stack), the scratchpad
  'static int ok(u32 a){return (a>=LO&&a<HI&&!MISS[a>>12])||(a>=0x58000000&&a<0x60000000)||(a>=0x70000000&&a<0x70004000);}')
r('if(++nins>400000)', 'if(++nins>400000000L)')
line('static u32 ea(', 'static u32 ea(u32 w,int n){ int b=w>>21&31; u32 a=(u32)S.r[b].d[0]+(s32)(int16_t)w; if(n==16)a&=~15u; if(a>>29==1)a&=0x1FFFFFFF; if(!ok(a)||((a&(n-1))&&n<16)){whya=pc;whyb=a;F(ok(a)?"unaligned":"bad address");} return a; }')
line('static void touch(', 'static void touch(u32 a,int k){}')
line('static int isrun(', 'static int isrun(u32 t){ return 1; }')
r('if(tg>=LO&&tg<imgend&&tg-a<0x4000)', 'if(tg>=a&&tg<fend(a))')
r('if(tg>=a&&tg<a+0x4000&&!isrun(tg))', 'if(tg>=a&&tg<fend(a))')
r('static void step(u32 w); static void run(u32 a);', '''static void step(u32 w); static void run(u32 a);
/* the function's end: the last jr ra no branch jumps over */
static u32 fend(u32 a){ static u32 c[65536],e[65536]; const u32 h=(a>>2)&65535; if(c[h]==a)return e[h];
  for(u32 x=a,far=a;;x+=4){ const u32 v=cw(x),o=v>>26; if((o>=4&&o<=7)||(o>=20&&o<=23)||(o==1&&(v>>16&31)<4)||(o==17&&(v>>21&31)==8)){ const u32 t=x+4+4*(s32)(int16_t)v; if(t>far)far=t; }
    if(v==0x03E00008&&x+8>far){ c[h]=a; return e[h]=x+8; } if(x-a>0x8000)F("no end"); } }''')
r('static void callto(u32 t){', '''static void vif0(u32 a,u32 e); static u32 psaddr(u32); static int chk(u32 t);
static void callto(u32 t){ if(t>=0x40000000)t=psaddr(t); if(chk(t))return; if(t==0x551A40){vif0(R(4).d[0],R(5).d[0]);return;} if(t==0x551A10)return; /* VIF0 DMA: start, wait */ ''')
s = re.sub(r'\bP\[([^\[\]]*?)>>2\]', r'P[((\1)>>2)&0x7FFFFF]', s); s = re.sub(r'\bP\[\(a>>2\)\+i\]', 'P[((a>>2)+i)&0x7FFFFF]', s)
s = re.sub(r'WPC\[([^\[\]]*?)>>2\]', r'WPC[((\1)>>2)&0x7FFFFF]', s)
r('static void wr(u32 a,u32 v,u32 p){', '''static u32 JA[1<<20],JO[1<<20]; static int nj,jon;
static void J(u32 a){ if(!jon)return; if(nj>=1<<20){printf("journal full\\n");exit(1);} a&=~3u; JA[nj]=a; memcpy(&JO[nj++],M+a,4); }
static void wr(u32 a,u32 v,u32 p){ J(a);''')
r('touch(x,KF); M[x]=c;', 'J(x); M[x]=c;'); r('touch(a,KB); M[a]=B;', 'J(a); M[a]=B;'); r('touch(a,KH); M[a]=B;', 'J(a); M[a]=B;')
open('world_emu.c', 'w').write(s + open(H + '/world.c').read())
