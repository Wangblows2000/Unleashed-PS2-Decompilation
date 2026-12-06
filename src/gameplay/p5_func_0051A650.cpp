#include "common.h"
struct E { f32 k; s32 a; s32 b; s32 c; };
struct V3 { s32 a; s32 b; s32 c; };
extern "C" void func_0051A650(E* a, u32 n, V3* out, f32 x) {
    u32 lo = 0;
    while (n - lo > 1) {
        u32 mid = (lo + n) >> 1;
        if (!(x < a[mid].k)) lo = mid;
        else n = mid;
    }
    E* e = (E*)((s32)a + (lo << 4));
    out->a = e->a;
    out->b = e->b;
    out->c = e->c;
}
