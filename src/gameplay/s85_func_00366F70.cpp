#include "common.h"
extern "C" s32 func_00100740(const char* a, const char* b);
extern "C" char D_007EB820[];
extern "C" char D_007EB828[];
extern "C" char D_007EB830[];
extern "C" char D_007EB838[];
extern "C" void func_00366F70(void* self, const char* s, s32* out) {
    if (func_00100740(s, D_007EB820) == 0) *out = 0;
    else if (func_00100740(s, D_007EB828) == 0) *out = 1;
    else if (func_00100740(s, D_007EB830) == 0) *out = 2;
    else if (func_00100740(s, D_007EB838) == 0) *out = 3;
    else *out = 0;
}
