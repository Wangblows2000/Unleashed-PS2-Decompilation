#include "common.h"
struct W19B { u32 d[4]; };
struct W19M { u32 d[8]; };
extern W19M D_0087C640;
extern W19B D_008802B0;
extern W19M* D_00872F54;
extern s8 D_00872CF4;
extern "C" void func_000EDCC0();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" void func_001F0D50(W19M* m); extern "C" void CVector_Destruct31(void* p, s32 f); static inline void W19Del(void* p) { if (p) CVector_Destruct31(p, 1); }
extern "C" void func_001ECED0(u8* s) {
    if (!*(void**)(s + 0x170)) return;
    { void* p = *(void**)(s + 0x170); if (p) { CVector_Destruct31(p, 1); *(void**)(s + 0x170) = 0; } }
    if (!D_00872F54) {
        if (!D_00872CF4) {
            func_00539F80(&D_0087C640, func_000EDCC0, &D_008802B0);
            D_00872CF4 = 1;
        }
        D_00872F54 = &D_0087C640;
    }
    func_001F0D50(D_00872F54);
}
