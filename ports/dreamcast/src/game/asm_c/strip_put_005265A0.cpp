/* func_005265A0 (kind, vertices v, number n): the vertices of a strip into the packet, 26 at most in one piece, the next piece starts with the last
 * two again. Out: 48 bytes { place, 1, colour or normal, u, v, 1, 0 }. The layout of the vertices (GP - 0x41B0: 1 normal, 2 colour, 3 normal and
 * place in the texture, 4 colour and place) is asked once here, not for every vertex. Test: tests/asm_c/test_stripput.sh. */
#include <stdint.h>
typedef uint32_t u32; typedef int32_t s32;
#define W(a) (*(u32 *)(uintptr_t)(a))
#define GP 0x00877F70u
#define ONE 0x3F800000u
#define INL static inline __attribute__((always_inline))
extern "C" u32 func_005371F0(void), func_005371A0(u32), func_00537240(u32, u32, u32, u32), func_00537260(u32);
template <int L> static __attribute__((noinline)) u32 piece(u32 *__restrict o, const u32 *__restrict v, s32 n, u32 words, u32 half) {
    for (; n > 0; n--, o += 12, v += words) {
        __builtin_prefetch(v + words);
        o[0] = v[0]; o[1] = v[1]; o[2] = v[2]; o[3] = ONE;
        if (L == 1 || L == 3) { o[4] = v[3]; o[5] = v[4]; o[6] = v[5]; o[7] = ONE; }
        if (L == 3) { o[8] = v[6]; o[9] = v[7]; }
        if (L == 4) { o[8] = v[4]; o[9] = v[5]; }
        if (L == 2 || L == 4) {
            const u32 c = v[3], add = half ? 1 : 0;
            o[4] = ((c >> 24) + add) >> add; o[5] = ((c >> 16 & 0xFF) + add) >> add; o[6] = ((c >> 8 & 0xFF) + add) >> add; o[7] = ((c & 0xFF) + 1) >> 1;
        }
        o[10] = ONE; o[11] = 0;
    }
    return (u32)(uintptr_t)o;
}
extern "C" u32 func_005265A0(u32 kind, u32 v, u32 count) {   /* argmask: 3 0 0 - */
    if (W(GP - 0x41A8)) { func_005371F0(); W(GP - 0x41A4) = func_005371A0(1); W(GP - 0x41A8) = 0; }
    s32 left = (s32)count;
    do {
        const s32 n = left < 27 ? left : 26;
        left = left < 27 ? 0 : left - 24;
        const u32 at = func_00537240(W(GP - 0x41A4), n, 3, kind ? 4 : 3), words = W(GP - 0x4198), half = W(GP - 0x4194);
        u32 *const o = (u32 *)(uintptr_t)at; const u32 *const s = (const u32 *)(uintptr_t)v;
        u32 e;
        switch (W(GP - 0x41B0)) {
        case 1: e = piece<1>(o, s, n, words, half); break;
        case 2: e = piece<2>(o, s, n, words, half); break;
        case 3: e = piece<3>(o, s, n, words, half); break;
        case 4: e = piece<4>(o, s, n, words, half); break;
        default: e = piece<0>(o, s, n, words, half);
        }
        W(GP - 0x41A4) = func_00537260(e);
        v += 4 * words * (n > 0 ? n : 0) - 8 * words;
    } while (left > 0);
    return 0;
}
