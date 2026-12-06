#include "common.h"
extern "C" u8 D_00865D10[];
extern "C" u8 D_00865D40[];
extern "C" u8 D_008621F8[];
extern "C" u8 D_007C2DE0[];
extern "C" s32 D_00872994;
extern "C" void* D_00872D88;
extern "C" s8 D_00873F8C;
extern "C" u8 D_00948130[];
extern "C" u8 D_00948BE0[];
extern "C" void TObject_Construct(void* self, void* h);
extern "C" void CMessageActor_Construct(void* p);
extern "C" void func_001FA490(void* out, const void* in);
extern "C" void func_001F94C0(void* p);
extern "C" void CMessageManager_Construct(void* p);
extern "C" void CMessageManager_Destruct(void* p, s32 f);
extern "C" void func_00539F80(void* o, void* d, void* m);
extern "C" void func_00109F00(void* reg, s32 a, void* p);
extern "C" void* func_0067ECC8(void* d, s32 c, u32 n);
static inline void* Reg() {
    if (!D_00872D88) {
        if (!D_00873F8C) {
            CMessageManager_Construct(D_00948130);
            func_00539F80(D_00948130, (void*)CMessageManager_Destruct, D_00948BE0);
            D_00873F8C = 1;
        }
        D_00872D88 = D_00948130;
    }
    return D_00872D88;
}
extern "C" u8* CVector_Construct5_ENM_DAY(u8* self, void* h) {
    TObject_Construct(self, h);
    CMessageActor_Construct(self + 0x20);
    *(void**)(self + 0x1C) = D_00865D10;
    *(void**)(self + 0x48) = D_00865D40;
    *(s32*)(self + 0x4C) = 0;
    *(s32*)(self + 0x50) = 0;
    func_001FA490(self + 0x70, D_007C2DE0);
    *(void**)(self + 0xBC) = D_008621F8;
    func_001F94C0(self + 0xB0);
    *(s32*)(self + 0xD0) = 0;
    *(s32*)(self + 0xD4) = 0;
    *(s32*)(self + 0xD8) = 0;
    *(s32*)(self + 0xDC) = 0;
    *(s32*)(self + 0xE0) = 0;
    u8* b = self;
    *(s32*)self = D_00872994;
    if (self) b = self + 0x20;
    func_00109F00(Reg(), 1, b);
    func_0067ECC8(self + 0x54, -1, 0x14);
    return self;
}
