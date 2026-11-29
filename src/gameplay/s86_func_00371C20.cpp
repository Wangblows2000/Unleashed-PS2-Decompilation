#include "common.h"
extern "C" int func_00119AD0(int);
extern "C" void func_002C2510(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002C1FC0(int, int, int);
extern "C" void func_002C2570();
struct G { int a, b, c; };
extern char D_00874A00[];
extern char D_00890BF8[];
extern char D_00875000[];
extern G* D_00873264;
extern char D_00872C2C;
extern "C" int func_00371C20(char* p, int x) {
    if (func_00119AD0(x) == 1) {
    if (D_00873264 == 0) {
        if (D_00872C2C == 0) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00890BF8);
            D_00872C2C = 1;
        }
        D_00873264 = (G*)D_00874A00;
    }
    func_002C1FC0(*(int*)((char*)D_00873264 + 8), 9, 0);
    *(int*)(p + 0x10000 - 0x5FC0) = 0;
    return 0;
    }
    return -1;
}
