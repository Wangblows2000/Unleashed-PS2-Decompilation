// Family template: tail call func_@A0@((small-data pointer D_@A1@) + @N0@, @N1@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A1@;
extern "C" void func_@A0@(void* p, s32 k);
extern "C" void func_@SELF@() {
    func_@A0@(D_@A1@ + @N0@, @N1@);
}
