/* (x, y, z) through the 4x4 row matrix m, w left out: *a = ((m[0] x + m[4] y) + m[8] z) + m[12], *b and *c the same with columns 1 and 2;
 * every product and sum rounded, in this order (no FTRV / FIPR, whose results differ). On the SH-4 loads and sums are paired: ~24 cycles.
 * tests/sh4/kern.sh compares the two forms. */
#ifndef DC_XFPOINT_H
#define DC_XFPOINT_H
static inline __attribute__((always_inline, optimize("fp-contract=off")))
void dc_xfpoint(const float *m, float x, float y, float z, float *pa, float *pb, float *pc) {
#ifdef __sh__
    float a, b, c, t;
    __asm__ __volatile__(
        "fmov.s @%[p]+,%[a]\n fmov.s @%[p]+,%[b]\n"
        "fmov.s @%[p]+,%[c]\n fmul %[x],%[a]\n"
        "add #4,%[p]\n        fmul %[x],%[b]\n"
        "fmov.s @%[p]+,fr3\n  fmul %[x],%[c]\n"
        "fmov.s @%[p]+,fr8\n"
        "fmov.s @%[p]+,fr9\n  fmul %[y],fr3\n"
        "add #4,%[p]\n        fmul %[y],fr8\n"
        "fmov.s @%[p]+,fr10\n fmul %[y],fr9\n"
        "fmov.s @%[p]+,%[t]\n fadd fr3,%[a]\n"
        "fmov.s @%[p]+,fr3\n  fadd fr8,%[b]\n"
        "add #4,%[p]\n        fmul %[z],fr10\n"
        "fmov.s @%[p]+,fr8\n  fmul %[z],%[t]\n"
        "fadd fr9,%[c]\n"
        "fmov.s @%[p]+,fr9\n  fmul %[z],fr3\n"
        "fadd fr10,%[a]\n"
        "fmov.s @%[p]+,fr10\n fadd %[t],%[b]\n"
        "fadd fr3,%[c]\n fadd fr8,%[a]\n fadd fr9,%[b]\n fadd fr10,%[c]"
        : [p] "+r"(m), [a] "=&f"(a), [b] "=&f"(b), [c] "=&f"(c), [t] "=&f"(t)
        : [x] "f"(x), [y] "f"(y), [z] "f"(z) : "fr3", "fr8", "fr9", "fr10", "memory");
    *pa = a; *pb = b; *pc = c;
#else
    *pa = ((m[0] * x + m[4] * y) + m[8] * z) + m[12];
    *pb = ((m[1] * x + m[5] * y) + m[9] * z) + m[13];
    *pc = ((m[2] * x + m[6] * y) + m[10] * z) + m[14];
#endif
}
#endif
