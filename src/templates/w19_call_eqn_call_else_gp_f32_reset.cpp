// Family template: if (f(self) == N) return g(self); if (G1 != G2) G1 = G2; return G3;  (G* are $gp float globals). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern f32 D_@A0@, D_@A1@, D_@A2@;
extern "C" s32 func_@A3@(void*);
extern "C" f32 func_@A4@(void*);
extern "C" f32 func_@SELF@(void* self) {
    if (func_@A3@(self) == @N0@) {
        return func_@A4@(self);
    }
    if (D_@A1@ != D_@A2@) D_@A1@ = D_@A2@;
    return D_@A0@;
}
