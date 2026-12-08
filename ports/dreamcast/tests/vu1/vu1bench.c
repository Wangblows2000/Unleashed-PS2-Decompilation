/* VU1 on-target benchmark + check (KOS ELF, never part of the game).  Replays the host-recorded cases
 * (vu1diff -D, format tests/vu1/vu1bench.h) through the SH-4 build of the translated chunks and src/platform/dc_vu1.c:
 *   - check: final registers / data memory / GIF stream hashed and compared with the host translation's results;
 *   - time:  dc_vu1_run() per case, minimum of REPS runs from the same restored state (GIF output only counted).
 * Serial output: "VUB: <unit> <entry> <ns> <vertices> <kqwc> <ok:R M K>" per case, then a summary.
 * Build/run: tests/vu1/Makefile.sh4 (OUT=build-vu1/run tools/run_flycast.sh build-vu1/vu1bench_O2.elf ...). */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include "dc_vu1.h"
#include "vu1bench.h"

/* dc_vu1.c VU0 section externs (unused here) */
const dc_vu1_prog_t dc_vu0_progs[1];
const unsigned dc_vu0_nprogs = 0;
dc_vq_t dc_vu0_data[256];
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i;
uint32_t dc_vu0_vi[32];

extern const uint8_t vub_blob[], vub_blob_end[];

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

/* calibration: a loop of known SH-4 instruction count (4 insns / iteration: add, add, dt, bf/s delay slot) */
static uint32_t calib(uint32_t n) {
    uint32_t a = 0, b = 1, c = n;
    uint64_t t0 = timer_ns_gettime64();
    __asm__ volatile("1: add %1,%0\n\tdt %2\n\tbf/s 1b\n\tadd #1,%1\n" : "+r"(a), "+r"(b), "+r"(c));
    uint64_t t1 = timer_ns_gettime64();
    return (uint32_t)(t1 - t0);
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    const vub_hdr_t *h = (const vub_hdr_t *)vub_blob;
    if (h->magic != VUB_MAGIC || h->prefix != offsetof(dc_vu1_t, mem)) { printf("VUB: bad blob (magic %08lx prefix %lu)\n", (unsigned long)h->magic, (unsigned long)h->prefix); return 1; }
    printf("VUB: start units %lu records %lu reps %d\n", (unsigned long)h->nunits, (unsigned long)h->nrec, REPS);
    uint32_t c1 = calib(1000000), c2 = calib(4000000);
    printf("VUB: calib 4-insn loop: %lu ns / 1M iter, %lu ns / 4M iter\n", (unsigned long)c1, (unsigned long)c2);
    const uint32_t *p = (const uint32_t *)(h + 1);
    for (uint32_t k = 0; k < h->nunits; k++) {
        uint32_t idx = p[0], nch = p[1];
        if (idx < 512) { unit_ptr[idx] = p; if (idx > unit_idx_max) unit_idx_max = idx; }
        p += 2;
        for (uint32_t c = 0; c < nch; c++) p += 2 + 2 * p[1];
    }
    uint32_t cur = 0xFFFFFFFF, bad_r = 0, bad_m = 0, bad_k = 0, nok = 0, miss = 0;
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
        memcpy(&dc_vu1, &snap, sizeof snap);
        hashing = 1; g_kh = 2166136261u; g_kq = g_kn = 0;
        unsigned m0 = dc_vu1_stats.dispatch_miss;
        dc_vu1_run(r->entry);
        hashing = 0;
        if (dc_vu1_stats.dispatch_miss != m0) miss++;
        int okr = vub_hash_regs(&dc_vu1) == r->h_regs && (dc_vu1.tpc & 0x7FF) == r->tpc;
        int okm = vub_hash_mem(&dc_vu1) == r->h_mem;
        int okk = g_kh == r->h_kick && g_kq == r->kqwc && g_kn == r->nkick;
        bad_r += !okr; bad_m += !okm; bad_k += !okk; nok += okr && okm && okk;
        /* timed runs */
        uint32_t best = 0xFFFFFFFF;
        for (int rep = 0; rep < REPS; rep++) {
            memcpy(&dc_vu1, &snap, sizeof snap);
            uint64_t t0 = timer_ns_gettime64();
            dc_vu1_run(r->entry);
            uint64_t t1 = timer_ns_gettime64();
            if ((uint32_t)(t1 - t0) < best) best = (uint32_t)(t1 - t0);
        }
        tot_ns += best; tot_v += r->nvert;
        printf("VUB: %lu %lu %lu %lu %lu %c%c%c%s\n", (unsigned long)r->unit, (unsigned long)r->entry, (unsigned long)best,
               (unsigned long)r->nvert, (unsigned long)r->kqwc, okr ? 'R' : 'r', okm ? 'M' : 'm', okk ? 'K' : 'k', r->flags & 1 ? " hostbad" : "");
    }
    printf("VUB: done records %lu ok %lu bad regs %lu mem %lu kick %lu miss %lu | total %lu us, %lu vertices\n",
           (unsigned long)h->nrec, (unsigned long)nok, (unsigned long)bad_r, (unsigned long)bad_m, (unsigned long)bad_k,
           (unsigned long)miss, (unsigned long)(tot_ns / 1000), (unsigned long)tot_v);
    printf("UNLEASHED-DC: exit\n");
    return 0;
}
