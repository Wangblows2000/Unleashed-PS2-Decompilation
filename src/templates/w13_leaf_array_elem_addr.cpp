// Family template: returns the address of +@N1@ in element i of an array of @N0@-byte records starting at this.
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* self, s32 i) {
    return self + i * @N0@ + @N1@;
}
