#include "common.h"
extern "C" int func_00100740(const char*, const char*);
extern char D_007EB038[], D_007EBE18[], D_007EBE20[], D_007EB048[];
extern "C" void func_0036F620(int, const char* s, int* out) {
    if (func_00100740(s, D_007EB038) == 0) *out = 0;
    else if (func_00100740(s, D_007EBE18) == 0) *out = 1;
    else if (func_00100740(s, D_007EBE20) == 0) *out = 2;
    else if (func_00100740(s, D_007EB048) == 0) *out = 3;
}
