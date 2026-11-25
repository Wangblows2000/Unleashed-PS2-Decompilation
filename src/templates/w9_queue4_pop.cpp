// Family template (TENTATIVE): if !func_@A0@(q) return 0; *out = q[0]; shift q[1..3] down; q[3] = @N0@ (empty);
// return 1. A 4-entry queue of ids.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(s32* q);
extern "C" s32 func_@SELF@(s32* q, s32* out) {
    s32 i;
    if (!func_@A0@(q)) {
        return 0;
    }
    *out = q[0];
    for (i = 1; i < 4; i++) {
        q[i - 1] = q[i];
    }
    q[3] = @N0@;
    return 1;
}
