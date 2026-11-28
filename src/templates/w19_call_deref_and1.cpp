// Family template: returns (*(u32*)func_@A0@() & 1) != 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32* func_@A0@(void);
extern "C" s32 func_@SELF@(void) {
    return (*func_@A0@() & 1) != 0;
}
