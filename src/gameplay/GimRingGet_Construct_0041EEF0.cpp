#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
extern "C" u8 D_008587F0[];
extern "C" u8 D_00858820[];
extern S509 D_00877120;
extern W19B D_00892290;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct(void*, int);
extern "C" void func_0041F0A0(void*, int, int);
extern "C" void* GimRingGet_Construct(char* t, int a, int b) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00892290);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct(t, func_000E5540(D_00872CD8, 0x11));
    *(void**)(t + 0x1C) = D_008587F0;
    *(void**)(t + 0x48) = D_00858820;
    *(int*)(t + 0x170) = 0x40A00000;
    *(int*)(t + 0x174) = -1;
    func_0041F0A0(t, a, b);
    return t;
}
/* GimRingGet_Construct was func_0041EEF0 (address 0x0041EEF0); evidence: analysis/naming/names.csv */
