// Family template: calls func_@A0@(this) and clears the 32-bit member at offset @N0@ of the returned
// object. Meanings unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void* self);
extern "C" void func_@SELF@(void* self) {
    *(s32*)(func_@A0@(self) + @N0@) = 0;
}
