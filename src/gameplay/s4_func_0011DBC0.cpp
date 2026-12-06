#include "common.h"
extern "C" int sq_rawget(void*, int);
extern "C" void func_00116D20(void*, int);
extern "C" int func_0011DBC0(void* a) {
    if (sq_rawget(a, -2) >= 0) { func_00116D20(a, 1); return 1; }
    func_00116D20(a, 0);
    return 1;
}
