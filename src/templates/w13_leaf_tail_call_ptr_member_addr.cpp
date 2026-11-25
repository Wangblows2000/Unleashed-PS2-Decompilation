// Family template: tail call func_@A0@(a, (word at +@N0@ of b) + @N1@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, void* b);
extern "C" void func_@SELF@(void* a, u8* b) {
    func_@A0@(a, *(u8**)(b + @N0@) + @N1@);
}
