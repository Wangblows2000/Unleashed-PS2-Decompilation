/* VU1 on-target benchmark + check (KOS ELF, never part of the game).  Replays the host-recorded cases
 * (vu1diff -D, format tests/vu1/vu1bench.h) through the SH-4 build of the translated chunks and src/platform/dc_vu1.c:
 *   - check: final registers / data memory / GIF stream hashed and compared with the host translation's results;
 *   - time:  dc_vu1_run() per case, minimum of REPS runs from the same restored state (GIF output only counted).
 * Serial output: "VUB: <unit> <entry> <ns> <vertices> <kqwc> <ok:R M K S> <VU pairs executed>" per case, then a summary.
 * On a check failure the final state is dumped ("VUD: <record> ..." lines, first 8 failures).  The same file builds on
 * the host (tests/vu1/Makefile bench_host): replays the blob with the host translation, dumps the records given as
 * arguments, so a target failure can be diffed word by word (tests/vu1/vud_diff.py).
 * Build/run: tests/vu1/sh4.mk (OUT=build-vu1/run_O2 RAM32=1 tools/run_flycast.sh build-vu1/sh4/vu1bench_O2.elf ...). */
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dc_vu1.h"
#include "vu1bench.h"
#ifdef __sh__
#include <kos.h>
#include <dc/matrix.h>
#else
#include <time.h>
#include <xmmintrin.h>
static uint64_t timer_ns_gettime64(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (uint64_t)t.tv_sec * 1000000000u + t.tv_nsec; }
#endif

/* dc_vu1.c VU0 section externs (unused here) */
const dc_vu1_prog_t dc_vu0_progs[1];
const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i;
uint32_t dc_vu0_vi[32];

extern const uint8_t vub_blob[], vub_blob_end[];
#ifdef __sh__
static void dc_xm_load_probe(const float *m, const float *v, float *o) {
    mat_load((const matrix_t *)m);
    register float x __asm__("fr0") = v[0]; register float y __asm__("fr1") = v[1];
    register float z __asm__("fr2") = v[2]; register float w __asm__("fr3") = v[3];
    __asm__ __volatile__("ftrv xmtrx,fv0" : "+f"(x), "+f"(y), "+f"(z), "+f"(w));
    o[0] = x; o[1] = y; o[2] = z; o[3] = w;
}
#endif

static int hashing;
static uint32_t g_kh, g_kq, g_kn;
void dc_gif_stream(const uint64_t *p, uint32_t qwc) {
    g_kq += qwc; g_kn++;
    if (hashing) { const uint32_t *w = (const uint32_t *)p; for (uint32_t k = 0; k < 4 * qwc; k++) g_kh = vub_h(g_kh, w[k]); }
}

#ifndef REPS
#define REPS 5
#endif
static dc_vu1_t snap __attribute__((aligned(32)));

static const uint32_t *unit_ptr[512];
static uint32_t unit_idx_max;

static void load_unit(const uint32_t *u) {
    dc_vu1_init();
    uint32_t nch = u[1]; const uint32_t *p = u + 2;
    for (uint32_t k = 0; k < nch; k++) {
        uint32_t addr = p[0], num = p[1];
        dc_vu1_vifcode(0x4A000000u | ((num & 0xFF) << 16) | addr, p + 2, 2 * num);
        p += 2 + 2 * num;
    }
}

#ifdef __sh__
/* calibration: a loop of known SH-4 instruction count (4 insns / iteration: add, add, dt, bf/s delay slot) */
static uint32_t calib(uint32_t n) {
    uint32_t a = 0, b = 1, c = n;
    uint64_t t0 = timer_ns_gettime64();
    __asm__ volatile("1: add %1,%0\n\tdt %2\n\tbf/s 1b\n\tadd #1,%1\n" : "+r"(a), "+r"(b), "+r"(c));
    uint64_t t1 = timer_ns_gettime64();
    return (uint32_t)(t1 - t0);
}

/* FPU behaviour probe under the dc_vu1_run FPSCR (RM = round to zero, DN = denormals flushed): real SH-4 gives
 * 1/3 = 3eaaaaaa (RZ), 3eaaaaab means round-to-nearest (emulator ignores RM); tiny*tiny -> 0 (DN/underflow). */
static void fpu_probe(void) {
    volatile float a = 1.0f, b = 3.0f, t = 1e-30f, big = 3e38f, mn = 1.1754944e-38f, half = 0.5f;
    volatile float f1 = 1.0f + 1.0f / 4194304.0f, f2 = 1.0f - 1.0f / 8388608.0f, f3 = -1.0f;   /* fmac probe */
    uint32_t o, n; __asm__ volatile("sts fpscr,%0" : "=r"(o));
    n = o | 1u | (1u << 18); __asm__ volatile("lds %0,fpscr" : : "r"(n));
    float q = a / b, m = t * t, s = big + big, d = mn * half;
    /* f1*f2 = 1 + 2^-23 - 2^-45: fmul RZ -> 1.0, then -1 -> 0 (00000000; round-to-nearest: 34000000);
     * a fused FMAC keeps the product exact: 2^-23 - 2^-45 = 33fffff8 */
    register float fr0 __asm__("fr0") = f1; float fm = f2, fn = f3;
    __asm__ volatile("fmac fr0,%1,%0" : "+f"(fn) : "f"(fm), "f"(fr0));
    volatile float sepm = f1 * f2; float sep = sepm + f3;
    volatile int32_t bigi = 16777219; volatile uint32_t dbits = 5; volatile float scale = 1.2676506e30f;   /* 2^100 */
    float fi = (float)bigi; union { uint32_t u; float f; } du; du.u = dbits; float dm = du.f * scale;
    volatile float five = 5.0f; float sq = sqrtf(five);
    float mt[16] __attribute__((aligned(32))) = { 1.1f, 2.2f, 3.3f, 4.4f, 5.5f, 6.6f, 7.7f, 8.8f, 9.9f, 1.3f, 2.7f, 3.1f, 0.3f, 0.7f, 0.9f, 1.7f };
    float v[4] = { 1.37f, -2.71f, 3.14f, 1.0f }, fo[4], so[4];
    dc_xm_load_probe(mt, v, fo);
    for (int i = 0; i < 4; i++) so[i] = ((mt[i] * v[0] + mt[4 + i] * v[1]) + mt[8 + i] * v[2]) + mt[12 + i] * v[3];
    __asm__ volatile("lds %0,fpscr" : : "r"(o));
    uint32_t u[4]; memcpy(&u[0], &q, 4); memcpy(&u[1], &m, 4); memcpy(&u[2], &s, 4); memcpy(&u[3], &d, 4);
    printf("VUB: fpu RZ|DN: 1/3=%08lx tiny^2=%08lx max+max=%08lx minnorm/2=%08lx\n", (unsigned long)u[0], (unsigned long)u[1], (unsigned long)u[2], (unsigned long)u[3]);
    { uint32_t x, y; memcpy(&x, &fn, 4); memcpy(&y, &sep, 4);
      printf("VUB: fmac f1*f2-1: fmac=%08lx fmul+fadd=%08lx (%s)\n", (unsigned long)x, (unsigned long)y, x == y ? "same" : "fmac fused"); }
    { uint32_t x, y; memcpy(&x, &fi, 4); memcpy(&y, &dm, 4);
      uint32_t z; memcpy(&z, &sq, 4);
      printf("VUB: fpu float(16777219)=%08lx (RZ 4b800001, RN 4b800002) denorm(5)*2^100=%08lx (DN: 0) sqrt(5)=%08lx (RZ 400f1bbc, RN 400f1bbd)\n", (unsigned long)x, (unsigned long)y, (unsigned long)z); }
    int dif = 0; for (int i = 0; i < 4; i++) { uint32_t x, y; memcpy(&x, &fo[i], 4); memcpy(&y, &so[i], 4); dif += x != y; }
    uint32_t x0, y0; memcpy(&x0, &fo[0], 4); memcpy(&y0, &so[0], 4);
    printf("VUB: ftrv vs scalar chain: %d of 4 lanes differ (x: %08lx vs %08lx)\n", dif, (unsigned long)x0, (unsigned long)y0);
}

#endif

/* final state of a record (diffable against the host replay) */
static void dump_state(uint32_t k) {
    const uint32_t *f = (const uint32_t *)dc_vu1.vf;
    for (int r = 1; r < 32; r++) printf("VUD: %lu vf%d %08lx %08lx %08lx %08lx\n", (unsigned long)k, r, (unsigned long)f[4 * r], (unsigned long)f[4 * r + 1], (unsigned long)f[4 * r + 2], (unsigned long)f[4 * r + 3]);
    for (int r = 1; r < 16; r++) printf("VUD: %lu vi%d %04lx\n", (unsigned long)k, r, (unsigned long)(dc_vu1.vi[r] & 0xFFFF));
    for (int a = 0; a < 1024; a++) {
        const uint32_t *w = dc_vu1.mem[a].u;
        if (w[0] | w[1] | w[2] | w[3]) printf("VUD: %lu mem%d %08lx %08lx %08lx %08lx\n", (unsigned long)k, a, (unsigned long)w[0], (unsigned long)w[1], (unsigned long)w[2], (unsigned long)w[3]);
    }
    printf("VUD: %lu kick %08lx %lu %lu tpc %lu\n", (unsigned long)k, (unsigned long)g_kh, (unsigned long)g_kq, (unsigned long)g_kn, (unsigned long)(dc_vu1.tpc & 0x7FF));
}

int main(int argc, char **argv) {
    const vub_hdr_t *h = (const vub_hdr_t *)vub_blob;
    static unsigned char want[4096]; unsigned ndump = 0;
    for (int a = 1; a < argc; a++) { long k = atol(argv[a]); if (k >= 0 && k < 4096) want[k] = 1; }
    (void)want;
    if (h->magic != VUB_MAGIC || h->prefix != offsetof(dc_vu1_t, mem)) { printf("VUB: bad blob (magic %08lx prefix %lu)\n", (unsigned long)h->magic, (unsigned long)h->prefix); return 1; }
    printf("VUB: start units %lu records %lu reps %d\n", (unsigned long)h->nunits, (unsigned long)h->nrec, REPS);
#ifdef __sh__
    uint32_t c1 = calib(1000000), c2 = calib(4000000);
    fpu_probe();
    printf("VUB: calib 4-insn loop: %lu ns / 1M iter, %lu ns / 4M iter\n", (unsigned long)c1, (unsigned long)c2);
#else
    _mm_setcsr((_mm_getcsr() & ~0x6000u) | 0x6000u | 0x8000u | 0x0040u);   /* RZ + FTZ + DAZ, as vu1diff */
#endif
    const uint32_t *p = (const uint32_t *)(h + 1);
    for (uint32_t k = 0; k < h->nunits; k++) {
        uint32_t idx = p[0], nch = p[1];
        if (idx < 512) { unit_ptr[idx] = p; if (idx > unit_idx_max) unit_idx_max = idx; }
        p += 2;
        for (uint32_t c = 0; c < nch; c++) p += 2 + 2 * p[1];
    }
    uint32_t cur = 0xFFFFFFFF, bad_r = 0, bad_m = 0, bad_k = 0, bad_s = 0, nok = 0, miss = 0;
    uint64_t tot_ns = 0, tot_v = 0;
    for (uint32_t k = 0; k < h->nrec; k++) {
        const vub_rec_t *r = (const vub_rec_t *)p;
        const uint8_t *pre = (const uint8_t *)(r + 1);
        const uint32_t *mw = (const uint32_t *)(pre + h->prefix);
        p = mw + 2 * r->nmem;
        if (r->unit != cur) {
            if (r->unit >= 512 || !unit_ptr[r->unit]) { printf("VUB: record %lu unknown unit\n", (unsigned long)k); continue; }
            load_unit(unit_ptr[r->unit]); cur = r->unit;
            if (dc_vu1_stats.mpg_unknown) { printf("VUB: unit %lu MPG not translated\n", (unsigned long)cur); dc_vu1_stats.mpg_unknown = 0; }
        }
        memset(&snap, 0, sizeof snap);
        memcpy(&snap, pre, h->prefix);
        for (uint32_t j = 0; j < r->nmem; j++) snap.mem[mw[2 * j] >> 2].u[mw[2 * j] & 3] = mw[2 * j + 1];
        /* check run */
        dc_vu1_sync();
        memcpy(&dc_vu1, &snap, sizeof snap);
        hashing = 1; g_kh = 2166136261u; g_kq = g_kn = 0;
        unsigned m0 = dc_vu1_stats.dispatch_miss;
        dc_vu1_run(r->entry);
        hashing = 0;
        if (dc_vu1_stats.dispatch_miss != m0) miss++;
        int okr = vub_hash_regs(&dc_vu1) == r->h_regs && (dc_vu1.tpc & 0x7FF) == r->tpc;
        int okm = vub_hash_mem(&dc_vu1) == r->h_mem;
        int okk = g_kh == r->h_kick && g_kq == r->kqwc && g_kn == r->nkick;
        /* structural: same control flow (stop pc, number and sizes of XGKICK packets) even where float rounding differs */
        int oks = (dc_vu1.tpc & 0x7FF) == r->tpc && g_kq == r->kqwc && g_kn == r->nkick;
        bad_r += !okr; bad_m += !okm; bad_k += !okk; bad_s += !oks; nok += okr && okm && okk;
#ifdef __sh__
        if (!(okr && okm && okk) && ndump < 8) { ndump++; dump_state(k); }
#else
        if (want[k & 4095]) dump_state(k);
#endif
        /* timed runs */
        uint32_t best = 0xFFFFFFFF;
        for (int rep = 0; rep < REPS; rep++) {
            dc_vu1_sync();
            memcpy(&dc_vu1, &snap, sizeof snap);
            uint64_t t0 = timer_ns_gettime64();
            dc_vu1_run(r->entry);
            uint64_t t1 = timer_ns_gettime64();
            if ((uint32_t)(t1 - t0) < best) best = (uint32_t)(t1 - t0);
        }
        tot_ns += best; tot_v += r->nvert;
        printf("VUB: %lu %lu %lu %lu %lu %c%c%c%c %lu%s\n", (unsigned long)r->unit, (unsigned long)r->entry, (unsigned long)best,
               (unsigned long)r->nvert, (unsigned long)r->kqwc, okr ? 'R' : 'r', okm ? 'M' : 'm', okk ? 'K' : 'k', oks ? 'S' : 's',
               (unsigned long)r->npairs, r->flags & 1 ? " hostbad" : "");
    }
    printf("VUB: done records %lu ok %lu bad regs %lu mem %lu kick %lu struct %lu miss %lu | total %lu us, %lu vertices\n",
           (unsigned long)h->nrec, (unsigned long)nok, (unsigned long)bad_r, (unsigned long)bad_m, (unsigned long)bad_k, (unsigned long)bad_s,
           (unsigned long)miss, (unsigned long)(tot_ns / 1000), (unsigned long)tot_v);
    printf("UNLEASHED-DC: exit\n");
    return 0;
}
