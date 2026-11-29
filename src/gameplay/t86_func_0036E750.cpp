#include "common.h"
extern "C" char D_007EBBB8[]; extern "C" char D_007EBBC0[]; extern "C" char D_007EBBC8[]; extern "C" char D_007EBBD0[];
extern "C" char D_007EBBD8[]; extern "C" char D_007EBBE0[]; extern "C" char D_007EBBE8[]; extern "C" char D_007EBBF0[];
extern "C" int func_00100740(const char*, const char*);
extern "C" void func_0036E750(void* self, const char* s, int* out) {
    if (func_00100740(s, D_007EBBB8) == 0) *out = 0;
    else if (func_00100740(s, D_007EBBC0) == 0) *out = 1;
    else if (func_00100740(s, D_007EBBC8) == 0) *out = 2;
    else if (func_00100740(s, D_007EBBD0) == 0) *out = 3;
    else if (func_00100740(s, D_007EBBD8) == 0) *out = 4;
    else if (func_00100740(s, D_007EBBE0) == 0) *out = 5;
    else if (func_00100740(s, D_007EBBE8) == 0) *out = 6;
    else if (func_00100740(s, D_007EBBF0) == 0) *out = 7;
    else *out = 0;
}
