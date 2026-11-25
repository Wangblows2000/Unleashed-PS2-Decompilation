// Family template: returns 2 if the word at +@N1@ is set, else 1 if the word at +@N0@ is set, else 0.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    s32 r = 0;
    if (*(s32*)(self + @N0@)) r = 1;
    if (*(s32*)(self + @N1@)) r = 2;
    return r;
}
