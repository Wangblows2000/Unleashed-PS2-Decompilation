/* Host test of the src/platform/dc_strfast.c strcmp algorithm (model_strcmp: its SH-4 code step for step in C):
 *  - result equal to the reference ((unsigned char) byte difference, newlib's) for every s1 / s2 alignment pair, every
 *    length 0..40, every first-difference position (or none), difference byte values incl. 0x80+ and NUL on one side;
 *  - no read outside the strings' own words: each string ends on the last byte(s) of a page followed by a PROT_NONE page
 *    (a read past the NUL's word faults);
 *  - 20 M random pairs with shared prefixes.
 *   cc -O2 -Wall tests/mem/strfast_host.c -o build-mem/strfast_host && build-mem/strfast_host   ("STRFAST_HOST ... fails 0") */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

/* The algorithm of src/platform/dc_strfast.c (SH-4 assembly), step for step; zbyte = CMP/STR against 0. */
typedef uint32_t __attribute__((may_alias)) w32_t;
static int zbyte(uint32_t x) { return ((x - 0x01010101u) & ~x & 0x80808080u) != 0; }
static int model_strcmp(const char *a, const char *b) {
    const unsigned char *s1 = (const unsigned char *)a, *s2 = (const unsigned char *)b;
    unsigned c1, c2;
    while ((uintptr_t)s1 & 3) {                          /* .Lsc_head */
        c1 = *s1++; c2 = *s2++;
        if (c1 != c2 || !c1) return (int)c1 - (int)c2;
    }
    const w32_t *w1 = (const w32_t *)s1;
    const unsigned k = (uintptr_t)s2 & 3;
    if (!k) {                                            /* .Lsc_wloop (its look-ahead load of s1 included) */
        const w32_t *w2 = (const w32_t *)s2;
        uint32_t x = *w1++, y;
        for (;;) {
            y = *w2++;
            if (zbyte(x)) break;
            int eq = x == y;
            x = *w1++;
            if (!eq) { w1--; break; }
        }
        w1--; w2--;
        s1 = (const unsigned char *)w1; s2 = (const unsigned char *)w2;
    } else {                                             /* .Lsc_sloop */
        const w32_t *w2 = (const w32_t *)((uintptr_t)s2 & ~(uintptr_t)3);
        const unsigned sr = 8 * k, sl = 32 - sr;
        const uint32_t pre = 0xFFFFFFFFu >> sl;
        uint32_t lo = *w2;
        while (!zbyte(lo | pre)) {
            uint32_t hi = w2[1], y = (lo >> sr) | (hi << sl), x = *w1;
            if (x != y || zbyte(x)) break;
            w1++; w2++; lo = hi;
        }
        s1 = (const unsigned char *)w1; s2 = (const unsigned char *)w2 + k;
    }
    do { c1 = *s1++; c2 = *s2++; } while (c1 == c2 && c1);   /* .Lsc_bytes */
    return (int)c1 - (int)c2;
}

static int ref(const unsigned char *a, const unsigned char *b) {
    for (;; a++, b++) if (*a != *b || !*a) return (int)*a - (int)*b;
}
static unsigned long fails, cases;
static void check(const char *a, const char *b) {
    int r = ref((const unsigned char *)a, (const unsigned char *)b), g = model_strcmp(a, b);
    cases++;
    if (r != g && fails++ < 20) printf("FAIL a %p b %p len %zu/%zu ref %d got %d\n", (void *)a, (void *)b, strlen(a), strlen(b), r, g);
}
static uint64_t rs = 88172645463325252ull;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (uint32_t)rs; }

int main(void) {
    const long pg = sysconf(_SC_PAGESIZE);
    /* two regions, each: data page + guard page; strings placed so their NUL is the page's last byte (or near it) */
    unsigned char *ra = mmap(NULL, 2 * pg, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    unsigned char *rb = mmap(NULL, 2 * pg, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (ra == MAP_FAILED || rb == MAP_FAILED || mprotect(ra + pg, pg, PROT_NONE) || mprotect(rb + pg, pg, PROT_NONE)) { perror("mmap"); return 1; }
    static const unsigned char dv[] = { 0, 1, 0x7F, 0x80, 0xFF };
    for (unsigned tail = 0; tail < 4; tail++)            /* bytes after the NUL up to the guard page */
    for (unsigned la = 0; la <= 40; la++)
    for (unsigned lb = 0; lb <= 40; lb++) {
        if (la != lb && la != lb + 1 && lb != la + 1 && la > 3 && lb > 3) continue;  /* lengths near each other */
        unsigned char *a = ra + pg - 1 - tail - la, *b = rb + pg - 1 - ((tail + la + lb) & 3) - lb;
        for (unsigned i = 0; i < la; i++) a[i] = (unsigned char)('a' + i % 23);
        for (unsigned i = 0; i < lb; i++) b[i] = (unsigned char)('a' + i % 23);
        a[la] = 0; b[lb] = 0;
        check((char *)a, (char *)b); check((char *)b, (char *)a);
        unsigned m = la < lb ? la : lb;
        for (unsigned p = 0; p < m; p++)                 /* a difference at p */
            for (unsigned v = 1; v < sizeof dv; v++) {
                unsigned char o = b[p]; b[p] = dv[v] == o ? 0x81 : dv[v];
                check((char *)a, (char *)b); check((char *)b, (char *)a);
                b[p] = o;
            }
    }
    /* every s1 / s2 alignment, strings at the page end */
    for (unsigned oa = 0; oa < 8; oa++) for (unsigned ob = 0; ob < 8; ob++) for (unsigned l = 0; l < 24; l++) {
        unsigned char *a = ra + pg - 1 - l - oa, *b = rb + pg - 1 - l - ob;
        for (unsigned i = 0; i < l; i++) a[i] = b[i] = (unsigned char)(0x41 + (i * 7) % 60);
        a[l] = b[l] = 0;
        check((char *)a, (char *)b);
        for (unsigned p = 0; p < l; p++) { b[p] ^= 0x80; check((char *)a, (char *)b); check((char *)b, (char *)a); b[p] ^= 0x80; }
    }
    /* random: shared prefix then random bytes (some NUL), random placement */
    for (unsigned long it = 0; it < 20000000ul; it++) {
        unsigned la = rnd() % 64, oa = rnd() % (unsigned)(pg - 66), ob = rnd() % (unsigned)(pg - 66), pre = rnd() % 70;
        if (rnd() & 1) oa = (unsigned)pg - 1 - la;       /* at the page end */
        unsigned char *a = ra + oa, *b = rb + ob;
        unsigned lb = la;
        for (unsigned i = 0; i < la; i++) a[i] = (unsigned char)(rnd() % 255 + 1);
        a[la] = 0;
        if (ob + lb >= (unsigned)pg) ob = (unsigned)pg - 1 - lb, b = rb + ob;
        for (unsigned i = 0; i <= lb; i++) b[i] = i < pre ? a[i] : (unsigned char)(rnd() & 0xFF);
        b[lb] = 0;
        check((char *)a, (char *)b);
    }
    printf("STRFAST_HOST cases %lu fails %lu\n", cases, fails);
    return fails != 0;
}
