/* Host test of src/pvr/gs_pvr.c ta_pack: random strip streams; covered pixels per triangle (centres, closed edges) equal
 * before and after, strips valid, returned bytes = the stored count. Run: tests/pvr/ta_pack.sh */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define TA_NLISTS 3
#define TA_CHUNK_SHIFT 7
#define TA_CHUNK 128
#define TA_NCHUNKS 32
#define PVR_CMD_VERTEX_EOL 0xF0000000u
typedef struct { uint32_t s[TA_NLISTS], e[TA_NLISTS]; } ta_seg_t;
uint8_t ta_pool[4096*32] __attribute__((aligned(32))); uint16_t ta_chunk[3][32];
#include "ta_pack.inc"
#define W 64
#define H 48
typedef struct { uint32_t hdr; uint32_t px[W*H]; } out_t;
static uint64_t img(ta_seg_t *sg,int ns,uint32_t *ent,uint32_t *sto){ /* order-dependent hash of (header, triangle uv tag, covered pixels) */
  uint64_t h=1469598103934665603ull;*ent=0;*sto=0;uint32_t hd=0,vs=28;
  for(int j=0;j<ns;j++){float v[64][3];uint32_t tg[64];int n=0;
   for(uint32_t i=sg[j].s[0];i<sg[j].e[0];i++){uint32_t*p=ta_at(0,i);(*ent)++;
    if(p[0]>>29!=7){if(n){puts("header in strip");exit(1);}if(p[0]>>29==4){hd=p[4];vs=16+(p[0]>>3&1?(p[0]&1?4:8):0)+(p[0]&4);}else h=(h^p[4])*1099511628211ull;continue;}
    memcpy(v[n],p+1,12);tg[n]=p[6];n++;
    if(p[0]>>28&1){if(n<3){puts("short strip");exit(1);}
      uint32_t u=0;for(int t=0;t<n-2;t+=6)u++;*sto+=12*u+vs*(n+2*(u-1));
      for(int t=2;t<n;t++){double ax=v[t-2][0],ay=v[t-2][1],bx=v[t-1][0],by=v[t-1][1],cx=v[t][0],cy=v[t][1];int any=0;
        double ar=(bx-ax)*(cy-ay)-(cx-ax)*(by-ay);if(ar==0)continue;
        for(int y=0;y<H;y++)for(int x=0;x<W;x++){double X=x+.5,Y=y+.5;double a=(bx-ax)*(Y-ay)-(X-ax)*(by-ay),b=(cx-bx)*(Y-by)-(X-bx)*(cy-by),c=(ax-cx)*(Y-cy)-(X-cx)*(ay-cy);
          if((a>=0&&b>=0&&c>=0)||(a<=0&&b<=0&&c<=0)){if(!any){any=1;h=(h^hd)*1099511628211ull;h=(h^tg[t-2])*1099511628211ull;h=(h^tg[t-1])*1099511628211ull;h=(h^tg[t])*1099511628211ull;}h=(h^(y*W+x))*1099511628211ull;}}}
      n=0;}}
   if(n){puts("open strip");exit(1);}}
  return h;}
int main(void){uint64_t tin=0,tout=0;
 for(int it=0;it<3000;it++){srand(it);for(int i=0;i<32;i++)ta_chunk[0][i]=i;for(int i=31;i>0;i--){int k=rand()%(i+1);uint16_t t=ta_chunk[0][i];ta_chunk[0][i]=ta_chunk[0][k];ta_chunk[0][k]=t;}
  ta_seg_t sg[3];uint32_t w=rand()%100;uint32_t tag=1;
  for(int j=0;j<3;j++){sg[j].s[0]=w;int ne=rand()%4;for(int q=0;q<ne*8;q++){
    if(!q||rand()%3==0){uint32_t*p=ta_at(0,w++);memset(p,0,32);if(q&&rand()%8==0){p[0]=0x20000000;p[4]=rand();p=ta_at(0,w++);memset(p,0,32);}p[0]=0x808C0000|(rand()&0xD);p[4]=rand();}
    int n=3+rand()%(rand()%3?3:18);float cx=rand()%(W*16+320)/16.f-10,cy=rand()%(H*16+320)/16.f-10,r=(rand()%4==0?20.f:rand()%2?0.6f:2.f);
    for(int k=0;k<n;k++){uint32_t*p=ta_at(0,w++);float x=cx+(rand()%257-128)/128.f*r,y=cy+(rand()%257-128)/128.f*r,z=1;if(rand()%3){x=(int)(x*16)/16.f;y=(int)(y*16)/16.f;}
      p[0]=k==n-1?0xF0000000:0xE0000000;memcpy(p+1,&x,4);memcpy(p+2,&y,4);memcpy(p+3,&z,4);p[6]=tag++;p[7]=0;}}
   sg[j].e[0]=w;}
  uint32_t e0,s0,e1,s1;uint64_t a=img(sg,3,&e0,&s0);uint32_t r=ta_pack(0,sg,3,W,H);uint64_t b=img(sg,3,&e1,&s1);
  if(a!=b||r!=s1){printf("FAIL it %d hash %d stored %u %u\n",it,a!=b,r,s1);return 1;}
  tin+=e0;tout+=e1;}
 printf("PASS 3000 streams, entries %llu -> %llu\n",(unsigned long long)tin,(unsigned long long)tout);return 0;}
