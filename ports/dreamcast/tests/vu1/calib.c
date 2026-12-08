/* Flycast SH-4 cost calibration: ns per instruction class (emulated TMU time).  TEST ONLY.
 * Each case is a 2-instruction loop (dt / bf) around 8 copies of one instruction; ns per copy = (case - empty) / 8 / N.
 *   tests/vu1/sh4.mk calib -> build-vu1/sh4/calib.elf; serial "CALIB:" lines. */
#include <kos.h>
#include <stdio.h>

KOS_INIT_FLAGS(INIT_DEFAULT);
#define N 200000
static float fbuf[64] __attribute__((aligned(32)));
static uint32_t ibuf[64] __attribute__((aligned(32)));
static float mat[16] __attribute__((aligned(32))) = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 };

#define R8(x) x x x x x x x x
#define CASE(name, setup, body)                                                                      \
    do {                                                                                             \
        uint64_t t0 = timer_ns_gettime64();                                                          \
        uint32_t n = N;                                                                              \
        __asm__ volatile(setup "1:\n\t" R8(body) "dt %0\n\tbf 1b\n\t"                               \
                         : "+r"(n) : "r"(fbuf), "r"(ibuf) : "r0", "r1", "r2", "r3", "fr0", "fr1", "fr2", \
                           "fr3", "fr4", "fr5", "fr6", "fr7", "macl", "fpul", "t", "memory");        \
        uint64_t t = timer_ns_gettime64() - t0;                                                      \
        long d = (long)t - (long)empty;                                                              \
        printf("CALIB: %-28s %8lu us total, %6ld ps per instruction\n", name, (unsigned long)(t / 1000), d * 1000 / 8 / N); \
        if (!empty_set) { empty = t; empty_set = 1; }                                                \
    } while (0)

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    uint64_t empty = 0; int empty_set = 1;
    mat_load((matrix_t *)mat);
    { uint64_t t0 = timer_ns_gettime64(); uint32_t n = N;
      __asm__ volatile("1:\n\tdt %0\n\tbf 1b\n\t" : "+r"(n) : : "t");
      empty = timer_ns_gettime64() - t0; printf("CALIB: empty loop %lu us = %lu ps per iteration\n", (unsigned long)(empty / 1000), (unsigned long)(empty * 1000 / N)); }
    CASE("nop", "", "nop\n\t");
    CASE("add #1,r1", "", "add #1,r1\n\t");
    CASE("mov.l @r,r1 (load)", "", "mov.l @%2,r1\n\t");
    CASE("mov.l r1,@r (store)", "", "mov.l r1,@%2\n\t");
    CASE("fmov.s @r,fr1 (load)", "", "fmov.s @%1,fr1\n\t");
    CASE("fmov.s fr1,@r (store)", "", "fmov.s fr1,@%1\n\t");
    CASE("mov #4,r0 + fmov.s @(r0,r)", "", "mov #4,r0\n\tfmov.s @(r0,%1),fr1\n\t");
    CASE("fmov fr1,fr2", "", "fmov fr1,fr2\n\t");
    CASE("fadd fr1,fr2", "fldi1 fr1\n\tfldi0 fr2\n\t", "fadd fr1,fr2\n\t");
    CASE("fmul fr1,fr2", "fldi1 fr1\n\tfldi1 fr2\n\t", "fmul fr1,fr2\n\t");
    CASE("fcmp/gt fr1,fr2", "fldi1 fr1\n\tfldi0 fr2\n\t", "fcmp/gt fr1,fr2\n\t");
    CASE("fdiv fr1,fr2", "fldi1 fr1\n\tfldi1 fr2\n\t", "fdiv fr1,fr2\n\t");
    CASE("fsqrt fr2", "fldi1 fr2\n\t", "fsqrt fr2\n\t");
    CASE("fsrra fr2", "fldi1 fr2\n\t", "fsrra fr2\n\t");
    CASE("ftrc fr2,fpul + sts", "fldi1 fr2\n\t", "ftrc fr2,fpul\n\tsts fpul,r1\n\t");
    CASE("ftrv xmtrx,fv4", "fldi1 fr4\n\tfldi1 fr5\n\tfldi1 fr6\n\tfldi1 fr7\n\t", "ftrv xmtrx,fv4\n\t");
    CASE("fipr fv4,fv4", "fldi1 fr4\n\tfldi1 fr5\n\tfldi1 fr6\n\tfldi1 fr7\n\t", "fipr fv4,fv4\n\t");
    CASE("lds fpscr (same value)", "sts fpscr,r3\n\t", "lds r3,fpscr\n\t");
    CASE("fschg x2 (pair)", "", "fschg\n\tfschg\n\t");
    CASE("pref @r", "", "pref @%1\n\t");
    CASE("mul.l + sts macl", "mov #3,r1\n\t", "mul.l r1,r1\n\tsts macl,r2\n\t");
    printf("CALIB: done\n");
    return 0;
}
