// Family template: tail call func_@A0@(a, b, f * (float at +@N0@ of b)). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, u8* b, f32 f);
extern "C" void func_@SELF@(void* a, u8* b, f32 f) {
    func_@A0@(a, b, f * *(f32*)(b + @N0@));
}
