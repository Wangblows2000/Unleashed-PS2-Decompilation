/* Per-site cache of a computed call's target, as mips2c emits it (dc_ic_miss: gamelink wide_ind.c). */
#pragma once
#include <stdint.h>
typedef struct { volatile uint32_t key; void *volatile fn; } dc_ic_t;
extern "C" void *dc_ic_miss(dc_ic_t *ic, uint32_t addr);
static inline __attribute__((always_inline)) void *mips_ic(dc_ic_t *ic, uint32_t a) {
    const uint32_t k1 = ic->key; void *f = ic->fn; const uint32_t k2 = ic->key;
    return __builtin_expect(k1 == a && k2 == a && a != 0, 1) ? f : dc_ic_miss(ic, a);
}
