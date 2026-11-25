// Family template: returns the float D_@A0@ (not small data: lui + lwc1). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern f32 D_@A0@[];
extern "C" f32 func_@SELF@() {
    return D_@A0@[0];
}
