/* func_00104E30 (emission self, parameters p): the memory of one emission in one piece: per texture stage a matrix, start values and the tables
 * of keys (64 bytes each) for colour and angles, one colour table for the whole, the texture's places. A table has a key for every moment at which one
 * of its channels has one, 20 at most. The original counts them anew for every stage from the same times. Test: tests/asm_c/test_emitpos.sh. */
#include "vec3.h"
typedef int32_t s32;
#define W(a) (*(u32 *)(uintptr_t)(a))
#define F(a) (*(f32 *)(uintptr_t)(a))
extern "C" u32 func_00108500(u32 n), func_0067ECC8(u32 d, u32 v, u32 n);
/* keys of n channels: count[c], time[c][10]; key 0 is the start */
static __attribute__((noinline)) u32 keys(u32 count, u32 time, int n) {
    u32 at[4], end[4];
    int left = 0;
    for (int c = 0; c < n; c++) {
        const s32 k = (s32)W(count + 4 * c);
        if (k > 1) { at[left] = time + 40 * c + 4; end[left++] = time + 40 * c + 4 * k; }
    }
    u32 steps = 0;
    for (f32 t = 0.0f; t < 1.0f;) {
        t = 1.0f;
        for (int c = 0; c < left; c++) if (at[c] < end[c] && !(t <= F(at[c]))) t = F(at[c]);
        if (++steps == 20) return 20;
        for (int c = 0; c < left; c++) if (at[c] < end[c] && !(t < F(at[c]))) at[c] += 4;
    }
    return steps + 1;
}
extern "C" u32 func_00104E30(u32 s, u32 p) {
    const u32 n = W(p + 0x278) == 2 ? W(p + 0x338) : 1;
    const u32 one = 64 * keys(p + 0x8B0, p + 0x810, 4), ang = 64 * keys(p + 0xA3C, p + 0x9C4, 3), all = 64 * keys(p + 0x608, p + 0x568, 4);
    const u32 m = func_00108500(80 * n + 64 * n + n * one + n * ang + all + 64 * W(p + 0xBD8));
    W(s + 0x148) = m;
    if (!m) return 0;
    W(s + 0x124) = m;
    u32 a = m + 64 * n;
    W(s + 0x64) = a; a += 16 * n;
    W(s + 0x68) = a; a += 16 * n;
    W(s + 0x6C) = a; a += 4 * n;
    W(s + 0x70) = a; a += 4 * n;
    for (u32 k = 0; k < n; k++, a += one) W(W(s + 0x70) + 4 * k) = a;
    W(s + 0x74) = a; a += 16 * n;
    W(s + 0x78) = a; a += 16 * n;
    W(s + 0x7C) = a; a += 4 * n;
    W(s + 0x80) = a; a += 4 * n;
    for (u32 k = 0; k < n; k++, a += ang) W(W(s + 0x80) + 4 * k) = a;
    W(s + 0xB4) = a; a += all;
    W(s + 0x110) = a;
    func_0067ECC8(m, 0, 64 * n);
    return 0;
}
