// Family template: if the word at +@N1@ differs from the word at +@N0@, copies it there. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    s32 v = *(s32*)(self + @N1@);
    if (v != *(s32*)(self + @N0@)) {
        *(s32*)(self + @N0@) = v;
    }
}
