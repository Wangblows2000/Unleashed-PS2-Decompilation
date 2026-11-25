// Family template: stores a at +@N0@ of the object pointed to by the small-data pointer D_@A0@ when it is non-null.
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A0@;
extern "C" void func_@SELF@(u32 a) {
    u8* o = D_@A0@;
    if (o) *(u32*)(o + @N0@) = a;
}
