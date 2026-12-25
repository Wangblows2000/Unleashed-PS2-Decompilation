#include "emu.h"
#include "micro.h"
#include "dc_vu1.h"
u32 ld32(int m,u32 a){return 0;} void st32(int m,u32 a,u32 v,u32 k){} u32 code(u32 a){return 0;}
dc_vq_t dc_vu0_data[256]; extern const dc_vu1_prog_t dc_vu0_progs[]; extern const unsigned dc_vu0_nprogs; void dc_vu1_xgkick(dc_vu1_t*v,uint32_t q){}
static u64 rs=88172645463325252ull; static u32 rnd(void){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs>>16;}
static f32 rf(int k){ u32 r=rnd()%(k?20:400); if(r==0)return 0; if(r==1)return 1; if(r==2)return -1; if(r==3&&k)return wf(0x80000000u); f32 v=((rnd()&0xFFFFFF)/16777216.0f*2-1); return r<6?v*100:v; }
int main(int c,char**v){ fesetround(FE_TOWARDZERO); FILE*f=fopen(getenv("EE_ELF"),"rb"); fseek(f,0x7534E8-0xD0000+0x200,0); fread(MI,8,256,f); fseek(f,0x753CF0-0xD0000+0x200,0); fread(MI[256],8,45,f);
 static const int E[]={0,21,44,121,134,182,221,241,257,283}; long tot=0; static u8 pcs[512]; int show=c>2;
 for(int e=0;e<10;e++){ long bad=0,b1=0,macb=0,unk=0,skip=0; char msg[200]=""; int N=atoi(v[1]);
  for(int it=0;it<N;it++){ static St s,o; static dc_vu1_t d; memset(&s,0,sizeof s); for(int i=1;i<32;i++)for(int l=0;l<4;l++)s.vf[i][l]=rf(it&1); if(it&2)for(int l=0;l<4;l++)s.vf[17][l]=1; for(int l=0;l<4;l++)s.va[l]=rf(1); s.q=rf(1); for(int i=1;i<16;i++)s.vi[i]=rnd()&0xFFFF; s.vf[0][3]=1; s.mac=rnd()&255;
   memset(&d,0,sizeof(d)-sizeof d.mem); memcpy(d.vf,s.vf,sizeof s.vf); memcpy(d.acc,s.va,16); d.q=s.q; for(int i=0;i<16;i++)d.vi[i]=s.vi[i]; d.mac=s.mac;
   if(vumicro(&s,E[e])){unk++;continue;} u32 pc=E[e]; int rc=0; for(int g=0;g<50;g++){ int k=-1; for(unsigned p=0;p<dc_vu0_nprogs;p++)if(pc>=dc_vu0_progs[p].addr&&pc<dc_vu0_progs[p].addr+dc_vu0_progs[p].num)k=p; if(k<0){rc=-9;break;} rc=dc_vu0_progs[k].fn(&d,pc); if(rc<0)break; pc=rc; }
   if(rc!=-1){bad++;snprintf(msg,200,"rc %d pc %u",rc,pc);continue;}
   int x=0; char m[200]; 
   #define SAME(p,q) (fw(p)==fw(q)||(p!=p&&q!=q)||(p==0&&q==0))
   for(int i=1;i<32&&!x;i++)for(int l=0;l<4;l++)if(!SAME(s.vf[i][l],d.vf[i][l])){x=1;snprintf(m,200,"case %d vf%d.%c ref %08X tr %08X",it,i,"xyzw"[l],fw(s.vf[i][l]),fw(d.vf[i][l]));break;}
   if(!x)for(int l=0;l<4;l++)if(!SAME(s.va[l],d.acc[l])){x=2;snprintf(m,200,"case %d acc%d",it,l);break;} if(!x&&!SAME(s.q,d.q)){x=2;snprintf(m,200,"case %d q %08X %08X",it,fw(s.q),fw(d.q));} if(!x)for(int i=1;i<16;i++)if(s.vi[i]!=d.vi[i]){x=2;snprintf(m,200,"case %d vi%d %X %X",it,i,s.vi[i],d.vi[i]);break;}
   if(x){ if(x==1)bad++; else b1++; if(!msg[0]||x==1)strcpy(msg,m);} macb+=s.mac!=(d.mac&255); }
  printf("entry %3d: %d runs, unknown %ld, VF differs %ld, only ACC/Q/VI %ld, final MAC %ld  %s\n",E[e],N,unk,bad,b1,macb,msg); }
}
