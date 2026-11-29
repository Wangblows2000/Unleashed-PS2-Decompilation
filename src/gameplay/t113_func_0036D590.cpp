#include "common.h"
extern "C" char D_007EBBB8[], D_007EBBC0[], D_007EBBC8[], D_007EBBD0[], D_007EBBD8[], D_007EBBE0[], D_007EBBE8[], D_007EBBF0[], D_007EBC00[], D_007EBC08[], D_007EBC18[], D_007EBC28[], D_007EBC38[], D_007EBC48[], D_007EBC50[];
extern "C" s32 func_00100740(const char* a, const char* b);
extern "C" void func_0036D590(void* self, const char* s, s32* out) {
    if (func_00100740(s, D_007EBBB8) == 0) *out = 0;
    else if (func_00100740(s, D_007EBBC0) == 0) *out = 1;
    else if (func_00100740(s, D_007EBBC8) == 0) *out = 2;
    else if (func_00100740(s, D_007EBBD0) == 0) *out = 3;
    else if (func_00100740(s, D_007EBBD8) == 0) *out = 4;
    else if (func_00100740(s, D_007EBBE0) == 0) *out = 5;
    else if (func_00100740(s, D_007EBBE8) == 0) *out = 6;
    else if (func_00100740(s, D_007EBBF0) == 0) *out = 7;
    else if (func_00100740(s, D_007EBC00) == 0) *out = 8;
    else if (func_00100740(s, D_007EBC08) == 0) *out = 9;
    else if (func_00100740(s, D_007EBC18) == 0) *out = 10;
    else if (func_00100740(s, D_007EBC28) == 0) *out = 11;
    else if (func_00100740(s, D_007EBC38) == 0) *out = 12;
    else if (func_00100740(s, D_007EBC48) == 0) *out = 13;
    else if (func_00100740(s, D_007EBC50) == 0) *out = 0x10;
    else *out = 8;
}
