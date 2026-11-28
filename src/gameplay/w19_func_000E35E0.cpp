#include "common.h"
struct W19B { u32 d[4]; };
struct W19M { u32 d[2]; s8 b8; u8 p[0x30]; }; struct W19T { u32 d[8]; };struct W19S { u32 p0; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); };
extern W19M D_00874500;
extern W19B D_0087C300;
extern W19M* D_00872C08;
extern s8 D_00872C04;
extern "C" void func_000D0230(W19M* m);
extern "C" void func_000D02D0();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern W19T D_0087C320; extern "C" void func_000E38B0(W19T* t, s32 f);
extern "C" s32 func_000E35E0(W19S* s) {
    s->v8();
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(&D_00874500);
            func_00539F80(&D_00874500, func_000D02D0, &D_0087C300);
            D_00872C04 = 1;
        }
        D_00872C08 = &D_00874500;
    }
    if (D_00872C08->b8 == 1) func_000E38B0(&D_0087C320, 1); else func_000E38B0(&D_0087C320, 0); return 1;
}
