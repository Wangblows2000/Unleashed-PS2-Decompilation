#include "common.h"
extern "C" void func_000E1670(void* p);
extern "C" void func_000E16E0();
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void* p, void* f, void* d);
extern "C" char* func_000E19A0(void* p);
extern "C" int func_000E1950(void* p, int a);
extern "C" void func_00454CF0(void* p);
extern "C" void func_002C4FC0(void* a, int b, int c, int d, int e, int f);
extern "C" void func_002C5C30(int a, int b, int c, int d);
extern "C" char D_00874C40[];
extern "C" char D_00897C70[];
extern "C" char D_00874A00[];
extern "C" char D_00897CA0[];
extern "C" void* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" void* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" void func_00453060(char* self) {
    int s0 = *(int*)(self + 0x174);
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_00897C70);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    u32 bits = *(u32*)(func_000E19A0(D_00872CC0) + 8);
    if (bits & 0x10) {
        s0--;
        if (s0 == 1) s0 = 0;
        if (s0 < 0) s0 = 3;
    } else if (bits & 0x20) {
        s0++;
        if (s0 == 1) s0 = 2;
        if (s0 >= 4) s0 = 0;
    }
    if (s0 == *(int*)(self + 0x174)) return;
    *(int*)(self + 0x174) = s0;
    func_00454CF0(self);
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_00897C70);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    if (func_000E1950(D_00872CC0, 0) & 7) {
        if (!D_00873264) {
            if (!D_00872C2C) {
                func_002C2510(D_00874A00);
                func_00539F80(D_00874A00, (void*)func_002C2570, D_00897CA0);
                D_00872C2C = 1;
            }
            D_00873264 = D_00874A00;
        }
        char* p = (char*)D_00873264;
        if (p) {
            if (*(u8*)p) {
                void* q = *(void**)(p + 4);
                if (q) func_002C4FC0(q, 0x904A9, 100, 0, 1, 1);
            }
        }
    } else {
        func_002C5C30(0x904A9, 0x10, 1, 0);
    }
}
