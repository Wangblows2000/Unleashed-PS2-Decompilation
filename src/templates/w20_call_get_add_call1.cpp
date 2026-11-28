// Family template: func_@A1@((u8*)func_@A0@() + @N0@, 1);
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@();
extern "C" void func_@A1@(u8* p, int v);
extern "C" void func_@SELF@() {
    func_@A1@(func_@A0@() + @N0@, 1);
}
