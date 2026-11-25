// Family template: tail call func_@A0@(b, word at +@N0@ + word at +@N1@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* b, s32 n);
extern "C" void func_@SELF@(u8* self, void* b) {
    func_@A0@(b, *(s32*)(self + @N0@) + *(s32*)(self + @N1@));
}
