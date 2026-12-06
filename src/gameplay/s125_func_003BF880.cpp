#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
extern "C" u8 D_008566B0[];
extern "C" u8 D_008566E0[];
extern S509 D_00877120;
extern W19B D_00891040;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct(void*, int);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_0067ECC8(void*, int, int);
extern "C" void* ObjectGenerator_Construct(char* t, char* a) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00891040);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct(t, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_008566B0;
    *(void**)(t + 0x48) = D_008566E0;
    *(int*)(t + 0x170) = *(int*)a;
    func_001FA490(t + 0x180, a + 0x10);
    *(int*)(t + 0x1C0) = *(int*)(a + 0x50);
    *(f32*)(t + 0x1C4) = *(f32*)(a + 0x54);
    *(f32*)(t + 0x1C8) = *(f32*)(a + 0x58);
    *(int*)(t + 0x1CC) = 1;
    *(int*)(t + 0x250) = 0;
    *(f32*)(t + 0x294) = 0.5f;
    func_0067ECC8(t + 0x1D0, 0, 0x40);
    func_0067ECC8(t + 0x210, 0, 0x40);
    func_0067ECC8(t + 0x254, 0, 0x40);
    if (*(f32*)(t + 0x1C4) < 0.0f) {
        for (u32 i = 0; i < 16; i++) *(f32*)(t + 0x210 + i * 4) = 1.0f;
    }
    return t;
}
/* ObjectGenerator_Construct was func_003BF880 (address 0x003BF880); evidence: analysis/naming/names.csv */
