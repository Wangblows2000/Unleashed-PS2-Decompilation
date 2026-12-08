/* Real-mesh viewer + VU1 measurement ELF (SH-4, KOS).  TEST ONLY: never linked into the game.
 * The corpus (tests/vu1/mesh_corpus.py, build-vu1/meshes/corpus.vmc) is embedded; every mesh goes through the game's
 * path: VIF1 codes -> dc_vu1_vifcode (src/platform/dc_vu1.c) -> translated VU1 program (vu1c chunks) -> XGKICK ->
 * dc_gif_stream -> dc_gs_gif_stream (src/pvr) -> PowerVR2.
 *  1. measure: per mesh, one kick hashing the GIF output (compare with the host translation: meshcheck in
 *     tests/vu1/sh4.mk), then REPS timed kicks with the GIF output counted only (VU1 + VIF cost, no GS);
 *     serial "MESHVIEW: mesh ..." lines.
 *  2. render: model MV_MODEL (index into the corpus' model list) every frame, PRMODE patched to IIP (Gouraud, no
 *     texture: texture binding is the PVR agent's harness), Z test GEQUAL as the game sets it; per-frame cost lines.
 * The trace build of dc_vu1.c (build-vu1/patch, vu1use.patch) adds VU1MPG / VU1USE / VU1CTX lines for vu1_hot.py. */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <arch/timer.h>
#include "dc_gs_pvr.h"
#include "gs_pvr_ext.h"
#include "pvr_ta.h"
#include "dc_vu1.h"
#include "vmc.h"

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

static int sink;                      /* 0: GIF -> PVR backend, 1: count only, 2: count + hash */
static uint32_t g_h, g_q, g_n;
void dc_gif_stream(const uint64_t *p, uint32_t qwc) {
    g_q += qwc; g_n++;
    if (!sink) { dc_gs_gif_stream(p, qwc); return; }
    if (sink == 2) { const uint32_t *w = (const uint32_t *)p; for (uint32_t k = 0; k < 4 * qwc; k++) g_h = (g_h ^ w[k]) * 16777619u; }
}

/* ---- GS environment (same register values as the PS2 game's 640x448 context, tests/pvr/pvrtest.c builders) */
static uint64_t pk[2 * 64] __attribute__((aligned(32)));
static uint32_t pq;
static void qw(uint64_t lo, uint64_t hi) { pk[2 * pq] = lo; pk[2 * pq + 1] = hi; pq++; }
static uint32_t ad_pos, ad_n;
static void ad_begin(void) { ad_pos = pq; qw(0, 0); ad_n = 0; }
static void ad(uint32_t reg, uint64_t v) { qw(v, reg); ad_n++; }
static void ad_end(void) { pk[2 * ad_pos] = ad_n | (1ull << 60); pk[2 * ad_pos + 1] = 0xE; }
static void flush(void) { dc_gs_gif_stream(pk, pq); pq = 0; }
enum { XYOFFSET_1 = 0x18, PRMODECONT = 0x1A, SCISSOR_1 = 0x40, TEST_1 = 0x47, FRAME_1 = 0x4C, ZBUF_1 = 0x4E };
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

static uint32_t prog_calls(void) { uint32_t c = 0; for (int k = 0; k < DC_VU1_MAXPROG; k++) c += dc_vu1_prog_calls[k]; return c; }

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    dc_gs_pvr_init();
    pvr_set_bg_color(0.0f, 0.0f, 0.0f);
    gspriv[0x80 >> 3] = (2559ull << 32) | (447ull << 44) | (3ull << 23);   /* DISPLAY1 640 x 448 */
    dc_gs_pvr_priv_write(0x12000080, gspriv);
    dc_vu1_init();
    static vmc_t v;
    if (vmc_open(&v, mv_corpus, (uint32_t)(mv_corpus_end - mv_corpus))) { printf("MESHVIEW: corpus rejected\n"); return 1; }
    printf("MESHVIEW: start corpus %u meshes %u streams %u B, REPS %d\n", (unsigned)v.h->nmesh, (unsigned)v.h->nstream, (unsigned)v.h->total, REPS);

    /* 1. measurement */
    uint64_t tall = 0; uint32_t vall = 0;
    for (uint32_t i = 0; i < v.h->nmesh; i++) {
        const vmc_mesh_t *m = &v.m[i];
        uint32_t miss0 = dc_vu1_stats.dispatch_miss, unk0 = dc_vu1_stats.mpg_unknown;
        sink = 2; g_h = 2166136261u; g_q = g_n = 0;
        if (vmc_kick(&v, i, VMC_PATH_VIF)) { printf("MESHVIEW: mesh %u kick failed\n", (unsigned)i); continue; }
        uint32_t h = g_h, gq = g_q, gn = g_n;
        sink = 1; uint64_t best = ~0ull; uint32_t calls = 0;
        for (int r = 0; r < REPS; r++) {
            uint32_t c0 = prog_calls();
            uint64_t t0 = timer_ns_gettime64();
            vmc_kick(&v, i, VMC_PATH_VIF);
            uint64_t t = timer_ns_gettime64() - t0;
            calls = prog_calls() - c0;
            if (t < best) best = t;
        }
        tall += best; vall += m->nvert;
        printf("MESHVIEW: mesh %u %s chunk %08lx k %08lx nv %u nb %u | kick %lu us %lu ns/v calls %u miss %u unk %u gif %u qw %u kicks hash %08lx\n",
               (unsigned)i, vmc_str(&v, m->name), (unsigned long)m->chunk, (unsigned long)m->k, (unsigned)m->nvert, (unsigned)m->nbatch,
               (unsigned long)(best / 1000), (unsigned long)(m->nvert ? best / m->nvert : 0), (unsigned)calls,
               (unsigned)(dc_vu1_stats.dispatch_miss - miss0), (unsigned)(dc_vu1_stats.mpg_unknown - unk0), (unsigned)gq, (unsigned)gn,
               (unsigned long)h);
    }
    printf("MESHVIEW: total kick %lu us for %u vertices (%lu ns/v), dispatch_miss %u mpg_unknown %u runs %u\n",
           (unsigned long)(tall / 1000), (unsigned)vall, (unsigned long)(vall ? tall / vall : 0), (unsigned)dc_vu1_stats.dispatch_miss,
           (unsigned)dc_vu1_stats.mpg_unknown, (unsigned)dc_vu1_stats.runs);

    /* 2. render the model MV_MODEL */
    const char *model = ""; uint32_t nmod = 0, sel[256], ns = 0, nv = 0;
    for (uint32_t i = 0; i < v.h->nmesh; i++) {
        if (strcmp(vmc_str(&v, v.m[i].model), model)) { model = vmc_str(&v, v.m[i].model); nmod++; }
        if (nmod == MV_MODEL + 1 && ns < 256) { sel[ns++] = i; nv += v.m[i].nvert; }
    }
    if (!ns) { printf("MESHVIEW: no model %d\n", MV_MODEL); return 1; }
    for (uint32_t k = 0; k < ns; k++) {                       /* untextured: PRMODE IIP (keep FGE/ABE bits) */
        uint32_t *c = vmc_stream(&v, v.m[sel[k]].s_const, NULL);
        c[v.m[sel[k]].prmode_word] &= ~0x10u;
    }
    printf("MESHVIEW: render model %d %s: %u meshes %u vertices\n", MV_MODEL, vmc_str(&v, v.m[sel[0]].model), (unsigned)ns, (unsigned)nv);
    sink = 0;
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
        }
        if (frame == 61) printf("MESHVIEW: ready\n");
    }
    return 0;
}
