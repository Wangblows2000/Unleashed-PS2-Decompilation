/* func_00592BF0 (shape, ray, input, result) -- (bin2asm, no decomp source): a long ray against a tree shape (tree +0x10, child container +0x34): the
 * query object of func_00630DD0 on the stack. The two debug timer entries (0x872F68, never with room) are left out.
 * Verification: tests/asm_c/test_phys2.sh (translation of the original against this, host). */
#include <stdint.h>
typedef uint32_t u32;
#define W(a) (*(const u32 *)(uintptr_t)(a))
extern "C" u32 func_00630DD0(u32, u32, u32, u32, u32, u32);
extern "C" void func_00592BF0(u32 s, u32 ray, u32 in, u32 res) {   /* argmask: 4 8 0 - */
    struct { u32 c[4], q[32]; } w __attribute__((aligned(16)));
    const u32 c = W(s + 0x34);
    w.q[16] = 0; w.q[17] = 0;
    w.c[0] = c; w.c[1] = 0; w.c[2] = W(in + 8); w.c[3] = in;
    func_00630DD0((u32)(uintptr_t)w.q, c ? c + 0x10 : 0, W(s + 0x10), ray, (u32)(uintptr_t)w.c, res);
}
