// Family template: p = func_@A0@(); func_@A1@(p + @N2@, @N0@); func_@A1@(p + @N2@, @N1@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void);
extern "C" void func_@A1@(void* p, s32 v);
extern "C" void func_@SELF@(void) {
    u8* p = func_@A0@();
    func_@A1@(p + @N2@, @N0@);
    func_@A1@(p + @N2@, @N1@);
}
