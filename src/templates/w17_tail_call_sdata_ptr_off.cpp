// Family template: tail call func_@A1@(a0, (u8*)D_@A0@ + @N0@) with D_@A0@ a small-data pointer. 12 bytes. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* D_@A0@;
extern "C" void func_@A1@(void* a, void* b);
extern "C" void func_@SELF@(void* a) {
    func_@A1@(a, D_@A0@ + @N0@);
}
