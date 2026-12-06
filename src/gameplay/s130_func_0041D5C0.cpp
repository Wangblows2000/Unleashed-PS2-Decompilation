#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
extern "C" u8 D_00858980[];
extern "C" u8 D_008589B0[];
extern S509 D_00877120;
extern W19B D_00892290;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern void* D_00873668;
extern int D_0087366C;
extern "C" void TMainTask_Construct(S509*);
extern "C" void func_000E4CE0();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void func_00108840(void*, int);
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void* func_0041C0B0(void*);
extern "C" void func_00265B20(void*, int, int, int);
extern "C" void func_001F9D70(void*, int);
extern "C" void* func_0041D5C0(char* t, int a, int b) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, func_000E4CE0, &D_00892290);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    func_00108840(t, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_00858980;
    *(void**)(t + 0x48) = D_008589B0;
    *(char*)(t + 0x170) = 0;
    *(int*)(t + 0x1A4) = 0x3F800000;
    *(int*)(t + 0x1A8) = 0;
    D_0087366C++;
    if (!D_00873668) {
        void* m = func_000D6BD0(0xFFB0);
        if (m) m = func_0041C0B0(m);
        D_00873668 = m;
    }
    func_00265B20(t + 0x174, 0x30, 0x10000001, a);
    *(int*)(t + 0x1A0) = b;
    func_001F9D70(t + 0xC0, a);
    return t;
}
