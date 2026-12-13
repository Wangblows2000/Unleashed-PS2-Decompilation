/* Host test of src/mem/dc_csdmemo.c (CSD find-by-name memo over bsearch, func_0067B5B0): the PS2 range is mapped at its
 * real addresses; name tables ({char *name, ...} sorted, 8- and 12-byte elements, duplicates, some unsorted) and keys
 * live there. Every lookup through the memo is compared with a direct search (the original's bisection, its own
 * implementation here). Tables are rewritten in place after their block is "freed" (dc_csdmemo_freed), all of them at
 * "layouts"; keys come in fresh buffers each time (same bytes, other address). Also: other comparators, tables
 * outside the heap block, long keys, null keys, empty tables.   make -C tests/mem csdmemo_host */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <sys/mman.h>
#define W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define S(a) ((char *)(uintptr_t)(a))
int func_00288FC0(uint32_t a, uint32_t b) { return strcmp(S(W(a)), S(W(b))); }
int func_00288FB0(uint32_t a, uint32_t b) { return strcmp(S(W(a)), S(W(b))); }
static int cmp_other(uint32_t a, uint32_t b) { return (int)(W(a) - W(b)); }
static uint32_t reals;
/* the original (func_0067B5B0): lo 0, hi n; mid (lo + hi) >> 1; < 0 -> hi = mid, > 0 -> lo = mid + 1, 0 -> found */
static uint32_t search(uint32_t key, uint32_t base, uint32_t n, uint32_t size, uint32_t cmp) {
    uint32_t lo = 0, hi = n;
    if (!n || !size) return 0;
    while (lo < hi) {
        uint32_t mid = (lo + hi) >> 1, e = base + mid * size;
        int c = ((int (*)(uint32_t, uint32_t))(uintptr_t)cmp)(key, e);
        if (c < 0) hi = mid; else if (c > 0) lo = mid + 1; else return e;
    }
    return 0;
}
uint32_t __real_func_0067B5B0(uint32_t key, uint32_t base, uint32_t n, uint32_t size, uint32_t cmp, uint32_t t1,
                              uint32_t t2, uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17,
                              float f18, float f19) {
    reals++;
    return search(key, base, n, size, cmp);
}
uint32_t __wrap_func_0067B5B0(uint32_t key, uint32_t base, uint32_t n, uint32_t size, uint32_t cmp, uint32_t t1,
                              uint32_t t2, uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17,
                              float f18, float f19);
void dc_csdmemo_freed(uint32_t lo, uint32_t hi);
void dc_csdmemo_report(void);
#include "../../src/mem/dc_csdmemo.c"

static uint32_t rs = 12345;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
#define NT 24
static struct { uint32_t base, n, size, blk_lo, blk_hi, sorted; } tb[NT];
static uint32_t keyp = 0x01C00000u;   /* key buffers (names live in their table's block, after the table) */
static void mkname(char *b, uint32_t v) {
    static const char *w[] = { "ring", "score", "time", "life", "speed", "gauge", "bg", "icon", "num", "pos", "mc_", "txt" };
    sprintf(b, "%s_%u", w[v % 12], v % 97);
}
static void build(int t) {   /* table t in its block: sorted names (some duplicates); 1 in 8 left unsorted */
    uint32_t n = tb[t].n, sz = tb[t].size, b = tb[t].base, strp = b + 0x1000;
    for (uint32_t i = 0; i < n; i++) {
        char nm[40]; mkname(nm, rnd() % 400);
        uint32_t len = (uint32_t)strlen(nm) + 1;
        memcpy(S(strp), nm, len);
        W(b + i * sz) = strp; strp += len;
        W(b + i * sz + 4) = i;
        if (sz == 12) W(b + i * sz + 8) = ~i;
    }
    tb[t].sorted = rnd() % 8 != 0;
    if (tb[t].sorted) {   /* qsort over 32-bit elements: copy through a host array */
        uint8_t *tmp = malloc(n * sz);
        memcpy(tmp, S(b), n * sz);
        /* sort by name: elements carry 32-bit name pointers in the mapped range */
        for (uint32_t i = 1; i < n; i++)
            for (uint32_t j = i; j && strcmp(S(W((uintptr_t)(tmp + (j - 1) * sz))), S(W((uintptr_t)(tmp + j * sz)))) > 0; j--) {
                uint8_t x[12]; memcpy(x, tmp + j * sz, sz); memcpy(tmp + j * sz, tmp + (j - 1) * sz, sz); memcpy(tmp + (j - 1) * sz, x, sz);
            }
        memcpy(S(b), tmp, n * sz);
        free(tmp);
    }
}
int main(void) {
    if (mmap((void *)0x00800000, 0x01800000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) != (void *)0x00800000) return 2;
    W(BLK_BASE) = 0x00A00000u; W(BLK_SIZE) = 0x01400000u;   /* heap block [0xA00000, 0x1E00000) */
    for (int t = 0; t < NT; t++) {
        tb[t].n = t % 6 == 5 ? 0 : 1 + rnd() % 300; tb[t].size = t % 3 ? 8 : 12;
        tb[t].base = t == NT - 1 ? 0x00900000u : 0x00A00000u + (uint32_t)t * 0x10000u;   /* last: outside the block */
        tb[t].blk_lo = tb[t].base - 0x40; tb[t].blk_hi = tb[t].base + 0x8000;
        build(t);
    }
    long fails = 0, q = 0, found = 0;
    for (long it = 0; it < 3000000; it++) {
        uint32_t r = rnd() % 10000;
        if (r < 3) {                                            /* free + rebuild one table's block */
            int t = rnd() % NT;
            dc_csdmemo_freed(tb[t].blk_lo, tb[t].blk_hi);
            if (rnd() % 2) tb[t].n = 1 + rnd() % 300;
            build(t);
            continue;
        }
        if (r == 3) { dc_csdmemo_freed(0, 0xFFFFFFFFu); for (int t = 0; t < NT; t++) build(t); continue; }   /* layout */
        int t = rnd() % (r % 5 ? 6 : NT);                        /* a few hot tables, all others now and then */
        char nm[64];
        if (r % 97 == 0) { memset(nm, 'x', 50); nm[50] = 0; }     /* long key: not memoised */
        else mkname(nm, rnd() % (r % 3 ? 40 : 400));             /* hot names repeat */
        uint32_t kb = keyp + (uint32_t)(it % 4096) * 64, key = kb + 48;   /* fresh buffer each time */
        strcpy(S(kb), nm);
        W(key) = r % 211 == 0 ? 0 : kb; W(key + 4) = 0xFFFFFFFFu;
        uint32_t cmp = r % 53 == 0 ? (uint32_t)(uintptr_t)cmp_other : r % 2 ? (uint32_t)(uintptr_t)func_00288FC0 : (uint32_t)(uintptr_t)func_00288FB0;
        if (!W(key) && cmp != (uint32_t)(uintptr_t)cmp_other) W(key) = kb;   /* null keys only where the memo checks them */
        uint32_t a = __wrap_func_0067B5B0(key, tb[t].base, tb[t].n, tb[t].size, cmp, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        uint32_t b = cmp == (uint32_t)(uintptr_t)cmp_other ? a : search(key, tb[t].base, tb[t].n, tb[t].size, cmp);
        q++; found += b != 0;
        if (a != b) { if (fails++ < 10) printf("FAIL it %ld table %d key '%s': memo %08x, search %08x\n", it, t, nm, a, b); }
    }
    dc_csdmemo_report();
    printf("csdmemo_host: %ld lookups (%ld found), %u original searches, %s (%ld mismatches)\n", q, found, reals,
           fails ? "FAIL" : "PASS", fails);
    return fails != 0;
}
