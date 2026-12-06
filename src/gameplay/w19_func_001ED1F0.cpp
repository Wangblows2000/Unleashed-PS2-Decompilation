#include "common.h"
struct W19B { u32 d[4]; };
struct W19M { u32 d[8]; };
extern W19M D_0087C7C0;
extern W19B D_00880290;
extern W19M* D_00872D88;
extern s8 D_00872D50;
extern "C" void CMessageManager_Construct(W19M* m);
extern "C" void CMessageManager_Destruct();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" void func_00109FD0(W19M* m, void* a);
extern "C" void func_001ED1F0(void* u, void* a) {
    if (!a) return;
    if (!D_00872D88) {
        if (!D_00872D50) {
            CMessageManager_Construct(&D_0087C7C0);
            func_00539F80(&D_0087C7C0, CMessageManager_Destruct, &D_00880290);
            D_00872D50 = 1;
        }
        D_00872D88 = &D_0087C7C0;
    }
    func_00109FD0(D_00872D88, a);
}
