// Family template: returns element (u16 at +@N1@) of the word array pointed to by the word at +@N0@. Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 func_@SELF@(u8* self) {
    return (*(u32**)(self + @N0@))[*(u16*)(self + @N1@)];
}
