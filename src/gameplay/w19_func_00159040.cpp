#include "common.h"
extern "C" s32 func_00159680(void* buf, s32 size, s32 n, void* f);
extern "C" s8 func_00159040(void* f) {
    s8 c[4];
    s32 ok = func_00159680(c, 4, 1, f) > 0;
    if (ok) return c[0];
    return 0;
}
