#define _GNU_SOURCE
#include "emu.h"
#include <setjmp.h>
#ifdef FP
#include "tabf.h"
#else
#include "tab.h"
#endif
   /* FN[]: {addr, nargs, fargs, name, fptr}; RUN[]: addresses of functions run for real (others: stub) */
#define LO 0xD0000u
extern f32 dc_vu0_vf[32][4];
#define ARENA 0x1000000u
#define HI 0x2000000u
#define STK 0x1F00000u
static u8 *I,*M; static u8 *K; static u32 *P,*WPC; static u32 *Dl; static int nd; // I initial image, M running copy, K known word, P provenance, WPC last writer
static u8 *IMG; static u32 imgend; static jmp_buf jb; static const char*why; static u32 whya,whyb; static u32 patches[4096]; static int np;
static u64 seed; static u32 rnd(void){seed^=seed<<13;seed^=seed>>7;seed^=seed<<17;return seed>>16;}
static f32 rfl(void){ static int big=-1; if(big<0)big=getenv("BIGF")!=0; if(big&&rnd()%4==0)return (f32)(rnd()%1000)*30000.0f; u32 k=rnd()%24; if(k==0)return 0; if(k==1)return 1; if(k==2)return -1; f32 v=((rnd()&0xFFFFFF)/16777216.0f*2-1); return k<8?v*8:k<20?v:v*0.05f;}
static u32 narena; static u32 fresh(void){u32 a=ARENA+0x1000*(1+narena++%3000); return a;}
u32 ld32(int m,u32 a){return 0;} void st32(int m,u32 a,u32 v,u32 k){} u32 code(u32 a){return 0;}
static u32 cw(u32 a){u32 v;memcpy(&v,IMG+a,4);return v;}
#define F(x) do{why=x;longjmp(jb,1);}while(0)

#ifdef MICRO
#include "micro.h"
#include "dc_vu1.h"
static long nmicro; dc_vq_t dc_vu0_data[256]; extern const dc_vu1_prog_t dc_vu0_progs[]; extern const unsigned dc_vu0_nprogs; void dc_vu1_xgkick(dc_vu1_t*v,uint32_t q){}
#endif
static St S; static u32 rp[32][2], fpp[32], rq[32][4], vp[32][4]; static int dbg; static u32 lop; static u32 pc; static long nins; static int mode; static u8 *cov;
static u32 clog_[4096][3]; static int ncl;
static int ok(u32 a){return (a>=LO&&a<imgend+0xF0000)||(a>=ARENA&&a<HI);}
enum{KI=1,KF,KB,KH};
static void setw(u32 a,u32 v){memcpy(I+a,&v,4);}
static void touch(u32 a,int k){ a&=~3u; if(K[a>>2])return; K[a>>2]=k; Dl[nd++]=a; u32 v; if(a>=STK)v=0; else if(k==KF)v=fw(rfl()); else if(k==KI){ static int m; if(!m)m=getenv("KIM")?atoi(getenv("KIM")):4; v=rnd()%m; } else if(k==KB){v=0;for(int i=0;i<4;i++)v|=(rnd()%(rnd()&1?4:29))<<8*i;} else {u32 q=rnd()&1?4:29; v=(rnd()%q)|(rnd()%q)<<16;} setw(a,v); memcpy(M+a,&v,4); P[a>>2]=a; }
static void patch(u32 p){ if(np>=4000)F("many patches"); u32 v=fresh(); if(p>=0x100&&p<0x200){ S.r[0].d[0]=0; extern u32 argv0[8]; if(getenv("ALIAS")&&rnd()%2){ int j=rnd()%4; if(ok(argv0[j]))v=argv0[j]; } argv0[(p-0x100)/4]=v; } else setw(p,v); np++; why=0; longjmp(jb,2); }
static u32 val(u32 p){ extern u32 argv0[8]; if(p>=0x100&&p<0x200)return argv0[(p-0x100)/4]; u32 v;memcpy(&v,I+p,4);return v; }
static u32 ea(u32 w,int n){ int b=w>>21&31; u32 a=(u32)S.r[b].d[0]+(s32)(int16_t)w; if(n==16)a&=~15u; if(!ok(a)||(a&(n-1))&&n<16){ for(int j_=0;j_<2;j_++){int j=pc==0x5827A8?1-j_:j_; u32 p=rp[b][j]; if(p&&!ok(val(p))){patch(p);} } if(ok(a))for(int j=0;j<2;j++){u32 p=rp[b][j]; if(p>=0x1000&&!ok(val(p))&&val(p)%16){ if(++np>4000)F("many patches"); setw(p,16*(val(p)&7)); longjmp(jb,2);} } whya=pc;whyb=a;F(ok(a)?"unaligned":"bad address"); } return a; }
static u32 rd(u32 a,int k){ touch(a,k); u32 v; memcpy(&v,M+(a&~3u),4); return v; }
static void wr(u32 a,u32 v,u32 p){ touch(a,KF); memcpy(M+a,&v,4); P[a>>2]=p; WPC[a>>2]=pc; }
static int isrun(u32 t){ for(int i=0;i<NRUN;i++)if(RUN[i]==t)return 1; return 0; }
typedef struct{u32 t,ni,nf,i[4],f[3];}CA; static CA ca[2][4096]; static int nca[2];
static int salt; u32 stubret(u32 t,int n){ (void)t; if(n<128&&!getenv("NOSALT")){u32 h=((n*2654435761u)^(salt*40503u*77u))>>9; h%=9; if(h<2)return h;} return ARENA+0x1000*(3100+(n&255)); }
static int salt;
f32 stubf(u32 t,int n){static const f32 k[8]={0.7f,3.0f,150.25f,-0.4f,0.0f,12.5f,1.0f,-7.0f}; return k[(n*5+n/8+salt)&7];}
u32 argv0[8]; f32 fargv[8]; static int stubs;
static void vcall(St*s,int n){ for(int i=1;i<32;i++)for(int l=0;l<4;l++){ u32 h=(i*7919u+l*104729u+n*1299709u)*2654435761u; s->vf[i][l]=((s32)(h>>8)-(1<<23))/(f32)(1<<23); } }
static int bge(s64 v){return v>=0;}
#define R(n) S.r[n]
#define SX(v) ((u64)(s64)(s32)(v))
static void wreg(int d,u64 v){ if(d){S.r[d].d[0]=v;} }
static void step(u32 w); static void run(u32 a);
static int depth;
static u32 hsh(u8*b){u32 h=0;for(int i=0;i<nd;i++)if(Dl[i]<STK){u32 v;memcpy(&v,b+Dl[i],4);if(v!=0){h+=(v^Dl[i])*2654435761u;}}return h;}
static u32 TH[4096][3]; static int nth;
void tcall(u32 a,u32 a0,u32 a1){ if(nth<4096){TH[nth][0]=a;TH[nth][1]=hsh((u8*)0);TH[nth][2]=fw(dc_vu0_vf[17][0]);nth++;} }
static u32 WR[2][20]; static int wn[2];
static void rrec(u32 t);
static void callto(u32 t){ if(t==0x62F5E0&&mode==0){ u32*g=WR[0]; wn[0]++; g[0]=R(4).d[0];g[1]=R(6).d[0];g[2]=R(8).d[0]; for(int i=0;i<8;i++){memcpy(&g[3+i],M+(u32)R(5).d[0]+4*i,4);memcpy(&g[11+i],M+(u32)R(7).d[0]+4*i,4);} } static int tr=-1; if(tr<0)tr=getenv("TRUNC")!=0; if(tr&&t==0x5B6DE8){R(8).d[0]=SX(R(8).d[0]);R(8).d[1]=0;} if(dbg&&mode==0&&ncl<4096){clog_[ncl][2]=hsh(M);} // return address semantic: run recursively
  if(ncl<4096){clog_[ncl][0]=t;clog_[ncl][1]=pc;ncl++;}
  if(isrun(t)){ if(++depth>60)F("deep"); u32 sp=(u32)R(29).d[0], opc=pc; run(t); pc=opc; depth--; (void)sp; }
  else { rrec(t); if(pc==0x5827C0){ u32 a=R(7).d[0]; for(int i=0;i<10;i++)wr(a+4+4*i,i==1?1:fw(stubf(0,stubs+i*3)),0); } if(t==0x167170){u32 q=stubret(t,stubs+128); if(R(6).d[0])wr(R(6).d[0],stubs%5==0?-1u:q,0); if(R(5).d[0]>=STK)wr(R(5).d[0],q,0);} R(2).d[0]=SX(stubret(t,stubs)); rp[2][0]=rp[2][1]=0; S.f[0]=fw(stubf(t,stubs)); fpp[0]=0; stubs++; } }
static void run(u32 a){ // until jr ra
  pc=a; for(;;){ if(++nins>400000){whya=pc;F("too long");}; u32 w=cw(pc),op=w>>26; int rs=w>>21&31,rt=w>>16&31,fu=w&63; int br=0,lk=0,tk=0; u32 t=pc+4+4*(s32)(int16_t)w; s64 a_=S.r[rs].d[0],b_=S.r[rt].d[0]; cov[pc>>2]=1;
    if(op==0&&(fu==8||fu==9)){ u32 tg=(u32)a_, p0=pc; pc=p0+4; step(cw(pc)); cov[pc>>2]=1; pc=p0;
      if(fu==8){ if(rs==31)return; if(tg>=LO&&tg<imgend&&tg-a<0x4000){pc=tg;continue;} callto(tg); return; } callto(tg); pc=p0+8; continue; }
    if(op==2||op==3){ u32 tg=(pc&0xF0000000)|(w&0x3FFFFFF)<<2, p0=pc; pc+=4; step(cw(pc)); pc=p0; if(op==2){ if(tg>=a&&tg<a+0x4000&&!isrun(tg)){pc=tg;continue;} callto(tg); return; } callto(tg); pc=p0+8; continue; }
    if(op==4||op==20){br=1;tk=a_==b_;lk=op>8;} else if(op==5||op==21){br=1;tk=a_!=b_;lk=op>8;} else if(op==6||op==22){br=1;tk=a_<=0;lk=op>8;} else if(op==7||op==23){br=1;tk=a_>0;lk=op>8;}
    else if(op==1&&(rt&0x1C)==0){br=1;tk=(rt&1)?a_>=0:a_<0;lk=rt>>1&1;} else if(op==17&&rs==8){br=1;tk=(rt&1)?S.fcc:!S.fcc;lk=rt>>1&1;}
    if(br){ u32 p0=pc; if(tk||!lk){pc=p0+4;step(cw(pc));cov[pc>>2]=1;} pc=tk?t:p0+8; continue; }
    step(w); pc+=4; } }
static void prv(int d,u32 a,u32 b){if(!a){a=b;b=0;} rp[d][0]=a; rp[d][1]=b; }
static void step(u32 w){ u32 op=w>>26; int rs=w>>21&31,rt=w>>16&31,rd_=w>>11&31,sa=w>>6&31,fu=w&63; u32 im=w&0xFFFF; s64 si=(int16_t)im; u64 A=S.r[rs].d[0],B=S.r[rt].d[0]; u32 a;
  switch(op){
  case 0: switch(fu){
    case 0: wreg(rd_,SX((u32)B<<sa)); prv(rd_,sa?0:rp[rt][0],0); return; case 2: wreg(rd_,SX((u32)B>>sa)); prv(rd_,0,0); return; case 3: wreg(rd_,SX((s32)B>>sa)); prv(rd_,rp[rt][0],0); return;
    case 4: wreg(rd_,SX((u32)B<<(A&31))); prv(rd_,0,0); return; case 6: wreg(rd_,SX((u32)B>>(A&31))); prv(rd_,0,0); return; case 7: wreg(rd_,SX((s32)B>>(A&31))); prv(rd_,0,0); return;
    case 10: if(!B){wreg(rd_,A);prv(rd_,rp[rs][0],rp[rs][1]);} return; case 11: if(B){wreg(rd_,A);prv(rd_,rp[rs][0],rp[rs][1]);} return; case 15: return; case 13: F("break");
    case 16: wreg(rd_,S.hi[0]); prv(rd_,0,0); return; case 18: wreg(rd_,S.lo[0]); prv(rd_,lop,0); return; case 17: S.hi[0]=A; return; case 19: S.lo[0]=A; lop=rp[rs][0]; return;
    case 24: {lop=0; s64 p=(s64)(s32)A*(s32)B; S.lo[0]=SX(p);S.hi[0]=SX(p>>32);wreg(rd_,S.lo[0]);prv(rd_,0,0);return;} case 25:{u64 p=(u64)(u32)A*(u32)B; S.lo[0]=SX(p);S.hi[0]=SX(p>>32);wreg(rd_,S.lo[0]);return;}
    case 26: if(!(s32)B)F("div 0"); S.lo[0]=SX((s32)A/(s32)B);S.hi[0]=SX((s32)A%(s32)B);return; case 27: if(!(u32)B)F("div 0"); S.lo[0]=SX((u32)A/(u32)B);S.hi[0]=SX((u32)A%(u32)B);return;
    case 32: case 33: wreg(rd_,SX(A+B)); prv(rd_,rp[rs][0]?rp[rs][0]:rp[rs][1],rp[rt][0]?rp[rt][0]:rp[rt][1]); return; case 34: case 35: wreg(rd_,SX(A-B)); prv(rd_,rp[rs][0],rp[rt][0]); return;
    case 36: wreg(rd_,A&B); prv(rd_,rp[rs][0],0); return; case 37: wreg(rd_,A|B); prv(rd_,rp[rs][0],rp[rt][0]); return; case 38: wreg(rd_,A^B); prv(rd_,0,0); return; case 39: wreg(rd_,~(A|B)); prv(rd_,0,0); return;
    case 42: wreg(rd_,(s64)A<(s64)B); prv(rd_,0,0); return; case 43: wreg(rd_,A<B); prv(rd_,0,0); return;
    case 44: case 45: wreg(rd_,A+B); prv(rd_,rp[rs][0]?rp[rs][0]:rp[rs][1],rp[rt][0]?rp[rt][0]:rp[rt][1]); return; case 46: case 47: wreg(rd_,A-B); prv(rd_,rp[rs][0],0); return;
    case 20: wreg(rd_,B<<(A&63)); return; case 22: wreg(rd_,B>>(A&63)); return; case 23: wreg(rd_,(s64)B>>(A&63)); return;
    case 56: wreg(rd_,B<<sa); return; case 58: wreg(rd_,B>>sa); return; case 59: wreg(rd_,(s64)B>>sa); return; case 60: wreg(rd_,B<<(sa+32)); prv(rd_,rp[rt][0],0); return; case 62: wreg(rd_,B>>(sa+32)); prv(rd_,rp[rt][0],0); return; case 63: wreg(rd_,(s64)B>>(sa+32)); prv(rd_,rp[rt][0],0); return; } break;
  case 8: case 9: wreg(rt,SX(A+si)); prv(rt,rp[rs][0],rp[rs][1]); return; case 24: case 25: wreg(rt,A+si); prv(rt,rp[rs][0],rp[rs][1]); return;
  case 10: wreg(rt,(s64)A<si); prv(rt,0,0); return; case 11: wreg(rt,A<(u64)si); prv(rt,0,0); return; case 12: wreg(rt,A&im); prv(rt,0,0); return; case 13: wreg(rt,A|im); return; case 14: wreg(rt,A^im); return; case 15: wreg(rt,SX(im<<16)); prv(rt,0,0); return;
  case 32: case 36: {a=ea(w,1); u32 v=rd(a,KB)>>8*(a&3)&255; wreg(rt,op==32?(u64)(s64)(int8_t)v:v); prv(rt,0,0); return;}
  case 33: case 37: {a=ea(w,2); u32 v=rd(a,KH)>>8*(a&3)&65535; wreg(rt,op==33?(u64)(s64)(int16_t)v:v); prv(rt,0,0); return;}
  case 35: case 39: {a=ea(w,4); u32 v=rd(a,KI); wreg(rt,op==35?SX(v):v); prv(rt,P[a>>2],0); return;}
  case 55: {a=ea(w,8); u32 l=rd(a,KI),h=rd(a+4,KI); wreg(rt,(u64)h<<32|l); prv(rt,P[a>>2],0); return;}
  case 30: {a=ea(w,16); Q128 q; for(int i=0;i<4;i++)q.w[i]=rd(a+4*i,KF); if(rt)S.r[rt]=q; prv(rt,P[a>>2],0); for(int i=1;i<4;i++)rq[rt][i]=P[(a>>2)+i]; return;}
  case 26: case 27: {a=ea(w,1); u32 b=a&~7u; int s=a&7; u64 v=(u64)rd(b+4,KF)<<32|rd(b,KF); u64 r=B; if(op==26){int sh=8*(7-s); r=(v<<sh)|(sh?B&((1ull<<sh)-1):0);} else {int sh=8*s; r=(v>>sh)|(sh?B&~(~0ull>>sh):0);} wreg(rt,r); prv(rt,0,0); return;}
  case 44: case 45: {a=ea(w,1); u32 b=a&~7u; int s=a&7; for(int i=0;i<8;i++){ int put=op==44?i<=s:i>=s; if(put){ u8 c=op==44?B>>8*(7-s+i):B>>8*(i-s); u32 x=b+i; touch(x,KF); M[x]=c; P[x>>2]=0; WPC[x>>2]=pc; } } return;}
  case 40: a=ea(w,1); touch(a,KB); M[a]=B; P[a>>2]=0; WPC[a>>2]=pc; return; case 41: a=ea(w,2); touch(a,KH); M[a]=B;M[a+1]=B>>8; P[a>>2]=0; WPC[a>>2]=pc; return;
  case 43: a=ea(w,4); wr(a,B,rp[rt][0]); return; case 63: a=ea(w,8); wr(a,B,rp[rt][0]); wr(a+4,B>>32,0); return;
  case 31: a=ea(w,16); for(int i=0;i<4;i++)wr(a+4*i,S.r[rt].w[i],i?rq[rt][i]:rp[rt][0]); return;
  case 47: case 51: return;
  case 49: a=ea(w,4); S.f[rt]=rd(a,KF); fpp[rt]=P[a>>2]; return; case 57: a=ea(w,4); wr(a,S.f[rt],fpp[rt]); return;
  case 54: a=ea(w,16); { f32 v[4]; for(int i=0;i<4;i++)v[i]=wf(rd(a+4*i,KF)); if(rt)memcpy(S.vf[rt],v,16);} return;
  case 62: a=ea(w,16); S.vf[0][0]=S.vf[0][1]=S.vf[0][2]=0;S.vf[0][3]=1; for(int i=0;i<4;i++)wr(a+4*i,fw(S.vf[rt][i]),0); return;
  case 18: if((w>>25&1)&&fu==56){ 
#ifdef MICRO
 if(vumicro(&S,(w>>6&0x7FFF)&511))F("micro"); nmicro++; stubs++;
#else
 vcall(&S,stubs++);
#endif
 return; } if(!(w>>25&1)&&rs==1)prv(rt,0,0); if(mode==2)S.mac=0; if(!cop2(&S,w,mode==1)){whya=pc;whyb=w;F("cop2 ?");} if(rs==2)prv(rt,0,0); S.r[0].d[0]=S.r[0].d[1]=0; return;
  case 17: { f32 x=wf(S.f[rd_]),y=wf(S.f[rt]),z; if(rs==0){wreg(rt,SX(S.f[rd_]));prv(rt,0,0);return;} if(rs==4){S.f[rd_]=B;fpp[rd_]=0;return;} if(rs==20&&fu==32){S.f[sa]=fw((f32)(s32)S.f[rd_]);return;} if(rs!=16)break;
    switch(fu){case 0:z=x+y;break;case 1:z=x-y;break;case 2:z=x*y;break;case 3:z=vudiv(x,y);break;case 4:z=sqrtf(fabsf(y));break;case 5:z=fabsf(x);break;case 6:z=x;break;case 7:z=wf(fw(x)^0x80000000u);break;case 22:z=y==0?wf(0x7F7FFFFF|(fw(x)&0x80000000u)):x/sqrtf(fabsf(y));break;
      case 24:S.acc=fw(x+y);return;case 25:S.acc=fw(x-y);return;case 26:S.acc=fw(x*y);return;case 28:z=wf(S.acc)+x*y;break;case 29:z=wf(S.acc)-x*y;break;case 30:S.acc=fw(wf(S.acc)+x*y);return;case 31:S.acc=fw(wf(S.acc)-x*y);return;
      case 36:S.f[sa]=fti(x);return;case 40:z=x>y?x:y;break;case 41:z=x<y?x:y;break;case 48:S.fcc=0;return;case 50:S.fcc=x==y;return;case 52:S.fcc=x<y;return;case 54:S.fcc=x<=y;return;default:goto bad;}
    S.f[sa]=fw(z);fpp[sa]=0;return;}
  case 28: { Q128 a_=S.r[rs],b_=S.r[rt],q; if(fu==0){s64 p=((s64)S.hi[0]<<32|(u32)S.lo[0])+(s64)(s32)A*(s32)B;S.lo[0]=SX(p);S.hi[0]=SX(p>>32);wreg(rd_,S.lo[0]);prv(rd_,lop,0);return;}
    if(fu==24){s64 p=(s64)(s32)A*(s32)B; S.lo[1]=SX(p);S.hi[1]=SX(p>>32);wreg(rd_,S.lo[1]);prv(rd_,0,0);return;} if(fu==32){s64 p=((s64)S.hi[1]<<32|(u32)S.lo[1])+(s64)(s32)A*(s32)B;S.lo[1]=SX(p);S.hi[1]=SX(p>>32);wreg(rd_,S.lo[1]);return;}
    if(fu==16){wreg(rd_,S.hi[1]);return;} if(fu==18){wreg(rd_,S.lo[1]);return;} if(fu==26){if(!(s32)B)F("div 0");S.lo[1]=SX((s32)A/(s32)B);S.hi[1]=SX((s32)A%(s32)B);return;}
    if(fu==63){for(int i=0;i<4;i++)q.w[i]=(s32)b_.w[i]>>sa;} else if(fu==60){for(int i=0;i<4;i++)q.w[i]=b_.w[i]<<sa;} else if(fu==62){for(int i=0;i<4;i++)q.w[i]=b_.w[i]>>sa;}
    else if(fu==8&&sa==0){for(int i=0;i<4;i++)q.w[i]=a_.w[i]+b_.w[i];} else if(fu==8&&sa==1){for(int i=0;i<4;i++)q.w[i]=a_.w[i]-b_.w[i];} else if(fu==8&&sa==18){q.w[0]=b_.w[0];q.w[1]=a_.w[0];q.w[2]=b_.w[1];q.w[3]=a_.w[1];} else if(fu==40&&sa==18){q.w[0]=b_.w[2];q.w[1]=a_.w[2];q.w[2]=b_.w[3];q.w[3]=a_.w[3];}
    else if(fu==9&&sa==14){q.d[0]=b_.d[0];q.d[1]=a_.d[0];} else if(fu==41&&sa==14){q.d[0]=a_.d[1];q.d[1]=b_.d[1];} else if(fu==41&&sa==18){q.d[0]=a_.d[0]|b_.d[0];q.d[1]=a_.d[1]|b_.d[1];} else if(fu==9&&sa==18){q.d[0]=a_.d[0]&b_.d[0];q.d[1]=a_.d[1]&b_.d[1];} else if(fu==9&&sa==19){q.d[0]=a_.d[0]^b_.d[0];q.d[1]=a_.d[1]^b_.d[1];} else if(fu==9&&sa==30){q=b_;q.w[0]=b_.w[2];q.w[2]=b_.w[0];} else if(fu==9&&sa==31){q=b_;q.w[0]=b_.w[1];q.w[1]=b_.w[2];q.w[2]=b_.w[0];} else break;
    if(rd_)S.r[rd_]=q; prv(rd_,0,0); return; }
  } bad: whya=pc;whyb=w;F("instruction ?"); }
static void begin(const struct fn*f){ for(int i=0;i<nd;i++){memcpy(M+Dl[i],I+Dl[i],4);P[Dl[i]>>2]=Dl[i];WPC[Dl[i]>>2]=0;} memset(&S,0,sizeof S); memset(rp,0,sizeof rp); nins=0;depth=0;stubs=0;ncl=0; if(mode==0)nca[0]=0;
  R(28).d[0]=0x877F70; R(29).d[0]=STK+0x80000; R(31).d[0]=0; for(int i=0;i<f->n;i++){R(4+i).d[0]=SX(argv0[i]);rp[4+i][0]=0x100+4*i;} for(int i=0;i<f->fn;i++)S.f[12+i]=fw(fargv[i]); }
static int vfr; static void vfset(void){ if(vfr){ static u64 z=0x9E3779B97F4A7C15ull; for(int i=1;i<33;i++)for(int l=0;l<4;l++){ z^=z<<13;z^=z>>7;z^=z<<17; f32 v=(s32)(z>>32)/2147483648.0f*50; if(i==32)S.va[l]=v; else if(!getenv("ONLY")||i<=8||(i>=11&&i<=13))S.vf[i][l]=v; } } }
static int go(const struct fn*f,int m){ mode=m; begin(f); vfset(); int r=setjmp(jb); if(r==1)return -1; if(r==2)return 2; run(f->a); return 0; }
/* ---- translation side ---- */

f32 dc_vu0_vf[32][4],dc_vu0_acc[4],dc_vu0_q,dc_vu0_i,dc_vu0_sink[4]; u32 dc_vu0_vi[32],dc_ee_sa,dc_mips_argsp; u64 dc_mips_qarg[2]; static int tstubs; static u32 fsp; static jmp_buf tj;
u32 func_0062F5E0(u32 q,u32 o,u32 c,u32 r,u32 k){ u32*g=WR[1]; wn[1]++; g[0]=q;g[1]=c;g[2]=k; memcpy(g+3,(void*)(uintptr_t)o,32); memcpy(g+11,(void*)(uintptr_t)r,32); return stubret(0,tstubs++); }
typedef struct{u64 v;f32 f;}SR;  static void crec(int s,u32 t,u32 ni,u32 nf,u32 a,u32 b,u32 c,u32 d,f32 x,f32 y,f32 z){ if(nca[s]<4096){CA*q=&ca[s][nca[s]++]; q->t=t;q->ni=ni;q->nf=nf;q->i[0]=a;q->i[1]=b;q->i[2]=c;q->i[3]=d;q->f[0]=fw(x);q->f[1]=fw(y);q->f[2]=fw(z);} }
 SR stub_call(void); SR stub_x(u32 t,u32 ni,u32 nf,u32 a,u32 b,u32 c,u32 d,f32 x,f32 y,f32 z){ crec(1,t,ni,nf,a,b,c,d,x,y,z); return stub_call(); } SR stub_call(void); SR stub_167170(u32 a,u32 b,u32 c){u32 q=stubret(0,tstubs+128); if(c)*(u32*)(uintptr_t)c=tstubs%5==0?-1u:q; if(b>=STK)*(u32*)(uintptr_t)b=q; return stub_call();} SR stub_call(void){SR r; r.v=stubret(0,tstubs); r.f=stubf(0,tstubs); tstubs++; return r;}
static SR stub_ind(u32 a,u32 b,u32 c,u32 d){ if(getenv("FN58")&&tstubs==0)for(int i=0;i<10;i++)((u32*)(uintptr_t)(d+4))[i]=i==1?1:fw(stubf(0,tstubs+i*3)); return stub_call(); }
void *mips_resolve(u32 a){ int k_=0; for(int i=0;i<NFN;i++)k_|=FN[i].a==a; if(!k_)crec(1,a,8,8,0,0,0,0,0,0,0); for(int i=0;i<NFN;i++)if(FN[i].a==a)return FN[i].f; return (void*)stub_ind; }
void *mips_resolve_w(u32 a,u32 x,u32 y,u32 z){return mips_resolve(a);} void *dc_ic_miss(void*c,u32 a){return mips_resolve(a);} void*dc_ic_miss_w(void*c,u32 a,u32 x,u32 y,u32 z){return mips_resolve(a);}
void mips_bad_jump(const char*f,u32 t){why="bad jump";whya=t;longjmp(tj,1);} void mips_trap_insn(const char*i,const char*f){why="trap";longjmp(tj,1);}

#ifdef MICRO
void dc_vu0_callms(u32 a){ static dc_vu1_t d; memcpy(d.vf,dc_vu0_vf,sizeof d.vf); d.vf[0][0]=d.vf[0][1]=d.vf[0][2]=0;d.vf[0][3]=1; memcpy(d.acc,dc_vu0_acc,16); d.q=dc_vu0_q; for(int i=0;i<16;i++)d.vi[i]=dc_vu0_vi[i]&0xFFFF; tstubs++; u32 pc=a>>3&0x1FF; int rc=-9; for(int g=0;g<50;g++){ int k=-1; for(unsigned p=0;p<dc_vu0_nprogs;p++)if(pc>=dc_vu0_progs[p].addr&&pc<dc_vu0_progs[p].addr+dc_vu0_progs[p].num)k=p; if(k<0)break; rc=dc_vu0_progs[k].fn(&d,pc); if(rc<0)break; pc=rc; } if(rc!=-1){why="micro rc";whya=pc;longjmp(tj,1);} memcpy(dc_vu0_vf[1],d.vf[1],31*16); memcpy(dc_vu0_acc,d.acc,16); dc_vu0_q=d.q; for(int i=1;i<16;i++)dc_vu0_vi[i]=d.vi[i]; }
#else
void dc_vu0_callms(u32 a){ static St z; vcall(&z,tstubs++); for(int i=1;i<32;i++)memcpy(dc_vu0_vf[i],z.vf[i],16); } 
#endif
void dc_vu0_callmsr(void){}
static int topf; u8 *h_frame2(unsigned n,unsigned own){ if(topf){topf=0; return (u8*)(uintptr_t)(STK+0x80000-own);} extern u8*h_frame(unsigned); return h_frame(n);}
static void rrec(u32 t){ if(mode==0)crec(0,t,8,8,R(4).d[0],R(5).d[0],R(6).d[0],R(7).d[0],wf(S.f[12]),wf(S.f[13]),wf(S.f[14])); }
u8 *h_frame(unsigned n){ fsp-=(n+63)&~63u; if(fsp<STK){why="stack";longjmp(tj,1);} memset((void*)(uintptr_t)fsp,0,n); return (u8*)(uintptr_t)fsp; }
#include <sys/mman.h>
#include <signal.h>
#include <ucontext.h>
static void segv(int s,siginfo_t*si,void*u){ why="segv"; if(dbg)printf("segv addr %p rip %llX nth %d\n",si->si_addr,(long long)((ucontext_t*)u)->uc_mcontext.gregs[REG_RIP],nth); whya=(u32)(uintptr_t)si->si_addr; longjmp(tj,1); }
static u8 *M0; static u32 *W0; static long nullp;
static long nn;
int main(int argc,char**argv){ int N=atoi(argv[1]); const char*only=argc>2?argv[2]:0; int from=argc>3?atoi(argv[3]):0; dbg=argc>3; fesetround(FE_TOWARDZERO);
  FILE*f=fopen(getenv("EE_ELF"),"rb"); IMG=calloc(1,HI);
#ifdef MICRO
 fseek(f,0x7534E8-0xD0000+0x200,0); fread(MI,8,256,f); fseek(f,0x753CF0-0xD0000+0x200,0); fread(MI[256],8,45,f);
#endif
 fseek(f,0x200,0); size_t n=fread(IMG+LO,1,8006656,f); imgend=LO+8006656; fclose(f);
  u8*low=mmap((void*)0x10000,HI-0x10000,3,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED|MAP_NORESERVE,-1,0); if(low!=(u8*)0x10000){perror("mmap");return 1;} low=0;
  #define BIG(n) mmap(0,n,3,MAP_PRIVATE|MAP_ANONYMOUS|MAP_NORESERVE,-1,0)
  I=BIG(HI);M=BIG(HI);M0=BIG(HI);K=BIG(HI/4);P=BIG(HI);WPC=BIG(HI);cov=BIG(HI/4);Dl=BIG(HI*2);
  memcpy(I+LO,IMG+LO,n);memcpy(M+LO,IMG+LO,n);memcpy((void*)(uintptr_t)LO,IMG+LO,n);
  for(u32 i=LO/4;i<imgend/4;i++)K[i]=9;  struct sigaction sa={0}; sa.sa_sigaction=segv; sa.sa_flags=SA_NODEFER|SA_SIGINFO; sigaction(SIGSEGV,&sa,0);sigaction(SIGFPE,&sa,0);sigaction(SIGBUS,&sa,0);
  for(int k=0;k<NFN;k++){ const struct fn*fn=&FN[k]; if(!fn->test&&!getenv("ALL"))continue; if(only&&!strstr(fn->name,only))continue; memset(cov,0,HI/4); nullp=0; long good=0,fail=0,dn=0,old=0,oldxyz=0,oldret=0,macd=0,tr=0,path=0; char fw_[200]="",tw[300]=""; u32 lanes=0; u32 pcs[64];int npc=0; char mt[200]="";
   for(int it=from;it<N;it++){ salt=it; seed=88172645463325252ull+it*1000003ull+fn->a*7919ull; for(int i=0;i<6;i++)rnd();
    for(int i=0;i<nd;i++){u32 a=Dl[i]; if(K[a>>2]!=9){K[a>>2]=0;} memset(I+a,0,4);memset(M+a,0,4);memset(M0+a,0,4);*(u32*)(uintptr_t)a=0;} nd=0; np=0;narena=0; for(int i=0;i<8;i++){argv0[i]=rnd()%3?rnd()%4:rnd()%256;fargv[i]=rfl();}
    int r; long gu=0; while((r=go(fn,0))==2&&++gu<3000); if(dbg&&!r)r=go(fn,0); if(r){fail++; if(!fw_[0]||rnd()%8==0)snprintf(fw_,200,"%s pc %X %X",why?why:"loop",whya,whyb); goto restore;}
    { good++; u32 v0=S.r[2].d[0],f0=S.f[0]; int nd0=nd; int c0=ncl; static u32 cl[4096][3]; memcpy(cl,clog_,sizeof cl); for(int i=0;i<nd;i++)memcpy(M0+Dl[i],M+Dl[i],4);

#ifdef VFLIVE
 { static long dep; vfr=1; int r2=go(fn,0); vfr=0; int d=r2!=0||ncl!=c0; u32 w0=0,p0=0; for(int i=0;i<nd0&&!w0;i++){u32 a=Dl[i]; if(a<STK&&memcmp(M+a,M0+a,4)){w0=a;p0=WPC[a>>2];}} if(d||w0){ tr++; if(tr==1)snprintf(tw,300,"case %d r %d [%X] writer %X",it,r2,w0,p0); if(getenv("LST")&&tr<4){printf("  %s case %d calls %d/%d:",fn->name,it,ncl,c0);int c=0;for(int i=0;i<nd0&&c<14;i++){u32 a=Dl[i];if(a<STK&&memcmp(M+a,M0+a,4)){u32 x,y;memcpy(&x,M+a,4);memcpy(&y,M0+a,4);printf(" [%X] %08X %08X by %X",a,x,y,WPC[a>>2]);c++;}}printf("\n");}} for(int i=nd0;i<nd;i++)*(u32*)(uintptr_t)Dl[i]=0; goto restore; }
#endif
      // translation
      for(int i=0;i<nd;i++)memcpy((void*)(uintptr_t)Dl[i],I+Dl[i],4); tstubs=0; nca[1]=0; topf=1; nth=0; fsp=STK+0xF0000; memset(dc_vu0_vf,0,sizeof dc_vu0_vf);dc_vu0_vf[0][3]=1;memset(dc_vu0_vi,0,sizeof dc_vu0_vi);dc_vu0_q=0;memset(dc_vu0_acc,0,16);dc_mips_argsp=STK+0x80000;
      u32 tv=0; f32 tf=0; int tb=setjmp(tj); if(!tb){ u32*g=argv0; f32*h=fargv;
#ifdef FP
 if(fn->ret==2)tf=((f32(*)(u32,u32,u32,u32,u32,u32,u32,u32,f32,f32,f32,f32,f32,f32,f32,f32))fn->f)(g[0],g[1],g[2],g[3],g[4],g[5],g[6],g[7],h[0],h[1],h[2],h[3],h[4],h[5],h[6],h[7]); else
#endif
 tv=((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32,f32,f32,f32,f32,f32,f32,f32,f32))fn->f)(g[0],g[1],g[2],g[3],g[4],g[5],g[6],g[7],h[0],h[1],h[2],h[3],h[4],h[5],h[6],h[7]); }
      if(dbg){ for(int i=0;i<nth||i<c0;i++)printf("   call %d ref %X from %X %08X  tr %X %08X vf17 %08X\n",i,cl[i][0],cl[i][1],cl[i][2],TH[i][0],TH[i][1],TH[i][2]); } int bad=0; if(tb&&whya<0x1000&&!strcmp(why,"segv")){nullp++;} else if(tb){bad=1;snprintf(tw,300,"case %d %s %X",it,why,whya);} else { for(int i=0;i<nd&&!bad;i++){u32 a=Dl[i]; if(a>=STK)continue; u32 x=*(u32*)(uintptr_t)a,y;memcpy(&y,M0+a,4); if(x!=y&&!(a>=ARENA&&0)){ if(((x&0x7FFFFFFF)>0x7F800000)&&((y&0x7FFFFFFF)>0x7F800000))continue; if(getenv("ZS")&&!((x|y)<<1))continue; bad=1; if(dbg)for(int j=i;j<nd;j++){u32 b=Dl[j],z;memcpy(&z,M0+b,4);if(b<STK&&*(u32*)(uintptr_t)b!=z)printf("  %X: %08X ref %08X writer %X\n",b,*(u32*)(uintptr_t)b,z,WPC[b>>2]);} snprintf(tw,300,"case %d [%X] %08X, ref %08X, writer %X",it,a,x,y,WPC[a>>2]);} } }
      
 if(!bad&&!tb&&nca[1]){ if(getenv("LSTC"))for(int i=0;i<nca[0]||i<nca[1];i++)printf("  %d %X %X  f12 %X %X\n",i,i<nca[0]?ca[0][i].t:0,i<nca[1]?ca[1][i].t:0,ca[0][i].f[0],ca[1][i].f[0]); for(int i=0;i<nca[0]||i<nca[1];i++){ CA*A=&ca[0][i],*B=&ca[1][i]; int b_=i>=nca[0]||i>=nca[1]||A->t!=B->t; if(!b_&&A->t==0x689188)continue; if(!b_&&B->ni<8)for(u32 j=0;j<B->ni&&j<4;j++)b_|=A->i[j]!=B->i[j]; if(!b_&&B->nf<8)for(u32 j=0;j<B->nf&&j<3;j++)b_|=A->f[j]!=B->f[j]; if(b_){ bad=1; snprintf(tw,300,"case %d call %d of %d/%d to %X tr %X args ref %X %X f %X %X tr %X %X f %X %X",it,i,nca[0],nca[1],A->t,B->t,A->i[0],A->i[1],A->f[0],A->f[1],B->i[0],B->i[1],B->f[0],B->f[1]); break; } } }
#ifdef FP
 if(!bad&&!tb&&((fn->ret==1&&tv!=v0)||(fn->ret==2&&fw(tf)!=f0&&!(tf!=tf)))){bad=1;snprintf(tw,300,"case %d returns %08X %08X, ref %08X %08X",it,tv,fw(tf),v0,f0);}
#endif
 if(!bad&&fn->a==0x630DD0&&(wn[0]!=1||wn[1]!=1||memcmp(WR[0],WR[1],76))){bad=1;snprintf(tw,300,"case %d walk arguments %d %d",it,wn[0],wn[1]);} wn[0]=wn[1]=0; tr+=bad; for(int i=0;i<nd;i++)*(u32*)(uintptr_t)Dl[i]=0;
      // lanes lost / mac 0
      for(int m=1;m<3;m++){ r=go(fn,m); int d=0,dx=0,dp=0; if(r)d=dx=1; else { if(ncl!=c0||memcmp(clog_,cl,c0*12))dp=1; for(int i=0;i<nd0;i++){u32 a=Dl[i]; if(a>=STK)continue; if(memcmp(M0+a,M+a,4)){ d=1; int lane=a>>2&3; u32 q=cw(WPC[a>>2]?WPC[a>>2]:LO)>>26; int vec=q==62||q==31; int junk=vec&&lane==3; if(!junk)dx=1; if(m==1){lanes|=1u<<(vec?lane:4); int s=0; while(s<npc&&pcs[s]!=WPC[a>>2])s++; if(s==npc&&npc<64)pcs[npc++]=WPC[a>>2];} } } if((u32)S.r[2].d[0]!=v0||S.f[0]!=f0){ if(m==1)oldret++; } }
        if(m==1){old+=d;oldxyz+=dx||dp;path+=dp;} else macd+=d||dp; } }
    restore: for(int i=0;i<nd;i++)if(K[Dl[i]>>2]==9){u32 a=Dl[i];memcpy(I+a,IMG+a,4);memcpy(M+a,IMG+a,4);memcpy((void*)(uintptr_t)a,IMG+a,4);} // image words written
   }
   if(getenv("COVPC")){char*e=getenv("COVPC");while(*e){u32 a=strtoul(e,&e,16);if(a>=fn->a&&a<fn->a+fn->size)printf(" %X:%d",a,cov[a>>2]);if(*e)e++;}printf("\n");}
   int c2=0,cc=0; for(u32 a=fn->a;a<fn->a+fn->size;a+=4){u32 w=cw(a); if(w>>25==0x25&&((w>>21&15)!=15)&&(w&63)!=56&&(w&0x7FC)!=0x3BC){c2++;cc+=cov[a>>2];}} 
   printf("%s runs %ld fail %ld (%s) | partial ops run %d/%d | TRANSLATION differs %ld (null %ld) %s | lanes lost: differs %ld, not only w: %ld, path %ld, v0/f0 %ld, lanes %s%s%s%s%s | mac 0: %ld\n",fn->name,good,fail,fw_,cc,c2,tr,nullp,tw,old,oldxyz,path,oldret,lanes&1?"x":"",lanes&2?"y":"",lanes&4?"z":"",lanes&8?"w":"",lanes&16?" scalar":"",macd);
   fflush(stdout); }

#ifdef MICRO
 printf("micro runs in the reference %ld\n",nmicro);
#endif
}
