#include "common.h"
struct Key2 { f32 k; f32 v; };
extern "C" void func_0051A4F0(Key2* t, u32 n, f32* out, f32 x) {
    u32 lo = 0;
    while (n - lo > 1) {
        u32 mid = (lo + n) >> 1;
        if (!(x < t[mid].k)) {
            lo = mid;
        } else {
            n = mid;
        }
    }
    Key2* p = &t[lo]; *out = p->v;
}
