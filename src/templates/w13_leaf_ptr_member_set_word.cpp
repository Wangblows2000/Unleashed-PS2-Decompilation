// Family template: stores the word argument at +@N1@ of the object pointed to by the word at +@N0@. Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u32 v) {
    *(u32*)(*(u8**)(self + @N0@) + @N1@) = v;
}
