#include "common.h"
extern "C" s32 func_00119AD0(void* a);
extern "C" void sq_getinteger(void* a, int k, s32* o);
extern "C" s32 func_0040E680(void* t, s32 v);
extern "C" s32 func_00410380(void* t, void* a) {
    s32 r = func_00119AD0(a);
    if (r == 2) {
        s32 v = 0;
        if (r >= 2) sq_getinteger(a, 2, &v);
        return (u8)func_0040E680(t, v);
    }
    return -1;
}
