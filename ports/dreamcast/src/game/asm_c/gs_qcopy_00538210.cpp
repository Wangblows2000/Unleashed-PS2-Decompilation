/* func_00538210(V *s) -- decomp src/gameplay/s19_func_00538210.cpp: append the GS packet at s (qword 0 holds the
 * qword count - 1 in bits 0..14) to the packet buffer: d = func_005371A0(0), copy n qwords, func_005371B0(d + n).
 * Why: the decomp's 128-bit element type (gamelink's mode(TI) rewrite: a 16-byte struct) makes GCC copy each element
 * with a 16-byte memcpy, i.e. one dc_memfast_cpy call per qword (b52 profile: 203 samples in the title / menu
 * windows 1-5, called from the CSD sprite batch setup 0x525760). Here: 4 word loads then 4 word stores per qword,
 * in order, as the EE's lq / sq pair does (whole qword read before it is written, so any overlap of s and d behaves
 * as on the EE; lq / sq ignore address bits 0..3, as below). build-xlate/REVIEW.md B57-Q.
 * ABI: as the decomp unit (translated callers: argmask row 1 0); host check tests/asm_c/test_gs_qcopy.sh. */
#include <stdint.h>
typedef uint32_t u32; typedef int32_t s32;
extern "C" u32 *func_005371A0(s32);
extern "C" void func_005371B0(u32 *);
extern "C" __attribute__((optimize("no-tree-loop-distribute-patterns"))) void func_00538210(u32 *s) {
    const u32 n0 = (s[0] & 0x7FFF) + 1; u32 n = n0;
    const u32 *p = (const u32 *)((uintptr_t)s & ~(uintptr_t)15);
    u32 *d = func_005371A0(0);
    u32 *q = (u32 *)((uintptr_t)d & ~(uintptr_t)15);
    do {
        u32 w0 = p[0], w1 = p[1], w2 = p[2], w3 = p[3];
        q[0] = w0; q[1] = w1; q[2] = w2; q[3] = w3;
        p += 4; q += 4;
    } while (--n);
    func_005371B0((u32 *)((uintptr_t)d + 16u * n0));
}
