#include "common.h"
extern "C" s32 func_00100740(const char* a, const char* b);
extern "C" char D_007EB860[];
extern "C" char D_007EB868[];
extern "C" char D_007EB048[];
extern "C" char D_007EB870[];
extern "C" void func_003674D0(void* self, const char* s, s32* out) {
    if (func_00100740(s, D_007EB860) == 0) *out = 0;
    else if (func_00100740(s, D_007EB868) == 0) *out = 1;
    else if (func_00100740(s, D_007EB048) == 0) *out = 2;
    else if (func_00100740(s, D_007EB870) == 0) *out = 3;
    else *out = 0;
}
