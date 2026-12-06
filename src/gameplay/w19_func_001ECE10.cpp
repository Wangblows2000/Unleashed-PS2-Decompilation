#include "common.h"
struct W19B { u32 d[4]; };
struct W19M { u32 d[8]; }; struct CC_CVector_12 { u32 d[8]; CC_CVector_12(s32 a, s32 b); };
extern W19M D_0087C640;
extern W19B D_008802B0;
extern W19M* D_00872F54;
extern s8 D_00872CF4;
extern "C" void func_000EDCC0();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" void func_001ECED0(u8* s); extern "C" void func_001F0C60(W19M* m, s32 a);
extern "C" void func_001ECE10(u8* s, s32 a, s32 b) {
    func_001ECED0(s);
    if (!D_00872F54) {
        if (!D_00872CF4) {
            func_00539F80(&D_0087C640, func_000EDCC0, &D_008802B0);
            D_00872CF4 = 1;
        }
        D_00872F54 = &D_0087C640;
    }
    func_001F0C60(D_00872F54, a); *(CC_CVector_12**)(s + 0x170) = new CC_CVector_12(0, b);
}
