// Family template: returns (u8)func_@A0@(@N0@) as int. Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(s32 a);
extern "C" s32 func_@SELF@() {
    return (u8)func_@A0@(@N0@);
}
