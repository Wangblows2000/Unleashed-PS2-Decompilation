/* Differential test of src/platform/dc_memfast.c (docs/SH4ZAM_ADOPTION.md P2) on the SH-4: every dc_memfast_cpy /
 * dc_memfast_set result is compared byte for byte (destination, 160 guard bytes before, 64 after, return value) with
 * newlib (__real_memcpy / __real_memset) run on an identical copy. Each call goes through memfast_probe.s, which also
 * checks FPSCR, fr12-15 and the XF bank (XMTRX) after the call and shows the path taken (SH4ZAM leaves data in fr0-11;
 * the 4-byte memcpy path and newlib touch no FP register): the path must match the dc_memfast.h predicate.
 * memcpy goes through __wrap_memcpy (its own word loop below 256 B).
 * Cases: P1 arenas, their P2 (uncached) and P0 (MMU off: physical) aliases; memcpy n 0-512 x src/dst offsets 0-31,
 * n = 0x880, 12416, 2048 +/- 40, 32 KiB, 64 KiB, random n up to 64 KiB (log-uniform); memset the same sizes with
 * c = 0x00/0xFF/0xA5/random; FPSCR 0x00040001 (EE threads) and 0 (KOS handlers) fast, PR/SZ/FR set -> newlib;
 * overlap, VRAM, AICA, TA, P3, store-queue addresses -> newlib. Everything again under a ~10 kHz TMU1 interrupt whose
 * handler does fschg/fmov.d and memcpy/memset through the wrap (its own results checked).
 * Linked with -Wl,--wrap=memcpy,--wrap=memset like the game (tests/mem/Makefile). Serial: "MEMFAST ..." lines,
 * "MEMFAST_EQ DONE <fails>". Run: OUT=build-mem/run_memfast tools/run_flycast.sh build-mem/memfast_eq.elf 30000 "MEMFAST_EQ DONE" */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <stdint.h>
#include <arch/timer.h>
#include <arch/cache.h>
#include "platform/dc_memfast.h"

void *__real_memcpy(void *, const void *, size_t);
void *__wrap_memcpy(void *, const void *, size_t);   /* the entry every caller gets: small word copies there, the rest = dc_memfast_cpy */
void *__real_memset(void *, int, size_t);
void memfast_probe(void *fn, const uint32_t *in, uint32_t *out);

#define ARENA (80u * 1024u)
#define NOISE (96u * 1024u)
#define GB 160u                       /* guard before */
#define GA 64u                        /* guard after */
#define SBASE 256u                    /* src offset in its arena (PREF reach below the src stays in the arena) */
static uint8_t *A, *B, *R, *N;        /* src, test dst, reference dst, noise (P1) */
static uint32_t rs = 0x12345678u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

static unsigned long n_cases, n_fast, n_bad, n_path, n_regs, fails;
static uint32_t fpscr_call = 0x00040001u;
static int expect_fallback;           /* FPSCR with PR/SZ/FR: every call must take newlib */

static uint32_t pin[36], pout[34];
static void probe_regs(void) { for (int i = 0; i < 16; i++) { pin[4 + i] = 0x3F800000u + i * 0x10101u; pin[20 + i] = 0x40000000u + i * 0x01010101u; } }
/* returns 1 if the call left data in fr0-11 (SH4ZAM block path), checks the preserved state */
static int probe(void *fn, void *d, uint32_t a1, uint32_t n) {
    pin[0] = (uint32_t)d; pin[1] = a1; pin[2] = n; pin[3] = fpscr_call;
    memfast_probe(fn, pin, pout);
    int bad = pout[0] != fpscr_call || pout[1] != (uint32_t)d;
    for (int i = 12; i < 16; i++) bad |= pout[2 + i] != pin[4 + i];
    for (int i = 0; i < 16; i++) bad |= pout[18 + i] != pin[20 + i];
    if (bad && n_regs++ < 8) printf("MEMFAST REGS fpscr %08lx->%08lx ret %08lx dst %p n %lu\n", (unsigned long)fpscr_call, (unsigned long)pout[0], (unsigned long)pout[1], d, (unsigned long)n);
    int fp = 0;
    for (int i = 0; i < 12; i++) fp |= pout[2 + i] != pin[4 + i];
    return fp;
}

static uint8_t *(*xa)(uint8_t *);    /* address view of the current pass */
static uint8_t *v_p1(uint8_t *p) { return p; }
static uint8_t *v_p2(uint8_t *p) { return (uint8_t *)(((uintptr_t)p & 0x1FFFFFFFu) | 0xA0000000u); }
static uint8_t *v_p0(uint8_t *p) { return (uint8_t *)((uintptr_t)p & 0x1FFFFFFFu); }

static void report(const char *what, uint8_t *d, uint32_t n, uint32_t so, uint32_t dof, int fast, int exp) {
    if (n_bad + n_path < 12) printf("MEMFAST MISMATCH %s dst %p n %lu so %lu do %lu fast %d expect %d\n", what, d, (unsigned long)n, (unsigned long)so, (unsigned long)dof, fast, exp);
}
static void cpy_case(uint32_t n, uint32_t so, uint32_t dof) {
    uint8_t *a = xa(A), *b = xa(B), *r = xa(R), *z = xa(N);
    uint32_t w = GB + dof + n + GA, k = rnd() & 0x3FFC;
    __real_memcpy(b, z + k, w); __real_memcpy(r, z + k, w);
    uint8_t *d = b + GB + dof, *s = a + SBASE + so;
    int fast = probe((void *)__wrap_memcpy, d, (uint32_t)s, n);
    __real_memcpy(r + GB + dof, s, n);
    int exp = !expect_fallback && dc_memfast_cpy_ok((uint32_t)d, (uint32_t)s, n) && !(((uint32_t)s - (uint32_t)d) & 7u);
    n_cases++; n_fast += fast;
    if (memcmp(b, r, w)) { report("cpy", d, n, so, dof, fast, exp); n_bad++; }
    else if (fast != exp) { report("cpy-path", d, n, so, dof, fast, exp); n_path++; }
}
static void set_case(uint32_t n, uint32_t dof, int c) {
    uint8_t *b = xa(B), *r = xa(R), *z = xa(N);
    uint32_t w = GB + dof + n + GA, k = rnd() & 0x3FFC;
    __real_memcpy(b, z + k, w); __real_memcpy(r, z + k, w);
    uint8_t *d = b + GB + dof;
    int fast = probe((void *)dc_memfast_set, d, (uint32_t)c, n);
    __real_memset(r + GB + dof, c, n);
    int exp = !expect_fallback && dc_memfast_set_ok((uint32_t)d, n);
    n_cases++; n_fast += fast;
    if (memcmp(b, r, w)) { report("set", d, n, (uint32_t)c, dof, fast, exp); n_bad++; }
    else if (fast != exp) { report("set-path", d, n, (uint32_t)c, dof, fast, exp); n_path++; }
}
static const uint8_t DO9[] = { 0, 1, 3, 4, 8, 16, 24, 28, 31 };
static void sizes(uint32_t n, int full) {
    static const int C[3] = { 0x00, 0xFF, 0xA5 };
    for (uint32_t so = 0; so < 32; so++)
        for (uint32_t i = 0; i < (full ? 32u : sizeof DO9); i++) cpy_case(n, so, full ? i : DO9[i]);
    for (uint32_t dof = 0; dof < 32; dof += full ? 1 : 3) { for (int c = 0; c < 3; c++) set_case(n, dof, C[c]); set_case(n, dof, rnd() & 0xFF); }
}
static uint32_t rnd_n(void) { uint32_t e = rnd() % 17; return e ? (rnd() & ((1u << e) - 1)) | (1u << (e - 1)) : 0; }   /* log-uniform 0..64 KiB */
static void pass(const char *name, uint8_t *(*view)(uint8_t *), int full, unsigned nrand) {
    unsigned long c0 = n_cases, f0 = n_fast, b0 = n_bad + n_path + n_regs;
    xa = view;
    if (view == v_p2) dcache_purge_all();     /* the arenas are then used only through P2 */
    uint64_t t0 = timer_ms_gettime64();
    for (uint32_t n = 0; n <= 512; n++) sizes(n, full);
    static const uint32_t big[] = { 0x880, 12416, 32768, 65536 };
    for (unsigned i = 0; i < 4; i++) sizes(big[i], 0);
    for (uint32_t n = 2048 - 40; n <= 2048 + 40; n++) sizes(n, 0);
    for (unsigned i = 0; i < nrand; i++) {
        uint32_t n = rnd_n();
        cpy_case(n, rnd() & 31, rnd() & 31);
        set_case(n, rnd() & 31, (i & 3) == 3 ? (int)(rnd() & 0xFF) : (int)((0xA5FF00u >> (8 * (i & 3))) & 0xFF));
    }
    if (view == v_p2) dcache_purge_all();
    unsigned long bad = n_bad + n_path + n_regs - b0;
    printf("MEMFAST PASS %s cases %lu fast %lu bad %lu ms %lu\n", name, n_cases - c0, n_fast - f0, bad, (unsigned long)(timer_ms_gettime64() - t0));
    fails += bad;
}

/* FPSCR: fast under the EE and handler values, newlib under PR, SZ or FR */
static void fpscr_cases(void) {
    static const uint32_t ok[] = { 0x00040001u, 0x00000000u, 0x00000001u, 0x00040000u };
    static const uint32_t no[] = { 0x00080000u, 0x00100000u, 0x00200000u, 0x000C0001u, 0x00140001u };
    unsigned long b0 = n_bad + n_path + n_regs, c0 = n_cases;
    xa = v_p1;
    for (unsigned i = 0; i < 9; i++) {
        fpscr_call = i < 4 ? ok[i] : no[i - 4]; expect_fallback = i >= 4;
        static const uint32_t ns[] = { 128, 256, 0x880, 2048, 12416, 65536 };
        for (unsigned j = 0; j < 6; j++) { cpy_case(ns[j], 0, 0); cpy_case(ns[j], 4, 4); cpy_case(ns[j], 8, 3); set_case(ns[j], 0, 0xFF); set_case(ns[j], 8, 0); }
    }
    fpscr_call = 0x00040001u; expect_fallback = 0;
    unsigned long bad = n_bad + n_path + n_regs - b0;
    printf("MEMFAST FPSCR cases %lu bad %lu\n", n_cases - c0, bad); fails += bad;
}

/* non-RAM classes and overlap: predicate says newlib; overlap and the safe device areas are also executed */
static void class_cases(void) {
    static const uint32_t dev[] = { 0xA4000000u, 0xA5000000u, 0xA5400000u, 0x85000000u, 0xA0800000u, 0xA0900000u, 0x90000000u, 0xB0000000u,
                                    0x10000000u | 0x80000000u, 0xCC100000u, 0xC0000000u, 0xE0000000u, 0xE3FFFFE0u, 0xFF000000u, 0xA05F8000u };
    unsigned long bad = 0, c0 = n_cases, r0 = n_regs;
    uint32_t ram = (uint32_t)B + GB;
    for (unsigned i = 0; i < sizeof dev / sizeof *dev; i++)
        for (uint32_t n = 128; n <= 65536; n <<= 1) {
            bad += dc_memfast_cpy_ok(dev[i], ram, n) + dc_memfast_cpy_ok(ram, dev[i], n) + dc_memfast_set_ok(dev[i], n);
            bad += dc_memfast_cpy_ok(dev[i] - n / 2, ram, n) + dc_memfast_set_ok(dev[i] - n / 2, n);   /* straddling ranges */
            n_cases += 5;
        }
    /* executed: overlap in the arena (newlib result, newlib path) */
    for (uint32_t n = 128; n <= 4096; n += 997)
        for (int dlt = -40; dlt <= 40; dlt += 4) {
            uint8_t *s = B + 8192, *d = s + dlt, *rs_ = R + 8192, *rd = rs_ + dlt;
            __real_memcpy(B, N, 16384); __real_memcpy(R, N, 16384);
            bad += dc_memfast_cpy_ok((uint32_t)d, (uint32_t)s, n) != 0;
            int fast = probe((void *)__wrap_memcpy, d, (uint32_t)s, n);
            if (n < 256) {   /* the entry's own word loop, from the end down: right for d > s, where newlib's result is neither */
                memmove(rd, rs_, n);
                if (dlt < 0) continue;
            } else __real_memcpy(rd, rs_, n);
            bad += fast + (memcmp(B, R, 16384) != 0); n_cases++;
        }
    /* executed: VRAM and sound RAM (P2) <-> RAM: newlib path, same bytes */
    static const uint32_t exe[] = { 0xA5200000u, 0xA4200000u, 0xA0900000u };
    for (unsigned i = 0; i < 3; i++)
        for (uint32_t n = 128; n <= 4096; n <<= 2) {
            uint8_t *dv = (uint8_t *)exe[i], *rv = dv + 8192;
            __real_memset(dv, 0x5A, n + 64); __real_memset(rv, 0x5A, n + 64);
            bad += probe((void *)__wrap_memcpy, dv, (uint32_t)(A + SBASE), n); __real_memcpy(rv, A + SBASE, n);
            bad += memcmp(dv, rv, n + 64) != 0;
            bad += probe((void *)dc_memfast_cpy, B + GB, (uint32_t)dv, n);
            bad += memcmp(B + GB, dv, n) != 0;
            bad += probe((void *)dc_memfast_set, dv, 0xA5, n); __real_memset(rv, 0xA5, n);
            bad += memcmp(dv, rv, n + 64) != 0; n_cases += 3;
        }
    bad += n_regs - r0;
    printf("MEMFAST CLASSES cases %lu bad %lu\n", n_cases - c0, bad); fails += bad;
}

/* ~10 kHz TMU1 interrupt: FP state use (fschg/fmov.d) and wrapped memcpy/memset with its own check */
#define TMU_TSTR  (*(volatile uint8_t  *)0xFFD80004u)
#define TMU_TCOR1 (*(volatile uint32_t *)0xFFD80014u)
#define TMU_TCNT1 (*(volatile uint32_t *)0xFFD80018u)
#define TMU_TCR1  (*(volatile uint16_t *)0xFFD8001Cu)
static volatile uint32_t irq_n, irq_bad;
static uint8_t hs[256] __attribute__((aligned(32))), hd[256 + 32] __attribute__((aligned(32)));
static uint64_t hfp[2] __attribute__((aligned(8)));
static void tmu_isr(irq_t src, irq_context_t *cx, void *data) {
    (void)src; (void)cx; (void)data;
    TMU_TCR1 = TMU_TCR1 & ~0x0100u;
    uint32_t k = ++irq_n;
    hfp[0] = (uint64_t)k * 0x9E3779B97F4A7C15ull; hfp[1] = 0;
    __asm__ __volatile__("fschg\n\tfmov.d @%0, dr2\n\tfmov.d dr2, @%1\n\tfschg" : : "r"(&hfp[0]), "r"(&hfp[1]) : "fr2", "fr3", "memory");
    for (int i = 0; i < 64; i++) ((uint32_t *)hs)[i] = k * 0x01000193u + i;
    dc_memfast_cpy(hd, hs, 256);            /* = __wrap_memcpy (alias) */
    int bad = hfp[1] != hfp[0] || memcmp(hd, hs, 256) != 0;
    dc_memfast_set(hd, (int)(k & 0xFF), 128);
    for (int i = 0; i < 128; i++) bad |= hd[i] != (uint8_t)k;
    irq_bad += bad;
}
static void tmu(int on) {
    irq_mask_t old = irq_disable();
    TMU_TSTR = TMU_TSTR & ~2u;
    if (on) {
        irq_set_handler(EXC_TMU1_TUNI1, tmu_isr, NULL);
        TMU_TCOR1 = TMU_TCNT1 = 50000000u / (4u * 10000u);
        TMU_TCR1 = 0x0020u;
        irq_set_priority(IRQ_SRC_TMU1, 15);
        TMU_TSTR = TMU_TSTR | 2u;
    } else {
        TMU_TCR1 = 0; irq_set_priority(IRQ_SRC_TMU1, 0); irq_set_handler(EXC_TMU1_TUNI1, NULL, NULL);
    }
    irq_restore(old);
}

/* Flycast timing of the dispatch against newlib, P1, src 32-aligned; rel = dst offset ((s - d) mod 8 = -rel) */
static void bench(void) {
    static const uint32_t ns[] = { 16, 64, 128, 256, 512, 0x880, 2048, 12416, 65536 };
    static const uint32_t rel[] = { 0, 4, 2, 1 };
    for (unsigned i = 0; i < sizeof ns / sizeof *ns; i++)
        for (unsigned j = 0; j < 4; j++) {
            uint32_t n = ns[i], reps = (2u << 20) / (n < 256 ? 256 : n); uint8_t *d = B + GB + rel[j], *s = A + SBASE;
            uint64_t t0 = timer_ns_gettime64(); for (uint32_t r = 0; r < reps; r++) __real_memcpy(d, s, n);
            uint64_t t1 = timer_ns_gettime64(); for (uint32_t r = 0; r < reps; r++) dc_memfast_cpy(d, s, n);
            uint64_t t2 = timer_ns_gettime64();
            printf("MEMFAST BENCH cpy n %lu rel %lu newlib_ns %lu memfast_ns %lu\n", (unsigned long)n, (unsigned long)rel[j], (unsigned long)((t1 - t0) / reps), (unsigned long)((t2 - t1) / reps));
            if (j > 1) continue;
            t0 = timer_ns_gettime64(); for (uint32_t r = 0; r < reps; r++) __real_memset(d, 0xFF, n);
            t1 = timer_ns_gettime64(); for (uint32_t r = 0; r < reps; r++) dc_memfast_set(d, 0xFF, n);
            t2 = timer_ns_gettime64();
            printf("MEMFAST BENCH set n %lu rel %lu newlib_ns %lu memfast_ns %lu\n", (unsigned long)n, (unsigned long)rel[j], (unsigned long)((t1 - t0) / reps), (unsigned long)((t2 - t1) / reps));
        }
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    A = memalign(4096, ARENA); B = memalign(4096, ARENA); R = memalign(4096, ARENA); N = memalign(4096, NOISE);
    for (uint32_t i = 0; i < ARENA / 4; i++) { ((uint32_t *)A)[i] = rnd(); }
    for (uint32_t i = 0; i < NOISE / 4; i++) ((uint32_t *)N)[i] = rnd();
    probe_regs();
    printf("MEMFAST START A %p B %p R %p\n", A, B, R);
    bench();
    fpscr_cases();
    class_cases();
    for (int irq = 0; irq < 2; irq++) {
        tmu(irq);
        pass(irq ? "P1+irq" : "P1", v_p1, 1, 20000);
        pass(irq ? "P2+irq" : "P2", v_p2, 0, 2000);
        pass(irq ? "P0+irq" : "P0", v_p0, 0, 2000);
        if (irq) { tmu(0); printf("MEMFAST IRQ ticks %lu bad %lu\n", (unsigned long)irq_n, (unsigned long)irq_bad); fails += irq_bad + (irq_n < 1000); }
    }
    printf("MEMFAST_EQ DONE %lu (cases %lu fast %lu mismatches %lu path %lu regs %lu)\n", fails, n_cases, n_fast, n_bad, n_path, n_regs);
    return 0;
}
