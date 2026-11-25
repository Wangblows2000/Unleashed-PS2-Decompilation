// Family template: returns the word at +@N1@ of the object pointed to by the word at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 func_@SELF@(u8* self) {
    return *(u32*)(*(u8**)(self + @N0@) + @N1@);
}
