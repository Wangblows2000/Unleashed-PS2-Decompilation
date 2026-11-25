// Family template: sets bit 0 of the u16 at +4 of the owner object func_@A0@(). Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@();
extern "C" void func_@SELF@() {
    u8* e = func_@A0@();
    *(u16*)(e + 4) |= 1;
}
