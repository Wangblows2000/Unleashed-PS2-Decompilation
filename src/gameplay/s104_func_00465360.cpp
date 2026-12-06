#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Cp { u32 d[12]; };
extern "C" u8 D_00859ED0[];
extern "C" u8 D_00859F00[];
extern S509 D_00877120;
extern W19B D_00897E40;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void func_000E4CE0();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void func_00108940(void*, int, int);
extern "C" void func_003D7AB0(void*);
extern "C" void func_000DA100(void*);
extern "C" void* func_00465360(char* t, char* s) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, func_000E4CE0, &D_00897E40);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    func_00108940(t, (int)s, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_00859ED0;
    *(void**)(t + 0x48) = D_00859F00;
    *(char*)(t + 0x170) = 0;
    *(Cp*)(t + 0x174) = *(Cp*)s;
    func_003D7AB0(t + 0x1A4);
    func_000DA100(t + 0x1C4);
    return t;
}
