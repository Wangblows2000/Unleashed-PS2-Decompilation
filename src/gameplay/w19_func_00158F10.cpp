#include "common.h"
extern "C" s32 func_00159680(void* buf, s32 size, s32 n, void* f);
extern "C" s8 func_00158F10(void* f) {
    s8 c;
    s32 ok = func_00159680(&c, 1, 1, f) > 0;
    if (ok) return c;
    return 0;
}
