// Family template: *a = func_@A0@(p[1]); *b = func_@A0@(p[2]); *c = func_@A0@(p[3]); return p + 4 (u16 elements; a
// packed-float decoder). Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@A0@(u16 v);
extern "C" u16* func_@SELF@(f32* a, f32* b, f32* c, u16* p) {
    *a = func_@A0@(p[1]);
    *b = func_@A0@(p[2]);
    *c = func_@A0@(p[3]);
    return p + 4;
}
