// Family template: returns the word at +@N0@ of the object pointed to by the small-data pointer D_@A0@, or 0 when
// it is null. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A0@;
extern "C" u32 func_@SELF@() {
    u8* o = D_@A0@;
    if (o) return *(u32*)(o + @N0@);
    return 0;
}
