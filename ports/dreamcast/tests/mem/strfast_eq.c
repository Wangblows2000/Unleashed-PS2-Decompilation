/* SH-4 test of src/platform/dc_strfast.c: strcmp (the link's only strcmp) against a byte-loop reference, built
 * -fno-builtin: every s1 / s2 address phase mod 8, lengths 0..40 (and 200, 1000), every first-difference position with
 * byte values 0x01 / 0x7F / 0x80 / 0xFF / NUL on either side, both argument orders; then 2 M random pairs with shared
 * prefixes. Also checks that the link resolved strcmp to dc_strfast (not newlib).
 *   make -C tests/mem strfast; OUT=build-mem/run_strfast tools/run_flycast.sh build-mem/strfast_eq.elf 3000 "STRFAST_EQ DONE" */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <kos.h>

static int ref(const unsigned char *a, const unsigned char *b) {
    for (;; a++, b++) if (*a != *b || !*a) return (int)*a - (int)*b;
}
static unsigned long fails, cases;
static void check(const unsigned char *a, const unsigned char *b) {
    int r = ref(a, b), g = strcmp((const char *)a, (const char *)b);
    cases++;
    if (r != g && fails++ < 20) printf("STRFAST FAIL a %p b %p ref %d got %d\n", (void *)a, (void *)b, r, g);
}
static uint32_t rs = 2463534242u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static unsigned char A[2048] __attribute__((aligned(32))), B[2048] __attribute__((aligned(32)));
int dc_strfast_strcmp(const char *, const char *);

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    static const unsigned char dv[] = { 0, 1, 0x7F, 0x80, 0xFF };
    static const unsigned lens[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 11, 13, 16, 17, 23, 31, 32, 33, 40, 200, 1000 };
    uint64_t t0 = timer_ms_gettime64();
    for (unsigned oa = 0; oa < 8; oa++) for (unsigned ob = 0; ob < 8; ob++)
    for (unsigned li = 0; li < sizeof lens / sizeof *lens; li++) for (int dl = -1; dl <= 1; dl++) {
        unsigned la = lens[li], lb = (int)la + dl < 0 ? 0 : la + dl;
        unsigned char *a = A + oa, *b = B + ob;
        for (unsigned i = 0; i < la; i++) a[i] = (unsigned char)(0x21 + (i * 7) % 90);
        for (unsigned i = 0; i < lb; i++) b[i] = (unsigned char)(0x21 + (i * 7) % 90);
        a[la] = 0; b[lb] = 0;
        check(a, b); check(b, a);
        unsigned m = la < lb ? la : lb;
        for (unsigned p = 0; p < m; p += (m > 64 ? 37 : 1))
            for (unsigned v = 0; v < sizeof dv; v++) {
                unsigned char o = b[p]; b[p] = dv[v] == o ? 0x81 : dv[v];
                check(a, b); check(b, a);
                b[p] = o;
            }
    }
    for (unsigned long it = 0; it < 2000000ul; it++) {
        unsigned la = rnd() % 48, pre = rnd() % 52, oa = rnd() % 1900, ob = rnd() % 1900;
        unsigned char *a = A + oa, *b = B + ob;
        for (unsigned i = 0; i < la; i++) a[i] = (unsigned char)(rnd() % 255 + 1);
        a[la] = 0;
        for (unsigned i = 0; i <= la; i++) b[i] = i < pre ? a[i] : (unsigned char)rnd();
        b[la] = 0;
        check(a, b);
    }
    int (*volatile f)(const char *, const char *) = strcmp;
    int ours = f == dc_strfast_strcmp;
    printf("STRFAST strcmp %p dc_strfast_strcmp %p\n", (void *)f, (void *)dc_strfast_strcmp);
    printf("STRFAST_EQ DONE %lu (cases %lu ms %lu)\n", fails + !ours, cases, (unsigned long)(timer_ms_gettime64() - t0));
    return 0;
}
