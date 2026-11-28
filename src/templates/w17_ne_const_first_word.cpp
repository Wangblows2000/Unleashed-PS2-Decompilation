// Family template: return *(s32*)self != @N0@. 16 bytes. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(s32* p) {
    return *p != @N0@;
}
