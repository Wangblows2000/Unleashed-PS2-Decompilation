// Family template: calls func_@A1@(func_@A0@() + @N0@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@();
extern "C" void func_@A1@(void* p);
extern "C" void func_@SELF@() {
    func_@A1@(func_@A0@() + @N0@);
}
