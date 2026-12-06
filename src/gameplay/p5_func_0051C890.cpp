#include "common.h"
struct KV { f32 k; s32 v; };
extern "C" void func_0051C890(KV* a, u32 n, s32* out, f32 key) {
    u32 lo = 0;
    while (n - lo > 1) {
        u32 mid = (lo + n) >> 1;
        if (!(key < a[mid].k)) lo = mid;
        else n = mid;
    }
    KV* r = a + lo;
    *out = r->v;
}
