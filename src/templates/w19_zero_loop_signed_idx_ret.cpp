// Family template: for (int i = 0; (u32)i < N; i++) a[i] = 0; return a;  (signed index, unsigned compare: loop entered by a jump to the test). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32* func_@SELF@(s32* a) {
    int i;
    for (i = 0; (u32)i < @N0@; i++) a[i] = 0;
    return a;
}
