#include "common.h"
extern "C" char D_00874C40[];
extern "C" char D_008984E0[];
extern "C" void* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" void func_000E1670(void*);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" char* func_000E19A0(void*);
inline void* getS() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, func_000E16E0, D_008984E0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
extern "C" void func_004C1B60(void*);
extern "C" void func_004C1D70(void*);
extern "C" void func_004C1DB0(void* self) {
    u32 f = *(u32*)(func_000E19A0(getS()) + 8);
    if (f & 2) {
        func_004C1B60(self);
    } else if (f & 1) {
        func_004C1D70(self);
    }
}
