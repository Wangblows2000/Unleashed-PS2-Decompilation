/* CSD (UI library) find-by-name memo: bsearch (func_0067B5B0) over the CSD name tables with the string comparators.
 *
 * The CSD library finds scenes / nodes / casts by name with bsearch over sorted {char *name, ...} tables
 * (func_00289090 recursive node find, func_00289AB0, func_002892A0, func_00289640, func_00289450 path find; comparators
 * func_00288FC0 / func_00288FB0 = strcmp(*a, *b), every comparison a computed call). Each probe reads a table entry
 * and its name string, scattered over the project data in the game heap: g55 hot-page faults at strcmp + the
 * comparator are 37 of 356 in DR, 42+ of 452 at night (CSD pages 0x015c/0x015d/0x016d; strcmp's callers are not in
 * the fault data: PROF builds print them, "PROF SC" lines, src/prof/dc_prof.c). Lookups the game repeats every frame
 * (HUD elements by name) return the same element each time.
 *
 * Here: calls with those comparators whose table lies in the game heap block are memoised, keyed by (table, count,
 * element size, comparator, the key string's bytes). A hit returns the element the original search returned for that
 * key and table; a miss runs the original (func_0067B5B0, unchanged) and stores its result. Entries die when the
 * heap block holding the table is freed (src/mem/dc_heaprel.c free wraps, block and pool frees) and at every heap
 * layout (func_000D61D0). Assumption: a CSD table and its name strings do not change while their block is allocated
 * (loaded project data). Checked: 1 hit in 64 also runs the original search and compares; a mismatch returns the
 * original's result, prints "csdmemo: MISMATCH" and turns the memo off for good. DIAG=1 builds check every hit (and
 * keep the memo on, counting). Counts: "csdmemo:" after the "heaprel:" line, and in PROF windows.
 * Other comparators, tables outside the heap block and keys of CSDM_KL or more bytes go to the original unchanged.
 * Cost: 128 entries x 68 B = 8.5 KiB KOS heap (calloc at the first lookup; none: original searches). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLK_BASE 0x00872C7Cu   /* game heap block base / size (gp-0x52F4 / -0x52F0) */
#define BLK_SIZE 0x00872C80u
#define RD(a)    (*(volatile uint32_t *)(uintptr_t)(a))
#define CSDM_N   128u          /* entries: 64 sets x 2 ways */
#define CSDM_KL  40u           /* key bytes kept (incl. NUL) */
typedef struct { uint32_t base, n, size, cmp, res, use; uint8_t len, valid; char key[CSDM_KL]; } cm_ent;
static cm_ent *cm;
static int cm_state;           /* 0 not yet, 1 on, -1 off (no memory, or a checked hit mismatched) */
#ifdef DC_DIAG
#define CM_CHECK(h) 1                  /* every hit */
#else
#define CM_CHECK(h) (((h) & 63u) == 0)   /* 1 hit in 64 */
#endif
static uint32_t cm_lo = 0xFFFFFFFFu, cm_hi, cm_clock;   /* bounds of the valid entries' tables: cheap free checks */
static struct { uint32_t calls, str, hits, miss, stores, skip, inval, chk, mism; } cs;

extern int func_00288FC0();
extern int func_00288FB0();
extern uint32_t __real_func_0067B5B0(uint32_t key, uint32_t base, uint32_t n, uint32_t size, uint32_t cmp, uint32_t t1,
                                     uint32_t t2, uint32_t t3, float f12, float f13, float f14, float f15, float f16,
                                     float f17, float f18, float f19);
static int cm_strcmp_cmp(uint32_t c) {
    return c == (uint32_t)(uintptr_t)func_00288FC0 || c == (uint32_t)(uintptr_t)func_00288FB0 || c == 0x00288FC0u ||
           c == 0x00288FB0u;
}
static uint32_t cm_hash(const char *k, uint32_t len, uint32_t base) {
    uint32_t h = 2166136261u ^ base;
    for (uint32_t i = 0; i < len; i++) h = (h ^ (uint8_t)k[i]) * 16777619u;
    return h;
}
uint32_t __wrap_func_0067B5B0(uint32_t key, uint32_t base, uint32_t n, uint32_t size, uint32_t cmp, uint32_t t1,
                              uint32_t t2, uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17,
                              float f18, float f19) {
#define REAL() __real_func_0067B5B0(key, base, n, size, cmp, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19)
    cs.calls++;
    if (!cm_strcmp_cmp(cmp)) return REAL();
    cs.str++;
    uint32_t hb = RD(BLK_BASE), hs = RD(BLK_SIZE);
    if (!key || !n || !size || base < hb || base - hb >= hs || n > hs / size) { cs.skip++; return REAL(); }
    if (!cm_state) {
        cm = calloc(CSDM_N, sizeof *cm);
        cm_state = cm ? 1 : -1;
        if (!cm) printf("csdmemo: no memory, original searches\n");
    }
    if (cm_state < 0) return REAL();
    const char *k = (const char *)(uintptr_t)RD(key);       /* the comparators compare *key: its name */
    uint32_t len = 0;
    if (!k) { cs.skip++; return REAL(); }
    while (len < CSDM_KL && k[len]) len++;
    if (len == CSDM_KL) { cs.skip++; return REAL(); }
    uint32_t h = cm_hash(k, len, base), set = (h % (CSDM_N / 2)) * 2;
    for (uint32_t w = 0; w < 2; w++) {
        cm_ent *e = &cm[set + w];
        if (e->valid && e->base == base && e->n == n && e->size == size && e->cmp == cmp && e->len == len &&
            !memcmp(e->key, k, len)) {
            e->use = ++cm_clock; cs.hits++;
            if (!CM_CHECK(cs.hits)) return e->res;
            cs.chk++;
            uint32_t r = REAL();
            if (r != e->res) {
                if (cs.mism++ < 16)
                    printf("csdmemo: MISMATCH key '%s' table %08lx n %lu: memo %08lx, search %08lx\n", e->key,
                           (unsigned long)base, (unsigned long)n, (unsigned long)e->res, (unsigned long)r);
#ifndef DC_DIAG
                cm_state = -1;
                printf("csdmemo: off, original searches from here\n");
#endif
            }
            return r;
        }
    }
    cs.miss++;
    uint32_t r = REAL();
    cm_ent *e = &cm[set + (cm[set].valid && (!cm[set + 1].valid || cm[set + 1].use < cm[set].use))];
    e->base = base; e->n = n; e->size = size; e->cmp = cmp; e->res = r; e->len = (uint8_t)len; e->use = ++cm_clock;
    memcpy(e->key, k, len); e->key[len] = 0; e->valid = 1; cs.stores++;
    if (base < cm_lo) cm_lo = base;
    if (base + n * size > cm_hi) cm_hi = base + n * size;
    return r;
#undef REAL
}
/* Heap memory [lo, hi) was freed (or laid out again): entries whose table starts inside it die. */
void dc_csdmemo_freed(uint32_t lo, uint32_t hi) {
    if (cm_state <= 0 || hi <= cm_lo || lo >= cm_hi) return;
    uint32_t nlo = 0xFFFFFFFFu, nhi = 0;
    for (uint32_t i = 0; i < CSDM_N; i++) {
        cm_ent *e = &cm[i];
        if (!e->valid) continue;
        if (e->base >= lo && e->base < hi) { e->valid = 0; cs.inval++; continue; }
        if (e->base < nlo) nlo = e->base;
        if (e->base + e->n * e->size > nhi) nhi = e->base + e->n * e->size;
    }
    cm_lo = nlo; cm_hi = nhi;
}
void dc_csdmemo_report(void) {
    printf("csdmemo: %s; bsearch %lu calls, %lu by name: %lu hits, %lu misses, %lu not memoised, %lu dropped by frees; "
           "%lu hits checked, %lu mismatches\n", cm_state > 0 ? "on" : cm_state ? "off" : "idle", (unsigned long)cs.calls,
           (unsigned long)cs.str, (unsigned long)cs.hits, (unsigned long)cs.miss, (unsigned long)cs.skip,
           (unsigned long)cs.inval, (unsigned long)cs.chk, (unsigned long)cs.mism);
}
