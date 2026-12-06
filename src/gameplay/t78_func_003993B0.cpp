#include "common.h"
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void*, s32);
extern "C" void func_00539F80(void* obj, void* dtor, void* node);
extern "C" int func_000E5540(void* p, int a);
extern "C" void Gimmick_Construct2(void* self, void* src, int a);
extern "C" void NNModel_Construct(void* p);
extern "C" void NNTexList_Construct(void* p);
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_00890EE0[];
extern "C" u8 D_008561B0[];
extern "C" u8 D_008561E0[];
struct B30_003993B0 { int w[12]; };
extern "C" char* GimSonicRocketWall_Construct(char* self, B30_003993B0* src) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00890EE0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    Gimmick_Construct2(self, src, func_000E5540(D_00872CD8, 5));
    *(void**)(self + 0x1C) = D_008561B0;
    *(void**)(self + 0x48) = D_008561E0;
    *(u8*)(self + 0x170) = 0;
    *(B30_003993B0*)(self + 0x174) = *src;
    NNModel_Construct(self + 0x1A4);
    NNTexList_Construct(self + 0x1C4);
    *(int*)(self + 0x1DC) = 0;
    return self;
}
/* GimSonicRocketWall_Construct was func_003993B0 (address 0x003993B0); evidence: analysis/naming/names.csv */
