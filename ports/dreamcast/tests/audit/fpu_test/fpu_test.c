/* Standalone KOS test for src/fpu/dc_fpu_ee.c (docs/ABI_AUDIT.md "EE float semantics").
 * Part A (always meaningful): EE result helpers and the instruction emulator on synthetic contexts, including an
 *   FPU op in an rts delay slot.
 * Part B (needs FPU exception support: real SH-4; reported as EMU-NO-TRAP otherwise): live traps with the
 *   enable bits set; every result must be the EE value, not inf/NaN.
 * Build/run: sh tests/audit/fpu_test/run.sh   (serial -> build-abi/fpu_run/serial.txt) */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <float.h>
#include "fpu/dc_fpu_ee.h"

static int fails;
static void ck(const char *what, uint32_t got, uint32_t want) {
    printf("%s %-44s got %08lx want %08lx\n", got == want ? "FPUTEST ok  " : "FPUTEST FAIL", what, (unsigned long)got, (unsigned long)want);
    if (got != want) fails++;
}
typedef union { uint32_t u; float f; } fu;
static uint32_t B(float f) { fu x; x.f = f; return x.u; }

/* first float argument is fr5, second fr4 (SH-4 little-endian GCC); fdiv in the rts delay slot */
float slot_div(float a, float b);
__asm__(".text\n.align 1\n.global _slot_div\n_slot_div:\n\tfmov fr5,fr0\n\trts\n\tfdiv fr4,fr0\n");

static void part_a(void) {
    ck("ee_div 1/0", dc_ee_div(B(1), 0, 0), 0x7F7FFFFF);
    ck("ee_div -1/0", dc_ee_div(B(-1), 0, 0), 0xFF7FFFFF);
    ck("ee_div 0/0", dc_ee_div(0, 0, 0), 0x7F7FFFFF);
    ck("ee_div -0/+0 (sign xor)", dc_ee_div(0x80000000u, 0, 0), 0xFF7FFFFF);
    ck("ee_div 1/denormal (= /0)", dc_ee_div(B(1), 0x00000001u, 0), 0x7F7FFFFF);
    ck("ee_div 6/3", dc_ee_div(B(6), B(3), 0), B(2));
    ck("ee_mul FLT_MAX*2", dc_ee_mul(B(FLT_MAX), B(2), 0), 0x7F7FFFFF);
    ck("ee_mul -FLT_MAX*2", dc_ee_mul(B(-FLT_MAX), B(2), 0), 0xFF7FFFFF);
    ck("ee_mul 1e-38*1e-3 (flush)", dc_ee_mul(B(1e-38f), B(1e-3f), 0), 0);
    ck("ee_add FLT_MAX+FLT_MAX", dc_ee_add(B(FLT_MAX), B(FLT_MAX), 0), 0x7F7FFFFF);
    ck("ee_add inf operand -> Fmax", dc_ee_add(0x7F800000u, 0, 0), 0x7F7FFFFF);
    ck("ee_sqrt -4", dc_ee_sqrt(B(-4), 0), B(2));
    ck("ee_sqrt -0 -> +0", dc_ee_sqrt(0x80000000u, 0), 0);
    ck("ee_cvtw 3e9", dc_ee_cvtw(B(3e9f)), 0x7FFFFFFF);
    ck("ee_cvtw -3e9", dc_ee_cvtw(B(-3e9f)), 0x80000000);
    ck("ee_cvtw -2.75", dc_ee_cvtw(B(-2.75f)), (uint32_t)-2);
    ck("ee_add RM=nearest 1 + 0.75ulp -> 1+ulp", dc_ee_add(B(1.0f), 0x33C00000u, 0), 0x3F800001);
    ck("ee_add RM=zero 1 + 0.75ulp -> 1 (EE chop)", dc_ee_add(B(1.0f), 0x33C00000u, 1), 0x3F800000);

    /* synthetic contexts: decode + register write + pc advance */
    static uint16_t code[4] __attribute__((aligned(4)));
    irq_context_t c; memset(&c, 0, sizeof c);
    code[0] = 0xF453;   /* fdiv fr5,fr4 */
    c.pc = (uint32_t)code; c.fr[4] = B(-3); c.fr[5] = 0; c.fpscr = 0x00040000;
    ck("emulate fdiv fr5,fr4: -3/0", dc_fpu_ee_emulate(&c) ? c.fr[4] : 0xDEAD, 0xFF7FFFFF);
    ck("emulate fdiv: pc += 2", c.pc, (uint32_t)code + 2);
    code[0] = 0xF66D;   /* fsqrt fr6 */
    c.pc = (uint32_t)code; c.fr[6] = B(-9);
    ck("emulate fsqrt fr6: -9", dc_fpu_ee_emulate(&c) ? c.fr[6] : 0xDEAD, B(3));
    code[0] = 0xF73D;   /* ftrc fr7,fpul */
    c.pc = (uint32_t)code; c.fr[7] = B(-1e10f);
    ck("emulate ftrc fr7: -1e10", dc_fpu_ee_emulate(&c) ? c.fpul : 0xDEAD, 0x80000000);
    code[0] = 0xF122;   /* fmul fr2,fr1 */
    c.pc = (uint32_t)code; c.fr[1] = B(3e38f); c.fr[2] = B(-10);
    ck("emulate fmul fr2,fr1: 3e38*-10", dc_fpu_ee_emulate(&c) ? c.fr[1] : 0xDEAD, 0xFF7FFFFF);
    code[0] = 0x000B; code[1] = 0xF453;   /* rts ; fdiv fr5,fr4 in the delay slot (SPC = the rts) */
    c.pc = (uint32_t)code; c.pr = 0x8C012344; c.fr[4] = B(5); c.fr[5] = 0;
    ck("emulate slot fdiv: 5/0", dc_fpu_ee_emulate(&c) ? c.fr[4] : 0xDEAD, 0x7F7FFFFF);
    ck("emulate slot fdiv: pc = pr (rts taken)", c.pc, 0x8C012344);
    code[0] = 0xB005; code[1] = 0xF453;   /* bsr +5 ; fdiv */
    c.pc = (uint32_t)code; c.fr[4] = B(1); c.fr[5] = 0;
    ck("emulate bsr slot: target", dc_fpu_ee_emulate(&c) ? c.pc : 0xDEAD, (uint32_t)code + 4 + 10);
    ck("emulate bsr slot: pr = branch + 4", c.pr, (uint32_t)code + 4);
    code[0] = 0x0009;   /* nop: not an FPU op -> not handled */
    c.pc = (uint32_t)code;
    ck("emulate non-FPU op -> 0", (uint32_t)dc_fpu_ee_emulate(&c), 0);
}

/* native FPSCR behaviour of this SH-4 implementation (no traps armed): DN flush and RM. Informational: emulators
 * differ from the SH7750 (flycast flushes denormal results under DN=1 but computes with denormal operands) */
static void info(const char *what, uint32_t got, uint32_t want) {
    printf("FPUTEST %s %-44s got %08lx hw %08lx\n", got == want ? "info=hw" : "info!=hw", what, (unsigned long)got, (unsigned long)want);
}
static void part_n(void) {
    volatile float tiny = 1e-38f, milli = 1e-3f, one = 1.0f, q = 0.75f * 1.1920929e-7f;   /* q = 0.75 ulp(1) */
    volatile fu den; den.u = 0x00000001u; volatile float p100 = 1.2676506e30f;               /* 2^100 */
    uint32_t o = __builtin_sh_get_fpscr();
    __builtin_sh_set_fpscr(o | (1u << 18));
    info("native DN=1: denormal result flushed", B(tiny * milli), 0);
    info("native DN=1: denormal operand = 0", B(den.f * p100), 0);
    __builtin_sh_set_fpscr((o | (1u << 18)) & ~3u);
    info("native RM=nearest: 1 + 0.75ulp", B(one + q), 0x3F800001);
    __builtin_sh_set_fpscr((o | (1u << 18) | 1u));
    info("native RM=zero: 1 + 0.75ulp", B(one + q), 0x3F800000);
    __builtin_sh_set_fpscr(o & ~0x7Cu);
    { volatile float z = 0.0f; volatile float r = one / z; (void)r; }
    info("native sticky Z/V/O flags after 1/0 (fpscr & 0x7C)", __builtin_sh_get_fpscr() & 0x7Cu, 0x20u);
    __builtin_sh_set_fpscr(o);
}

static void part_b(void) {
    volatile float one = 1.0f, mone = -1.0f, zero = 0.0f, big = FLT_MAX, two = 2.0f;
    unsigned t0 = dc_fpu_ee_traps();
    float r1 = one / zero, r2 = mone / zero, r3 = zero / zero, r4 = big * two, r5 = big + big;
    float s = -4.0f; __asm__ volatile("fsqrt %0" : "+f"(s));
    float big3 = 3e9f; int32_t ti; __asm__ volatile("ftrc %1,fpul\n\tsts fpul,%0" : "=r"(ti) : "f"(big3));
    float sd = slot_div(one, zero);
    unsigned nt = dc_fpu_ee_traps() - t0;
    printf("FPUTEST live traps taken: %u\n", nt);
    if (!nt) {
        printf("FPUTEST EMU-NO-TRAP: this SH-4 implementation does not raise FPU exceptions (IEEE results: %08lx %08lx %08lx %08lx)\n",
               (unsigned long)B(r1), (unsigned long)B(r2), (unsigned long)B(r3), (unsigned long)B(r4));
        return;
    }
    ck("live 1/0", B(r1), 0x7F7FFFFF);
    ck("live -1/0", B(r2), 0xFF7FFFFF);
    ck("live 0/0", B(r3), 0x7F7FFFFF);
    ck("live FLT_MAX*2", B(r4), 0x7F7FFFFF);
    ck("live FLT_MAX+FLT_MAX", B(r5), 0x7F7FFFFF);
    ck("live fsqrt -4", B(s), B(2));
    ck("live ftrc 3e9", (uint32_t)ti, 0x7FFFFFFF);
    ck("live fdiv in rts delay slot", B(sd), 0x7F7FFFFF);
    dc_fpu_ee_report();
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    printf("FPUTEST start fpscr %08lx\n", (unsigned long)__builtin_sh_get_fpscr());
    part_a();
    part_n();
    dc_fpu_ee_init(DC_FPU_EN_DEFAULT);
    printf("FPUTEST armed fpscr %08lx\n", (unsigned long)__builtin_sh_get_fpscr());
    part_b();
    printf("FPUTEST DONE %d failures\n", fails);
    return 0;
}
