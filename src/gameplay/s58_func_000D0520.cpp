#include "common.h"
struct B1 { u32 d[4]; };
struct S1 { u32 d[2]; void* f8; u32 e[5]; };
extern S1 D_00874A00;
extern B1 D_008749F0;
extern S1* D_00873264;
extern s8 D_00872C2C;
extern s8 D_00872C14;
extern s16 D_00872C1C;
extern s8 D_00872C20;
extern s16 D_00872C24;
extern s8 D_00872C28;
extern "C" void func_002C2510(S1*);
extern "C" void func_002C2570();
extern "C" void func_002C1300(void*);
extern "C" void func_002C1FC0(void*, int, int);
extern "C" void func_00539F80(S1* m, void (*d)(), B1* b);
inline S1* getS() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(&D_00874A00);
            func_00539F80(&D_00874A00, func_002C2570, &D_008749F0);
            D_00872C2C = 1;
        }
        D_00873264 = &D_00874A00;
    }
    return D_00873264;
}
extern "C" void func_000D0520() {
    if (D_00872C14) D_00872C14 = 0;
    if (D_00872C1C) D_00872C1C = 0;
    if (D_00872C20) D_00872C20 = 0;
    if (D_00872C24) D_00872C24 = 0;
    if (!D_00872C28) D_00872C28 = 1;
    if (getS()->f8) {
        func_002C1300(getS()->f8);
        func_002C1FC0(getS()->f8, 9, 0);
    }
}
