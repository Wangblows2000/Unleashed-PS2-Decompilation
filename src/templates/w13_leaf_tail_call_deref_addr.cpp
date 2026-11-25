// Family template: tail call func_@A0@((word at +0 of this) + @N0@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(u8** self) {
    func_@A0@(*self + @N0@);
}
