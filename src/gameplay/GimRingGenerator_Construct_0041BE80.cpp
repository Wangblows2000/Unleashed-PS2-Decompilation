#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct B64 { u32 d[16]; };
extern "C" u8 D_00858780[];
extern "C" u8 D_008587B0[];
extern S509 D_00877120;
extern W19B D_00892280;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct(void*, int);
extern "C" void* GimRingGenerator_Construct(char* t, B64* src) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00892280);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct(t, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_00858780;
    *(void**)(t + 0x48) = D_008587B0;
    *(B64*)(t + 0x170) = *src;
    return t;
}
/* GimRingGenerator_Construct was func_0041BE80 (address 0x0041BE80); evidence: analysis/naming/names.csv */
