/* dc_sqrun.h: a run of TA vertex entries through the SH-4 store queues, past the operand cache (docs/VU1.md "Strip entries through the store queues").
 * dc_sqs: KOS's store queue mutex (dc_sqmmu.c has KOS's sq.c), the way from the TA pool's P1 addresses to the store-queue window onto it (0: there is none), and a count
 * of all who took the queues or wrote to them. */
#pragma once
#include <kos/mutex.h>
#include <kos/thread.h>
#include <arch/irq.h>
#include <stdint.h>
#include "dc_strip.h"
#include "dc_strip_s.h"
typedef struct { mutex_t m; uint32_t k; volatile uint32_t gen; } __attribute__((aligned(32))) dc_sqs_t;
extern dc_sqs_t dc_sqs;
typedef void dc_sqloop_t(const dc_strip_k_t *k, const uint32_t *rec, uint32_t *d, const uint32_t *ends);
void dc_strip_fq(const dc_strip_k_t *k, const uint32_t *rec, uint32_t *d, const uint32_t *ends);
void dc_strip_nq(const dc_strip_k_t *k, const uint32_t *rec, uint32_t *d, const uint32_t *ends);
void dc_strip_hq(const dc_strip_k_t *k, const uint32_t *rec, uint32_t *d, const uint32_t *ends);
#ifndef DC_SQ_TOUCHED
#define DC_SQ_TOUCHED() ((void)0)       /* (tests/sh4/sq_strip.c: what other threads do while the pager waits there) */
#endif
#define DC_SQ_MIN 8u                    /* entries: fewer do not pay for the way in and out (about 60 cycles) */
#define DC_SQ_MAX 128u                  /* entries of a call at most: two pages of records, interrupts off for some 15 us */
/* f's n entries (records of 5 words) to d in the TA pool.  0: they are not there, or not all of them right: the caller's cached loop makes them, over all of it.
 *  - Interrupts are off, 13 to 30 us for the longest run (128 entries): no other thread and no sq_wait can write to a queue half full.  A thread stopped in the middle
 *    of its own burst holds the mutex: nothing is done then.  No waiting either way.
 *  - The first and the last word the loop reads (two pages at most) are read before, with interrupts still on: a dropped page comes back from the disc there, not with them off.
 *    Read again behind that: should one have gone in between, the pager may still wait (dc_vmem.c can_block: the thread that draws holds the EE token), before anything is in a
 *    queue.  Another thread may stop in its burst meanwhile: so the holder and the count are read behind that.  Should one run in the middle of the loop all the same, the count has moved.
 *  - The entries' lines leave the cache unwritten (OCBI) first: an old one written back later would lie over the new entry in RAM.  Only lines written whole; nothing reads
 *    them before the loop's end, when the last entry has left its queue.  From then on they are memory like any other: read and changed through the cache, flushed before the DMA.
 * plant: 1 no OCBI, 2 interrupts on and nobody's mutex asked, 4 the count not looked at (dc_sqbench.c and tests/sh4/sq_strip.c: the faults a check has to see) */
static inline __attribute__((always_inline)) uint32_t dc_sq_run(dc_sqloop_t *f, const dc_strip_k_t *k, const uint32_t *rec, uint32_t *d, const uint32_t *ends, uint32_t n, int plant) {
    const uint32_t w = dc_sqs.k;
    if (!w) return 0;
    const volatile uint32_t *const r = rec;
    (void)r[0]; (void)r[5 * n + 4];
    const irq_mask_t o = plant & 2 ? 0 : irq_disable();
    (void)r[0]; (void)r[5 * n + 4]; (void)r[0];
    DC_SQ_TOUCHED();
    const kthread_t *const h = *(kthread_t *const volatile *)&dc_sqs.m.holder;     /* (not moved before the reads) */
    const uint32_t g = dc_sqs.gen;
    uint32_t ok = 0;
    if ((plant & 2) | (h == NULL) || h == thd_current) {
        if (!(plant & 1)) {
            uint32_t *e = d, m = n >> 1;
            if (n & 1) __asm__ volatile("ocbi	@%0\n	add	#32,%0" : "+r"(e) : : "memory");
            __asm__ volatile("1:	ocbi	@%0\n	add	#32,%0\n	dt	%1\n	ocbi	@%0\n	bf/s	1b\n	add	#32,%0" : "+r"(e), "+r"(m) : : "t", "memory");
        }
        f(k, rec, (uint32_t *)((uintptr_t)d + w), ends);
        ok = (dc_sqs.gen == g) | (uint32_t)(plant >> 2);
    }
    if (!(plant & 2)) irq_restore(o);
    return ok;
}
#ifdef DC_BENCH
void dc_sq_check(dc_sqloop_t *f, const dc_strip_k_t *k, const uint32_t *rec, const uint32_t *d, const uint32_t *ends, uint32_t n, uint32_t uv16);   /* dc_sqbench.c */
#endif
