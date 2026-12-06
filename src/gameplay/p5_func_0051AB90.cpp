/*
 * func_0051AB90 -- SLUS_218.46, 0x0051AB90, 252 bytes. Names are placeholders.
 * Binary search of a sorted {key, value} s16 table by (s16)x, then 16.16 linear interpolation of the value.
 */
#include "common.h"
struct KV {
    s16 key;
    s16 val;
};
extern "C" void func_0051AB90(KV* tab, u32 n, s16* out, f32 x) {
    s16 k = (s16)(s32)x;
    u32 lo = 0;
    s32 hi = n;
    while (hi - lo > 1) {
        u32 mid = (lo + hi) >> 1;
        if (k >= tab[mid].key) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    KV* e = &tab[lo];
    if ((s32)lo >= (s32)(n - 1)) {
        *out = e->val;
    } else {
        s32 t = (s32)((65536.0f * (x - (f32)e[1].key)) / (f32)(e[0].key - e[1].key));
        *out = e[1].val + (((s16)(e[0].val - e[1].val) * t) >> 16);
    }
}
