#include "common.h"
struct W19B { u32 d[4]; };
struct W19M { u32 d[8]; };
extern W19M D_00874C40;
extern W19B D_00874C20;
extern W19M* D_00872CC0;
extern s8 D_00872C34;
extern "C" void func_000E1670(W19M* m);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" void func_000E19B0(W19M* m); extern s32 D_00872C30;
extern "C" void func_000D0810() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(&D_00874C40);
            func_00539F80(&D_00874C40, func_000E16E0, &D_00874C20);
            D_00872C34 = 1;
        }
        D_00872CC0 = &D_00874C40;
    }
    func_000E19B0(D_00872CC0); D_00872C30 = D_00872C30 - 1;
}
