#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
extern S509 D_00874A00;
extern W19B D_00886A20;
extern S509* D_00873264;
extern s8 D_00872C2C;
extern "C" void func_002C2510(S509*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_00505020(void*, int);
struct R { char pad[0x14]; int f14; int f18; };
extern "C" R* func_000FDA10(int, int);
extern "C" void func_002C4C60(void*, int, int);
static inline S509* inst() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(&D_00874A00);
            func_00539F80(&D_00874A00, func_002C2570, &D_00886A20);
            D_00872C2C = 1;
        }
        D_00873264 = &D_00874A00;
    }
    return D_00873264;
}
extern "C" void func_0033DB60(int a, int b) {
    func_00505020(*(void**)((char*)inst() + 0xC), 3);
    if (func_000FDA10(b, 0)->f18 >= 0x20) {
        int v = func_000FDA10(b, 0)->f14;
        func_002C4C60(*(void**)((char*)inst() + 4), 1, v);
    }
}
