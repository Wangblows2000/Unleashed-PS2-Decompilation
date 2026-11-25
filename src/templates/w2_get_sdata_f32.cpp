// Family template: return a float global in the small-data area (`jr $ra; lwc1 $f0, D($gp)`). @A0@ the global.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 D_@A0@;
extern "C" f32 func_@SELF@() {
    return D_@A0@;
}
