#include "common.h"
struct W19B { u32 d[4]; };
struct W19M { u32 d[8]; }; struct W19A { u32 a[8]; }; struct W19Sub { u32 d[4]; }; struct W19S : W19A, W19Sub { u8 q[0x120-0x30]; s32 f120; s32 f124; };
extern W19M D_0087C7C0;
extern W19B D_0087FD70;
extern W19M* D_00872D88;
extern s8 D_00872D50;
extern "C" void CMessageManager_Construct(W19M* m);
extern "C" void CMessageManager_Destruct();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" void func_00109ED0(W19M* m, W19Sub* s);
extern "C" void func_0016AA70(W19S* s, void* u, s32 a2, s32 a3) {
    W19Sub* sub = s;
    if (!D_00872D88) {
        if (!D_00872D50) {
            CMessageManager_Construct(&D_0087C7C0);
            func_00539F80(&D_0087C7C0, CMessageManager_Destruct, &D_0087FD70);
            D_00872D50 = 1;
        }
        D_00872D88 = &D_0087C7C0;
    }
    func_00109ED0(D_00872D88, sub); s->f120 = a2; s->f124 = a3;
}
