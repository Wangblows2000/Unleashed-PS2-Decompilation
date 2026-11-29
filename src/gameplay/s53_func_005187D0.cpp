#include "common.h"
extern "C" void func_005186D0(void*, void*, int);
extern "C" void func_00518750(void*, void*, int);
extern "C" void func_00518650(void*, void*, int);
extern "C" void func_005187D0(void* d, void* s, int x, int y, int z) {
    if (y || d != s) func_005186D0(d, s, y);
    if (z) func_00518750(d, d, z);
    if (x) func_00518650(d, d, x);
}
