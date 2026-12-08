/* Selective dc_mips_argsp publication (src/prof/patches/mips2c_trace_argsp.patch), executed on the host with real game
 * code translated by mips2c: caller func_008424B0 (static init) passes args 9-13 on its stack and calls
 * func_00553B30, which reads arg 9 at its incoming sp+0 (`lw v1, 0x0(sp)`, no own frame) and stores it to obj+0x18
 * (arg 10 at +8 -> obj+0x1C). run_argsp.sh links the variants:
 *   sel_   MIPS2C_ARGSP=sel with the link-aware masks (callee row column 4 = 1): the caller must publish
 *   all_   MIPS2C_ARGSP=all (pre-patch behaviour)
 *   bad_   negative control: callee row forced to column 4 = 0 (a wrong omission), callee translated without the guard:
 *          must FAIL this check, proving the check catches an omitted publication
 * Before each call dc_mips_argsp points at a poison area, so a callee that reads a stale pointer sees 0xDEAD0009. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
extern "C" {
volatile u32 dc_trace[32]; volatile u32 dc_trace_i; volatile u32 dc_mips_argsp; u32 dc_ee_sa;
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s in %s\n", i, fn); }
void dc_mips_cache_line(u32) {}
void func_005A6910(void) {} void func_005A69A0(void) {}   /* addresses the caller stores (fold_addr) */
u32 func_005A69D0(void) { return 0x00123450; }   /* first callee of func_008424B0: returns a handle stored to 0x0081F8CC */
u32 sel_func_008424B0(u32, u32, u32, u32, u32, u32, u32, u32); u32 all_func_008424B0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 bad_func_008424B0(u32, u32, u32, u32, u32, u32, u32, u32);
}
static u32 W(u32 a) { u32 v; memcpy(&v, (void *)(uintptr_t)a, 4); return v; }
static int res[3];
static void *run(void *) {
    static u32 poison[16];
    for (int k = 0; k < 16; k++) poison[k] = 0xDEAD0009u + k;
    u32 (*fn[3])(u32, u32, u32, u32, u32, u32, u32, u32) = {sel_func_008424B0, all_func_008424B0, bad_func_008424B0};
    for (int v = 0; v < 3; v++) {
        memset((void *)(uintptr_t)0x0081F800, 0, 0x200);
        dc_mips_argsp = (u32)(uintptr_t)poison;
        fn[v](0, 0, 0, 0, 0, 0, 0, 0);
        u32 o = 0x0081F950;   /* a0 = 0x820000 - 0x6B0 */
        res[v] = W(o + 0x18) == 0x0081F8D0u && W(o + 0x1C) == 5 && W(o + 0x20) == 0 && W(0x0081F8CC) == 0x00123450u;
        printf("argsp: %s: obj+0x18 (arg 9, incoming +0) = %08x, obj+0x1C (arg 10) = %08x -> %s\n",
               v == 0 ? "selective, link-aware masks" : v == 1 ? "always publish (pre-patch)" : "negative control, wrong omission",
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
    printf("argsp: %s (selective and always-publish correct; the wrong omission detected)\n", ok ? "PASS" : "FAIL");
    return !ok;
}
