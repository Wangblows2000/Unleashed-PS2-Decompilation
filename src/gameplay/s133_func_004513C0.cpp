#include "common.h"
extern "C" char* D_00873264;
extern "C" char D_00872C2C;
extern "C" char D_00874A00[];
extern "C" char D_00897CA0[];
extern "C" void func_002C2510(char*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(char*, void*, char*);
extern "C" void func_002C07B0(int);
extern "C" void func_000E1FE0(int);
extern "C" void func_00222E30(void*, int);
extern "C" void CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(void*, int);
extern "C" void func_000FD0C0(void*, int);
extern "C" void func_0031B510(void*, int);
extern "C" void func_000D6BF0(void*);
extern "C" char* func_004513C0(char* t, s16 flag) {
    if (t) {
        *(u16*)(*(char**)(t + 0x164) + 4) |= 1;
        *(u16*)(*(char**)(t + 0x168) + 4) |= 1;
        if (D_00873264 == 0) {
            if (D_00872C2C == 0) {
                func_002C2510(D_00874A00);
                func_00539F80(D_00874A00, (void*)func_002C2570, D_00897CA0);
                D_00872C2C = 1;
            }
            D_00873264 = D_00874A00;
        }
        func_002C07B0(*(int*)(D_00873264 + 8));
        func_000E1FE0(0);
        func_00222E30(t + 0x154, -1);
        CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(t + 0x13C, -1);
        CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(t + 0x124, -1);
        CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(t + 0x10C, -1);
        func_000FD0C0(t + 0xE0, -1);
        func_000FD0C0(t + 0xB4, -1);
        func_000FD0C0(t + 0x88, -1);
        func_000FD0C0(t + 0x5C, -1);
        func_000FD0C0(t + 0x30, -1);
        func_000FD0C0(t + 0x4, -1);
        func_0031B510(t, -1);
        if (flag > 0) func_000D6BF0(t);
    }
    return t;
}
