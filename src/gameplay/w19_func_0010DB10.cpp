#include "common.h"
struct W19B { u32 d[4]; };
struct W19M { u32 d[8]; }; struct W19O { u32 p0[0xC4/4]; s32 fC4; };
extern W19M D_00874500;
extern W19B D_0087F898;
extern W19M* D_00872C08;
extern s8 D_00872C04;
extern "C" void func_000D0230(W19M* m);
extern "C" void func_000D02D0();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" void func_000D0320(W19M* m, s32 i, s32 a); extern "C" void* func_00364F90(); extern "C" void func_003695B0(void* p); extern "C" void func_0036CC00(void* p, s32 a);
extern "C" s32 func_0010DB10(W19O* o, s32 a) {
    func_0036CC00(func_00364F90(), a);
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(&D_00874500);
            func_00539F80(&D_00874500, func_000D02D0, &D_0087F898);
            D_00872C04 = 1;
        }
        D_00872C08 = &D_00874500;
    }
    func_000D0320(D_00872C08, 0x1F, 0xD); return o->fC4 = 1;
}
