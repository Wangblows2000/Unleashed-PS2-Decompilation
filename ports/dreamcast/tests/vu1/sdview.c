/* SH-4 (flycast) check of the stream-direct path (src/platform/dc_sd.c; docs/VU1.md "Stream-direct batches").  TEST ONLY.
 * The embedded corpus, every mesh through the game's VIF1 path (dc_vu1_vif1_run) three times from the same VU1 state:
 * SD off (per code + native kernels), SD with the C pass, SD with the assembly pass (dc_sd_sh4.c).  Per mesh the GIF
 * stream hash and the VU1 registers are compared (all three), and VU1 memory (C vs assembly: both skip the same
 * input); the kick time is the minimum of REPS runs (MMU on, as in the game).  -DSD_TA (sdviewta_*): tests/vu1/ta_stub.c linked, the direct TA
 * path on (the compact packets), its entries and call sequence compared too (reset per run, closed after it).  Lines:
 *   SDVIEW: mesh <i> v <n> | off <ns> C <ns> asm <ns> [MISMATCH ...]
 *   SDVIEW: done meshes M vertices V | ns/v off X C Y asm Z | mismatches asm-C A sd-off B
 * -DSD_SPH (sdviewsph_*, a native corpus): a small drawn area and a wide depth fit; the C pass's run is the assembly
 * pass without the sphere test (dc_vu1n_sph_out), so "asm-C" compares the batches it rejects with the same batches
 * transformed ("sph regs / mem / pool / outside"; no-clip batches are not dropped after the transform: there the
 * pool may only lose triangles outside the area).
 * -DSD_RUN (sdviewrun_*, a native corpus): the C pass's run is the assembly pass batch by batch, the assembly pass's with
 * dc_vu1n_nc_run: "asm-C" = TA entries, GIF stream, registers (but the reads past the last vertex) and VU memory outside
 * the batches' input differ.
 * tests/vu1/sd.mk sdview; run: OUT=<dir> WALL=600 TMO=650 tools/run_flycast.sh build-vu1/sh4/sdview_dr.elf 3000 'SDVIEW: done' */
#include <kos.h>
#include <arch/timer.h>
#include <arch/mmu.h>
#include <stdio.h>
#include <string.h>
#include "dc_vu1.h"
#include "dc_sd.h"
#include "vmc.h"

#ifndef REPS
#define REPS 3
#endif
const dc_vu1_prog_t dc_vu0_progs[1];
const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i;
uint32_t dc_vu0_vi[32];
extern uint8_t sd_corpus[], sd_corpus_end[];
extern int dc_sd_use_c, dc_sd_off;
extern void (*dc_vu1n_ta_cap)(const uint32_t *tag, const uint32_t *iv, uint32_t n) __attribute__((weak));
#ifdef SD_TA
void dc_vu1_ta_close(void); uint32_t ta_stub_hash(uint32_t *nent); void ta_stub_reset(void);
uint32_t ta_stub_pool_hash(void); const uint32_t *ta_stub_pool(uint32_t *nent);
static uint32_t p0[8 * 16384] __attribute__((aligned(32))), p0n, ph[3];
/* the pool's triangles (7 vertex words each, the strips resolved): equal for a corpus and its native packets
 * (tests/vu1/vmc_nm1.py), whose batches, hence call sequence and VU1 registers, differ */
static uint32_t trih[3] = { 2166136261u, 2166136261u, 2166136261u }, trin[3];
static void tri_add(int md) {
    uint32_t n, h = trih[md]; const uint32_t *p = ta_stub_pool(&n);
    for (uint32_t i = 0, k = 0; i < n; i++, p += 8) {
        if (++k >= 3) { trin[md]++; for (int j = -16; j < 8; j++) if (j & 7) h = (h ^ p[j]) * 16777619u; }
        if (p[0] == 0xF0000000u) k = 0;
    }
    trih[md] = h;
}
#endif

#ifdef SD_TA
extern int dc_vu1n_norun;
#endif
#ifdef SD_RUN
static uint32_t run_rh[3], run_rx[3], run_bad[4];
#endif
#ifdef SD_SPH
extern int dc_vu1n_sph_no; extern float ta_stub_win[6];
static uint32_t p1[8 * 16384] __attribute__((aligned(32))), p1n, sph_bad[5], sph_lost, sph_rh[3];
/* the next triangle of a pool from entry *i (k: vertices of the open strip): its last entry, or NULL */
static const uint32_t *tri_next(const uint32_t *p, uint32_t n, uint32_t *i, uint32_t *k) {
    while (*i < n) {
        const uint32_t *e = p + 8 * (*i)++;
        const uint32_t c = ++*k;
        if (e[0] == 0xF0000000u) *k = 0;
        if (c >= 3) return e;
    }
    return NULL;
}
static int tri_eq(const uint32_t *a, const uint32_t *b) { for (int j = -16; j < 8; j++) if ((j & 7) && a[j] != b[j]) return 0; return 1; }
static int tri_outside(const uint32_t *t) {
    const float w = ta_stub_win[1] - (2048.0f - 320.0f), h = ta_stub_win[3] - (2048.0f - 224.0f);
    int a = 15;
    for (int j = -16; j <= 0; j += 8) {
        const float x = ((const float *)(t + j))[1], y = ((const float *)(t + j))[2] * (448.0f / 480.0f);
        a &= (x <= 0.0f) | (x >= w) << 1 | (y <= 0.0f) << 2 | (y >= h) << 3;
    }
    return a != 0;
}
/* p1 (without the test) -> the pool now (with it): only triangles outside the area gone; 0 = yes */
static int sph_pool(void) {
    uint32_t n, i = 0, k = 0, i1 = 0, k1 = 0; const uint32_t *p = ta_stub_pool(&n), *a = tri_next(p, n, &i, &k), *b;
    while ((b = tri_next(p1, p1n, &i1, &k1))) {
        if (a && tri_eq(a, b)) { a = tri_next(p, n, &i, &k); continue; }
        if (!tri_outside(b)) return 1;
        sph_lost++;
    }
    return a != NULL;
}
#endif
#ifdef SD_TA
/* TA output stage alone ("SDVIEW: tabench"): every compact packet dc_vu1n_ta_iv gets in the assembly path's run (tag,
 * the last vertex's GIF words, the records: dc_vu1_native.c -DDC_VU1N_TA_CAP) is recorded and replayed REPS times through
 * dc_vu1n_ta_iv with nothing else running (per mesh: batch close, stub reset); the minimum, and the stub's hash of one
 * untimed replay (entries + call sequence: equal across builds = same output).  Record: 24 words n, 3 -, tag[4],
 * last[12], 4 -; then 8 n record words (32-byte aligned); n = 0: a mesh starts. */
#define CAPW (720u << 10)
static uint32_t cap[CAPW] __attribute__((aligned(32))), capn, capov;
static void cap_fn(const uint32_t *tag, const uint32_t *iv, uint32_t n) {
    if (capn + 24 + 8 * n + 24 > CAPW) { capov = 1; return; }
    uint32_t *c = cap + capn;
    c[0] = n; memcpy(c + 4, tag, 16); memcpy(c + 8, tag + 4 + 12 * (n - 1), 48); memcpy(c + 24, iv, 32 * n);
    capn += 24 + 8 * n;
}
/* dropped packets (ta_drop): n | 0x80000000, tag, the last two vertices' records in words 8-23, no records after */
extern void (*dc_vu1n_ta_dcap)(const uint32_t *tag, const uint32_t *r2, uint32_t n) __attribute__((weak));
extern uint32_t dc_vu1n_ta_dropc[4] __attribute__((weak));
void dc_vu1n_ta_drop_test(const uint32_t *tag, const uint32_t *r2, uint32_t n) __attribute__((weak));
static uint32_t capnd, cap_nodrop;
static void dcap_fn(const uint32_t *tag, const uint32_t *r2, uint32_t n) {
    if (capn + 48 > CAPW) { capov = 1; return; }
    uint32_t *c = cap + capn;
    c[0] = n | 0x80000000u; memcpy(c + 4, tag, 16); memcpy(c + 8, r2, 64);
    capn += 24; capnd++;
}
static uint64_t cap_play(uint32_t *hash, uint32_t *np, uint32_t *nvp) {
    uint32_t h = 2166136261u, npk = 0, nvt = 0;
    const uint64_t t0 = timer_ns_gettime64();
    for (uint32_t o = 0; o < capn;) {
        const uint32_t *c = cap + o, n = c[0];
        if (n >> 31) { o += 24; if (!cap_nodrop) dc_vu1n_ta_drop_test(c + 4, c + 8, n & 0x7FFF); continue; }
        o += 24 + 8 * n;
        if (!n) { dc_vu1_ta_close(); if (hash) { const uint32_t x = ta_stub_hash(NULL); h = (h ^ x) * 16777619u; } ta_stub_reset(); continue; }
        uint32_t *m = dc_vu1.mem[0].u;
        for (int j = 0; j < 4; j++) m[j] = c[4 + j];
        for (int j = 0; j < 12; j++) m[4 + 12 * (n - 1) + j] = c[8 + j];
        dc_vu1n_ta_iv(&dc_vu1, 0, c + 24, n);
        npk++; nvt += n;
    }
    dc_vu1_ta_close();
    const uint64_t t = timer_ns_gettime64() - t0;
    if (hash) { const uint32_t x = ta_stub_hash(NULL); *hash = (h ^ x) * 16777619u; }
    ta_stub_reset();
    *np = npk; *nvp = nvt;
    return t;
}
#endif
static uint32_t g_h;
void dc_gif_stream(const uint64_t *p, uint32_t qwc) {
    const uint32_t *w = (const uint32_t *)p;
    for (uint32_t k = 0; k < 4 * qwc; k++) g_h = (g_h ^ w[k]) * 16777619u;
}
static uint32_t fnv(uint32_t h, const void *p, size_t n) { const uint8_t *b = p; while (n--) h = (h ^ *b++) * 16777619u; return h; }
static dc_vu1_t snap __attribute__((aligned(32)));

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    __builtin_sh_set_fpscr(__builtin_sh_get_fpscr() | 1u | (1u << 18));   /* the game's FPSCR (src/main.c: RM = zero, DN): the VU mode */
    mmu_init_basic();               /* MMU on, as in the game: flycast charges memory ops 5 cycles with it (2 without) */
    vmc_t v;
    if (vmc_open(&v, sd_corpus, (uint32_t)(sd_corpus_end - sd_corpus))) { printf("SDVIEW: corpus rejected\n"); return 1; }
#ifdef SD_TA
    dc_vu1_ta_on = 1;
    printf("SDVIEW: start corpus %u meshes, REPS %d, direct TA (stub)\n", (unsigned)v.h->nmesh, REPS);
#else
    printf("SDVIEW: start corpus %u meshes, REPS %d\n", (unsigned)v.h->nmesh, REPS);
#endif
    dc_vu1_init(); memset(dc_vu1.mem, 0, sizeof dc_vu1.mem);
#ifdef SD_SPH
    { const float w[6] = { 2048.0f - 322.0f, 2048.0f - 60.0f, 2048.0f - 226.0f, 2048.0f - 20.0f, 1e-30f, 1e30f }; memcpy(ta_stub_win, w, sizeof w); }
#endif
    uint64_t tot[3] = { 0, 0, 0 }; uint32_t nv = 0, bad_ac = 0, bad_so = 0, bad_rg = 0, oh = 2166136261u;
    for (uint32_t i = 0; i < v.h->nmesh; i++) {
        dc_vu1_sync();
        memcpy(&snap, &dc_vu1, sizeof snap);
        uint32_t gh[3], rh[3], mh[3], th[3] = { 0, 0, 0 }; uint64_t best[3];
        dc_vu1_t after[1];
        for (int md = 0; md < 3; md++) {           /* 0 off, 1 C, 2 asm */
#ifdef SD_SPH
            dc_sd_off = md == 0; dc_sd_use_c = 0; dc_vu1n_sph_no = md != 2;
#else
            dc_sd_off = md == 0; dc_sd_use_c = md == 1;
#endif
#ifdef SD_TA
            dc_vu1n_norun = 1;
#endif
#ifdef SD_RUN
            dc_sd_use_c = 0; dc_vu1n_norun = md != 2;
#endif
            best[md] = ~0ull;
            for (int r = 0; r < REPS; r++) {
                dc_vu1_sync();
                memcpy(&dc_vu1, &snap, sizeof snap);
                g_h = 2166136261u;
#ifdef SD_TA
                ta_stub_reset();
#endif
                const uint64_t t0 = timer_ns_gettime64();
                if (vmc_kick(&v, i, VMC_PATH_VIF)) printf("SDVIEW: kick error mesh %u\n", (unsigned)i);
#ifdef SD_TA
                dc_vu1_ta_close();
#endif
                const uint64_t t = timer_ns_gettime64() - t0;
                if (t < best[md]) best[md] = t;
            }
            gh[md] = g_h;
#ifdef SD_TA
            th[md] = ta_stub_hash(NULL); ph[md] = ta_stub_pool_hash(); tri_add(md);
            if (md == 0) { uint32_t ne; const uint32_t *pp = ta_stub_pool(&ne); p0n = ne; memcpy(p0, pp, 32 * ne); }
#ifdef SD_SPH
            if (md == 1) { uint32_t ne; const uint32_t *pp = ta_stub_pool(&ne); p1n = ne; memcpy(p1, pp, 32 * ne); }
            if (md == 2) { sph_bad[2] += ph[1] != ph[2]; if (sph_pool()) { sph_bad[3]++; printf("SDVIEW: MISMATCH sph pool mesh %u\n", (unsigned)i); } }
#else
            if (md == 2 && th[0] != th[2]) {
                uint32_t ne; const uint32_t *pp = ta_stub_pool(&ne);
                printf("SDVIEW:  ta pool %d entries %lu/%lu\n", ph[0] != ph[2], (unsigned long)p0n, (unsigned long)ne);
                for (uint32_t e = 0; e < ne && e < p0n; e++)
                    if (memcmp(pp + 8 * e, p0 + 8 * e, 32)) {
                        printf("SDVIEW:  entry %lu off", (unsigned long)e);
                        for (int j = 0; j < 8; j++) printf(" %08lx", (unsigned long)p0[8 * e + j]);
                        printf(" | sd");
                        for (int j = 0; j < 8; j++) printf(" %08lx", (unsigned long)pp[8 * e + j]);
                        printf("\n");
                        break;
                    }
            }
#endif
#endif
            dc_vu1_sync();
#ifdef SD_SPH
            {   /* the registers without what a no-clip batch's tail reads past its last vertex (stale input: nc_tail) */
                static dc_vu1_t z; memcpy(&z, &dc_vu1, offsetof(dc_vu1_t, mem));
                memset(z.vf[20], 0, 48); memset(z.vf[25], 0, 16); memset(z.acc, 0, 16); z.q = 0;
                sph_rh[md] = fnv(2166136261u, &z, offsetof(dc_vu1_t, mem));
            }
#endif
#ifdef SD_RUN
            {
                static dc_vu1_t z; memcpy(&z, &dc_vu1, offsetof(dc_vu1_t, mem));
                memset(z.vf[20], 0, 48); memset(z.vf[25], 0, 16); memset(z.acc, 0, 16); z.q = 0;
                run_rh[md] = fnv(2166136261u, &z, offsetof(dc_vu1_t, mem));
                const uint32_t tp = dc_vu1.tops & 0x3FF, nl = dc_vu1.mem[tp].u[0];   /* the last batch: header, tags, last GIF vertex */
                uint32_t x = fnv(2166136261u, &dc_vu1.mem[tp], 32); x = fnv(x, &dc_vu1.mem[tp + 112], 16);
                run_rx[md] = nl >= 1 && tp + 113 + 3 * nl <= 1024 ? fnv(x, &dc_vu1.mem[tp + 110 + 3 * nl], 48) : x;
            }
#endif
            rh[md] = fnv(2166136261u, &dc_vu1, offsetof(dc_vu1_t, mem));
            mh[md] = fnv(2166136261u, dc_vu1.mem, sizeof dc_vu1.mem);
            dc_vu1_sync(); if (md == 0) memcpy(after, &dc_vu1, sizeof dc_vu1);
        }
        dc_vu1_sync();
        memcpy(&dc_vu1, after, sizeof dc_vu1);    /* the next mesh starts from the per-code path's state */
#ifdef SD_RUN
        run_bad[0] += ph[1] != ph[2]; run_bad[1] += run_rh[1] != run_rh[2]; run_bad[2] += run_rx[1] != run_rx[2]; run_bad[3] += gh[1] != gh[2];
        const int ac = gh[1] != gh[2] || run_rh[1] != run_rh[2] || run_rx[1] != run_rx[2] || ph[1] != ph[2],
#else
        const int ac = gh[1] != gh[2] || rh[1] != rh[2] || mh[1] != mh[2] || th[1] != th[2],
#endif
#ifdef SD_TA      /* TA entries (pool), not the GIF stream / call sequence: SD does not XGKICK the all-behind and near-plane
                   * batches' empty packets, so its strip batches stay open where the per-code path ends and begins them */
                  so = rh[0] != rh[2] || ph[0] != ph[2];
#else
                  so = gh[0] != gh[2] || rh[0] != rh[2] || th[0] != th[2];
#endif
#ifdef SD_SPH
        sph_bad[0] += rh[1] != rh[2]; sph_bad[4] += sph_rh[1] != sph_rh[2]; sph_bad[1] += mh[1] != mh[2];
#endif
        bad_ac += ac; bad_so += so; bad_rg += rh[0] != rh[2];
        oh = fnv(oh, &gh[2], 4); oh = fnv(oh, &rh[2], 4); oh = fnv(oh, &mh[2], 4); oh = fnv(oh, &th[2], 4);
        nv += v.m[i].nvert;
        for (int md = 0; md < 3; md++) tot[md] += best[md];
        printf("SDVIEW: mesh %u v %u | off %lu C %lu asm %lu%s%s\n", (unsigned)i, (unsigned)v.m[i].nvert, (unsigned long)best[0],
               (unsigned long)best[1], (unsigned long)best[2], ac ? " MISMATCH asm-C" : "", so ? " MISMATCH sd-off" : "");
        if (so) printf("SDVIEW:  sd-off gif %d regs %d ta %d\n", gh[0] != gh[2], rh[0] != rh[2], th[0] != th[2]);
    }
#if defined(SD_TA) && !defined(SD_SPH)
    if (&dc_vu1n_ta_cap) {
        dc_sd_off = 0; dc_sd_use_c = 0;
        for (uint32_t i = 0; i < v.h->nmesh; i++) {
            if (capn + 24 <= CAPW) { cap[capn] = 0; capn += 24; }
            dc_vu1_sync(); ta_stub_reset();
            dc_vu1n_ta_cap = cap_fn; vmc_kick(&v, i, VMC_PATH_VIF); dc_vu1n_ta_cap = NULL;
            dc_vu1_ta_close();
        }
        dc_vu1_sync(); ta_stub_reset();
        uint32_t h = 0, np = 0, nvt = 0; uint64_t best = ~0ull;
        cap_play(&h, &np, &nvt);
        for (int r = 0; r < REPS + 2; r++) { const uint64_t t = cap_play(NULL, &np, &nvt); if (t < best) best = t; }
        printf("SDVIEW: tabench packets %lu vertices %lu%s | ns/packet %lu ns/v %lu | hash %08lx\n", (unsigned long)np, (unsigned long)nvt,
               capov ? " (capture full)" : "", (unsigned long)(best / (np ? np : 1)), (unsigned long)(best / (nvt ? nvt : 1)), (unsigned long)h);
        /* the same with dropped packets: a narrower drawn area and a wide depth fit (the stub's window), so batches
         * beyond its right edge or all back-facing are dropped; replayed with and without the drops' joins */
        if (&dc_vu1n_ta_dcap) {
            extern float ta_stub_win[6];
            const float w[6] = { 2048.0f - 322.0f, 2048.0f + 100.0f, 2048.0f - 226.0f, 2048.0f + 226.0f, 1e-30f, 1e30f };
            memcpy(ta_stub_win, w, sizeof w);
            capn = 0; capov = 0;
            for (uint32_t i = 0; i < v.h->nmesh; i++) {
                if (capn + 24 <= CAPW) { cap[capn] = 0; capn += 24; }
                dc_vu1_sync(); ta_stub_reset();
                dc_vu1n_ta_cap = cap_fn; dc_vu1n_ta_dcap = dcap_fn; vmc_kick(&v, i, VMC_PATH_VIF); dc_vu1n_ta_cap = NULL; dc_vu1n_ta_dcap = NULL;
                dc_vu1_ta_close();
            }
            dc_vu1_sync(); ta_stub_reset();
            uint64_t b2[2] = { ~0ull, ~0ull }; uint32_t h2 = 0;
            dc_vu1n_ta_dropc[0] = dc_vu1n_ta_dropc[1] = dc_vu1n_ta_dropc[2] = dc_vu1n_ta_dropc[3] = 0;
            cap_play(&h2, &np, &nvt);
            const uint32_t dj[4] = { dc_vu1n_ta_dropc[0], dc_vu1n_ta_dropc[1], dc_vu1n_ta_dropc[2], dc_vu1n_ta_dropc[3] };
            for (int md = 0; md < 2; md++) { cap_nodrop = md; for (int r = 0; r < REPS + 2; r++) { const uint64_t t = cap_play(NULL, &np, &nvt); if (t < b2[md]) b2[md] = t; } }
            cap_nodrop = 0;
            printf("SDVIEW: tabench drops: packets %lu dropped %lu%s (fused join %lu, next join %lu, skip %lu, after a drop %lu) | total ns %lu, without the drops %lu: ns/drop %ld | hash %08lx\n",
                   (unsigned long)np, (unsigned long)capnd, capov ? " (capture full)" : "", (unsigned long)dj[0], (unsigned long)dj[1], (unsigned long)dj[2], (unsigned long)dj[3],
                   (unsigned long)b2[0], (unsigned long)b2[1], capnd ? (long)((int64_t)(b2[0] - b2[1]) / (int64_t)capnd) : 0, (unsigned long)h2);
        }
    }
#endif
    { extern unsigned dc_vu1_sdchk[2] __attribute__((weak));       /* sd.mk SDCHK (default): the P / L matcher, asm vs C */
      if (dc_vu1_sdchk) printf("SDVIEW: matcher asm vs C %u compared, %u differing\n", dc_vu1_sdchk[0], dc_vu1_sdchk[1]); }
    dc_vu1_report();                /* VU1 / VU1SD counter lines before the done line (the shape P memo's hits) */
    { extern uint32_t dc_nc_skipchk[4] __attribute__((weak));   /* sd.mk sdviewchk: the cull's skip state vs the kernels' */
      if (&dc_nc_skipchk) printf("SDVIEW: skip check %lu batches compared, %lu differing (%lu words)\n", (unsigned long)dc_nc_skipchk[0],
                                 (unsigned long)dc_nc_skipchk[1], (unsigned long)dc_nc_skipchk[2]); }
#ifdef SD_TA
    printf("SDVIEW: triangles off %lu %08lx C %lu %08lx asm %lu %08lx\n", (unsigned long)trin[0], (unsigned long)trih[0], (unsigned long)trin[1],
           (unsigned long)trih[1], (unsigned long)trin[2], (unsigned long)trih[2]);
#endif
#ifdef SD_RUN
    printf("SDVIEW: runs against single batches, meshes differing: TA entries %lu, registers %lu, last batch in VU memory %lu, GIF %lu\n",
           (unsigned long)run_bad[0], (unsigned long)run_bad[1], (unsigned long)run_bad[2], (unsigned long)run_bad[3]);
#endif
#ifdef SD_SPH
    printf("SDVIEW: sph meshes differing: regs %lu (%lu but for the reads past the last vertex), VU memory %lu, TA entries %lu; a visible triangle lost or changed %lu; outside triangles not sent %lu\n",
           (unsigned long)sph_bad[0], (unsigned long)sph_bad[4], (unsigned long)sph_bad[1], (unsigned long)sph_bad[2], (unsigned long)sph_bad[3], (unsigned long)sph_lost);
#endif
    printf("SDVIEW: output hash %08lx (assembly path: GIF, registers, VU memory, TA; equal across builds = same output)\n",
           (unsigned long)oh);
    printf("SDVIEW: done meshes %u vertices %lu | ns/v off %lu C %lu asm %lu | mismatches asm-C %lu sd-off %lu (registers %lu)\n",
           (unsigned)v.h->nmesh, (unsigned long)nv, (unsigned long)(tot[0] / nv), (unsigned long)(tot[1] / nv),
           (unsigned long)(tot[2] / nv), (unsigned long)bad_ac, (unsigned long)bad_so, (unsigned long)bad_rg);
    return 0;
}
