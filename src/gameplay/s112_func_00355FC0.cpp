#include "common.h"
extern "C" s32 func_00119AD0(void* L);
extern "C" s32 func_0030A6E0(s32* out, void* L, s32 idx);
extern "C" s32 func_0030A700(f32* out, void* L, s32 idx);
extern "C" s32 func_0030A710(s32* out, void* L, s32 idx);
extern "C" void func_00343CA0(void* self, s32 a, f32 b, f32 c);
extern "C" void func_000DCC90(void* o, s32 v);
extern "C" void func_000D2760(void* o, s32 f);
extern "C" void func_003461A0(void* self, void* a, void* b, f32 c, f32 d);
extern "C" s32 func_00355FC0(void* self, void* L) {
    s32 n = func_00119AD0(L);
    s32 a;
    f32 b, c;
    s32 d, e;
    f32 f, g;
    if (n == 4) {
        if (func_0030A6E0(&a, L, 2) && func_0030A700(&b, L, 3) && func_0030A700(&c, L, 4)) {
            func_00343CA0(self, a, b, c);
            return 0;
        }
    } else if (n == 5) {
        if (func_0030A710(&d, L, 2) && func_0030A710(&e, L, 3) && func_0030A700(&f, L, 4) && func_0030A700(&g, L, 5)) {
            char x[12];
            char y[12];
            func_000DCC90(x, d);
            func_000DCC90(y, e);
            func_003461A0(self, x, y, f, g);
            func_000D2760(y, -1);
            func_000D2760(x, -1);
            return 0;
        }
    }
    return -1;
}
