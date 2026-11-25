// Family template: returns the word at +@N1@ of the object pointed to by the word at +@N0@ of the object returned
// by func_@A0@(). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@();
extern "C" u32 func_@SELF@() {
    return *(u32*)(*(u8**)(func_@A0@() + @N0@) + @N1@);
}
