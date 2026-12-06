#include "common.h"
extern "C" char D_00854870[];
extern "C" char D_008548C0[];
extern "C" char D_0087C7C0[];
extern "C" char D_00886A30[];
extern "C" void* D_00872D88;
extern "C" s8 D_00872D50;
extern "C" void func_003206F0(void* a);
extern "C" void CMessageActor_Construct(void* a);
extern "C" void CMessageManager_Construct(void* a);
extern "C" void CMessageManager_Destruct(void* a);
extern "C" void func_00539F80(void* a, void* b, void* c);
extern "C" void func_00109ED0(void* a, void* b);
extern "C" char* MAdventure_Construct(char* self) {
    func_003206F0(self);
    CMessageActor_Construct(self + 0xC);
    char* b;
    *(void**)self = D_00854870;
    *(void**)(self + 0x34) = D_008548C0;
    b = self;
    *(int*)(self + 0x38) = 0;
    *(int*)(self + 0x3C) = 0;
    if (self) b = self + 0xC;
    if (!D_00872D88) {
        if (!D_00872D50) {
            CMessageManager_Construct(D_0087C7C0);
            func_00539F80(D_0087C7C0, (void*)CMessageManager_Destruct, D_00886A30);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    func_00109ED0(D_00872D88, b);
    return self;
}
/* MAdventure_Construct was func_0033E530 (address 0x0033E530); evidence: analysis/naming/names.csv */
