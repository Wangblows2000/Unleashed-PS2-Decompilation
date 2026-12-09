/* Memo of mips_resolve results (dc_mips_rt.c): computed-call target address -> callable SH-4 function.
 * Exact: mips_resolve's answer for an address is a pure function of it (the sorted entry table, game_funcs, the code
 * bytes and the .text / .cold bounds never change after boot), and only successful answers are stored (a corrupt
 * target still takes the reporting path every time). A hit costs three loads and two compares instead of a binary
 * search over ~20k function starts (b18 AUTO_LOAD: mips_resolve 0.96 ms per frame, build-sh4/prof/b18).
 * Concurrency (single SH-4 core, preemptive threads, interrupts): a store is one interrupt-masked step (RMEMO_LOCK);
 * a lookup reads key, fn, key without masking and accepts only when both key reads equal the address, so a store
 * that lands between its loads either leaves the key unchanged (same address -> same answer) or changes it (miss).
 * Host test: tests/asm_c/test_resolve_memo.sh. */
#pragma once
#include <stdint.h>
#define RMEMO_N 512u   /* 4 KiB: 512 x {key, fn} */
typedef struct { volatile uint32_t key; void *volatile fn; } dc_rmemo_t;
extern dc_rmemo_t dc_rmemo[RMEMO_N];
static inline uint32_t dc_rmemo_hash(uint32_t a) { return ((a >> 2) ^ (a >> 11)) & (RMEMO_N - 1); }
static inline void *dc_rmemo_get(uint32_t a) {   /* a != 0; NULL = miss */
    dc_rmemo_t *e = &dc_rmemo[dc_rmemo_hash(a)];
    uint32_t k1 = e->key; void *f = e->fn; uint32_t k2 = e->key;
    return (k1 == a && k2 == a) ? f : (void *)0;
}
#ifndef RMEMO_LOCK   /* KOS: mask interrupts (no preemption, no ISR) for the three stores */
#include <kos/irq.h>
#define RMEMO_LOCK()   irq_mask_t rmemo_old_ = irq_disable()
#define RMEMO_UNLOCK() irq_restore(rmemo_old_)
#endif
static inline void dc_rmemo_put(uint32_t a, void *f) {   /* a != 0, f != NULL */
    dc_rmemo_t *e = &dc_rmemo[dc_rmemo_hash(a)];
    RMEMO_LOCK();
    e->key = 0; e->fn = f; e->key = a;
    RMEMO_UNLOCK();
}
