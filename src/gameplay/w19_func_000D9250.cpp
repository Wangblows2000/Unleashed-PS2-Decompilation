#include "common.h"
struct W19B { u32 d[4]; };
struct W19M { u32 d[8]; };
extern W19M D_00874500;
extern W19B D_00878180;
extern W19M* D_00872C08;
extern s8 D_00872C04;
extern "C" void func_000D0230(W19M* m);
extern "C" void func_000D02D0();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" void func_000D0320(W19M* m, s32 i, s32 a);
extern "C" void func_000D9250(void* u, s32 a) {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(&D_00874500);
            func_00539F80(&D_00874500, func_000D02D0, &D_00878180);
            D_00872C04 = 1;
        }
        D_00872C08 = &D_00874500;
    }
    func_000D0320(D_00872C08, 0x1F, a);
}
