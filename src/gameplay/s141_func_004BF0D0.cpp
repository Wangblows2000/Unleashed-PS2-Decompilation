#include "common.h"
extern "C" void* D_00803288[3];
extern "C" void* D_008032A0[3];
extern "C" void* D_008032D0[3];
extern "C" char D_00803338[];
extern "C" s32 func_002173B0(void* p, void* a);
extern "C" s32 func_00217440(void* p, void* a, void* b);
extern "C" void func_002178B0(void* p, void* a);
extern "C" void func_005146C0(void* p, void* a, int b, void* c, f32 f);
extern "C" void func_00346C30(int a, int b);
extern "C" s32 func_004BF0D0(char* self) {
    if (*(u8*)(self + 0x180) == 0) return 0;
    void* s2 = D_00803288[0];
    void* s1;
    if (func_002173B0(self + 0x724, s2) == 0) {
        if (func_00217440(self + 0x724, s2, D_00803338) != 0) goto act;
    }
    s1 = D_008032A0[0];
    if (func_002173B0(self + 0x724, s1) != 0) goto next;
    if (func_00217440(self + 0x724, s1, D_00803338) == 0) goto next;
act:
    func_005146C0(self + 0x724, (void*)*(int*)(self + 0x73C), *(int*)(self + 0x174), D_008032A0[0], 1.5f);
    return 1;
next:
    if (func_00217440(self + 0x724, s1, D_00803338) != 0) {
        func_002178B0(self + 0x724, s2);
        func_002178B0(self + 0x724, s1);
        func_002178B0(self + 0x724, D_008032D0[0]);
        func_00346C30(*(volatile int*)(self + 0x73C), *(volatile int*)(self + 0x17C));
        *(int*)(self + 0x174) = -0x3E7;
        *(u8*)(self + 0x180) = 0;
        *(int*)(self + 0x168) = 0x1A;
        *(int*)(self + 0x170) = -1;
    }
    return 0;
}
