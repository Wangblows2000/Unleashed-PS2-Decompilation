/* Real-mesh viewer + VU1 measurement ELF (SH-4, KOS).  TEST ONLY: never linked into the game.
 * The corpus (tests/vu1/mesh_corpus.py, build-vu1/meshes/corpus.vmc) is embedded; every mesh goes through the game's
 * path: VIF1 codes -> dc_vu1_vifcode (src/platform/dc_vu1.c) -> translated VU1 program (vu1c chunks) -> XGKICK ->
 * dc_gif_stream -> dc_gs_gif_stream (src/pvr) -> PowerVR2.
 *  1. measure: per mesh, one kick hashing the GIF output (compare with the host translation: meshcheck in
 *     tests/vu1/sh4.mk), then REPS timed kicks with the GIF output counted only (VU1 + VIF cost, no GS);
 *     serial "MESHVIEW: mesh ..." lines.
 *  2. render: model MV_MODEL (index into the corpus' model list) every frame, PRMODE patched to IIP (Gouraud, no
 *     texture: texture binding is the PVR agent's harness), Z test GEQUAL as the game sets it; per-frame cost lines.
 *  With a VU1 source set that has the direct TA path (dc_vu1_ta.h; MV_TA):
 *  3. MV_TACMP: per mesh, the native kernels' packets through the GS parser (XGKICK) and through the direct TA path,
 *     each in a fresh frame from the same VU1 state, untextured and textured: the TA pool words of all lists, the
 *     depth fit and the VU1 state after the mesh must be equal ("MESHVIEW: ta ..." lines).  VU1 memory: not the GIF qwords
 *     a compact-records batch leaves unwritten (dc_vu1n_iv_hook, native.o built with -DDC_VU1N_IV_TEST).
 *  Render: MV_TEX textures every mesh with a 64x64 checker bound at TEX0 (dc_gs_pvr_bind_dt, RGB565 twiddled);
 *     MV_TA_RENDER 0 renders through the GS parser, 1 (default) through the direct TA path.
 * The trace build of dc_vu1.c (build-vu1/patch, vu1use.patch) adds VU1MPG / VU1USE / VU1CTX lines for vu1_hot.py. */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <arch/timer.h>
#include "dc_gs_pvr.h"
#include "gs_pvr_ext.h"
#include "pvr_ta.h"
#include "dc_vu1.h"
#include "vmc.h"
#include "gifcmp.h"
#if __has_include("dc_vu1_ta.h")
#define MV_TA 1
#include "dc_vu1_ta.h"
#endif
#include "third_party/file_dctex.h"
#if defined(MV_TA) || defined(MV_TEX)
#define MV_TEXTURE 1
#endif
#ifndef MV_TA_RENDER
#define MV_TA_RENDER 1
#endif

KOS_INIT_FLAGS(INIT_DEFAULT);

#ifndef REPS
#define REPS 3
#endif
#ifndef MV_MODEL
#define MV_MODEL 0
#endif

/* dc_vu1.c VU0 section externs (unused here) */
const dc_vu1_prog_t dc_vu0_progs[1];
const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i;
uint32_t dc_vu0_vi[32];

extern uint8_t mv_corpus[], mv_corpus_end[];

static int sink;                      /* 0: GIF -> PVR backend, 1: count only, 2: count + hash + capture into cap */
static uint32_t g_h, g_q, g_n;
#define CAPQ 16384
static uint32_t capA[4 * CAPQ] __attribute__((aligned(32))), capB[4 * CAPQ] __attribute__((aligned(32)));
static uint32_t *cap, capn;
void dc_gif_stream(const uint64_t *p, uint32_t qwc) {
    g_q += qwc; g_n++;
    if (!sink) { dc_gs_gif_stream(p, qwc); return; }
    if (sink == 2) {
        const uint32_t *w = (const uint32_t *)p;
        for (uint32_t k = 0; k < 4 * qwc; k++) g_h = (g_h ^ w[k]) * 16777619u;
        if (capn + qwc <= CAPQ) { memcpy(cap + 4 * capn, p, 16 * qwc); capn += qwc; }
    }
}
#ifndef MV_RENDER_NATIVE
#define MV_RENDER_NATIVE 1
#endif

/* ---- GS environment (same register values as the PS2 game's 640x448 context, tests/pvr/pvrtest.c builders) */
static uint64_t pk[2 * 64] __attribute__((aligned(32)));
static uint32_t pq;
static void qw(uint64_t lo, uint64_t hi) { pk[2 * pq] = lo; pk[2 * pq + 1] = hi; pq++; }
static uint32_t ad_pos, ad_n;
static void ad_begin(void) { ad_pos = pq; qw(0, 0); ad_n = 0; }
static void ad(uint32_t reg, uint64_t v) { qw(v, reg); ad_n++; }
static void ad_end(void) { pk[2 * ad_pos] = ad_n | (1ull << 60); pk[2 * ad_pos + 1] = 0xE; }
static void flush(void) { dc_gs_gif_stream(pk, pq); pq = 0; }
enum { XYOFFSET_1 = 0x18, PRMODECONT = 0x1A, SCISSOR_1 = 0x40, TEST_1 = 0x47, FRAME_1 = 0x4C, ZBUF_1 = 0x4E,
       TEX0_1 = 0x06, CLAMP_1 = 0x08, TEX1_1 = 0x14 };
#define MV_TBP 0x3800                 /* checker texture (MV_TEX / MV_TACMP textured) */
#define FBP_A 0
#define FBP_B 140
#define ZBP 280
#define OX (2048 - 320)
#define OY (2048 - 224)
static uint64_t test(int ztst) { return 1ull << 16 | (uint64_t)ztst << 17; }   /* ZTE, ZTST 1 ALWAYS / 2 GEQUAL */
static uint64_t gspriv[0x400];
static int cur_buf;
static void begin_frame(void) {
    uint32_t fbp = cur_buf ? FBP_B : FBP_A;
    ad_begin();
    ad(FRAME_1, fbp | (10ull << 16));
    ad(ZBUF_1, ZBP | (1ull << 24));
    ad(XYOFFSET_1, (OX * 16) | ((uint64_t)(OY * 16) << 32));
    ad(SCISSOR_1, (639ull << 16) | (447ull << 48));
    ad(PRMODECONT, 1); ad(TEST_1, test(1));
    /* context 1 texture: TBP MV_TBP TBW 1 CT32 64x64 TCC MODULATE, bilinear magnification, REPEAT */
    ad(TEX0_1, MV_TBP | (1ull << 14) | (6ull << 26) | (6ull << 30) | (1ull << 34)); ad(TEX1_1, 1ull << 5); ad(CLAMP_1, 0);
    ad_end();
    /* clear: sprite, colour + Z 0 */
    qw(1 | (1ull << 15) | (1ull << 46) | (6ull << 47) | (3ull << 60), 0x551);   /* NLOOP 1 EOP PRE sprite, RGBAQ XYZ2 XYZ2 */
    qw(24 | (24ull << 32), 40 | (128ull << 32));
    qw((uint64_t)(OX * 16) | ((uint64_t)(OY * 16) << 32), 0);
    qw((uint64_t)((OX + 640) * 16) | ((uint64_t)((OY + 448) * 16) << 32), 0);
    ad_begin(); ad(PRMODECONT, 0); ad(TEST_1, test(2)); ad_end();   /* the game's mesh state: PRMODE from the program's A+D */
    flush();
}
static void present(void) {
    gspriv[0x70 >> 3] = cur_buf ? FBP_B : FBP_A;
    dc_gs_pvr_priv_write(0x12000070, gspriv);
    cur_buf ^= 1;
}

#ifdef MV_PROF
extern uint64_t dc_vu1_prof_ns[4];    /* dc_vu1.c -DDC_VU1_PROF: native kernels, translated runs, UNPACK, GIF consumer */
void dc_vu1_prof_report(void);        /* dc_vu1.c -DDC_VU1_PROF: the game's "VU1PROF:" lines (make VU1PROF=1) */
static uint64_t prof[2][4];
#endif
#ifdef MV_TEXTURE
static dc_tex mv_tex; static fDtHeader mv_hdr __attribute__((aligned(32)));
static void tex_init(void) {          /* 64x64 RGB565 checker with a colour ramp, twiddled into VRAM, bound at MV_TBP */
    static uint16_t img[64 * 64] __attribute__((aligned(32)));
    for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
        unsigned r = x * 4, g = y * 4, b = ((x / 8 + y / 8) & 1) ? 255 : 48;
        img[y * 64 + x] = (uint16_t)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
    }
    pvr_ptr_t p = pvr_mem_malloc(sizeof img);
    pvr_txr_load_ex(img, p, 64, 64, PVR_TXRLOAD_16BPP);
    memset(&mv_hdr, 0, sizeof mv_hdr);
    mv_hdr.pvr_type = (1u << 27) | (3u << 3) | 3u;   /* RGB565 twiddled, U / V size 64 */
    mv_tex.vram = p; mv_tex.pvr_type = mv_hdr.pvr_type; mv_tex.w = mv_tex.h = 64; mv_tex.size = sizeof img; mv_tex.hdr_copy = &mv_hdr;
    dc_gs_pvr_bind_dt(MV_TBP, 32, &mv_tex);
}
#endif
#ifdef MV_TACMP
extern void (*dc_vu1n_iv_hook)(uint32_t lo, uint32_t hi) __attribute__((weak));   /* -DDC_VU1N_IV_TEST native.o */
extern void (*dc_sd_iv_hook)(uint32_t lo, uint32_t hi) __attribute__((weak));     /* dc_sd.o (the s variants) */
static uint8_t iv_mask[1024];         /* VU1 qwords a compact-records batch left unwritten (this mesh's runs) */
static void iv_left(uint32_t lo, uint32_t hi) { for (uint32_t q = lo; q < hi && q < 1024; q++) iv_mask[q] = 1; }
#define TACAP 16384                   /* entries */
static uint32_t ta_cap[8 * TACAP] __attribute__((aligned(32)));
static uint32_t ta_ncap[3];
static int ta_flat; static uint32_t ta_nz;   /* untextured half: vertex depth words that differ, not in ndiff (a kernel's packet has Q = 1 / w, the parser
                                              * (Z - a) / b, gs_pvr.c VU_STQ) */
static uint32_t ta_grab(uint32_t *dst, int cmp, uint32_t *ndiff, int32_t *first) {   /* pool words of lists 0..2 */
    uint32_t pos = 0;
    for (int l = 0; l < 3; l++) {
        if (cmp && ta_cnt[l] != ta_ncap[l]) { *ndiff += 1000000; if (*first < 0) *first = (int32_t)pos; }
        if (!cmp) ta_ncap[l] = ta_cnt[l];
        for (uint32_t j = 0; j < ta_cnt[l] && pos < TACAP; j++, pos++) {
            const uint32_t *e = ta_entry(l, j);
            if (!cmp) memcpy(dst + 8 * pos, e, 32);
            else for (int k = 0; k < 8; k++) if (dst[8 * pos + k] != e[k]) {
                if (ta_flat && k == 3 && (e[0] >> 29) == 7) { ta_nz++; continue; }
                (*ndiff)++; if (*first < 0) *first = (int32_t)pos;
            }
        }
    }
    return pos;
}
/* the pool as the PVR sees it: per list, a control entry (not a vertex, command bits 31-29 != 7) equal in all 8 words
 * to the list's previous control entry is dropped (a duplicate header changes no PVR state); FNV-1a over the rest.
 * Two encodings with the same canonical hash differ only by duplicate headers (PRIMSW compare, docs/VU1.md) */
static uint32_t ta_raw;                /* ta_canon: FNV-1a over every entry word (raw encoding) */
static uint32_t ta_canon(uint32_t *nent, uint32_t *nhdr, uint32_t *ndup) {
    uint32_t h = 2166136261u, r = 2166136261u;
    for (int l = 0; l < 3; l++) {
        for (uint32_t j = 0; j < ta_cnt[l]; j++) { const uint32_t *e = ta_entry(l, j); for (int k = 0; k < 8; k++) { r ^= e[k]; r *= 16777619u; } }
        r ^= 0xA5A5A5A5u + (uint32_t)l; r *= 16777619u;
    }
    ta_raw = r;
    for (int l = 0; l < 3; l++) {
        const uint32_t *prev = NULL;
        for (uint32_t j = 0; j < ta_cnt[l]; j++) {
            const uint32_t *e = ta_entry(l, j);
            (*nent)++;
            if ((e[0] >> 29) != 7) {
                (*nhdr)++;
                if (prev && !memcmp(prev, e, 32)) { (*ndup)++; continue; }
                prev = e;
            }
            for (int k = 0; k < 8; k++) { h ^= e[k]; h *= 16777619u; }
        }
        h ^= 0xA5A5A5A5u + (uint32_t)l; h *= 16777619u;
    }
    return h;
}
static uint32_t ta_patch_prmode(vmc_t *v, uint32_t i, int tex) {   /* PRMODE TME on / off; returns the original */
    uint32_t *c = vmc_stream(v, v->m[i].s_const, NULL), o = c[v->m[i].prmode_word];
    c[v->m[i].prmode_word] = tex ? (o | 0x10u) : (o & ~0x10u);
    return o;
}
#endif

#ifdef MV_IL
/* forced interleaving (strip batch test, meshview TA compare, DC_VU1_TA_SBATCH): after every MV_IL-th VU1 run, with a batch possibly open,
 * GS traffic through the game's entry points: a flat triangle (GIF PACKED RGBAQ + XYZ2), every 3rd time an unbind,
 * every 61st a flip (MV_IL_FLIP); the output must equal the same run with -DDC_VU1_TA_SBATCH=0 */
static uint64_t il_pk[2 * 8] __attribute__((aligned(32)));
static uint32_t il_n;
static void il_hook(void) {
    if (++il_n % MV_IL) return;
    const uint32_t k = il_n / MV_IL, x0 = (2048 - 320 + 8 + (k & 63)) * 16, y0 = (2048 - 224 + 8) * 16;
    il_pk[0] = 3 | (1ull << 15) | (1ull << 46) | (3ull << 47) | (2ull << 60); il_pk[1] = 0x51;   /* NLOOP 3, EOP, PRE, TRI */
    il_pk[2] = 200 | (60ull << 32); il_pk[3] = 30 | (128ull << 32);                                /* RGBAQ */
    for (int i = 0; i < 3; i++) {
        il_pk[4 + 2 * i] = (x0 + (i == 1) * 160) | ((uint64_t)(y0 + (i == 2) * 160) << 32);
        il_pk[5 + 2 * i] = 0x100000u;                                                               /* Z */
    }
    il_pk[2] = 200 | (60ull << 32);
    {   /* PACKED order RGBAQ, XYZ2 per loop: rebuild as 3 x (RGBAQ, XYZ2) */
        static uint64_t q[2 * 7] __attribute__((aligned(32)));
        q[0] = il_pk[0]; q[1] = il_pk[1];
        for (int i = 0; i < 3; i++) { q[2 + 4 * i] = il_pk[2]; q[3 + 4 * i] = il_pk[3]; q[4 + 4 * i] = il_pk[4 + 2 * i]; q[5 + 4 * i] = il_pk[5 + 2 * i]; }
        dc_gs_gif_stream(q, 7);
    }
    if (k % 3 == 0) dc_gs_pvr_unbind(0x3F00);
#ifdef MV_IL_FLIP
    if (k % 61 == 0) dc_gs_pvr_flip();
#endif
}
#endif
static uint32_t prog_calls(void) { uint32_t c = 0; for (int k = 0; k < DC_VU1_MAXPROG; k++) c += dc_vu1_prog_calls[k]; return c; }

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    __builtin_sh_set_fpscr(__builtin_sh_get_fpscr() | 1u | (1u << 18));   /* the game's FPSCR (src/main.c): the fused strip join runs */
    dc_gs_pvr_init();
    pvr_set_bg_color(0.0f, 0.0f, 0.0f);
    gspriv[0x80 >> 3] = (2559ull << 32) | (447ull << 44) | (3ull << 23);   /* DISPLAY1 640 x 448 */
    dc_gs_pvr_priv_write(0x12000080, gspriv);
    dc_vu1_init();
    static vmc_t v;
    if (vmc_open(&v, mv_corpus, (uint32_t)(mv_corpus_end - mv_corpus))) { printf("MESHVIEW: corpus rejected\n"); return 1; }
    printf("MESHVIEW: start corpus %u meshes %u streams %u B, REPS %d\n", (unsigned)v.h->nmesh, (unsigned)v.h->nstream, (unsigned)v.h->total, REPS);
#ifdef MV_TA
    dc_vu1_ta_on = 0;                 /* measurement: GIF packets to the capture sink */
#endif
#ifdef MV_TEXTURE
    tex_init();
#endif

    /* 1. measurement: per mesh the translated programs, then the native kernels, from the same VU1 state */
    static dc_vu1_t snap __attribute__((aligned(32)));
    uint64_t tall[2] = { 0, 0 }; uint32_t vall = 0; gifcmp_t tot; memset(&tot, 0, sizeof tot); tot.first_bad_qw = -1;
    unsigned nat_all = 0, fb_all = 0, struct_meshes = 0;
    for (uint32_t i = 0; i < v.h->nmesh; i++) {
        const vmc_mesh_t *m = &v.m[i];
        uint32_t miss0 = dc_vu1_stats.dispatch_miss, unk0 = dc_vu1_stats.mpg_unknown;
        uint32_t h[2], gq[2], gn[2], calls[2] = { 0, 0 }, capq[2]; uint64_t best[2]; unsigned nat = 0, fb = 0;
        dc_vu1_sync();
        memcpy(&snap, &dc_vu1, sizeof snap);
        for (int nv = 0; nv < 2; nv++) {
            dc_vu1_native_on = nv;
            dc_vu1_sync();
            memcpy(&dc_vu1, &snap, sizeof snap);
            unsigned n0 = dc_vu1_stats.native, f0 = dc_vu1_stats.native_fallback;
            sink = 2; g_h = 2166136261u; g_q = g_n = 0; cap = nv ? capB : capA; capn = 0;
            if (vmc_kick(&v, i, VMC_PATH_VIF)) { printf("MESHVIEW: mesh %u kick failed\n", (unsigned)i); break; }
            h[nv] = g_h; gq[nv] = g_q; gn[nv] = g_n; capq[nv] = capn;
            if (nv) { nat = dc_vu1_stats.native - n0; fb = dc_vu1_stats.native_fallback - f0; }
            sink = 1; best[nv] = ~0ull;
#ifdef MV_PROF
            memset(dc_vu1_prof_ns, 0, sizeof dc_vu1_prof_ns);
#endif
            for (int r = 0; r < REPS; r++) {
                uint32_t c0 = prog_calls();
                uint64_t t0 = timer_ns_gettime64();
                vmc_kick(&v, i, VMC_PATH_VIF);
                uint64_t t = timer_ns_gettime64() - t0;
                calls[nv] = prog_calls() - c0;
                if (t < best[nv]) best[nv] = t;
            }
            tall[nv] += best[nv];
#ifdef MV_PROF
            for (int k = 0; k < 4; k++) prof[nv][k] += dc_vu1_prof_ns[k] / REPS;
            printf("MESHVIEW: prof mesh %u %s nv %u: kick %lu us kernels %lu translated %lu unpack %lu gif %lu\n", (unsigned)i,
                   nv ? "native" : "translated", (unsigned)m->nvert, (unsigned long)(best[nv] / 1000),
                   (unsigned long)(dc_vu1_prof_ns[0] / REPS / 1000), (unsigned long)(dc_vu1_prof_ns[1] / REPS / 1000),
                   (unsigned long)(dc_vu1_prof_ns[2] / REPS / 1000), (unsigned long)(dc_vu1_prof_ns[3] / REPS / 1000));
#endif
        }
        vall += m->nvert; nat_all += nat; fb_all += fb;
        gifcmp_t c; memset(&c, 0, sizeof c); c.first_bad_qw = -1;
        if (capq[0] != capq[1]) { c.structural = 1; c.first_bad_qw = 0; }
        else gifcmp(capA, capB, capq[0], &c);
        struct_meshes += c.structural != 0;
        tot.verts += c.verts; tot.words_diff += c.words_diff; tot.structural += c.structural; tot.adc += c.adc;
        tot.rgba_diff += c.rgba_diff; tot.xy_diff += c.xy_diff; tot.z_diff += c.z_diff; tot.f_diff += c.f_diff; tot.st_diff += c.st_diff;
        if (c.xy_max > tot.xy_max) tot.xy_max = c.xy_max;
        if (c.z_max > tot.z_max) tot.z_max = c.z_max;
        if (c.f_max > tot.f_max) tot.f_max = c.f_max;
        if (c.rgba_max > tot.rgba_max) tot.rgba_max = c.rgba_max;
        if (c.st_rel > tot.st_rel) tot.st_rel = c.st_rel;
        printf("MESHVIEW: mesh %u %s chunk %08lx k %08lx nv %u nb %u | kick %lu us %lu ns/v calls %u miss %u unk %u gif %u qw %u kicks hash %08lx"
               " | native %lu us %lu ns/v batches %u fallback %u hash %08lx | diff words %ld struct %ld adc %ld xy %ld/%lu z %ld/%lu f %ld/%lu rgba %ld/%lu st %ld/%.2e\n",
               (unsigned)i, vmc_str(&v, m->name), (unsigned long)m->chunk, (unsigned long)m->k, (unsigned)m->nvert, (unsigned)m->nbatch,
               (unsigned long)(best[0] / 1000), (unsigned long)(m->nvert ? best[0] / m->nvert : 0), (unsigned)calls[0],
               (unsigned)(dc_vu1_stats.dispatch_miss - miss0), (unsigned)(dc_vu1_stats.mpg_unknown - unk0), (unsigned)gq[0], (unsigned)gn[0],
               (unsigned long)h[0], (unsigned long)(best[1] / 1000), (unsigned long)(m->nvert ? best[1] / m->nvert : 0), nat, fb,
               (unsigned long)h[1], c.words_diff, c.structural, c.adc, c.xy_diff, (unsigned long)c.xy_max, c.z_diff, (unsigned long)c.z_max,
               c.f_diff, (unsigned long)c.f_max, c.rgba_diff, (unsigned long)c.rgba_max, c.st_diff, (double)c.st_rel);
        (void)gq[1]; (void)gn[1];
    }
    printf("MESHVIEW: total kick translated %lu us, native %lu us for %u vertices (%lu / %lu ns/v, x%.1f), native batches %u fallback %u, "
           "dispatch_miss %u mpg_unknown %u runs %u\n", (unsigned long)(tall[0] / 1000), (unsigned long)(tall[1] / 1000), (unsigned)vall,
           (unsigned long)(vall ? tall[0] / vall : 0), (unsigned long)(vall ? tall[1] / vall : 0), tall[1] ? (double)tall[0] / (double)tall[1] : 0.0,
           nat_all, fb_all, (unsigned)dc_vu1_stats.dispatch_miss, (unsigned)dc_vu1_stats.mpg_unknown, (unsigned)dc_vu1_stats.runs);
    printf("MESHVIEW: native vs translated: %ld vertices, %ld differing words, structural %ld (meshes %u), ADC %ld, XY %ld (max %lu/16 px), "
           "Z %ld (max %lu/16), F %ld (max %lu), RGBA %ld (max %lu), ST %ld (max rel %.2e)\n", tot.verts, tot.words_diff, tot.structural,
           struct_meshes, tot.adc, tot.xy_diff, (unsigned long)tot.xy_max, tot.z_diff, (unsigned long)tot.z_max, tot.f_diff,
           (unsigned long)tot.f_max, tot.rgba_diff, (unsigned long)tot.rgba_max, tot.st_diff, (double)tot.st_rel);

#ifdef MV_PROF
    for (int nv = 0; nv < 2; nv++)
        printf("MESHVIEW: prof %s: kick %lu us | native kernels %lu us, translated runs %lu us, UNPACK %lu us, GIF consumer %lu us"
               " (inside the runs) | rest (VIF parse, MSCAL, timers) %lu us\n", nv ? "native" : "translated",
               (unsigned long)(tall[nv] / 1000), (unsigned long)(prof[nv][0] / 1000), (unsigned long)(prof[nv][1] / 1000),
               (unsigned long)(prof[nv][2] / 1000), (unsigned long)(prof[nv][3] / 1000),
               (unsigned long)((tall[nv] - prof[nv][0] - prof[nv][1] - prof[nv][2]) / 1000));
#endif

#ifdef MV_IL
    vmc_vu_hook = il_hook;
#endif
#ifdef MV_TACMP
    {   /* 3. direct TA path vs GS parser: pool words, depth fit, VU1 state */
        static dc_vu1_t snap0 __attribute__((aligned(32))), after __attribute__((aligned(32))), cmpv __attribute__((aligned(32)));
        if (&dc_vu1n_iv_hook) dc_vu1n_iv_hook = iv_left;
        if (&dc_sd_iv_hook) dc_sd_iv_hook = iv_left;
        uint32_t tot_diff = 0, tot_ent = 0, tot_dir = 0, tot_kick = 0, bad = 0;
        sink = 0;
        for (int tex = 1; tex >= 0; tex--)              /* textured first: its depth fit is there for the untextured half */
            for (uint32_t i = 0; i < v.h->nmesh; i++) {
                const uint32_t o = ta_patch_prmode(&v, i, tex);
                ta_flat = !tex;
                uint32_t nd = 0, ne = 0, dir = 0, kick = 0; int32_t first = -1; float za[2], zb[2]; int zok[2]; int vdiff = 0;
                dc_vu1_sync();
                memcpy(&snap0, &dc_vu1, sizeof snap0);
                /* -2, -1: warm-up through the parser, twice: the compared runs must start from the same gs_pvr state. Besides the
                 * depth fit, a frame carries GS registers from the previous run (PRIM, ST / Q of its last vertex), which the
                 * MV_IL injections read (PACKED RGBAQ keeps Q; PRMODECONT 0 makes them textured STQ, so they sample the fit
                 * with that Q). One warm-up starts from the previous mesh's end state, so the parser run would start from
                 * f(prev) and the direct run from f(f(prev)); after two the state is the mesh's own fixed point. */
                memset(iv_mask, 0, sizeof iv_mask);
                for (int dm = -2; dm < 2; dm++) {
                    dc_vu1_sync();
                    memcpy(&dc_vu1, &snap0, sizeof snap0);
                    dc_vu1_ta_on = dm > 0;
#ifdef MV_IL
                    il_n = 0;                 /* the same injection points in every run of the mesh */
#endif
                    if (dm < 0) { begin_frame(); vmc_kick(&v, i, VMC_PATH_VIF); present(); present(); continue; }
                    unsigned d0 = dc_vu1_stats.ta_direct, x0 = dc_vu1_stats.xgkick;
                    begin_frame();
                    vmc_kick(&v, i, VMC_PATH_VIF);
#if DC_VU1_TA_SBATCH
                    if (dc_vu1_ta_sopen) dc_vu1_ta_close();   /* as the next GS entry would (gs_pvr.c hooks) */
#endif
                    ne = ta_grab(ta_cap, dm, &nd, &first);
                    if (dm) {
                        uint32_t ce = 0, ch = 0, cd = 0; const uint32_t hh = ta_canon(&ce, &ch, &cd);
                        printf("MESHVIEW: tacanon mesh %u %s entries %u headers %u dup %u canon %08x raw %08x\n", (unsigned)i,
                               tex ? "textured" : "untextured", (unsigned)ce, (unsigned)ch, (unsigned)cd, (unsigned)hh, (unsigned)ta_raw);
                    }
                    gs_pvr_zfit(&za[dm], &zb[dm], &zok[dm]);
                    if (dm) {
                        dir = dc_vu1_stats.ta_direct - d0; kick = dc_vu1_stats.xgkick - x0;
                        dc_vu1_sync();
                        memcpy(&cmpv, &dc_vu1, sizeof cmpv);
                        for (int q = 0; q < 1024; q++) if (iv_mask[q]) cmpv.mem[q] = after.mem[q];
                        vdiff = memcmp(&after, &cmpv, sizeof after) != 0;
                        if (vdiff) {          /* where: VU memory qwords (first, count), anything else (first byte) */
                            uint32_t nq = 0, q0 = 0; long r0 = -1;
                            for (uint32_t q = 0; q < 1024; q++) if (memcmp(&after.mem[q], &cmpv.mem[q], 16)) { if (!nq) q0 = q; nq++; }
                            for (size_t b = 0; b < offsetof(dc_vu1_t, mem); b++) if (((const uint8_t *)&after)[b] != ((const uint8_t *)&cmpv)[b]) { r0 = (long)b; break; }
                            printf("MESHVIEW: ta mesh %u vu1 state: %u memory qwords differ (first %u, tops %x), other state first byte %ld\n",
                                   (unsigned)i, (unsigned)nq, (unsigned)q0, (unsigned)cmpv.tops, r0);
                        }
                    }
                    else { dc_vu1_sync(); memcpy(&after, &dc_vu1, sizeof after); }
                    present(); present();     /* second: empty flip, both runs draw into the same FBP */
                }
                const int zd = zok[0] != zok[1] || (zok[0] && (memcmp(&za[0], &za[1], 4) || memcmp(&zb[0], &zb[1], 4)));
                tot_diff += nd; tot_ent += ne; tot_dir += dir; tot_kick += kick; bad += nd || zd || vdiff;
                if (nd || zd || vdiff || i < 3 || dir != kick)
                    printf("MESHVIEW: ta mesh %u %s entries %u direct %u/%u differing words %u (first entry %ld) zfit %s vu1 %s\n", (unsigned)i,
                           tex ? "textured" : "untextured", (unsigned)ne, (unsigned)dir, (unsigned)kick, (unsigned)nd, (long)first,
                           zd ? "DIFF" : "same", vdiff ? "DIFF" : "same");
                vmc_stream(&v, v.m[i].s_const, NULL)[v.m[i].prmode_word] = o;
            }
        printf("MESHVIEW: ta total: %u meshes x 2, %u entries, direct packets %u of %u kicks, differing words %u, meshes differing %u; untextured depth words not compared %u\n",
               (unsigned)v.h->nmesh, (unsigned)tot_ent, (unsigned)tot_dir, (unsigned)tot_kick, (unsigned)tot_diff, (unsigned)bad, (unsigned)ta_nz);
    }
#endif

    /* 2. render the model MV_MODEL */
    const char *model = ""; uint32_t nmod = 0, sel[256], ns = 0, nv = 0;
    for (uint32_t i = 0; i < v.h->nmesh; i++) {
        if (strcmp(vmc_str(&v, v.m[i].model), model)) { model = vmc_str(&v, v.m[i].model); nmod++; }
#ifdef MV_ALLMESH                     /* every mesh of the corpus (pixel compares on the close corpus) */
        if (ns < 256) { sel[ns++] = i; nv += v.m[i].nvert; }
#else
        if (nmod == MV_MODEL + 1 && ns < 256) { sel[ns++] = i; nv += v.m[i].nvert; }
#endif
    }
    if (!ns) { printf("MESHVIEW: no model %d\n", MV_MODEL); return 1; }
    for (uint32_t k = 0; k < ns; k++) {                       /* untextured: PRMODE IIP (keep FGE/ABE bits) */
        uint32_t *c = vmc_stream(&v, v.m[sel[k]].s_const, NULL);
#ifdef MV_TEX
        c[v.m[sel[k]].prmode_word] |= 0x10u;                  /* textured: the checker at MV_TBP */
#else
        c[v.m[sel[k]].prmode_word] &= ~0x10u;
#endif
    }
    printf("MESHVIEW: render model %d %s: %u meshes %u vertices\n", MV_MODEL, vmc_str(&v, v.m[sel[0]].model), (unsigned)ns, (unsigned)nv);
    sink = 0;
    dc_vu1_native_on = MV_RENDER_NATIVE;
#ifdef MV_TA
    dc_vu1_ta_on = MV_TA_RENDER;
    printf("MESHVIEW: render path %s, %s, %s\n", MV_RENDER_NATIVE ? "native" : "translated", MV_TA_RENDER ? "direct TA" : "GS parser",
#ifdef MV_TEX
           "textured"
#else
           "untextured"
#endif
           );
#else
    printf("MESHVIEW: render path %s\n", MV_RENDER_NATIVE ? "native" : "translated");
#endif
    for (int frame = 0;; frame++) {
        uint64_t t0 = timer_ns_gettime64();
        begin_frame();
        for (uint32_t k = 0; k < ns; k++) vmc_kick(&v, sel[k], VMC_PATH_VIF);
        uint64_t t1 = timer_ns_gettime64();
        present();
        uint64_t t2 = timer_ns_gettime64();
        if (frame == 2 || frame == 60) {
            pvr_stats_t st; pvr_get_stats(&st);
            printf("MESHVIEW: frame %d: VU1+GS %lu us (%lu ns/v) flip %lu us (TA wait %lu submit %lu) entries op %u pt %u tr %u | PVR render %lu us\n",
                   frame, (unsigned long)((t1 - t0) / 1000), (unsigned long)(nv ? (t1 - t0) / nv : 0), (unsigned long)((t2 - t1) / 1000),
                   (unsigned long)(ta_last.wait_ns / 1000), (unsigned long)(ta_last.submit_ns / 1000), (unsigned)gs_pvr_stats.entries[0],
                   (unsigned)gs_pvr_stats.entries[1], (unsigned)gs_pvr_stats.entries[2], (unsigned long)(st.rnd_last_time / 1000));
            dc_gs_pvr_report();
#ifdef MV_TA
            printf("MESHVIEW: frame %d: direct packets %u xgkicks %u\n", frame, dc_vu1_stats.ta_direct, dc_vu1_stats.xgkick);
#endif
#ifdef MV_PROF
            dc_vu1_prof_report();     /* the in-game profile lines: frame 2 = since start, frame 60 = frames 3-60 */
#endif
        }
        if (frame == 61) printf("MESHVIEW: ready\n");
    }
    return 0;
}
