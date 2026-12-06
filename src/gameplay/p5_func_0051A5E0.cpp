#include "common.h"
struct E { f32 k; s32 v; };
extern "C" void func_0051A5E0(E* a, u32 n, s32* out, f32 x) {
    u32 lo = 0;
    while (n - lo > 1) {
        u32 mid = (lo + n) >> 1;
        if (!(x < a[mid].k)) lo = mid;
        else n = mid;
    }
    *out = *(s32*)((s32)a + (lo << 3) + 4);
}
