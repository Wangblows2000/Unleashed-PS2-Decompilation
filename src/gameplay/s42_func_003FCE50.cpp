#include "common.h"
extern "C" s32 func_00119AD0(void* a);
extern "C" void sq_getinteger(void* a, int k, s32* o);
struct S42F { char pad[0x10]; };
extern "C" f32 func_003FCE50(char* t, void* a) {
    s32 r = func_00119AD0(a);
    if (r == 2) {
        s32 v = 0;
        if (r >= 2) sq_getinteger(a, 2, &v);
        int j = (u16)v << 3;
        return *(f32*)(j + (int)t + 0x10);
    }
    return -1.0f;
}
