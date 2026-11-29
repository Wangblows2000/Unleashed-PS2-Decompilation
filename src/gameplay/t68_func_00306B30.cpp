#include "common.h"
extern "C" s32 func_00119AD0(void* L);
extern "C" s32 func_0030A700(f32* out, void* L, s32 idx);
extern "C" void func_000F6240(void* o, f32 a, f32 b);
static inline void set(void*** self, f32 a, f32 b) { void* o = **self; if (o) func_000F6240(o, a, b); }
extern "C" s32 func_00306B30(void*** self, void* L) {
    s32 n = func_00119AD0(L);
    if (n == 2) {
        f32 f;
        if (func_0030A700(&f, L, 2)) {
            set(self, f, 1.0f);
            return 0;
        }
    } else if (n == 3) {
        f32 b, a;
        if (func_0030A700(&a, L, 2) && func_0030A700(&b, L, 3)) {
            set(self, a, b);
            return 0;
        }
    }
    return -1;
}
