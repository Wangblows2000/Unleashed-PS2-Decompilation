#include "common.h"
struct M { int a; int b; int c; };
extern "C" char D_00874A00[];
extern "C" char D_00890BF8[];
extern "C" M* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_002C1FC0(int, int, int);
extern "C" void func_00370F80(char* self) {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, func_002C2570, D_00890BF8);
            D_00872C2C = 1;
        }
        D_00873264 = (M*)D_00874A00;
    }
    func_002C1FC0(D_00873264->c, 9, 0);
    *(int*)(self + 0x10000 - 0x5FC0) = 0;
}
