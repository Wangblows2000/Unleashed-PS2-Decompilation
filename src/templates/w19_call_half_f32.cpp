// Family template: return 0.5f * func_@A0@(). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@A0@(void);
extern "C" f32 func_@SELF@(void) {
    return 0.5f * func_@A0@();
}
