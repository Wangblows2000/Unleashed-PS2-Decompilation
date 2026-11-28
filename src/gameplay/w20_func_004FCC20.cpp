// check, call chain with global arg
// Names unknown.
#include "common.h"
extern "C" int func_004F73E0(void* o);
extern "C" void* D_00873380;
extern "C" void* func_0034E1B0(void* g);
extern "C" void func_0034DCD0(void* p);
extern "C" void func_004FDC90(void* o, int a, int b);
extern "C" void func_004FDCE0(void* o);
extern "C" int func_004FCC20(void* o) {
    if (!func_004F73E0(o)) return -100;
    func_0034DCD0(func_0034E1B0(D_00873380));
    func_004FDC90(o, 6, 3);
    func_004FDCE0(o);
    return 0;
}
