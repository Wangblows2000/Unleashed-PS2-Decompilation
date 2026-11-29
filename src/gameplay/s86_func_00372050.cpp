#include "common.h"
extern "C" int func_00100740(const char*, const char*);
extern char D_007EB828[], D_007EB820[], D_007EBE68[], D_007EBE70[], D_007EBE78[];
extern "C" void func_00372050(int, const char* s, int* out, int* in) {
    if (func_00100740(s, D_007EB828) == 0) *out = in[0];
    else if (func_00100740(s, D_007EB820) == 0) *out = in[1];
    else if (func_00100740(s, D_007EBE68) == 0) *out = in[2];
    else if (func_00100740(s, D_007EBE70) == 0) *out = in[3];
    else if (func_00100740(s, D_007EBE78) == 0) *out = in[4];
    else *out = 0;
}
