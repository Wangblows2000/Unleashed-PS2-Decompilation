// own R5900 + COP2 macro reference, straight from the instruction word. Two machines in lock step: m=0 right lanes, m=1 lanes lost (all four)
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fenv.h>
typedef uint32_t u32; typedef int32_t s32; typedef uint64_t u64; typedef int64_t s64; typedef float f32; typedef uint8_t u8;
static inline u32 fw(f32 f){u32 u;memcpy(&u,&f,4);return u;} static inline f32 wf(u32 u){f32 f;memcpy(&f,&u,4);return f;}
typedef union{u64 d[2];u32 w[4];uint16_t h[8];u8 b[16];} Q128;
typedef struct{Q128 r[32];u64 hi[2],lo[2];u32 f[32];u32 acc;int fcc;f32 vf[32][4],va[4],q,i;u32 vi[32];u32 mac;u32 sa;} St;
extern u32 ld32(int m,u32 a); extern void st32(int m,u32 a,u32 v,u32 mask);
extern u32 code(u32 a);
static f32 sat(f32 q){u32 u=fw(q);return (u&0x7F800000)==0x7F800000?wf((u&0x80000000u)|0x7F7FFFFF):q;}
static f32 vudiv(f32 a,f32 b){ if(b==0)return wf(0x7F7FFFFFu|((fw(a)^fw(b))&0x80000000u)); return sat(a/b); }
static f32 vursq(f32 a,f32 b){ if(b==0)return wf(0x7F7FFFFFu|((fw(a)^fw(b))&0x80000000u)); return sat(a/sqrtf(fabsf(b))); }
static s32 fti(f32 x){ if(x>=2147483648.0f)return 0x7FFFFFFF; if(x<=-2147483648.0f)return (s32)0x80000000; return (s32)x; }
static void macset(St*s,const f32*r,int dest){ u32 m=0; for(int l=0;l<4;l++) if(dest>>(3-l)&1){ if(r[l]==0)m|=1u<<(3-l); if(fw(r[l])>>31)m|=0x10u<<(3-l);} s->mac=m; }
// returns 0 if not handled
static int cop2(St*s,u32 w,int old){
  u32 rs=w>>21&31,ft=w>>16&31,fs=w>>11&31,fd=w>>6&31,fu=w&63;
  s->vf[0][0]=s->vf[0][1]=s->vf[0][2]=0; s->vf[0][3]=1;
  if(!(rs&16)){
    if(rs==1){ if(ft)memcpy(&s->r[ft],s->vf[fs],16); return 1; }
    if(rs==5){ if(fs)memcpy(s->vf[fs],&s->r[ft],16); return 1; }
    if(rs==2){ u32 v=fs==17?s->mac:fs==22?fw(s->q):fs==21?fw(s->i):s->vi[fs]; if(ft)s->r[ft].d[0]=(s64)(s32)v; return 1; }
    if(rs==6){ u32 v=s->r[ft].w[0]; if(fs==22)s->q=wf(v); else if(fs==21)s->i=wf(v); else if(fs)s->vi[fs]=v; return 1; }
    return 0; }
  int dest=w>>21&15, e=old?15:dest; const f32*S=s->vf[fs],*T=s->vf[ft]; f32 b[4],r[4]; int kind=-1,acc=0,out=fd; enum{ADD,SUB,MADD,MSUB,MAX,MINI,MUL};
  #define BC(v) {f32 x_=v;b[0]=b[1]=b[2]=b[3]=x_;}
  if(fu<60){
    if(fu<28){ static const int k[7]={ADD,SUB,MADD,MSUB,MAX,MINI,MUL}; kind=k[fu>>2]; BC(T[fu&3]); }
    else if(fu<40){ static const int k[12]={MUL,MAX,MUL,MINI,ADD,MADD,ADD,MADD,SUB,MSUB,SUB,MSUB}; static const char src[13]="qiiiqqiiqqii"; kind=k[fu-28]; BC(src[fu-28]=='q'?s->q:s->i); }
    else if(fu<48&&fu!=46){ static const int k[8]={ADD,MADD,MUL,MAX,SUB,MSUB,-1,MINI}; kind=k[fu-40]; memcpy(b,T,16); }
    else if(fu==46){ f32 t[4]={S[1]*T[2],S[2]*T[0],S[0]*T[1],S[1]*T[2]}; int n=old?4:3; for(int l=0;l<n;l++)r[l]=s->va[l]-t[l]; macset(s,r,14); if(fd)for(int l=0;l<n;l++)s->vf[fd][l]=r[l]; return 1; }
    else return 0;
  } else {
    int i=fd<<2|(fu&3); acc=1;
    if(i<16){ static const int k[4]={ADD,SUB,MADD,MSUB}; kind=k[i>>2]; BC(T[i&3]); }
    else if(i>=24&&i<28){ kind=MUL; BC(T[i&3]); }
    else if(i==28){kind=MUL;BC(s->q);} else if(i==30){kind=MUL;BC(s->i);}
    else if(i>=32&&i<40){ static const int k[8]={ADD,MADD,ADD,MADD,SUB,MSUB,SUB,MSUB}; static const char src[9]="qqiiqqii"; kind=k[i-32]; BC(src[i-32]=='q'?s->q:s->i); }
    else if(i==40||i==41||i==42||i==44||i==45){ kind=i==40?ADD:i==41?MADD:i==42?MUL:i==44?SUB:MSUB; memcpy(b,T,16); }
    else if(i==46){ f32 x=S[1]*T[2],y=S[2]*T[0],z=S[0]*T[1]; s->va[0]=x;s->va[1]=y;s->va[2]=z; f32 q[4]={x,y,z,0}; macset(s,q,14); return 1; }
    else if(i>=16&&i<24){ static const f32 k[4]={1,16,4096,32768}; if(ft)for(int l=0;l<4;l++){ f32 v; if(i<20){v=(f32)(s32)fw(S[l])/k[i&3];} else v=wf((u32)fti(S[l]*k[i&3])); r[l]=v; } if(ft)for(int l=0;l<4;l++)if(e>>(3-l)&1)s->vf[ft][l]=r[l]; return 1; }
    else if(i==29||i==48||i==49){ for(int l=0;l<4;l++)r[l]=i==29?fabsf(S[l]):i==48?S[l]:S[(l+1)&3]; if(ft)for(int l=0;l<4;l++)if(e>>(3-l)&1)s->vf[ft][l]=r[l]; return 1; }
    else if(i==47||i==59) return 1;
    else if(i==56){ s->q=vudiv(S[w>>21&3],T[w>>23&3]); return 1; }
    else if(i==57){ s->q=sqrtf(fabsf(T[w>>23&3])); return 1; }
    else if(i==58){ s->q=vursq(S[w>>21&3],T[w>>23&3]); return 1; }
    else return 0;
  }
  for(int l=0;l<4;l++){ f32 a=S[l]; switch(kind){case ADD:r[l]=a+b[l];break;case SUB:r[l]=a-b[l];break;case MUL:r[l]=a*b[l];break;
    case MADD:r[l]=s->va[l]+a*b[l];break;case MSUB:r[l]=s->va[l]-a*b[l];break;case MAX:r[l]=a>b[l]?a:b[l];break;case MINI:r[l]=a<b[l]?a:b[l];break;default:return 0;} }
  if(kind!=MAX&&kind!=MINI) macset(s,r,dest);
  if(acc){ for(int l=0;l<4;l++)if(e>>(3-l)&1)s->va[l]=r[l]; } else if(fd) for(int l=0;l<4;l++)if(e>>(3-l)&1)s->vf[fd][l]=r[l];
  return 1;
}
