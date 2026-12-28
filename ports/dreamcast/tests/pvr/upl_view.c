/* Host test of the texture path of src/pvr/gs_pvr.c: uploads, sets, views, CLUTs and VRAM as they are in the source (cut out by the
 * build lines), under random packets, draws, flips, movie bindings and asset loads. An oracle knows what lies at every GS block and
 * what a draw must get: texels, format, palette; nothing where the texture, its CLUT or a band is missing; the movie where one is
 * bound. VRAM of a frame in flight may not be freed; chains, counts and VRAM sums are checked every 16 steps.
 *   mkdir -p build-rh; sed -n '/^\/\* PVR vertex buffer: one/,/^\/\* -* render targets/p' src/pvr/gs_pvr.c |
 *     grep -v '^#define \(UPL_MAX\|VIEW_MAX\|RS_N\|ZMIN\) \|^_Static_assert(sizeof(upl_t)' > build-rh/upl_view_tex.inc
 *   sed -n '/^static void gif_layout/,/^}/p' src/pvr/gs_pvr.c > build-rh/upl_view_gif.inc
 *   cc -O2 -w -no-pie -fno-strict-aliasing -Ibuild-rh -Isrc/pvr -Isrc/platform tests/pvr/upl_view.c -o build-rh/upl_view && build-rh/upl_view [seed] [ops]
 * Planted faults it must catch: tex_view without nz, without khi, without the DT test, with a note for a banded view or for a CLUT outside the set;
 * pal_bind without the CLUT format bit of ub_t.pu or CSA in its test; pal_bind_new that leaves pu of units it writes, or a half palette valid whose units it writes; pal_bind that stamps only the first unit; upl_release or rs_free that leave pu; rs_wake without its test
 * of the order; pd_sync_run that takes a set with a gap as one span; pd_live that takes a set asleep for a live one;
 * pd_off (-DCALM=2) without the test for a gap, or that leaves PD_BIT; pd_sync_run or pd_pack that drop a moved set's older entries;
 * view_get_new without klo = 0; a page away whose snapshot keeps its number when the asset is written (snap_new out of mk).
 * Exit 0: all as expected. Run it also with -DCALM=1 and 2, -DVIEW_MAX=32 and 64 (view table full), -DGS_PVR_RUN_CHECK=1 (the self-check of
 * gs_pvr_runchk.h must agree with the oracle). */
#define _GNU_SOURCE
#include <stdint.h>
#define PVR_HOT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#ifndef UPL_MAX
#define UPL_MAX 352
#endif
#ifndef VIEW_MAX
#define VIEW_MAX 256
#endif
#ifndef VRAMSZ
#define VRAMSZ (512u<<10)
#endif
#ifndef RS_N
#define RS_N 176u
#endif
#ifndef CALM   /* 1: fewer flips, loads and bases: most packets known, most textures found by tex_view's note */
#define CALM 0
#endif
#define ZMIN 1e-8f
#define TA_NCHUNKS 4
#define TA_CHUNK 4
#define TA_NLISTS 3
#define DC_GS_PVR_VBUF (640u<<10)
typedef void *pvr_ptr_t; typedef uint32_t dc_dma_ticket;
static uint32_t dc_perf_lost, ta_guard_n;
typedef void kthread_t;                       /* vthd: one thread here */
#define thd_get_current() ((kthread_t *)0)
#define thd_get_label(t) ""
typedef struct { uint32_t frame_count; uint32_t vtx_buffer_used_max; } pvr_stats_t;
typedef struct { uint32_t w[8]; } pvr_poly_hdr_t; 
typedef struct { uint32_t cap_own, cap_other, cap_lost; } gs_pvr_stats_t;
typedef struct { pvr_ptr_t vram; uint32_t pvr_type; uint16_t w,h; uint32_t size; void *hdr_copy; } dc_tex;
#define DC_DMA_PVR 0
#define DC_DMA_VRAM64 0
#define dc_dma_pvr(...) 0
#define dc_dma_wait(...) ((void)0)
#define dc_texchk_upload(...) ((void)0)
#define dc_vm_note_consumed ((void(*)(uint32_t,uint32_t))0)
static uint32_t flips; static void pvr_get_stats(pvr_stats_t *s){ s->frame_count=flips; }
static void pvr_wait_ready(void){} static void pvr_wait_render_done(void){} static void ta_wait_idle(void){}
static int ta_is_open; static uint32_t dc_vu1_ta_sopen; static void dc_vu1_ta_close(void){}
static uint32_t pal[1024];
#undef pvr_set_pal_entry
static void pvr_set_pal_entry(int i, uint32_t v){ pal[i]=v; }
static uint32_t pal_now(void);
static uint32_t pal_fr[64], pal_over;   /* the frame whose draws read a unit; units written again in that frame */
static void ta_pal(uint32_t u, const uint32_t *e){ pal_over += pal_fr[u] && pal_fr[u] == pal_now(); for (int i = 0; i < 16; i++) pal[u * 16 + i] = e[i]; }
static inline uint32_t ta_udiv(uint32_t a, uint32_t b){ return a / b; }
/* vram: first fit, 32 B units */
static uint8_t *vram; static uint32_t vsz[VRAMSZ/32]; static uint32_t vfreeb=VRAMSZ;
static uint8_t used[VRAMSZ/32];
static uint32_t dc_pvrmem_largest(void){ uint32_t b=0,c=0; for(uint32_t i=1;i<VRAMSZ/32;i++){ if(!used[i]){ if(++c>b)b=c; } else c=0; } return b*32; }
static uint32_t pvr_mem_available(void){ return vfreeb; }
static void die(const char *m){ printf("FAIL %s\n",m); fflush(stdout); exit(1); }
static int nwrong; static void wrong(const char *m,uint32_t a){ if(++nwrong<=5) printf("WRONG %s %x\n",m,a); }
static pvr_ptr_t pvr_mem_malloc(uint32_t n){ n=(n+31)/32; uint32_t c=0; for(uint32_t i=1;i<VRAMSZ/32;i++){ if(!used[i]){ if(++c==n){ uint32_t s=i+1-n; memset(used+s,1,n); vsz[s]=n; vfreeb-=n*32; return vram+s*32; } } else c=0; } return NULL; }
static void inflight_free(uint8_t *p,uint32_t n);
static void pvr_mem_free(pvr_ptr_t p){ uint32_t s=((uint8_t*)p-vram)/32; if(!vsz[s]) die("double free"); inflight_free(p,vsz[s]*32); memset(used+s,0,vsz[s]); vfreeb+=vsz[s]*32; vsz[s]=0; }
static void pvr_txr_load(const void *s, void *d, uint32_t n){ memcpy(d,s,n); }
#define dc_cold_l2_release_idle ((uint32_t(*)(uint32_t))0)
#define dc_cold_l2_release_keep ((uint32_t(*)(uint32_t))0)
#define dc_cold_l2_release_span ((int(*)(uint32_t,int))0)
#define dc_vm_vraw_release ((uint32_t(*)(uint32_t))0)
#define dc_zvram_release ((uint32_t(*)(uint32_t))0)
#define dc_zvram_release_run ((uint32_t(*)(uint32_t))0)
#define PVR_TXRFMT_PAL8BPP (6<<27)
#define PVR_TXRFMT_PAL4BPP (5<<27)
#define PVR_TXRFMT_8BPP_PAL(x) ((x)<<25)
#define PVR_TXRFMT_4BPP_PAL(x) ((x)<<21)
#include <malloc.h>
#include "pvr_hash_bulk.h"
#include "pvrtex.h"
#include "dc_stats.h"
#define VU_SCLOSE() ((void)0)
#define VU_SCLOSE1() ((void)0)
#define DC_TP_SYNC() ((void)0)
#define ZV_RUN_MIN (512u<<10)
#define SCN_MAX_ 1
volatile uint32_t dc_dma_chain_serial;
int dc_vm_peek(uint32_t a,void*d,uint32_t n){ memcpy(d,(void*)(uintptr_t)a,n); return 0; }
/* the assets' pages: seen at P1 too (0x88000000); one look in four finds the page away */
static uint32_t apt_w[2],apt_n; const volatile uint32_t *dc_vm_apt(uint32_t a){ apt_n=apt_n*1103515245u+12345u; const uint32_t r=apt_n>>16; if(!(r&31)) return NULL; apt_w[0]=r&3?(a&~0xFFFFu):0; return apt_w; }
/* a page away: its snapshot's number, a new one when an asset is written (mk) and now and then; the sets are given to other pages too */
uint32_t dc_vm_snap_ser[8]; static uint32_t snap_c,snap_n; static void snap_new(void){ for(int i=0;i<8;i++) dc_vm_snap_ser[i]=++snap_c; }
unsigned dc_vm_snap_set(uint32_t a){ snap_n=snap_n*1103515245u+12345u; const uint32_t r=snap_n>>16; if(!(r&63)) snap_new(); return snap_c&&(r&7)?1+(r>>8)%8:0; }
void *__real_func_005041B0(void*k,int32_t s,void*n){return 0;}
int dc_gs_pvr_bind_dt_uv(uint32_t,uint32_t,const dc_tex*,float,float); void dc_gs_pvr_unbind(uint32_t);
#include "upl_view_tex.inc"
static int vram_drain(void){ return 0; }
static void tgt_invalidate_range(uint32_t a,uint32_t b){} 
#define tg0 tgr_lo
#define tg1 tgr_hi
static int tgt_overlaps_range(uint32_t a,uint32_t b){ return a<tg1&&tg0<b; }
static uint32_t gif_left; static struct { uint32_t words; uint8_t flg,nreg,ri,fast; uint32_t key; uint64_t regs; uint8_t rid[16]; } gif;
#include "upl_view_gif.inc"
void dc_gs_gif_stream(const uint64_t *p, uint32_t q){
  while(q){ if(gif_left){ uint32_t n=gif_left<q?gif_left:q; xfer_feed(p,n*16); gif_left-=n; p+=2*n; q-=n; continue; }
    const uint32_t *w=(const uint32_t*)p; uint32_t nl=w[0]&0x7FFF, flg=w[1]>>26&3;
    if(flg==2){ gif_layout(0,2,16); gif_left=nl; p+=2; q--; continue; }
    p+=2;q--; for(;nl;nl--,p+=2,q--) switch(((uint32_t*)p)[2]&255){ case 0x50: rl_sync(); gs.bitbltbuf=p[0];break; case 0x51: gs.trxpos=p[0];break; case 0x52: gs.trxreg=p[0];break; case 0x53: rl_sync(); gs.trxdir=p[0]; xfer_begin(); break; } } }
#include "gs_pvr_run.h"
#ifdef GS_PVR_RUN_CHECK
#include "gs_pvr_runchk.h"
#endif
/* ---- assets ---- */
#ifndef NA
#define NA 90
#endif
enum { K_T8B, K_PAL8, K_T4P, K_T4B, K_CT32, K_BAND, K_T8NC, K_N };
typedef struct { int kind,ntr,id; uint8_t *leaf; uint32_t off[2],nl[2],rrw[2],rrh[2],psm[2],blocks[2]; uint8_t psmt,tw,th; pvtx_rec_t T; uint32_t clutid; uint8_t data[4096+64]; uint32_t cl[256]; uint32_t cn; uint32_t *pkt[8]; int pd[8][2]; uint8_t built,other; } asset;
/* a banded texture of an odd id: its two halves in a packet each (the second at word 36), so its set holds the first half only */
#define SPLIT(X) ((X)->kind==K_BAND&&(X)->id&1)
/* other: packets whose 2nd transfer reads other bytes (no texture) */
static asset A[NA]; static uint8_t *lo;
static uint32_t rng; static uint32_t rnd(uint32_t n){ rng^=rng<<13; rng^=rng>>17; rng^=rng<<5; return rng%n; }
static uint32_t pal_now(void){ return frame_no; }
static void mk(int a,int id){   /* content by id: equal ids = equal records in different leaves */
  asset *X=&A[a]; uint32_t sv=rng; rng=id*2654435761u|1; rnd(2); int k=X->kind=rnd(K_N); X->id=id; pvtx_rec_t R[2]; memset(R,0,sizeof R); uint32_t src[2]={0,0};
  uint32_t nr=0; X->ntr=0; memset(X->data,0,sizeof X->data);
  int clut=k==K_T8B||k==K_PAL8||k==K_T4P||k==K_T4B;
  X->tw=X->th=4+rnd(2); X->psmt=k==K_CT32||k==K_BAND?0:k==K_T4P||k==K_T4B?0x14:0x13;
  uint32_t W=1u<<X->tw,H=W, by=X->psmt==0?W*H*4:X->psmt==0x13?W*H:W*H/2;
  uint32_t off=0; pvtx_rec_t *T;
  if(clut){ X->cn=X->psmt==0x13?256:16; for(uint32_t i=0;i<X->cn;i++)X->cl[i]=rnd(0x7fffffff); X->psm[0]=0; X->rrw[0]=X->cn==256?16:8; X->rrh[0]=X->cn==256?16:2; R[0].usize=X->cn*4; R[0].kind=PVTX_CLUT; R[0].fmt=X->cn; R[0].size=X->cn*4; R[0].hhi=id; R[0].hlo=X->clutid=id*77777u+5; R[0].aux=X->cn==256&&id&1?128:0; R[0].off=0; X->off[0]=0; off=X->cn*4; nr=1; }
  T=&R[nr]; X->psm[nr]=X->psmt; X->rrw[nr]=W; X->rrh[nr]=H; if(k==K_BAND){X->rrh[nr]=H/2;by/=2;} T->usize=by; T->kind=PVTX_TEX; T->psm=X->psmt; T->twth=X->tw|X->th<<4; T->hhi=id; T->hlo=id*99991u+3; X->off[nr]=off; src[nr]=off;
  T->size=X->psmt==0x14&&k==K_T4P?W*H/2:k==K_PAL8?W*H:W*H*2; T->off=clut?1024+0:0; T->fmt=(2u<<27)|rnd(16)*0; T->flags=rnd(3)|rnd(3)<<6; if(k==K_T8B||k==K_T4B||k==K_T8NC){T->flags|=PVTX_FL_BAKED;T->aux=X->clutid;} if(k==K_T8NC)T->aux=0; if(k==K_T4P)T->aux=0x10000|rnd(65536); if(k==K_BAND)T->flags|=0x10;
  for(uint32_t i=0;i<T->size;i++)X->data[i]=rnd(256); 
  nr++;
  if(k==K_BAND){ R[1]=(pvtx_rec_t){.hhi=id,.hlo=id*31u+9,.usize=by,.kind=PVTX_KNOWN,.aux=T->hlo}; T=&R[0]; X->psm[1]=0;X->rrw[1]=W;X->rrh[1]=H/2;X->off[1]=src[1]=by; nr=2; }
  X->T=*T; X->ntr=nr; uint32_t span=X->off[nr-1]+R[nr-1].usize;
  for(uint32_t i=0;i<nr;i++){X->nl[i]=R[i].usize/16;X->blocks[i]=(R[i].usize+255)/256;}
  uint8_t *L=X->leaf; snap_new(); memset(L,0,8192); pvn_stub_t *st=(void*)L; pvn_blk_t *B=(void*)(L+16); uint32_t dof=(16+40*nr+31+16)/32*32+16; B->nrec=nr;B->data_off=dof;B->svr_id=id; 
  for(uint32_t i=0;i<nr;i++) R[i].off+=dof; memcpy(B+1,R,nr*sizeof*R); memcpy((uint8_t*)(B+1)+nr*sizeof*R,src,nr*4);
  X->T.off=T->off; if(clut)memcpy(L+16+R[0].off,X->cl,X->cn*4); memcpy(L+16+T->off,X->data,T->size);
  st->magic=PVN_MAGIC; st->blk=16; st->span=span; st->check=(uint32_t)pvr_hash(B,16+36*nr); rng=sv; }
/* ---- model ---- */
static uint32_t dt_at; static int dt_on;   /* the movie: bound at a block until an upload goes over its 40 blocks */
static struct { uint32_t b0,b1; int a,k,gen; asset snap; } M[400]; static int nm;
static int nmiss,nfullv,ndraw,nok,npk_,nrun,nneg;
static void m_cut(uint32_t a,uint32_t b,int start){ int n=0; for(int i=0;i<nm;i++) if(start? !(M[i].b0>=a&&M[i].b0<b) : !(M[i].b0<b&&a<M[i].b1)) { if(n!=i)M[n]=M[i]; n++; } nm=n; }
static struct { uint8_t *p; uint32_t n,fr; } fl[4096]; static int nfl; static unsigned early;
static void inflight_free(uint8_t *p,uint32_t n){ uint32_t r=retired(); for(int i=0;i<nfl;i++) if(fl[i].fr>r&&fl[i].p<p+n&&p<fl[i].p+fl[i].n){ if(!S.zq_force) die("VRAM of a frame in flight freed"); early++; } }
/* a CLUT whose texture was written over: no TEX0 of the game names it any more, and it goes when its set moves (rs_pic); here a draw may still ask: it gets it or nothing */
static int alone(int m){ if(M[m].k||!M[m].snap.cn||M[m].snap.kind>K_T4B||M[m].snap.ntr!=2) return 0; for(int i=0;i<nm;i++) if(M[i].gen==M[m].gen&&M[i].k==1) return 0; return 1; }
static int m_at(uint32_t b){ for(int i=0;i<nm;i++) if(M[i].b0<=b&&b<M[i].b1) return i; return -1; }
/* -DKEEP_MARK: a packet written anew keeps the mark in its first tag (the game's writers clear it): must fail (reword) */
#ifdef KEEP_MARK
#define MARK(w) (w)[1]
#else
#define MARK(w) 0
#endif
static void build(asset *X,int a,int p){ uint32_t *w=X->pkt[p]; const uint32_t mark=MARK(w), mark2=MARK(w+36); (void)mark2; int xp=(a+p)&1;
  for(int i=0;i<X->ntr;i++){ uint32_t x=xp&&!i; memset(w,0,32*4); if(!i||SPLIT(X)) w[1]=i?mark2:mark; w[0]=0x10000005+x; w[3]=0x51000005+x; w[4]=3+x; w[5]=0x10000000; w[6]=0xE; w[9]=X->pd[p][i]|1u<<16|(uint32_t)X->psm[i]<<24; w[10]=0x50; uint32_t *z=w+12; if(x){ z[2]=0x51; z+=4; } z[0]=X->rrw[i]; z[1]=X->rrh[i]; z[2]=0x52; z[6]=0x53; z[8]=X->nl[i]|0x8000; z[9]=0x08000000; z[12]=0x30000000|X->nl[i]; z[13]=(uint32_t)(uintptr_t)(X->leaf+(i&&X->other>>p&1?8192:X->off[i])); z[15]=0x51000000|X->nl[i]; w=z+16; if(!i&&SPLIT(X)){ w[0]=0x60000000; w[1]=w[2]=w[3]=0; w=X->pkt[p]+36; } }
  w[0]=0x60000000;w[1]=w[2]=w[3]=0; X->built|=1<<p; }
/* what the game does to packets: written when the asset's list is made, over memory freed (another list's) or its own, then only
 * their destination addresses are patched (func_00539180: no notice) */
static void lists(int a){ int b=rnd(NA); asset*X=&A[a],*Y=&A[b];
  if(rnd(2)){ for(int p=0;p<8;p++){ uint32_t*t=X->pkt[p]; X->pkt[p]=Y->pkt[p]; Y->pkt[p]=t; }
    for(int p=0;p<8;p++){ build(X,a,p); build(Y,b,p); } }
  X->built=0; }
/* a packet written again in place where a known one is not read: another source for its second transfer */
static void reword(int a,int p){ asset*X=&A[a]; if(X->ntr==2&&X->built>>p&1){ X->other^=1<<p; build(X,a,p); } }
static void patch(int a,int p){ asset*X=&A[a]; int d=0x1000+(int)rnd(10)*24+(int)rnd(9)-X->pd[p][0]; uint32_t*q=X->pkt[p]; if(!(X->built>>p&1)||(X->ntr==2&&(X->pd[p][1]+d<0x1000||X->pd[p][1]+d>0x1100))) return;
  for(int i=0;i<X->ntr;i++){ X->pd[p][i]+=d; q[9]+=d; q=SPLIT(X)?X->pkt[p]+36:q+28+((q[0]&2)<<1); } }
/* packets go out alone or, in a burst, as one row (a model's texture list): the ones gs_pvr_upl_run stops at tag by tag, as dc_ps2hw.c tex_list does */
#ifndef ONE
#define ONE 0   /* 1: every packet by its own call, as before the rows: the same result for a seed */
#endif
static struct { uint32_t q[64]; asset *X[64]; uint8_t i0[64],i1[64],xp[64]; int n,open; } row; static int nrow,nstop;
static void row_out(void){ int k=0; while(k<row.n){
  uint32_t t=0; if(rnd(CALM>1?400:12)){ if(ONE) while(k+t<(uint32_t)row.n&&gs_pvr_upl_run(row.q+k+t,1)) t++; else t=gs_pvr_upl_run(row.q+k,row.n-k); } k+=t; nrun+=t; nrow+=t>1; if(k==row.n) break; nstop+=t>0;
  uint32_t*q=(uint32_t*)(uintptr_t)row.q[k]; asset*X=row.X[k];
  for(int i=row.i0[k];i<row.i1[k];i++){ uint32_t x=row.xp[k]&&!i; dc_gs_gif_stream((uint64_t*)(q+4),5+x); q+=24+4*x; dc_gs_gif_stream((uint64_t*)(uintptr_t)q[1],X->nl[i]); q+=4; } k++; } row.n=0; }
static void packet(int a,int p){ asset*X=&A[a]; if(!(X->built>>p&1)) build(X,a,p);
  const int xp=(a+p)&1, np=SPLIT(X)?2:1;
  for(int h=0;h<np;h++){ npk_++; const int k=row.n++; row.q[k]=(uint32_t)(uintptr_t)(X->pkt[p]+36*h); row.X[k]=X; row.xp[k]=xp; row.i0[k]=h; row.i1[k]=np==2?h+1:X->ntr; if(!row.open||row.n==64) row_out(); }
  for(int i=0;i<X->ntr;i++){ uint32_t b=X->pd[p][i]; if(dt_on&&b<dt_at+40&&dt_at<b+X->blocks[i]) dt_on=0; m_cut(b,b+X->blocks[i],0); M[nm].b0=b;M[nm].b1=b+X->blocks[i];M[nm].a=a;M[nm].k=i;M[nm].snap=*X;M[nm].gen=npk_;if(i&&X->other>>p&1)M[nm].snap.kind=K_T8NC;nm++; } }
static void draw(uint32_t tbp0,unsigned psm,unsigned tw,unsigned th,uint32_t cbp,unsigned csa){
  view_t *V; const unsigned cpsm=rnd(16)?0:2; ndraw++; int unit=-3; uint32_t vf0=S.vram_fail, vs0=S.vram_short;
  V=tex_view(tbp0|(uint64_t)psm<<20|(uint64_t)tw<<26|(uint64_t)th<<30|(uint64_t)cbp<<37|(uint64_t)cpsm<<51|(uint64_t)csa<<56|(uint64_t)!rnd(8)<<34,1);
  if(V&&V->pal){ unit=pal_bind(cbp,csa,cpsm,V->pal==8?256:16); if(unit<0) V=NULL; else { V->alpha=1; V->fmt=unit; } }
  if(dt_on&&tbp0==dt_at&&psm!=0x13){ if(!V||!V->dt) wrong("movie not drawn",tbp0); return; }
  if(V&&V->dt){ wrong("movie drawn",tbp0); return; }
  /* what lies there: X the texture whose record this draw names, C its CLUT */
  int m=m_at(tbp0), c=m_at(cbp); const asset *X=m>=0&&M[m].b0==tbp0?&M[m].snap:NULL; if(X&&(M[m].k!=(X->ntr==2&&X->kind!=K_BAND?1:0))) X=NULL;
  const asset*C=!cpsm&&c>=0&&   /* (every CLUT here is CT32: with a 16-bit CPSM there is none) */
  M[c].b0==cbp&&M[c].k==0&&M[c].snap.cn&&(M[c].snap.kind<=K_T4B)?&M[c].snap:NULL;
  if(X&&(X->psmt!=psm||X->tw!=tw||X->th!=th)) X=NULL;
  if(X) switch(X->kind){ case K_T8B: case K_T4B: if(!C||C->clutid!=X->T.aux) X=NULL; break; case K_PAL8: case K_T4P: if(!C) X=NULL; break; case K_T8NC: X=NULL; break;
     case K_BAND: { int b=m_at(tbp0+X->blocks[0]); if(b<0||M[b].b0!=tbp0+X->blocks[0]||M[b].k!=1||M[b].snap.kind!=K_BAND||M[b].snap.id!=X->id) X=NULL; } }
  if(V&&!X){ wrong("drawn, nothing expected",tbp0); return; }
  if(!V&&X&&C&&alone(c)){ nneg++; return; }
  if(!V&&X){ nmiss++; if(unit!=-1&&S.vram_fail==vf0&&S.vram_short==vs0&&view_live<VIEW_MAX) wrong("not drawn",tbp0); return; }   /* else: a table or VRAM full of this frame's */
  if(!V){ nneg++; return; }
  tv_ci=-1;   /* (stale after a baked view found by its note: nothing binds a palette then) */
  if(V->baked&&(V->csa!=csa||V->cseq!=upl[clut_upl(cbp,0)].seq)) wrong("bound to another CLUT upload",tbp0);
  if(memcmp((uint8_t*)V->vram+V->toff,X->data,X->T.size)) wrong("texels",tbp0);
  if(V->w!=1u<<tw||V->h!=1u<<th||(V->kb&3)!=(X->T.flags>>6)||V->ns) wrong("view size / amin",tbp0);
  int wp=X->kind==K_PAL8?8:X->kind==K_T4P?4:0; if(V->pal!=wp){ wrong("palette kind",tbp0); return; }
  if(!wp&&(V->fmt!=(X->T.fmt)||V->alpha!=((X->T.flags&3)!=0))) wrong("format / alpha",tbp0);
  if(wp){ uint32_t nc=wp==8?(C->cn==256&&C->id&1?128:256):16;   /* (every other palette of 256 uses 128: half a bank) */
    for(uint32_t i=0;i<nc;i++){ uint32_t b=(C->cn>=256?csa*16:0)+i; if(pal[unit*16+i]!=(b<C->cn?C->cl[b]:0)){ wrong("palette",tbp0); break; } } if(pal_over){ wrong("palette unit written while its frame uses it",tbp0); pal_over=0; } for(uint32_t i=0;i<nc/16;i++) pal_fr[unit+i]=frame_no; if(wp==4&&V->amask!=(X->T.aux&0xffff)) wrong("amask",tbp0); }
  if(V->last_used!=frame_no) wrong("last_used",tbp0);
  if(nfl<4096){ fl[nfl].p=(uint8_t*)V->vram+V->toff; fl[nfl].n=X->T.size; fl[nfl++].fr=frame_no; }
  nok++; }
static void inv(void){ pd_sync();
 int lv=0; static uint8_t in[VIEW_MAX]; memset(in,0,sizeof in);
  for(int i=0;i<UPL_MAX;i++){ int n=0,last=-1; if(!ub[i].b1){ if(upl[i].vhead) die("views on a free slot"); continue; } for(uint16_t k=upl[i].vhead;k;k=views[k-1].unext){ view_t*v=&views[k-1]; if(++n>VIEW_MAX) die("chain loop"); if(in[k-1]++) die("view in two chains"); if(v->upl!=i) die("view upl"); if(v->vidx<last) die("chain order"); last=v->vidx; if(v->state==1&&v->borrow&&v->vram!=upl[i].vram) die("stale vram"); lv+=!v->ghost; } }
  for(int k=0;k<npv;k++) if(views[k].dt) lv++;
  if(lv!=view_live) die("view_live"); int al=0; for(int i=0;i<nm;i++) al+=alone(i); if((nus>nm||nus<nm-al)&&!(warned[0]&16)) die("table size");
  uint32_t vt=0; for(int i=0;i<UPL_MAX;i++) vt+=upl[i].vbytes; for(int j=0;j<npark;j++) vt+=park[j].b32*32; if(vt!=vram_tex) die("vram_tex"); if(vt+vram_zq!=VRAMSZ-vfreeb) {printf("vt %u zq %u used %u nzq %d\n",vt,vram_zq,VRAMSZ-vfreeb,nzq);die("vram leak");}; }
static void flip(void){ flips+=rnd(4)?1:rnd(3); fc_snap[frame_no&7]=flips; frame_no++; pd_sync(); park_age(); zq_reap(); uint32_t r=retired(); int n=0; for(int i=0;i<nfl;i++) if(fl[i].fr>r) fl[n++]=fl[i]; nfl=n; }
int main(int c,char**v){ tgr_chg=0; tg0=tg1=0; rng=c>1?atoi(v[1]):1; long ops=c>2?atol(v[2]):300000; int nbase=CALM?5:10, ids=80;
  lo=mmap((void*)0x08000000,1<<21,3,MAP_SHARED|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE,-1,0); if(lo!=MAP_FAILED&&mremap(lo,0,1<<21,MREMAP_MAYMOVE|MREMAP_FIXED,(void*)0x88000000ul)==MAP_FAILED) return 9; vram=mmap(0,VRAMSZ+65536,3,MAP_PRIVATE|MAP_ANONYMOUS|MAP_32BIT,-1,0); if(lo==MAP_FAILED||vram==MAP_FAILED) return 9;
  static uint32_t pb_[NA][8][80] __attribute__((aligned(16))); for(int i=0;i<VIEW_MAX;i++) views[i].upl=-1;
  for(int a=0;a<NA;a++){ A[a].leaf=lo+a*16384; for(int i=0;i<8192;i++) A[a].leaf[8192+i]=(uint8_t)(i*7+(i>>8)*31+a*13+0x55); mk(a,1+rnd(ids)); for(int p=0;p<8;p++) A[a].pkt[p]=pb_[a][p]; }
  uint32_t base[32]; for(int i=0;i<32;i++) base[i]=0x1000+i*24;
  #define SETP(a) for(int p=0;p<8;p++){ asset*X=&A[a]; uint32_t b=base[rnd(nbase)]+(rnd(6)?0:rnd(9)); X->pd[p][0]=b; X->pd[p][1]=X->kind==K_BAND||rnd(4)?b+X->blocks[0]:base[rnd(nbase)]+12; if(X->pd[p][1]<X->pd[p][0]+(int)X->blocks[0]&&X->pd[p][0]<X->pd[p][1]+(int)X->blocks[1]) X->pd[p][1]=b+X->blocks[0]; \
    if(X->ntr==2&&X->kind!=K_BAND&&!rnd(4)){ X->pd[p][1]=b; X->pd[p][0]=b+X->blocks[1]+(rnd(3)?0:rnd(9)); } \
    if(CALM>1&&p) X->pd[p][1]=X->pd[p][0]+X->pd[0][1]-X->pd[0][0]; }   /* the game's layout: the CLUT first and lowest, its texture right behind it; one in four the other way round */
  for(int a=0;a<NA;a++) SETP(a)
  int win=0; static dc_tex dt={(void*)64,3u<<27,512,256,0,0}; int bound=0;
  for(long o=0;o<ops;o++){ uint32_t w=rnd(100);
    if(w<45){ int a=(win+rnd(CALM?12:24))%NA; packet(a,rnd(rnd(3)?2:8)); if(rnd(2)){ row.open=rnd(3)!=0; for(int r=rnd(CALM>1?60:CALM?24:8);r--;) packet((win+rnd(CALM>1?16:6))%NA,CALM>1?rnd(3):0); row_out(); row.open=0; }   /* more textures than draws: put off (pd); 2: an asset's packets for several addresses, its uploads always as far apart, as the game's (pd_off) */
      if(rnd(3)){ int m=nm-1; if(m>=0){ asset*X=&M[m].snap; int t=X->ntr==2&&X->kind!=K_BAND; uint32_t tb=M[m].b0, cb=tb; if(X->kind==K_BAND) tb=M[m-1].b0; else if(t) cb=M[m-1].b0; draw(tb,X->psmt,X->tw,X->th,cb,X->kind==K_PAL8&&!rnd(4)?rnd(3):0); } } }
    else if(w<85){ if(nm){ int m=rnd(nm),k=rnd(nm); asset*X=&M[m].snap; draw(rnd(20)?M[m].b0:M[m].b0+rnd(4),rnd(20)?X->psmt:0x13,X->tw-(rnd(20)==0),X->th,M[k].b0,rnd(8)?0:rnd(4)); } }
    else if(w<92) dc_dma_chain_serial++;
    else if(w<93) { dc_dma_chain_serial++; if(rnd(3)) patch(rnd(NA),rnd(8)); else reword((win+rnd(24))%NA,rnd(2)); }
    else if(w<97) { dc_dma_chain_serial++; if(CALM&&rnd(8)) continue; flip(); if(!rnd(6)) win=rnd(NA); }
    else if(w==97){ dc_dma_chain_serial++; if(CALM&&rnd(4)) continue; int same=rnd(2), a=same?(win+rnd(24))%NA:rnd(NA); const asset O=A[a];   /* leaf freed, another loaded there */
      int t=0; do mk(a,1+rnd(ids)); while(same&&t++<200&&(A[a].id==O.id||A[a].kind!=O.kind||A[a].ntr!=O.ntr||SPLIT(&A[a])!=SPLIT(&O)||memcmp(A[a].rrw,O.rrw,sizeof O.rrw)||memcmp(A[a].rrh,O.rrh,sizeof O.rrh)||memcmp(A[a].off,O.off,sizeof O.off)));
      if(!same||t>200) { SETP(a) lists(a); } }                                                 /* of the same shape: its packets fit the new one */
    else if(w==98){ uint32_t b0=base[rnd(nbase)]+rnd(8),b1=b0+1+rnd(20); int no=0, bm=-1; pd_sync(); asset B; uint32_t bt=0;
      for(int m=0;m<nm;m++) if(M[m].k==1&&M[m].snap.kind==K_BAND&&rnd(2)) bm=m;               /* the second band of a texture just drawn goes */
      if(bm>=0){ B=M[bm].snap; b0=M[bm].b0; b1=b0+1; bt=b0-B.blocks[0]; draw(bt,0,B.tw,B.th,bt,0); pd_sync(); }
      for(int k=us_lt(b0),e=us_lt(b1);k<e;k++) no=us_put(uo,no,us[k]); for(int k=0;k<no;k++) if(ub[uo[k]].set) upl_sleep(uo[k]); else upl_release(uo[k]); CM(cm_cut(b0,b1)); m_cut(b0,b1,1); if(bm>=0) draw(bt,0,B.tw,B.th,bt,0); }
    else { if(bound){ dc_gs_pvr_unbind(bound); bound=dt_on=0; } else if(!rnd(CALM>1?40:3)){ bound=0x1000+24*rnd(nbase); if(dc_gs_pvr_bind_dt(bound,40,&dt)) bound=0;
           else { dt_at=bound; dt_on=1; int m=m_at(bound); asset*X=m>=0?&M[m].snap:NULL; draw(bound,X&&X->psmt!=0x13?X->psmt:0,X?X->tw:9,X?X->th:9,bound,0); } } if(rnd(3)==0){ tg0=0x1000+rnd(200); tg1=tg0+rnd(30);} else tg0=tg1=0; }
    if(!(o&15)) inv(); }
#ifdef GS_PVR_RUN_CHECK
  printf("self-check: %u packets, %u views, %u differences | ",ck.run,ck.view,ck.bad); if(ck.bad) nwrong++;
#endif
  printf("%d draws: %d as expected, %d with nothing to draw, %d short of a table | %d packets, %d whole, %u known (%u differ), %u views by note, %u moved, %u given to the copy, %u put off in %u looks, %u woken, %u learned | views peak %u: %s\n",
         ndraw,nok,nneg,nmiss,npk_,nrun,rc_s.known,rc_s.kbad,rc_s.tv,rc_s.move,rc_s.twin,rc_s.put,rc_s.sync,rc_s.wake,rc_s.no,view_peak,nwrong||rc_s.kbad?"WRONG":"equal"); return nwrong||rc_s.kbad; }
