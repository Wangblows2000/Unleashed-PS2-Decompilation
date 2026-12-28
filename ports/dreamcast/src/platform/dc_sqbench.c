/* dc_sqbench: BENCH=1 discs only (with dc_bench.c): do the strips that go through the store queues (dc_sqrun.h) arrive on this console, and what does it save?  No emulator shows either.
 * One row, the bench table's last:   sq 0/512 w0 p0|0 0|61 9 88|44.1>31.7 x5400
 *   runs wrong / runs looked at in the game (every 256th, 0.1 to 0.2 ms an update by estimate: made again by the cached loop beside the pool, compared with RAM and with what the cache shows), entries wrong whole (a line
 *   that stayed: OCBI, or a wrong way out: the TLB) and in part (somebody else's words: the lock)
 *   | at boot, with a thread that copies by the store queues all the time: runs wrong, copies of the thread wrong: both must be 0
 *   | the same with the faults planted: no OCBI, interrupts on (ours, theirs).  0 here: this row can show nothing, whatever stands before it
 *   | cycles an entry, cached loop > store queues, 128 entries at a time over the whole pool, with the flush before the DMA; x: entries an update that went
 *     this way, all stages.  x * (difference) / 200000 = ms an update saved in the loops; what the other data gain in the cache is not in it: only the stages' avg has that. */
#include <kos.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include "../pvr/pvr_ta.h"
#include "dc_sqrun.h"
dc_sqloop_t dc_strip_f, dc_strip_n, dc_strip_h;
void dc_strip_xm(const float *m);
#define P2(p) ((const volatile uint32_t *)(((uintptr_t)(p) & 0x1FFFFFFFu) | 0xA0000000u))
char dc_sq_row[56];
uint32_t dc_sq_ents;                            /* dc_bench.c */
static uint32_t per, runs, looked, wrong, whole, part, own, their, pl[3], cy[2];   /* pl: planted; cy: tenths */
static void row(void) {
    snprintf(dc_sq_row, sizeof dc_sq_row, "sq %lu/%lu w%lu p%lu|%lu %lu|%lu %lu %lu|%lu.%lu>%lu.%lu x%lu", (unsigned long)wrong, (unsigned long)looked, (unsigned long)whole, (unsigned long)part,
             (unsigned long)own, (unsigned long)their, (unsigned long)pl[0], (unsigned long)pl[1], (unsigned long)pl[2],
             (unsigned long)cy[0] / 10, (unsigned long)cy[0] % 10, (unsigned long)cy[1] / 10, (unsigned long)cy[1] % 10, (unsigned long)per);
}
static uint32_t cmp(const volatile uint32_t *a, const uint32_t *b, uint32_t n, uint32_t uv16, uint32_t *wh, uint32_t *pa) {   /* entries that differ */
    uint32_t bad = 0;
    for (; n--; a += 8, b += 8) {
        uint32_t m = 0;
        for (uint32_t j = 0; j < 8; j++) if (a[j] != b[j] && !(uv16 && (j == 5 || j == 7))) m++;
        if (m) { bad++; if (m >= 5) ++*wh; else ++*pa; }  /* (command word, colour and last word are often the old entry's too) */
    }
    return bad;
}
static uint32_t side[8 * TA_CHUNK] __attribute__((aligned(32)));
void dc_sq_check(dc_sqloop_t *f, const dc_strip_k_t *k, const uint32_t *rec, const uint32_t *d, const uint32_t *ends, uint32_t n, uint32_t uv16) {
    dc_sq_ents += n;
    if (runs++ & 255) return;
    f(k, rec, side, ends);
    looked++;
    if (cmp(P2(d), side, n, uv16, &whole, &part) | cmp(d, side, n, uv16, &whole, &part)) wrong++;
    if (!(looked & 15) || wrong) row();
}
void dc_sq_done(uint32_t n) { per = n; row(); printf("BENCH| %s\n", dc_sq_row); }
/* ---- at boot ---- */
#define CB 4096u
static uint32_t *src, *dst;
static volatile uint32_t stop, slow, copies;
static void *copier(void *a) {
    (void)a;
    while (!stop) {
        sq_cpy(dst, src, CB);
        for (uint32_t i = 0; i < CB / 4; i++) if (P2(dst)[i] != src[i]) { their++; break; }
        copies++;
        if (slow) thd_sleep(1);
    }
    return NULL;
}
void dc_sq_selftest(void) {
    static const float m[16] __attribute__((aligned(8))) = { 1.5f, 0.2f, 1, 0.01f, -0.3f, 1.2f, 1, 0.01f, 0.4f, 0.6f, 1, 0.01f, 320, 240, 5, 3 };
    const dc_strip_k_t k = { 150.0f, -300.0f, 1.0f / 4096, 0, 1.0f / 4096, 0, 0xFFFFFFFFu, 0, 0xFF000000u, 0x80000000u };
    uint32_t *const rec = memalign(32, 5 * 4 * (TA_CHUNK + 1)), ends[TA_CHUNK / 16 + 1], h = 1;
    src = memalign(32, CB); dst = memalign(32, CB);
    if (!rec || !src || !dst || !dc_sqs.k) { snprintf(dc_sq_row, sizeof dc_sq_row, "sq: no window or no memory"); printf("BENCH| %s\n", dc_sq_row); free(rec); free(src); free(dst); return; }
    for (uint32_t i = 0; i < 5 * (TA_CHUNK + 1); i++) {
        h = h * 1103515245u + 12345u;
        const float v = (float)(int32_t)(h >> 16 & 1023) * 0.1f - 50.0f;
        if (i % 5 == 0 || i % 5 == 4) rec[i] = h; else memcpy(rec + i, &v, 4);
    }
    for (uint32_t i = 0; i < CB / 4; i++) src[i] = 0x5A000000u + i;
    for (uint32_t i = 0; i < TA_CHUNK / 16; i++) ends[i] = 0x8000u;
    ends[TA_CHUNK / 16] = 0;
    dcache_flush_range((uintptr_t)src, CB); dcache_inval_range((uintptr_t)dst, CB);
    dc_strip_xm(m);
    dc_strip_f(&k, rec, side, ends);
    stop = 0;
    for (int ph = 0; ph < 5; ph++) {                    /* 0 1: as in the game, 2: no OCBI, 3 4: nothing kept off.  1 4: the copier below us, stopped in the middle of its bursts */
        const int low = ph == 1 || ph == 4, plant = ph < 2 ? 0 : ph == 2 ? 1 : 6;
        const uint32_t t0 = their; uint32_t bad = 0, w = 0, p = 0, c = 0;
        slow = !low; stop = 0;
        kthread_t *const t = ph == 2 ? NULL : thd_create(false, copier, NULL);
        if (t) thd_set_prio(t, thd_get_current()->prio + (low ? 1 : -1));
        for (const uint64_t e = timer_ms_gettime64() + 300; timer_ms_gettime64() < e; c = (c + 1) % TA_NCHUNKS) {
            uint32_t *const d = (uint32_t *)(void *)(ta_pool + c * 32 * TA_CHUNK);
            for (uint32_t i = 0; i < 8 * TA_CHUNK; i++) d[i] = 0xDDDD0000u + i;                      /* old lines, not written back */
            dc_strip_xm(m);
            if (!dc_sq_run(dc_strip_fq, &k, rec, d, ends, TA_CHUNK, plant)) dc_strip_f(&k, rec, d, ends);
            dcache_flush_range((uintptr_t)d, 32 * TA_CHUNK);
            bad += cmp(P2(d), side, TA_CHUNK, 0, &w, &p) != 0;
            if (low) thd_sleep(1);
        }
        stop = 1;
        if (t) thd_join(t, NULL);
        if (ph < 2) own += bad; else { pl[ph == 2 ? 0 : 1] += bad; pl[2] += their - t0; their = t0; }
        printf("BENCH: sq phase %d: %lu runs wrong (entries whole %lu, in part %lu), copies wrong %lu\n", ph, (unsigned long)bad, (unsigned long)w, (unsigned long)p, (unsigned long)(ph < 2 ? their : pl[2]));
    }
    for (int q = 0; q < 2; q++) {
        const int o = irq_disable();
        const uint64_t t = timer_ns_gettime64();
        for (uint32_t c = 0; c < TA_NCHUNKS; c++) {
            uint32_t *const d = (uint32_t *)(void *)(ta_pool + c * 32 * TA_CHUNK);
            if (!q || !dc_sq_run(dc_strip_fq, &k, rec, d, ends, TA_CHUNK, 0)) dc_strip_f(&k, rec, d, ends);
            dcache_flush_range((uintptr_t)d, 32 * TA_CHUNK);
        }
        cy[q] = (uint32_t)((timer_ns_gettime64() - t) * 2 / (TA_NCHUNKS * TA_CHUNK));                /* 200 MHz: tenths of a cycle */
        irq_restore(o);
    }
    row();
    printf("BENCH| %s\n", dc_sq_row);
    free(rec); free(src); free(dst);
}
