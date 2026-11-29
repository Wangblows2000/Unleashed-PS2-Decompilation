#include "common.h"
extern "C" char D_007EBD98[];
extern "C" char D_007EBDA0[];
extern "C" char D_007EBDA8[];
extern "C" char D_007EBDB0[];
extern "C" char D_007EBDC0[];
extern "C" char D_007EBDC8[];
extern "C" char D_007EBDD0[];
extern "C" char D_007EBDD8[];
extern "C" char D_007EBDE8[];
extern "C" char D_007EBDF8[];
extern "C" char D_007EBE08[];
extern "C" s32 func_00100740(const char*, const char*);
extern "C" void func_0036F170(void* t, const char* n, s32* out) {
    if (!func_00100740(n, D_007EBD98)) {
        *out = 0;
    } else if (!func_00100740(n, D_007EBDA0)) {
        *out = 1;
    } else if (!func_00100740(n, D_007EBDA8)) {
        *out = 2;
    } else if (!func_00100740(n, D_007EBDB0)) {
        *out = 3;
    } else if (!func_00100740(n, D_007EBDC0)) {
        *out = 4;
    } else if (!func_00100740(n, D_007EBDC8)) {
        *out = 5;
    } else if (!func_00100740(n, D_007EBDD0)) {
        *out = 6;
    } else if (!func_00100740(n, D_007EBDD8)) {
        *out = 7;
    } else if (!func_00100740(n, D_007EBDE8)) {
        *out = 8;
    } else if (!func_00100740(n, D_007EBDF8)) {
        *out = 9;
    } else if (!func_00100740(n, D_007EBE08)) {
        *out = 10;
    } else {
        *out = 0;
    }
}
