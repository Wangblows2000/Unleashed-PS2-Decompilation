#include "common.h"
extern "C" int func_004F73E0(void* s);
extern "C" void func_004FDC90(void* s, int a, int b);
extern "C" void func_004FDCE0(void* s);
extern "C" int func_004FD090(void* s, int a) {
    if (!func_004F73E0(s)) return -100;
    func_004FDC90(s, a, 5);
    func_004FDCE0(s);
    return 0;
}
