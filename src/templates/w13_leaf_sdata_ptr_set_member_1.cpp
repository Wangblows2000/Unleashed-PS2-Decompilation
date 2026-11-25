// Family template: stores 1 at +@N0@ of the object pointed to by the small-data pointer D_@A0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A0@;
extern "C" void func_@SELF@() {
    *(s32*)(D_@A0@ + @N0@) = 1;
}
