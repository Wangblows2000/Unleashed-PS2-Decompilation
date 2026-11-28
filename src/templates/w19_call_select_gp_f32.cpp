// Family template: return func_@A0@() ? D_@A1@ : D_@A2@ with two gp-relative f32 globals. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern f32 D_@A1@;
extern f32 D_@A2@;
extern "C" s32 func_@A0@(void);
extern "C" f32 func_@SELF@(void) {
    if (func_@A0@()) return D_@A1@;
    return D_@A2@;
}
