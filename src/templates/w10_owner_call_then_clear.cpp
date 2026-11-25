// Family template: func_@A1@(func_@A0@(this)); func_@A0@(this)->word at +@N0@ = 0 (func_@A0@ = owner getter).
// Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void* s);
extern "C" void func_@A1@(u8* e);
extern "C" void func_@SELF@(void* self) {
    func_@A1@(func_@A0@(self));
    u8* e = func_@A0@(self);
    *(u32*)(e + @N0@) = 0;
}
