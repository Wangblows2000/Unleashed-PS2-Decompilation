// Family template: calls func_@A0@(this) and stores the constant @N1@ into the 32-bit member at offset
// @N0@ of the returned object. Meanings unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void* self);
extern "C" void func_@SELF@(void* self) {
    u8* p = func_@A0@(self);
    *(s32*)(p + @N0@) = @N1@;
}
