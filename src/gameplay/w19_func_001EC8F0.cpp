#include "common.h"
struct W19B { u32 d[4]; };
struct W19M { u32 d[8]; };
extern W19M D_00874C40;
extern W19B D_008802A0;
extern W19M* D_00872CC0;
extern s8 D_00872C34;
extern "C" void func_000E1670(W19M* m);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" void func_000E1A70(W19M* m, f32 a); extern "C" void func_001ECAE0(void* o, f32 a);
extern "C" void func_001EC8F0(void* o, f32 a) {
    
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(&D_00874C40);
            func_00539F80(&D_00874C40, func_000E16E0, &D_008802A0);
            D_00872C34 = 1;
        }
        D_00872CC0 = &D_00874C40;
    }
    func_000E1A70(D_00872CC0, a); func_001ECAE0(o, a);
}
