#include "common.h"
extern "C" u8* func_00420340();
extern "C" s32 func_00119AD0(void* L);
extern "C" void func_00119170(void* L, s32 idx, s32* out);
extern "C" s32 D_00760518[];
extern "C" s32 D_0076051C[];
static inline u8 get(s32 x) {
    if (!(x >= D_00760518[0] && x <= D_0076051C[0])) return 1;
    u8* p = func_00420340() + x;
    return p[0x365D];
}
extern "C" s32 func_0036CC80(void* a, void* L) {
    s32 n = func_00119AD0(L);
    if (n == 2) {
        s32 x = 0;
        if (n >= 2) func_00119170(L, 2, &x);
        return get(x);
    }
    return -1;
}
