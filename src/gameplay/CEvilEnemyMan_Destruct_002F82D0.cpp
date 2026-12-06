#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
extern "C" u8 D_00853D30[];
extern "C" u8 D_00853D60[];
extern "C" u8 D_0084A2C0[];
extern S509 D_0087C7C0;
extern W19B D_00885E80;
extern S509* D_00872D88;
extern s8 D_00872D50;
extern "C" s32 D_008732CC;
extern "C" s8 D_008732C8;
extern "C" s32 D_008732D0;
extern "C" char D_00885E70[];
extern "C" void func_000FAF80(void*);
extern "C" void CMessageManager_Construct(S509*);
extern "C" void CMessageManager_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_00109FD0(S509*, void*);
extern "C" void DisplayerBase_Destruct(void*, s32);
extern "C" void func_002FB0B0(void*, s32);
extern "C" void CVector_Destruct();
extern "C" void CVector_Destruct58();
extern "C" void func_005396D0(void* p, void (*d)(), u32 sz, u32 n);
extern "C" void CNutsBattleField_Destruct(void*, s32);
extern "C" void func_00363C70(void*, s32);
extern "C" void CMessageActor_Destruct(void*, s32);
extern "C" void TObject_Destruct(void*, s32);
extern "C" void func_000D6BF0(void*);
extern "C" char* CEvilEnemyMan_Destruct(char* t, s16 flag) {
    if (t) {
        *(void**)(t + 0x1C) = D_00853D30;
        *(void**)(t + 0x48) = D_00853D60;
        if (*(u8*)(t + 0x4C)) {
            if (D_008732CC > 0) {
                if (--D_008732CC == 0) {
                    func_000FAF80(D_00885E70);
                    D_008732C8 = 0;
                }
                *(u8*)(t + 0x4C) = 0;
            }
        }
        char* m = t;
        if (t) m += 0x20;
        if (!D_00872D88) {
            if (!D_00872D50) {
                CMessageManager_Construct(&D_0087C7C0);
                func_00539F80(&D_0087C7C0, CMessageManager_Destruct, &D_00885E80);
                D_00872D50 = 1;
            }
            D_00872D88 = &D_0087C7C0;
        }
        func_00109FD0(D_00872D88, m);
        D_008732D0 = 0;
        DisplayerBase_Destruct(t + 0x139C, -1);
        func_002FB0B0(t + 0x1270, -1);
        if (t + 0xA60) func_005396D0(t + 0xA70, CVector_Destruct, 0x10, 0x80);
        CNutsBattleField_Destruct(t + 0xA00, -1);
        func_00363C70(t + 0x9C0, -1);
        func_005396D0(t + 0x60, CVector_Destruct58, 0x250, 4);
        if (t + 0x50) *(void**)(t + 0x5C) = D_0084A2C0;
        CMessageActor_Destruct(t + 0x20, 0);
        TObject_Destruct(t, 0);
        if (flag > 0) func_000D6BF0(t);
    }
    return t;
}
/* CEvilEnemyMan_Destruct was func_002F82D0 (address 0x002F82D0); evidence: analysis/naming/names.csv */
