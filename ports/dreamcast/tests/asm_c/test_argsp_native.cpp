/* Skipping dc_mips_argsp before native callees (src/prof/patches/argsp_native.patch), executed on the host: the real
 * translated caller func_008424B0 (args 1-8 in registers, 9-13 on its stack) calls func_00553B30, linked here as a
 * native unit (tests/asm_c/argsp_native/). run_argsp_native.sh derives the callee's mask row with the patched
 * gamelink's argsp_reader() on the callee SOURCE, translates the caller with MIPS2C_ARGSP=sel and links:
 *   plain_   decomp-like callee (does not name dc_mips_argsp): row 0, the caller skips the store; register args intact
 *   forced_  callee reading arg 9/10 through dc_mips_argsp: argsp_reader() forces row 1, the caller publishes
 *   bad_     the same reader with the row left at 0 (what a rule without the reader check would do): must read poison
 * dc_mips_argsp points at a poison area before every call. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <sys/mman.h>
typedef uint32_t u32;
extern "C" {
volatile u32 dc_trace[32]; volatile u32 dc_trace_i; volatile u32 dc_mips_argsp; u32 dc_ee_sa;
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s in %s\n", i, fn); }
void dc_mips_cache_line(u32) {}
void func_005A6910(void) {} void func_005A69A0(void) {}
u32 func_005A69D0(void) { return 0x00123450; }
u32 plain_func_008424B0(u32, u32, u32, u32, u32, u32, u32, u32); u32 forced_func_008424B0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 bad_func_008424B0(u32, u32, u32, u32, u32, u32, u32, u32);
}
static u32 W(u32 a) { u32 v; memcpy(&v, (void *)(uintptr_t)a, 4); return v; }
static int res[3];
static void *run(void *) {
    static u32 poison[16];
    for (int k = 0; k < 16; k++) poison[k] = 0xDEAD0009u + k;
    u32 (*fn[3])(u32, u32, u32, u32, u32, u32, u32, u32) = {plain_func_008424B0, forced_func_008424B0, bad_func_008424B0};
    const char *nm[3] = {"decomp-like callee, store skipped", "reader callee, row forced by argsp_reader", "reader callee, row NOT forced (negative control)"};
    const u32 o = 0x0081F950;
    for (int v = 0; v < 3; v++) {
        memset((void *)(uintptr_t)0x0081F800, 0xEE, 0x200);
        dc_mips_argsp = (u32)(uintptr_t)poison;
        fn[v](0, 0, 0, 0, 0, 0, 0, 0);
        int regs = W(o) == 0x00772D60u && W(o + 4) == 0x0081F310u && W(o + 8) == 0x50 && W(o + 0xC) == 1 && W(o + 0x10) == 0 && W(o + 0x14) == 0;
        int stk = W(o + 0x18) == 0x0081F8D0u && W(o + 0x1C) == 5;
        res[v] = v == 0 ? regs && W(o + 0x18) == 0xEEEEEEEEu : regs && stk;
        printf("argsp_native: %s: register args %s, obj+0x18 = %08x obj+0x1C = %08x -> %s\n", nm[v], regs ? "ok" : "WRONG",
               W(o + 0x18), W(o + 0x1C), res[v] ? "correct" : "WRONG");
    }
    return 0;
}
int main() {
    void *win = mmap((void *)0x600000, 0x3A7000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    size_t ss = 1 << 20;
    void *stk = mmap(0, ss, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    if (win == MAP_FAILED || stk == MAP_FAILED) { perror("mmap"); return 1; }
    pthread_attr_t at; pthread_attr_init(&at); pthread_attr_setstack(&at, stk, ss);
    pthread_t t; pthread_create(&t, &at, run, 0); pthread_join(t, 0);
    int ok = res[0] && res[1] && !res[2];
    printf("argsp_native: %s (skip before the decomp-like callee correct; reader kept publishing; unforced reader detected)\n", ok ? "PASS" : "FAIL");
    return !ok;
}
