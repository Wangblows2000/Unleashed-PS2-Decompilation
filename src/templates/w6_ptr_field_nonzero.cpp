// Family template: returns whether the 32-bit member at offset @N1@ of the object pointed to by the
// member at offset @N0@ is non-zero. Owner classes and member names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self) {
    return *(s32*)(*(u8**)(self + @N0@) + @N1@) != 0;
}
