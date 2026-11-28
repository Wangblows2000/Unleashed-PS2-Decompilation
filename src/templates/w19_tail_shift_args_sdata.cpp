// Family template: `func_@A0@(a, D_@A1@, b, c, d)` tail call (small-data word inserted as second argument). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern s32 D_@A1@;
extern "C" void func_@A0@(s32 a, s32 d0, s32 b, s32 c, s32 d);
extern "C" void func_@SELF@(s32 a, s32 b, s32 c, s32 d) {
    func_@A0@(a, D_@A1@, b, c, d);
}
