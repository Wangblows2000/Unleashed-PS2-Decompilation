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
extern "C" void func_004C1690(void*);
extern "C" void func_004C1890(char* self) {
    s32 n = *(s32*)(self + 0xD4);
    u32 f = *(u32*)(func_000E19A0(getS()) + 8);
    if ((f & 0x40) || (f & 0x80)) {
        n = (n + 1) % 2;
    }
    if (n != *(s32*)(self + 0xD4)) {
        *(s32*)(self + 0xD4) = n;
        func_004C1690(self);
    }
}
