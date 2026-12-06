#include "common.h"
extern "C" s32 func_00119AD0(void* a);
extern "C" void sq_getinteger(void* a, int k, s32* o);
extern "C" s32 func_00410110(u16* t, void* a) {
    s32 r = func_00119AD0(a);
    if (r == 2) {
        s32 v = 0;
        if (r >= 2) sq_getinteger(a, 2, &v);
        *t = v;
        return 0;
    }
    if (r == 1) {
        *t = 1;
        return 0;
    }
    return -1;
}
