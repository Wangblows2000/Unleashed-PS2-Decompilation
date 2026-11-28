// Family template: *(u8*)(func_@A0@() + @N0@) = 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void);
extern "C" void func_@SELF@(void) {
    *(func_@A0@() + @N0@) = 0;
}
