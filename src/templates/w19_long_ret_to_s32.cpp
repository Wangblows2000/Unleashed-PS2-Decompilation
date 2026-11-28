// Family template: returns (s32)func_@A0@() where the callee returns a 64-bit long. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" long func_@A0@(void);
extern "C" s32 func_@SELF@(void) {
    return (s32)func_@A0@();
}
