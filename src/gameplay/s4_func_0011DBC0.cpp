#include "common.h"
extern "C" int func_0011A5C0(void*, int);
extern "C" void func_00116D20(void*, int);
extern "C" int func_0011DBC0(void* a) {
    if (func_0011A5C0(a, -2) >= 0) { func_00116D20(a, 1); return 1; }
    func_00116D20(a, 0);
    return 1;
}
