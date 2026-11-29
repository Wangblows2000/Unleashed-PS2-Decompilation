#include "common.h"
extern "C" char D_00874C40[];
extern "C" char D_00898480[];
extern "C" char* D_00872CC0;
extern "C" char D_00872C34;
extern "C" char D_00874A00[];
extern "C" char D_00898470[];
extern "C" char* D_00873264;
extern "C" char D_00872C2C;
extern "C" s16 D_00873900;
extern "C" s16 D_00873904;
extern "C" int D_00767090[];
extern "C" void func_000E1670(void* p);
extern "C" void func_000E16E0();
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" char* func_000E19A0(void* p);
extern "C" int func_002C1900(void* p);
extern "C" void func_002C1850(void* p);
extern "C" void func_002C0E30(void* p, int a);
extern "C" void func_002C1FC0(void* p, int a, int b);
static inline char* inst() {
    if (D_00872CC0 == 0) {
        if (D_00872C34 == 0) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, func_000E16E0, D_00898480);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
static inline char* inst2() {
    if (D_00873264 == 0) {
        if (D_00872C2C == 0) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, func_002C2570, D_00898470);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return D_00873264;
}
extern "C" void func_004BDE40() {
    if (*(u32*)(func_000E19A0(inst()) + 8) & 1) {
        if (!func_002C1900(*(void**)(inst2() + 8)) || D_00873900 == 1) {
            func_002C1850(*(void**)(inst2() + 8));
            func_002C0E30(*(void**)(inst2() + 8), D_00767090[D_00873904]);
            D_00873900 = 0;
        } else {
            func_002C1FC0(*(void**)(inst2() + 8), 9, 0);
            D_00873900 = 1;
        }
    }
}
