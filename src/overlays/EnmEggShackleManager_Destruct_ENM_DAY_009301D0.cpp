#include "common.h"
extern "C" u8 D_00865D10[];
extern "C" u8 D_00865D40[];
extern "C" u8 D_008621F8[];
extern "C" void* D_008740F8;
extern "C" void* D_00872D88;
extern "C" s8 D_00873F8C;
extern "C" u8 D_00948130[];
extern "C" u8 D_00948BE0[];
extern "C" void CMessageManager_Construct(void* p);
extern "C" void CMessageManager_Destruct(void* p, s32 f);
extern "C" void func_00539F80(void* o, void* d, void* m);
extern "C" void func_00109FD0(void* reg, void* p);
extern "C" void CMessageActor_Destruct(void* p, s32 f);
extern "C" void TObject_Destruct(void* p, s32 f);
extern "C" void func_000D6BF0(void* p);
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
extern "C" u8* EnmEggShackleManager_Destruct_ENM_DAY(u8* self, s16 flag) {
    if (self) {
        *(void**)(self + 0x1C) = D_00865D10;
        *(void**)(self + 0x48) = D_00865D40;
        u8* b = self;
        if (self) b += 0x20;
        func_00109FD0(Reg(), b);
        D_008740F8 = 0;
        if (self + 0xB0) *(void**)(self + 0xBC) = D_008621F8;
        CMessageActor_Destruct(self + 0x20, 0);
        TObject_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
