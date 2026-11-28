#include "common.h"
typedef void (*F)(void*, char*, int, int, int, int);
extern "C" F func_0011C840();
extern char D_007AC8C0[];
extern "C" void func_00157C60(void* a0, int a1, int a2, int a3, int t0) {
    F f = func_0011C840();
    if (f) f(a0, D_007AC8C0, a2, a3, t0, a1);
}
