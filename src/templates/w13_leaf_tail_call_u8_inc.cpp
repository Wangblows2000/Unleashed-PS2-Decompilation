// Family template: tail call func_@A0@((u8)(a + @N0@)). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u8 a);
extern "C" void func_@SELF@(s32 a) {
    func_@A0@((u8)(a + @N0@));
}
