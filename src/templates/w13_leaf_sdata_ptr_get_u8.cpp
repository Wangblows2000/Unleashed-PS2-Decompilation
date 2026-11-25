// Family template: returns the u8 at +@N0@ of the object pointed to by the small-data pointer D_@A0@. Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A0@;
extern "C" u8 func_@SELF@() {
    return *(D_@A0@ + @N0@);
}
