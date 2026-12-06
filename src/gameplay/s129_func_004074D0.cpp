#include "common.h"
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct();
extern "C" int func_000E5540(void*, int);
extern "C" void TObject_Construct(void*, int);
extern "C" void DisplayerBase_Construct2(void*);
extern "C" void CVector_Construct77(void*);
extern "C" void BasicString_AssignCStr(void*, void*);
extern "C" void func_001F94C0(void*);
extern "C" void func_00407600(void*);
extern "C" char D_00877120[]; extern "C" char D_00891FE0[]; extern "C" char D_007F6AE0[];
extern "C" u8 D_00857D10[]; extern "C" u8 D_0084A2C0[];
extern "C" void* D_00872CD8; extern "C" s8 D_00872C48;
static inline int getv() {
    if (!D_00872CD8) {
        if (!D_00872C48) { TMainTask_Construct(D_00877120); func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00891FE0); D_00872C48 = 1; }
        D_00872CD8 = D_00877120;
    }
    return func_000E5540(D_00872CD8, 0x11);
}
extern "C" void* TNPCModel_Construct(char* self) {
    char* s0;
    TObject_Construct(self, getv());
    *(void**)(self + 0x1C) = D_00857D10;
    DisplayerBase_Construct2(self + 0x20);
    CVector_Construct77(self + 0x50);
    s0 = self + 0x230;
    char* b = s0 + 0x18;
    for (u32 i = 0; i < 3; i++) *(s32*)(b + i * 4) = 0;
    *(s32*)s0 = 0;
    *(s32*)(s0 + 4) = 0;
    *(s32*)(s0 + 8) = 0;
    *(s32*)(s0 + 0xC) = 0;
    *(s32*)(s0 + 0x10) = -1;
    *(s32*)(s0 + 0x14) = 0;
    BasicString_AssignCStr(s0 + 0x18, D_007F6AE0);
    *(u8*)(s0 + 0x24) = 0;
    *(f32*)(self + 0x260) = 1.0f;
    *(s32*)(self + 0x264) = 0;
    *(void**)(self + 0x27C) = D_0084A2C0;
    func_001F94C0(self + 0x270);
    func_00407600(self);
    return self;
}
/* TNPCModel_Construct was func_004074D0 (address 0x004074D0); evidence: analysis/naming/names.csv */
