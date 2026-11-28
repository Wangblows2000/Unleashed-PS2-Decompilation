#include "common.h"
struct W19B { u32 d[4]; };
struct W19M { u32 d; };
extern W19M D_00872CD0;
extern W19B D_0087C340;
extern W19M* D_00872CC8;
extern s8 D_00872CCC;
extern "C" void func_000E3AF0(W19M* m);
extern "C" void func_000E3860();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" void func_000E3B10(W19M* m, f32 a);
extern "C" void func_000E37F0(f32 a) {
    if (!D_00872CC8) {
        if (!D_00872CCC) {
            func_000E3AF0(&D_00872CD0);
            func_00539F80(&D_00872CD0, func_000E3860, &D_0087C340);
            D_00872CCC = 1;
        }
        D_00872CC8 = &D_00872CD0;
    }
    func_000E3B10(D_00872CC8, a);
}
