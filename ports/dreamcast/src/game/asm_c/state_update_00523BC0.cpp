/* func_00523BC0 -- decomp src/gameplay/p5_func_00523BC0.cpp: brings three packet states up to date before a draw (about 120 calls an update,
 * nearly always nothing to do): light 0x89C914 (sent: 0x89C960), fog mode 0x89C91C (sent: 0x89C95C, only without light), and the flag 0x89C69C.
 * Verification: tests/asm_c/test_nnmat.sh (translation of the original against this, host). */
#include <stdint.h>
#define W(a) (*(volatile uint32_t *)(uintptr_t)(a))
extern "C" uint32_t func_00520A90(uint32_t), func_00520B00(uint32_t), func_00536940(void);
extern "C" void func_00523BC0(void) {   /* argmask: 0 0 0 - */
    uint32_t v = W(0x0089C914u);
    if (__builtin_expect(W(0x0089C960u) != v, 0)) { func_00520A90(v); v = W(0x0089C914u); W(0x0089C960u) = v; }
    if (!v && (v = W(0x0089C91Cu)) != W(0x0089C95Cu)) { func_00520B00(v); W(0x0089C95Cu) = W(0x0089C91Cu); }
    if (__builtin_expect(W(0x0089C69Cu) != 0, 0)) { func_00536940(); W(0x0089C69Cu) = 0; }
}
