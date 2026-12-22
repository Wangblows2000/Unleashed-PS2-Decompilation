/* PS2 VU1 on SH-4: data-memory model, VIF1 UNPACK/MPG/MSCAL handling, dispatch to build-time translated microprograms
 * (tools/vu1c.py output) and XGKICK -> GIF.  No runtime interpretation: an MPG upload is matched by content hash to a
 * translated chunk; unknown uploads are logged and their programs are skipped.
 * Hooks for dc_ps2hw.c: replace the VIF1 "MPG" / "UNPACK" / "MSCAL" cases in dc_vif1_stream() with
 *     int n = dc_vu1_vifcode(code, w, nwords);  if (n >= 0) { w += n; nwords -= n; continue; }
 * (returns number of 32-bit data words consumed after the vifcode, or -1 if the code is not a VU1/VIF-register code.)
 */
#ifndef DC_VU1_H
#define DC_VU1_H
#include <stdint.h>

/* SH-4 target test: sh-elf-gcc -m4-single defines __sh__ / __SH4_SINGLE__, never __SH4__. */
#if defined(__sh__) && !defined(DC_VU_SH4)
#define DC_VU_SH4 1
#endif
/* stage profile (tests only, -DDC_VU1N_SPROF, SH-4): raw TMU2 ticks (Pck / 4: 80.2 ns) per stage, calls per stage,
 * vertices of the native batches (tests/vu1/vstress.c prints them per phase) */
#if defined(DC_VU1N_SPROF) && defined(DC_VU_SH4)
extern uint64_t dc_vu1n_sp[29]; extern uint32_t dc_vu1n_spc[29], dc_vu1n_spv;
static inline uint32_t dc_sp_rd(void) { return *(volatile uint32_t *)0xFFD80024u; }
static inline void dc_sp_acc(int k, uint32_t t0) {
    const uint32_t t1 = dc_sp_rd();
    dc_vu1n_sp[k] += t0 >= t1 ? t0 - t1 : t0 + *(volatile uint32_t *)0xFFD80020u - t1; dc_vu1n_spc[k]++;
}
#define SP_T(t) const uint32_t t = dc_sp_rd()
#define SP_ACC(k, t) dc_sp_acc(k, t)
#else
#define SP_T(t) ((void)0)
#define SP_ACC(k, t) ((void)0)
#endif

typedef union { float f[4]; uint32_t u[4]; uint64_t q[2]; } dc_vq_t;

typedef struct dc_vu1 {
    float vf[32][4] __attribute__((aligned(32)));
    float acc[4], q, p, i;
    uint32_t vi[16];
    uint32_t mac, status, clip, r;
    uint32_t tops, itop;                 /* values seen by XTOP / XITOP in the running program */
    uint32_t tpc;                        /* resume address for MSCNT (instruction after the E-bit delay slot) */
    uint32_t miss_pc;                    /* last entry/JR target that had no translated label */
    dc_vq_t mem[1024] __attribute__((aligned(32)));   /* VU1 data memory, 16 KiB */
} dc_vu1_t;

typedef int (*dc_vu1_fn)(dc_vu1_t *v, uint32_t pc);
typedef struct { uint32_t key; uint16_t addr, num; dc_vu1_fn fn; } dc_vu1_prog_t;   /* sorted by key */
extern const dc_vu1_prog_t dc_vu1_progs[];
extern const unsigned dc_vu1_nprogs;

extern dc_vu1_t dc_vu1;

void dc_vu1_init(void);                  /* FBRST reset: clears VIF1 state, micro memory map */
/* Handle one VIF1 code. data = words following the code, avail = words available. Returns words consumed or -1. */
int  dc_vu1_vifcode(uint32_t code, const uint32_t *data, uint32_t avail);
/* VIF1: every complete code (+ payload) of w[0..nwords) as vif_stream's per-code path would handle it; returns the words
 * consumed (stops before DIRECT*, a split payload or an unhandled code).  cl / wl: the caller's snooped STCYCL. */
uint32_t dc_vu1_vif1_run(const uint32_t *w, uint32_t nwords, unsigned *vifcnt, unsigned *ubytes, unsigned *mbytes,
                         uint32_t *cl, uint32_t *wl);
void dc_vu1_report(void);                /* "VU1:" cumulative counters line (dc_ps2hw.c report) */
void dc_vu1_run(uint32_t entry);         /* start VU1 at micro address (MSCAL semantics for TOPS/ITOP not applied) */
void dc_vu1_xgkick(dc_vu1_t *v, uint32_t qaddr);

/* Provided by dc_ps2hw.c (must be non-static): feed a GIF packet (qwc quadwords) to the PowerVR2 backend. */
extern void dc_gif_stream(const uint64_t *p, uint32_t qwc);

/* statistics */
typedef struct { unsigned mpg, mpg_unknown, mscal, runs, dispatch_miss, unpack, xgkick, progs_used; uint32_t last_unknown_key, last_miss_key, last_miss_pc;
                 unsigned native, native_fallback, ta_direct, native_lib, lib_clip, native_cull, cull_lib, cull_bf, cull_bf_tris,
                 ta_tris, ta_adc; } dc_vu1_stats_t;   /* native: batches run by a
                                                                       * dc_vu1_native.c kernel; native_fallback: kernel entries
                                                                       * handed back; ta_direct: kernel packets converted into
                                                                       * the TA pool (dc_vu1_ta.h) instead of XGKICKed;
                                                                       * native_lib: native batches that took the library path
                                                                       * (a vertex outside the guard band); lib_clip:
                                                                       * triangles the library path clipped; native_cull:
                                                                       * batches dropped whole (direct TA path: every vertex
                                                                       * beyond one edge of the drawn area or behind) */
extern dc_vu1_stats_t dc_vu1_stats;
/* Reached VU1 programs (hot/cold code split, tests/vu1/vu1_hot.py): dispatches per dc_vu1_progs[] index.  Unless
 * DC_VU1_NO_TRACE, the serial console gets one line per program at its first upload ("VU1MPG vu1c_<key> ...", or
 * "VU1MPG unknown key ..." for an upload without a translation) and at its first dispatch ("VU1USE vu1c_<key> first
 * call #<n> (run <r>)"), and one "VU1CTX" line per distinct run context (thread, SR.IMASK, IRQ). */
#define DC_VU1_MAXPROG 512
extern uint32_t dc_vu1_prog_calls[DC_VU1_MAXPROG];

/* Native kernels (dc_vu1_native.c; docs/VU1.md "Native kernels").  With DC_VU1_NATIVE != 0 (default) dc_vu1_run calls
 * fn(v, pc) before a program's translated chunk: it returns -1 (batch done: GIF kicked, TPC and the carried registers
 * set), 0 (pc is not its batch entry) or 1 (batch it does not cover, e.g. a vertex outside the guard band: nothing the
 * program reads was changed, the translated program runs it).  The table is weak: without dc_vu1_native.o linked every
 * program runs translated.  dc_vu1_native_on = 0 switches the kernels off at run time (tests). */
#ifndef DC_VU1_NATIVE
#define DC_VU1_NATIVE 1
#endif
typedef int (*dc_vu1n_fn)(dc_vu1_t *v, uint32_t pc);
typedef struct { uint32_t key; dc_vu1n_fn fn; } dc_vu1n_t;               /* sorted by key (= dc_vu1_prog_t.key) */
extern const dc_vu1n_t dc_vu1_natives[] __attribute__((weak));
extern const unsigned dc_vu1_nnatives __attribute__((weak));
extern int dc_vu1_native_on;
/* dc_vu1_native.c, for kernels in other files: the batch's GIF packet (tag at qword tagqw, n PACKED ST / RGBAQ / XYZF2
 * vertices) to the direct TA path, else XGKICK; dc_vu1n_xgkick: any other packet (closes an open TA strip batch first) */
void dc_vu1n_kick(dc_vu1_t *v, uint32_t tagqw, uint32_t n);
void dc_vu1n_xgkick(dc_vu1_t *v, uint32_t addr);
int dc_vu1n_kick_relaxed(dc_vu1_t *v, uint32_t tagqw, uint32_t n);
/* a packet from any buffer (tag + n vertices of 12 words) to the direct TA path: PRIM 4 strip / PRIM 5 fan, joining
 * the open batch when batch != 0; 1 = taken, 0 = refused (dc_sd.c: the SD near-plane pieces and fans) */
int dc_vu1n_ta_packet(dc_vu1_t *v, const uint32_t *tag, const uint32_t *gif, uint32_t n, int batch);
/* a skinned batch (51e3322a two = 1 / 3c86d23c two = 0) from its VIF source instead of TOP (dc_sd.c shape S);
 * -1 done, else nothing sent */
int dc_vu1n_sd_skin(dc_vu1_t *v, const dc_vq_t *src, uint32_t pc, int two);
/* a lit batch (41493c4e itof = 0 / 5914e443 itof = 1) from its input gathered elsewhere (dc_sd.c shape L); as dc_vu1n_sd_skin */
int dc_vu1n_sd_lit(dc_vu1_t *v, const dc_vq_t *src, uint32_t pc, int itof);
/* dc_sd.c's prelit batches keep the native kernel's state and decisions (dc_vu1_native.c; fl = 1 d8dd38e2, 3 c7a466da):
 * guess: bit 0 batch_k asks the off-target query first (dc_vu1n_sd_off: its fan_close and gs_pvr_vu_off, 1 = the
 * packet consumed), bit 1 it starts in library mode (lib_path guess 1);
 * done: after a taken batch (offc0 = dc_vu1n_sd_offc() before its kick; lib 1: the library path's output, -1 library
 * mode's direct exit); drop: batch_k's post-pass drop of
 * the packet at TOP+112; libcull: lib_emit's drop test (cq: clip x y per vertex, oc: 16 = behind) */
int dc_vu1n_sd_guess(int fl, uint32_t top);
int dc_vu1n_sd_off(const uint32_t *tag);
/* dc_sd.c's no-clip prelit batch (6acba9e3 itof 1 / c515657b 0; dc_vu1_native2.c): vif 1 (SH-4) from its VIF
 * streams, the input written to VU memory in the same pass, else from VU memory at TOP (the caller gathered); as
 * dc_vu1n_6acba9e3, with the compact packet when the direct TA path can take it */
struct dc_sd_batch;
int dc_vu1n_sd_nc(dc_vu1_t *v, const struct dc_sd_batch *b, int itof, int vif);
/* Compact packet (dc_sd.c's batches to the direct TA path without the GIF packet): per vertex 8 words (DC_IV_*), T Q S
 * (ST words 1 2 0), Z (XYZF2 word 2), X Y (XYZF2 words 0 1), R | G << 8 | B << 16 | A << 24 (the RGBAQ words' low
 * bytes; USN colour only: the GIF words are those bytes), F (XYZF2 word 3: fog << 4, ADC bit 15); 32-byte aligned,
 * n <= 35 (the order puts T Q and S Z in the FMOV.D pairs the TA conversion wants).
 * The batch's tag stays at qword tagqw with its last vertex's GIF words at tagqw + 1 + 3 (n - 1) (gs_pvr reads the GS
 * registers there); qwords between are not written.
 * dc_vu1n_ta_iv: as dc_vu1n_kick's direct TA attempt (strip tags only: PRIM type not 5; NLOOP = n >= 3); 1 = taken,
 * 0 = not: the caller writes the GIF packet (dc_vu1_iv_gif) and goes on as after a refused attempt (XGKICK, ...).
 * dc_vu1n_sd_drop_ta_iv: dc_vu1n_sd_drop on it, then (not dropped) dc_vu1n_ta_iv on the packet at TOP+112: 3 dropped,
 * 1 taken by the TA path, 0 neither; the caller has checked n >= 3, NLOOP n of the tag at TOP+112 and no cached
 * constant in [TOP+112, TOP+112+3n] (dc_sd.c's ivc). */
#define DC_VU1_IV_MAX 35
#include "dc_vu1_ta.h"                                            /* DC_IV_*: the record's words */
int dc_vu1n_ta_iv(dc_vu1_t *v, uint32_t tagqw, const uint32_t *iv, uint32_t n);
int dc_vu1n_ta_iv_on(void);                                   /* the direct TA path is on (dc_vu1n_ta_iv may take) */
int dc_vu1n_sd_drop_ta_iv(dc_vu1_t *v, uint32_t top, const uint32_t *iv, uint32_t n);
/* Batch spheres against the drawn area, before a vertex is transformed (dc_nnmesh.h: a native mesh packet's sphere; the
 * no-clip handlers and dc_sd.c sd_fast).  dc_vu1n_sph_key: whose rows are set (constants' dc_vu1_kgen, the packet's
 * grid, 1 no-clip / 2 c7a466da family); not the batch's: dc_vu1n_sph_set(L, grid) first, L = the screen x, y and w rows
 * (x = L0 . P / L2 . P in the window's units, GS pixels).  dc_vu1n_sph_out: 1 = every vertex in the sphere is in front
 * (w in (lo, hi), lo >= 0), beyond the same edge of the drawn area (its 2 pixel margin, as the drop on the transformed
 * vertices), and has its Q inside the depth fit's range: nothing of the batch can be drawn and the fit does not change;
 * asked of the state as it is now (gs_pvr_vu_window).  tag: the batch's GIF tag */
typedef struct { uint32_t gen, kind; const float *grid; } dc_vu1n_sph_key_t;
extern dc_vu1n_sph_key_t dc_vu1n_sph_key;
void dc_vu1n_sph_set(const float L[3][4], const float *grid);
struct dc_nnmesh_pk;
int dc_vu1n_sph_out(const uint32_t *tag, const struct dc_nnmesh_pk *t, float lo, float hi);
/* Runs of batches of one native mesh packet (dc_vu1_native2.c dc_vu1n_nc_run), the per-batch questions asked per run:
 *   dc_vu1n_run_room(tag)     entries free over the pool's unused chunks when packets with this tag join the open strip batch
 *                             fused (dc_vu1n_fuse_begin's conditions; k->d the next entry, one free there), else 0;
 *   dc_vu1n_sph_run(tag, uses) dc_vu1n_sph_out's planes for the rows set, 5 floats each (a b c -n d: a x + b y + c z - n R
 *                             + d > 0 = the sphere beyond that edge, grid units), counted as `uses` batches; NULL: no window.
 *                             A fifth one is the caller's (dc_vu1n_sph_set keeps it);
 *   dc_vu1n_sph_sure          the answer for a sphere beyond an edge (asked of the state as it is now; the planes may be
 *                             other ones afterwards: ask dc_vu1n_sph_run again) */
uint32_t dc_vu1n_run_room(const uint32_t *tag);
int dc_vu1n_run_open(const uint32_t *tag, int st);   /* no strip batch open, gs_pvr_vu_state(tag) = st: gs_pvr_vu_open for the
                                 * assembly converter's constants (k: dc_vu1n_fb_k, a new dc_vu1n_fb_gen); 0 = not; the
                                 * batch is the kernel's until it sets dc_vu1_ta_sopen (its first packet joined) */
float *dc_vu1n_sph_run(const uint32_t *tag, uint32_t uses);
int dc_vu1n_sph_sure(const uint32_t *tag, const struct dc_nnmesh_pk *t);
/* the run: up to nt batches from entry t, the streams at *pp (advanced), 6acba9e3's formats; top: TOP of the first batch and
 * of the second (they alternate).  No strip batch open: the run opens one at the first batch it draws.  Returns the batches done (0: none, nothing changed): the TA pool, TPC, the lazy tail and
 * the counters as the handler leaves them batch by batch, TOPS the last one's; VU memory: the last batch's header, tags and
 * last GIF vertex only (no input: nothing reads it, as for a dropped batch) */
uint32_t dc_vu1n_nc_run(dc_vu1_t *v, const struct dc_nnmesh_pk *t, uint32_t nt, const float *grid, const uint32_t **pp, const uint32_t top[2]);
/* dc_vu1n_ta_drop: the packet with this tag (NLOOP n, at TOP+112) is not drawn, as a culled one: r2 = the records of
 * its last two vertices (the open strip batch's history and gs_pvr's GS registers); the direct TA path on */
void dc_vu1n_ta_drop(const uint32_t *tag, const uint32_t *r2, uint32_t n);
static inline void dc_vu1_iv_gif(dc_vq_t *g, const uint32_t *e, const uint32_t l3) {   /* one vertex; l3: ST lane 3 */
    const uint32_t c = e[DC_IV_C];
    g[0].u[0] = e[DC_IV_S]; g[0].u[1] = e[DC_IV_T]; g[0].u[2] = e[DC_IV_Q]; g[0].u[3] = l3;
    g[1].u[0] = c & 255; g[1].u[1] = (c >> 8) & 255; g[1].u[2] = (c >> 16) & 255; g[1].u[3] = c >> 24;
    g[2].u[0] = e[DC_IV_X]; g[2].u[1] = e[DC_IV_Y]; g[2].u[2] = e[DC_IV_Z]; g[2].u[3] = e[DC_IV_F];
}
/* Fused kernels (dc_vu1_native2.c nc_fuse, dc_sd_sh4.c dc_sd_ncf_*; dc_vu1_ta.h "Fused strip packets"): see
 * dc_vu1_native.c */
uint32_t *dc_vu1n_fuse_begin(const uint32_t *tag);
extern dc_vu1_ta_t *const dc_vu1n_fuse_kp;
extern uint32_t dc_vu1n_fb_gen;      /* unchanged = the batch's k (dc_vu1n_fuse_kp) has the same conversion constants */
/* dc_vu1n_fuse_begin's usual answer without the call (dc_vu1_native.c's state): the batch's k (dc_vu1n_fb_k) ->d when
 * the strip batch is open with no fan, the batch's converter choice is cached ok (dc_vu1n_fb_fok for dc_vu1n_fb_fgen ==
 * dc_vu1n_fb_gen) and ta_fuse_d's cached room stands for this tag: dc_vu1n_fzc_miss(tag, k, n, gs_pvr_vu_fgen) 0
 * (gs_pvr_vu_fgen and the tag's words as at the last fuse that answered an entry pointer, and either room for 2 n + 16
 * entries in the chunk, not above that fuse's room, or dc_vu1_ta.h's room rule: 2 n + 16 within that fuse's
 * gs_pvr_vu_froom and n entries left in the chunk; the caller needs at most n).  The caller tests dc_vu1_ta_on and
 * dc_vu1_fp_same; anything else: dc_vu1n_fuse_begin */
uint32_t *dc_vu1n_fuse_begin_slow(const uint32_t *tag);   /* dc_vu1n_fuse_begin without its quick test (its miss) */
/* a weak object's address, or alt's when the object is not linked, without a branch: a read through it never touches
 * address 0 (a TLB miss in the game, whose MMU is on) */
static inline uintptr_t dc_weak_or(uintptr_t a, const uintptr_t alt) {
    __asm__("" : "+r"(a));
    return a | (alt & -(uintptr_t)(a == 0));
}
typedef struct { uint32_t gen, t0, t1, t2, t3, room, froom; } dc_vu1n_fzc_t;
extern dc_vu1n_fzc_t dc_vu1n_fzc;
extern uint32_t dc_vu1n_fb_fgen, dc_vu1n_fb_fok;
extern dc_vu1_ta_t dc_vu1n_fb_k;
static inline uint32_t dc_vu1n_fzc_miss(const uint32_t *tag, const dc_vu1_ta_t *k, const uint32_t n, const uint32_t fgen) {
    const uint32_t room = dc_vu1_ta_fuse_room_n(n), c = (uint32_t)(k->dend - k->d);   /* c: the chunk's rest in words */
    uint32_t x = (fgen ^ dc_vu1n_fzc.gen) | ((tag[0] & ~0x7FFFu) ^ dc_vu1n_fzc.t0) | (tag[1] ^ dc_vu1n_fzc.t1)
               | (tag[2] ^ dc_vu1n_fzc.t2) | (tag[3] ^ dc_vu1n_fzc.t3);
    __asm__("" : "+r"(x));                                /* (one branch) */
    x |= ((uint32_t)(room > dc_vu1n_fzc.room) | (uint32_t)(c < 8 * room)) & ((uint32_t)(room > dc_vu1n_fzc.froom) | (uint32_t)(c < 8 * n));
    __asm__("" : "+r"(x));
    return x;
}
struct dc_sd_batch;
int dc_vu1n_sd_ncf(dc_vu1_t *v, const struct dc_sd_batch *b);   /* dc_vu1_native2.c: a 6acba9e3 batch fused; -1 = taken (counted in dc_sd_stats), else dc_sd.c dc_sd_ncf_decline's answer */
int dc_vu1n_fuse_finish(dc_vu1_ta_t *k, uint32_t *d, const uint32_t *tag, uint32_t n);
void dc_vu1n_sd_done(int fl, uint32_t offc0, int lib);
uint32_t dc_vu1n_sd_offc(void);
int dc_vu1n_sd_drop(dc_vu1_t *v, uint32_t top, uint32_t n);
int dc_vu1n_sd_libdrop(dc_vu1_t *v, uint32_t top, uint32_t n);   /* lib_path's lib_drop (library mode, every w inside) */
int dc_vu1n_sd_libcull(dc_vu1_t *v, uint32_t top, const float (*cq)[4], const uint32_t *oc, uint32_t n, uint32_t front,
                       float f16w, const float *K);
void dc_vu1n_bf_report(void);                                        /* VU1BF: back-face census per program */
extern uint16_t dc_vu1_cur_prog;                                     /* dc_vu1_progs index of the running chunk */   /* every w inside, x / y beyond: 1 = the TA took it */
/* Bumped whenever VU1 state a kernel may cache can have changed (translated runs, dc_vu1_init, EE access to VU1 data,
 * UNPACK into the qwords the kernels read): kernels reuse constants built under the same value. */
extern uint32_t dc_vu1_kgen;
/* Lazy register tail: a native kernel may leave the registers its batch ends with (never TPC) unwritten and set
 * dc_vu1_tail to the function that writes them from state it kept plus VU memory.  dc_vu1_sync() runs and clears it
 * (in the VU FPSCR); dc_vu1.c calls it before anything else can read or write VU1 registers or VU memory
 * (dc_vu1_vifcode, dc_vu1_vif1_run's tail_peek, EE access, reset, stream-direct handlers not known to be tail-blind).
 * Only a stream-direct handler may leave a tail pending (dc_vu1_run itself does not sync).  Code that reads dc_vu1 directly
 * (tests) calls dc_vu1_sync() first.  dc_vu1_native2.c nc_tail_run. */
extern void (*dc_vu1_tail)(dc_vu1_t *v);
void dc_vu1_sync(void);
/* Direct TA path (dc_vu1_ta.h): a kernel's GIF packet converted into the TA pool when src/pvr/gs_pvr.c takes it;
 * dc_vu1_ta_on = 0 sends every packet through XGKICK (tests).  dc_vu1_caller_fp runs fn in the caller's FPSCR. */
extern int dc_vu1_ta_on;
int dc_vu1_caller_fp(int (*fn)(void *), void *arg);
extern uint32_t dc_vu1_run_fpscr, dc_vu1_in_run;   /* dc_vu1.c: the caller's FPSCR while a VU1 program / handler runs */
static inline int dc_vu1_fp_same(void) {   /* 1: the caller's FPSCR is the VU mode (dc_vu1_caller_fp would switch nothing) */
#ifdef DC_VU_SH4
    const uint32_t f = dc_vu1_run_fpscr;
    return (int)((dc_vu1_in_run == 0) | ((f | 1u | (1u << 18)) == f));   /* (no branch) */
#else
    return 1;
#endif
}
#ifdef DC_VU1_PROF
/* VU1 profile (SH-4, -DDC_VU1_PROF on dc_vu1.c and dc_vu1_native.c; game: make VU1PROF=1): per-program runs, native /
 * handed-back batches, packets (direct TA share), GS vertices, ns per vertex; dc_vu1_prof_report prints the window since
 * its previous call ("VU1PROF:" lines, docs/VU1.md "In-game profile"); dc_vu1_prof_direct: a direct TA packet of n vertices */
void dc_vu1_prof_report(void);
void dc_vu1_prof_direct(uint32_t n);
#endif
/* dc_vu1n_fuse_finish's body (dc_vu1_native.c's state; the fused glue of dc_vu1_native2.c inlines it):
 * gs_pvr_vu_fuse_done (0: not joined, nothing kept), the back-face census (stats builds: bf_join's running sums), the
 * packet joined at d, its last vertex's GIF words (tag + 4 + 12 (n - 1)) kept for the batch's end (fb_keep) */
typedef struct { uint32_t prog, np, tri, adc; } dc_vu1n_bfp_t;
extern dc_vu1n_bfp_t dc_vu1n_bfp;
void dc_vu1n_bf_flush(void);
extern uint32_t dc_vu1n_fb_last[12];
extern const uint32_t *dc_vu1n_fb_g;
extern uint32_t dc_vu1n_fb_n;
static inline int dc_vu1n_fuse_end(dc_vu1_ta_t *k, uint32_t *d, const uint32_t *tag, const uint32_t n) {
    if (!gs_pvr_vu_fuse_done(k, n)) return 0;
#ifndef DC_NOSTATS
    if (__builtin_expect(dc_vu1n_bfp.prog != dc_vu1_cur_prog, 0)) dc_vu1n_bf_flush();
    dc_vu1n_bfp.np++; dc_vu1n_bfp.tri += n - 2;
#endif
    k->d = d + 8 * n; k->last = d + 8 * (n - 1); k->pre = 3; k->nput += n; k->ntri += n - 2;
    const uint32_t *const w = tag + 4 + 12 * (n - 1);
    for (int i = 0; i < 12; i += 4) {
        const uint32_t a = w[i], b = w[i + 1], c = w[i + 2], e = w[i + 3];
        dc_vu1n_fb_last[i] = a; dc_vu1n_fb_last[i + 1] = b; dc_vu1n_fb_last[i + 2] = c; dc_vu1n_fb_last[i + 3] = e;
    }
    dc_vu1n_fb_g = dc_vu1n_fb_last; dc_vu1n_fb_n = 1;
#if defined(DC_VU1_PROF) && defined(DC_VU_SH4)
    dc_vu1_prof_direct(n);
#endif
    return 1;
}
#endif
