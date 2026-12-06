#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
extern "C" u8 D_00858330[];
extern "C" u8 D_00858360[];
extern S509 D_0087C7C0;
extern W19B D_00892260;
extern S509* D_00872D88;
extern s8 D_00872D50;
extern "C" void* GimTriggerPlane_Construct(void*, void*);
extern "C" void CMessageManager_Construct(S509*);
extern "C" void CMessageManager_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_00109F00(S509*, int, void*);
extern "C" void func_0041B450(void*, int, int, int, int);
extern "C" void func_000E5580(void*, int);
extern "C" void* GimTriggerPlaneChangeCamera_Construct(char* t, void* a1) {
    GimTriggerPlane_Construct(t, a1);
    *(void**)(t + 0x1C) = D_00858330;
    *(void**)(t + 0x48) = D_00858360;
    t[0x210] = 0;
    char* m = t;
    if (t) m = t + 0x20;
    if (!D_00872D88) {
        if (!D_00872D50) {
            CMessageManager_Construct(&D_0087C7C0);
            func_00539F80(&D_0087C7C0, CMessageManager_Destruct, &D_00892260);
            D_00872D50 = 1;
        }
        D_00872D88 = &D_0087C7C0;
    }
    func_00109F00(D_00872D88, 8, m);
    func_0041B450(t, 0x40, 0x80, 0xFF, 0xFF);
    func_000E5580(t, 5);
    return t;
}
/* GimTriggerPlaneChangeCamera_Construct was func_00419520 (address 0x00419520); evidence: analysis/naming/names.csv */
