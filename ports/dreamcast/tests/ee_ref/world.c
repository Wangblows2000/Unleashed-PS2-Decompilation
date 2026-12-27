/* world.c (after world_gen.py's interpreter): steps of the physics world out of a RAM dump of a run, by the EE's own words; the chosen natives of src/game/asm_c
 * are run at each of their calls as well and compared: every word written, v0.  Usage and limits: world.sh */
#include <sys/mman.h>
#include <sys/personality.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <ucontext.h>
#include "nattab.h"
#define NNAT (int)(sizeof NAT/sizeof NAT[0])
static u32 g32(u32 a){u32 v;memcpy(&v,M+a,4);return v;} static f32 gf(u32 a){return wf(g32(a));}
u32 argv0[8];
static u32 NT[30000][2]; static int nnt;
static u32 psaddr(u32 t){ if(!nnt){FILE*f=fopen("nat.txt","r");while(fscanf(f,"%x %x",&NT[nnt][0],&NT[nnt][1])==2)nnt++;fclose(f);} for(int i=0;i<nnt;i++)if(NT[i][0]==t)return NT[i][1]; if(t==0x40000001)return 0; whyb=t; F("native without a PS2 address"); }
static void vif0(u32 a,u32 e){ e+=16; while(a<e){ u32 w=g32(a); a+=4; u32 c=w>>24&0x7F; if(c==0x4A){ int k=w>>16&255; if(!k)k=256; memcpy(MI[w&511],M+a,8*k); a+=8*k; } else if(c>7&&c!=0x10&&c!=0x11&&c!=0x13)F("vif0"); } }
/* ---- natives ---- */
f32 dc_vu0_vf[32][4],dc_vu0_acc[4],dc_vu0_q,dc_vu0_i,dc_vu0_sink[4]; u32 dc_vu0_vi[32],dc_ee_sa; volatile u32 dc_mips_argsp; u64 dc_mips_qarg[2];
f32 thunk_f; extern void shim(void);
__asm__(".text\n.globl shim\nshim: push %rbp\n mov %rsp,%rbp\n sub $0xE0,%rsp\n mov %edi,(%rsp)\n mov %esi,4(%rsp)\n mov %edx,8(%rsp)\n mov %ecx,12(%rsp)\n mov %r8d,16(%rsp)\n mov %r9d,20(%rsp)\n"
 " movss %xmm0,0x40(%rsp)\n movss %xmm1,0x44(%rsp)\n movss %xmm2,0x48(%rsp)\n movss %xmm3,0x4C(%rsp)\n movss %xmm4,0x50(%rsp)\n movss %xmm5,0x54(%rsp)\n movss %xmm6,0x58(%rsp)\n movss %xmm7,0x5C(%rsp)\n"
 " mov %r11d,%edi\n mov %rsp,%rsi\n lea 16(%rbp),%rdx\n call cthunk\n movss thunk_f(%rip),%xmm0\n leave\n ret\n");
static void vin(void){ memcpy(dc_vu0_vf,S.vf,sizeof dc_vu0_vf); memcpy(dc_vu0_acc,S.va,16); dc_vu0_q=S.q; dc_vu0_i=S.i; memcpy(dc_vu0_vi,S.vi,sizeof dc_vu0_vi); }
static void vout(void){ memcpy(S.vf,dc_vu0_vf,sizeof dc_vu0_vf); memcpy(S.va,dc_vu0_acc,16); S.q=dc_vu0_q; S.i=dc_vu0_i; memcpy(S.vi,dc_vu0_vi,sizeof dc_vu0_vi); }
static int inchk; static long nthunk;
u64 cthunk(u32 t,const u32*g,const u32*st){ const f32*x=(const f32*)(g+16); St k=S; u32 opc=pc; int d=depth; nthunk++;
  vout(); for(int i=0;i<6;i++)S.r[4+i].d[0]=SX(g[i]); S.r[10].d[0]=SX(st[0]); S.r[11].d[0]=SX(st[2]); for(int i=0;i<8;i++)S.f[12+i]=fw(x[i]);
  u32 sp=((u32)S.r[29].d[0]-0x400)&~15u; if(dc_mips_argsp>=0x10000)memcpy(M+sp,(void*)(uintptr_t)dc_mips_argsp,64); S.r[29].d[0]=sp; u32 as=dc_mips_argsp;
  callto(t); u64 v=S.r[2].d[0]; thunk_f=wf(S.f[0]); St e=S; vin(); S=k; memcpy(S.vf,e.vf,sizeof S.vf); memcpy(S.va,e.va,16); S.q=e.q; memcpy(S.vi,e.vi,sizeof S.vi); pc=opc; depth=d; dc_mips_argsp=as; return v; }
static u8*jit; static u32 jt[4096]; static int nji;
void*thunk_for(u32 a){ if((a>=0x40000000&&a<0x58000000)||a>=0x80000000)a=psaddr(a); else if(a>=0x58000000)return (void*)(uintptr_t)a; for(int i=0;i<nji;i++)if(jt[i]==a)return jit+16*i; if(nji>=4096)exit(1); u8*p=jit+16*nji; jt[nji++]=a; p[0]=0x41;p[1]=0xBB;memcpy(p+2,&a,4);p[6]=0xE9; s32 d=(s32)((u8*)shim-(p+11)); memcpy(p+7,&d,4); return p; }
void*mips_resolve(u32 a){return thunk_for(a);} void*mips_resolve_w(u32 a,u32 x,u32 y,u32 z){return thunk_for(a);} void*dc_ic_miss(void*c,u32 a){return thunk_for(a);} void*dc_ic_miss_w(void*c,u32 a,u32 x,u32 y,u32 z){return thunk_for(a);}
struct{volatile u32 key;void*volatile fn;} dc_rmemo[1024];
void mips_bad_jump(const char*f,u32 t){F("bad jump");} void mips_trap_insn(const char*i,const char*f){F("trap in a native");}
/* pages written by the native: a copy of each before its first write */
static u8 pg[0x2000]; static u32 dl[0x2000]; static int ndl; static u8*bk; static int prot;
static void segv(int s,siginfo_t*si,void*u){ uintptr_t a=(uintptr_t)si->si_addr; if(prot&&a>=0x10000&&a<HI){ u32 p=a>>12; if(!pg[p]){ pg[p]=1; dl[ndl++]=p; memcpy(bk+((u64)p<<12),(void*)((u64)p<<12),4096); mprotect((void*)((u64)p<<12),4096,3); return; } }
  { greg_t*const ip=&((ucontext_t*)u)->uc_mcontext.gregs[REG_RIP]; const u32 t=(u32)*ip; if((uintptr_t)*ip==a&&((t>=0x40000000&&t<0x57000000)||t>=0x80000000)){ *ip=(greg_t)(uintptr_t)thunk_for(t); return; } }   /* a call straight to the console's code */
  printf("SEGV %lX rip %llX pc %X\n",(long)a,(long long)((ucontext_t*)u)->uc_mcontext.gregs[REG_RIP],pc); fflush(stdout); _exit(2); }
static u32 SEL[64]; static int nsel; static struct{long n,bad,ret,stop,flt;}CT[64]; static int stepno;
typedef struct{u64 v;f32 f;}SR; typedef SR(*nfn)(u32,u32,u32,u32,u32,u32,u32,u32,f32,f32,f32,f32,f32,f32,f32,f32);
static int same(u32 x,u32 y){ return x==y||((x&0x7FFFFFFF)>0x7F800000&&(y&0x7FFFFFFF)>0x7F800000); }
static int chk(u32 t){ int k=-1; if(inchk)return 0; for(int i=0;i<nsel;i++)if(SEL[i]==t)k=i; if(k<0)return 0;
  void*f=0; for(int i=0;i<NNAT;i++)if(NAT[i].a==t)f=NAT[i].f; if(!f){printf("no native %X\n",t);exit(1);}
  St s0=S; u32 pc0=pc; int d0=depth; static u32 EA[1<<20],EV[1<<20]; const u32 sp=(u32)S.r[29].d[0]; jmp_buf sv; memcpy(&sv,&jb,sizeof jb);
  inchk=1; nj=0; jon=1; int stop=setjmp(jb); if(!stop)run(t); else { printf("EE words stop: %s %X %X\n",why,whya,whyb); fflush(stdout); exit(1);} jon=0; int n=nj; St s1=S;
  for(int i=0;i<n;i++){EA[i]=JA[i];memcpy(&EV[i],M+JA[i],4);} for(int i=n-1;i>=0;i--)memcpy(M+JA[i],&JO[i],4);
  S=s0; pc=pc0; depth=d0; vin(); dc_mips_argsp=sp; ndl=0; prot=1; mprotect((void*)0x10000,HI-0x10000,PROT_READ); SR r; r.v=0; r.f=0;
  int ns=setjmp(jb); if(!ns){ u32 a[8]; f32 x[8]; for(int i=0;i<8;i++){a[i]=S.r[4+i].d[0];x[i]=wf(S.f[12+i]);} r=((nfn)f)(a[0],a[1],a[2],a[3],a[4],a[5],a[6],a[7],x[0],x[1],x[2],x[3],x[4],x[5],x[6],x[7]); }
  prot=0; mprotect((void*)0x10000,HI-0x10000,3); CT[k].n++;
  /* expected image of the touched pages: the copy with the EE's words over it */
  static u8 ex[4096]; int bad=0; u32 show=0; char head[300]; snprintf(head,300,"step %d %X call %ld args %X %X %X %X %X %X",stepno,t,CT[k].n,(u32)s0.r[4].d[0],(u32)s0.r[5].d[0],(u32)s0.r[6].d[0],(u32)s0.r[7].d[0],(u32)s0.r[8].d[0],(u32)s0.r[9].d[0]);
  if(ns){CT[k].stop++; printf("%s: native stops: %s %X %X\n",head,why,whya,whyb);}
  /* words the EE wrote */
  for(int i=n-1;i>=0;i--){ u32 a=EA[i]; if((a>=STK&&a<sp)||a>=0x58000000)continue; if(!same(g32(a),EV[i])){ if(show++<6&&CT[k].bad<20)printf("%s: [%X] ours %08X EE %08X (%g %g)\n",head,a,g32(a),EV[i],gf(a),wf(EV[i])); bad++; } }
  /* words only ours wrote: page against its copy, but for the EE's words */
  for(int q=0;q<ndl;q++){ u32 p=dl[q]; memcpy(ex,bk+((u64)p<<12),4096); for(int i=0;i<n;i++)if(EA[i]>>12==p)memcpy(ex+(EA[i]&4095),&EV[i],4); for(int i=0;i<1024;i++){ u32 a=(p<<12)+4*i,e; if(a>=STK&&a<sp)continue; memcpy(&e,ex+4*i,4); int w=0; if(g32(a)!=e){ for(int j=0;j<n&&!w;j++)w=EA[j]==a; if(!w){ if(show++<6&&CT[k].bad<20)printf("%s: [%X] ours %08X, the EE leaves %08X\n",head,a,g32(a),e); bad++; } } } }
  if(bad)CT[k].bad++; if(!ns&&(u32)r.v!=(u32)s1.r[2].d[0])CT[k].ret++; { u32 rf; memcpy(&rf,&r.f,4); f32 ef=wf(s1.f[0]); u32 e0; memcpy(&e0,&ef,4); if(!ns&&!same(rf,e0))CT[k].flt++; }
  /* go on with the EE's result */
  for(int q=0;q<ndl;q++){ u32 p=dl[q]; memcpy((void*)((u64)p<<12),bk+((u64)p<<12),4096); pg[p]=0; } for(int i=0;i<n;i++)memcpy(M+EA[i],&EV[i],4); S=s1; pc=pc0; depth=d0; memcpy(&jb,&sv,sizeof jb); inchk=0; return 1; }
static int N;
/* every word the steps wrote against the next dump (NEXT): what our step left there; by the function that wrote it last */
static u32 fnof(u32 a){ u32 b=0; for(int i=0;i<nnt;i++)if(NT[i][1]<=a&&NT[i][1]>b)b=NT[i][1]; return b; }
static void next(const char*nm){ u8*B=calloc(1,HI); FILE*f=fopen(nm,"rb"); if(!f||fread(B,1,HI,f)!=HI){printf("no %s\n",nm);exit(1);} fclose(f); psaddr(0x40000000|1);
  long n=0,bad=0; static struct{u32 f;long n;}h[512]; int nh=0; for(u32 a=0x700000;a<STK;a+=4)if(WPC[a>>2]){ n++; u32 y; memcpy(&y,B+a,4); if(same(g32(a),y))continue; if(y>=0x40000000&&g32(a)<0x6FF1E4&&g32(a)>=LO)continue;
    bad++; const u32 w=fnof(WPC[a>>2]); int i=0; while(i<nh&&h[i].f!=w)i++; if(i==nh&&nh<512)h[nh++].f=w; if(h[i].n++<4)printf("  %06X wrote [%X] %08X, the dump has %08X (%g %g)\n",w,a,g32(a),y,gf(a),wf(y)); }
  printf("words written %ld, other in the next dump %ld:",n,bad); for(int i=0;i<nh;i++)printf(" %06X %ld",h[i].f,h[i].n); printf("\n"); }
/* bodies that move freely: user pointer, position */
static void bodies(const u32 w){ for(int q=0;q<2;q++)for(u32 j=0;j<g32(w+(q?0x38:0x2C));j++){ const u32 s=g32(g32(w+(q?0x34:0x28))+4*j); for(u32 k=0;k<g32(s+0x50);k++){ const u32 b=g32(g32(s+0x4C)+4*k); if(M[b+0xD8]==2)printf(" %X%s:%.3f,%.3f,%.3f",g32(b+0xC),q?"z":"",gf(b+0x130),gf(b+0x134),gf(b+0x138)); } } printf("\n"); }
/* PROXY=SELF,N,R,V: N moves of a character proxy (0x20F470, then what it stands on, 0x211A00), each from a place up to R metres (R/4 in height) from the dump's,
 * with a velocity up to V m/s in any direction; the first with the dump's own place and velocity */
static f32 pmrnd(void){ static u32 x=12345; x=x*1664525u+1013904223u; return (f32)(x>>8)*0x1p-23f-1.0f; }
static void put(u32 a,f32 v){ memcpy(M+a,&v,4); }
static void proxy(const char*e,f32 dt){ u32 self; int n; f32 R=0,V=0,p0[3]; if(sscanf(e,"%x,%d,%f,%f",&self,&n,&R,&V)<2){printf("PROXY?\n");exit(1);} for(int i=0;i<3;i++)p0[i]=gf(self+0x100+4*i);
  const u32 out=STK+0xF0000,dn=out+0x40; int hit=0,on=0,stop=0; f32 far=0;
  for(int q=0;q<n;q++){ if(q)for(int i=0;i<3;i++){ put(self+0x100+4*i,p0[i]+pmrnd()*(i==1?R/4:R)); put(self+0x110+4*i,pmrnd()*V); }
    f32 b[3],l=0; for(int i=0;i<3;i++)b[i]=gf(self+0x100+4*i)+gf(self+0x110+4*i)*dt;
    for(int k=0;k<2;k++){ memset(&S,0,sizeof S); S.r[28].d[0]=0x877F70; S.r[29].d[0]=STK+0xE0000; S.r[4].d[0]=self; S.f[12]=fw(dt); nins=0; depth=0; ncl=0; nca[0]=0; mode=0; stubs=0;
      if(k){ for(int i=0;i<32;i++)put(out+4*i,0); put(dn+4,-1.0f); S.r[5].d[0]=out; S.r[6].d[0]=dn; S.r[7].d[0]=0; }
      const int r=setjmp(jb); if(r){ if(stop++<5)printf("proxy %d: STOP %s pc %X %X\n",q,why,whya,whyb); break; } callto(k?0x211A00:0x20F470); }
    for(int i=0;i<3;i++)l+=fabsf(gf(self+0x100+4*i)-b[i]); if(l>0.001f)hit++; if(l>far)far=l; if(g32(out))on++; }
  printf("proxy moves %d: other than free flight %d (largest %g m), stands on something %d, stops %d\n",n,hit,far,on,stop); }
static void*work(void*z){
  u32 w=g32(g32(g32(0x872F48)+0x170)),sim=g32(w+8); printf("world %X sim %X vt %X active %d\n",w,sim,g32(sim),g32(w+0x2C)); f32 dt=wf(0x3D088888); fesetround(FE_TOWARDZERO); const int bod=getenv("BODIES")!=0; { const char*e=getenv("SHIFT"); int k; float d[3]; if(e&&sscanf(e,"%d,%f,%f,%f",&k,d,d+1,d+2)==4&&k>0){ int n=0,m=0; for(u32 j=0;j<g32(w+0x2C);j++){ const u32 s=g32(g32(w+0x28)+4*j); for(u32 i=0;i<g32(s+0x50);i++){ const u32 b=g32(g32(s+0x4C)+4*i);
      if(!(gf(b+0x19C)>0)||n++%k)continue; m++; for(int o=0x130;o<=0x150;o+=16)for(int x=0;x<3;x++){ f32 y=gf(b+o+4*x)+d[x]; memcpy(M+b+o+4*x,&y,4); } } } printf("shifted %d of %d free bodies\n",m,n); } }
  if(bod){printf("0:");bodies(w);}
  for(stepno=1;stepno<=N;stepno++){ memset(&S,0,sizeof S); S.r[28].d[0]=0x877F70; S.r[29].d[0]=STK+0xE0000; S.r[4].d[0]=sim; S.f[12]=fw(dt); nins=0; depth=0; ncl=0; nca[0]=0; mode=0; stubs=0;
    int r=setjmp(jb); if(r){printf("STOP %s pc %X %X after %ld\n",why,whya,whyb,nins); break;} run(0x5DDB70); if(bod){printf("%d: active %d",stepno,g32(w+0x2C));bodies(w);} }
  { const char*e=getenv("PROXY"); if(e)proxy(e,dt); }
  for(int i=0;i<nsel;i++)printf("%06X calls %ld, memory differs %ld, v0 differs %ld, f0 differs %ld (only what the function returns has a meaning), native stops %ld\n",SEL[i],CT[i].n,CT[i].bad,CT[i].ret,CT[i].flt,CT[i].stop);
  if(getenv("NEXT"))next(getenv("NEXT")); printf("steps %d, calls from natives %ld, active %d\n",stepno-1,nthunk,g32(w+0x2C)); return 0; }
int main(int c,char**v){ if(!(personality(0xffffffff)&ADDR_NO_RANDOMIZE)){ personality(ADDR_NO_RANDOMIZE); execv("/proc/self/exe",v); }   /* a random heap start can lie in the fixed blocks */
  N=atoi(v[1]); for(int i=2;i<c;i++)if(nsel<64)SEL[nsel++]=strtoul(v[i],0,16); IMG=calloc(1,HI); FILE*f=fopen(getenv("EE_ELF"),"rb");
  fseek(f,0x7534E8-0xD0000+0x200,0); fread(MI,8,256,f); fseek(f,0x753CF0-0xD0000+0x200,0); fread(MI[256],8,45,f); fseek(f,0x200,0); fread(IMG+LO,1,8006656,f); imgend=LO+8006656; fclose(f);
  if(mmap((void*)0x10000,HI-0x10000,3,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED|MAP_NORESERVE,-1,0)!=(void*)0x10000){perror("mmap");return 1;} mmap((void*)0x70000000,0x4000,3,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED,-1,0);
  jit=mmap((void*)0x57000000,65536,7,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED,-1,0); void*stk=mmap((void*)0x5E000000,16<<20,3,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED|MAP_NORESERVE,-1,0); bk=mmap(0,HI,3,MAP_PRIVATE|MAP_ANONYMOUS|MAP_NORESERVE,-1,0);
  M=0; P=calloc(HI/4+4,4); WPC=calloc(HI/4+4,4); cov=calloc(1,HI/4+4); Dl=calloc(16,4);
  f=fopen(getenv("MEM")?getenv("MEM"):"mem.bin","rb"); fseek(f,0x10000,0); fread((void*)0x10000,1,HI-0x10000,f); fclose(f); f=fopen("miss.bin","rb"); fread(MISS,1,0x2000,f); fclose(f);
  for(u32 p=STK>>12;p<HI>>12;p++)MISS[p]=0; memset((void*)(uintptr_t)STK,0,HI-STK);
  struct sigaction sa={0}; sa.sa_sigaction=segv; sa.sa_flags=SA_SIGINFO|SA_NODEFER; sigaction(SIGSEGV,&sa,0); sigaction(SIGBUS,&sa,0);
  pthread_attr_t at; pthread_attr_init(&at); pthread_attr_setstack(&at,stk,16<<20); pthread_t th; pthread_create(&th,&at,work,0); pthread_join(th,0); return 0; }
