// Family template: if the small-data pointer D_@A0@ is set, sets bit 0 of the word at +@N0@ of its object. Real
// names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A0@;
extern "C" void func_@SELF@() {
    u8* o = D_@A0@;
    if (o) *(u32*)(o + @N0@) |= 1;
}
