// Family template: o = word at +@N0@; if b < o's first word, calls func_@A0@(o, b). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* o, s32 b);
extern "C" void func_@SELF@(u8* self, s32 b) {
    s32* o = *(s32**)(self + @N0@);
    if (b < *o) func_@A0@(o, b);
}
