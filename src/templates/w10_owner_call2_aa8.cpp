// Family template: e = func_@A0@() (owner); func_@A1@(e, e + 0xAA8, @N0@, 0); func_@A2@(e). Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@();
extern "C" void func_@A1@(u8* e, void* p, s32 a, s32 b);
extern "C" void func_@A2@(u8* e);
extern "C" void func_@SELF@() {
    u8* e = func_@A0@();
    func_@A1@(e, e + 0xAA8, @N0@, 0);
    func_@A2@(e);
}
