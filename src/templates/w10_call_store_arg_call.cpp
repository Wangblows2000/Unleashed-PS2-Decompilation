// Family template: func_@A0@(this); word at +@N0@ = arg; func_@A1@(this). Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u8* self);
extern "C" void func_@A1@(u8* self);
extern "C" void func_@SELF@(u8* self, u32 v) {
    func_@A0@(self);
    *(u32*)(self + @N0@) = v;
    func_@A1@(self);
}
