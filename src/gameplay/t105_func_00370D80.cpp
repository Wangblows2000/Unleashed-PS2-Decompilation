#include "common.h"
extern "C" s32 D_008733B8;
extern "C" s32 func_00119AD0(void* L);
extern "C" void sq_getinteger(void* L, s32 i, s32* v);
extern "C" void func_0036F910(void* self, s32 a, s32 b, s32 c, s32 d);
static inline s32 geti(void* L, s32 i, s32 n) {
    s32 v = 0;
    if (n >= i) sq_getinteger(L, i, &v);
    return v;
}
extern "C" s32 func_00370D80(void* self, void* L) {
    s32 n = func_00119AD0(L);
    D_008733B8 = 1;
    if (n == 1) {
        func_0036F910(self, 0x4A, 0x1D, 0x4A, 0x1D);
        return 0;
    } else if (n == 2) {
        func_0036F910(self, geti(L, 2, n), 0x1D, 0x4A, 0x1D);
        return 0;
    } else if (n == 3) {
        s32 a = geti(L, 2, n);
        s32 b = geti(L, 3, n);
        func_0036F910(self, a, b, 0x4A, 0x1D);
        return 0;
    } else if (n == 5) {
        s32 a = geti(L, 2, n);
        s32 b = geti(L, 3, n);
        s32 c = geti(L, 4, n);
        s32 d = geti(L, 5, n);
        func_0036F910(self, a, b, c, d);
        return 0;
    }
    D_008733B8 = 0;
    return -1;
}
