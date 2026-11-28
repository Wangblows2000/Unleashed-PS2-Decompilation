// Family template: func_@A0@(2); func_@A1@(0); func_@A2@(0, 1, 0, 0); func_@A3@(); return @N0@. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(s32 a);
extern "C" void func_@A1@(s32 a);
extern "C" void func_@A2@(s32 a, s32 b, s32 c, s32 d);
extern "C" void func_@A3@(void);
extern "C" s32 func_@SELF@(void) {
    func_@A0@(2);
    func_@A1@(0);
    func_@A2@(0, 1, 0, 0);
    func_@A3@();
    return @N0@;
}
