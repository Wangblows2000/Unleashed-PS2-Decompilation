/* Memo of mips_resolve results (dc_mips_rt.c): computed-call target address -> callable SH-4 function.
 * Exact: mips_resolve's answer for an address is a pure function of it (the sorted entry table, game_funcs, the code
 * bytes and the .text / .cold bounds never change after boot), and only successful answers are stored (a corrupt
 * target still takes the reporting path every time). A hit costs three loads and two compares (six in way 1) instead
 * of a binary search over ~20k function starts (b18 AUTO_LOAD: mips_resolve 0.96 ms per frame, build-sh4/prof/b18).
 * 2-way set associative, 512 sets (P3, build-plan/nonrender_plan_b94.md #7): the 512-entry direct-mapped memo took
 * conflict misses in play (g84: resolve_slow + dc_overlay_contains 82 samples over DR + night, the SH-4 entry search).
 * A store goes to way 0 and moves the entry it replaces to way 1 (that way's old entry is dropped).
 * Concurrency (single SH-4 core, preemptive threads, interrupts): a store, move included, is one interrupt-masked step
 * (RMEMO_LOCK); a lookup reads key, fn, key of a way without masking and accepts only when both key reads equal the
 * address, so a store that lands between its loads either leaves that way's key unchanged (same address -> same
 * answer) or changes it (miss). Every way with key k holds k's answer before and after a store.
 * Host test: tests/asm_c/test_resolve_memo.sh. */
#pragma once
#include <stdint.h>
#define RMEMO_SETS 512u
#define RMEMO_N (2u * RMEMO_SETS)   /* 8 KiB: 512 sets x 2 ways x {key, fn}; set s = entries 2s (way 0), 2s + 1 */
typedef struct { volatile uint32_t key; void *volatile fn; } dc_rmemo_t;
extern dc_rmemo_t dc_rmemo[RMEMO_N];
static inline uint32_t dc_rmemo_hash(uint32_t a) { return ((a >> 2) ^ (a >> 11)) & (RMEMO_SETS - 1); }   /* set */
static inline void *dc_rmemo_get(uint32_t a) {   /* a != 0; NULL = miss */
    dc_rmemo_t *e = &dc_rmemo[2 * dc_rmemo_hash(a)];
    uint32_t k1 = e[0].key; void *f = e[0].fn; uint32_t k2 = e[0].key;
    if (k1 == a && k2 == a) return f;
    k1 = e[1].key; f = e[1].fn; k2 = e[1].key;
    return (k1 == a && k2 == a) ? f : (void *)0;
}
#ifndef RMEMO_LOCK   /* KOS: mask interrupts (no preemption, no ISR) for the stores */
#include <kos/irq.h>
#define RMEMO_LOCK()   irq_mask_t rmemo_old_ = irq_disable()
#define RMEMO_UNLOCK() irq_restore(rmemo_old_)
#endif
static inline void dc_rmemo_put(uint32_t a, void *f) {   /* a != 0, f != NULL */
    dc_rmemo_t *e = &dc_rmemo[2 * dc_rmemo_hash(a)];
    RMEMO_LOCK();
    uint32_t k = e[0].key;
    if (k && k != a) { e[1].key = 0; e[1].fn = e[0].fn; e[1].key = k; }   /* way 0 -> way 1 */
    e[0].key = 0; e[0].fn = f; e[0].key = a;
    RMEMO_UNLOCK();
}
