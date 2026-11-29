#include "common.h"
extern "C" s32 func_00100740(const char* a, const char* b);
extern "C" char D_007EBD78[];
extern "C" char D_007EBD80[];
extern "C" char D_007EBD88[];
extern "C" char D_007EBD90[];
extern "C" void func_0036E8F0(void* self, const char* s, s32* out) {
    if (func_00100740(s, D_007EBD78) == 0) *out = 0;
    else if (func_00100740(s, D_007EBD80) == 0) *out = 1;
    else if (func_00100740(s, D_007EBD88) == 0) *out = 2;
    else if (func_00100740(s, D_007EBD90) == 0) *out = 3;
    else *out = 0;
}
