#include "common.h"
extern "C" s32 func_00119AD0(void* L);
extern "C" s32 func_0030A6E0(s32* out, void* L, s32 idx);
extern "C" s32 func_0030A710(s32* out, void* L, s32 idx);
extern "C" s32 func_003422C0(void* self, s32 a, s32 b);
extern "C" void func_00116CB0(void* L, s32 v);
extern "C" void func_000DCC90(void* o, s32 v);
extern "C" void func_000D2760(void* o, s32 f);
extern "C" s32 func_00342F40(void* self, void* a, void* b);
extern "C" s32 func_00356120(void* self, void* L) {
    if (func_00119AD0(L) == 3) {
        s32 a, b;
        if (func_0030A6E0(&a, L, 2) && func_0030A6E0(&b, L, 3)) {
            func_00116CB0(L, func_003422C0(self, a, b));
            return 1;
        }
        s32 c, d;
        if (func_0030A710(&c, L, 2) && func_0030A710(&d, L, 3)) {
            char x[16];
            char y[16];
            func_000DCC90(x, c);
            func_000DCC90(y, d);
            s32 r = func_00342F40(self, x, y);
            func_000D2760(y, -1);
            func_000D2760(x, -1);
            func_00116CB0(L, r);
            return 1;
        }
    }
    return -1;
}
