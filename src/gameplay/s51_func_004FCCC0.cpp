#include "common.h"
extern "C" int func_004F73E0();
extern "C" int func_0034E240(int, int);
extern "C" void func_0034DD10(int, u8);
extern "C" void func_004FDC90(void*, int, int);
extern "C" void func_004FDCE0(void*);
extern int D_00873380;
extern "C" int func_004FCCC0(void* s, int i) {
    if (i < 0 || i >= 6) return -20;
    if (!func_004F73E0()) return -100;
    func_0034DD10(func_0034E240(D_00873380, i), i);
    func_004FDC90(s, i, 3);
    func_004FDCE0(s);
    return 0;
}
