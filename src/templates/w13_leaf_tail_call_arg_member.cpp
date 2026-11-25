// Family template: tail call func_@A0@(a, b->word at +@N0@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, u32 v);
extern "C" void func_@SELF@(void* a, u8* b) {
    func_@A0@(a, *(u32*)(b + @N0@));
}
