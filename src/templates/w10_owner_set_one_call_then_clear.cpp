// Family template: e = func_@A0@(this); f32 at e + @N0@ = 1.0f; func_@A1@(e); func_@A0@(this)->word at +@N1@ = 0.
// Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void* s);
extern "C" void func_@A1@(u8* e);
extern "C" void func_@SELF@(void* self) {
    u8* e = func_@A0@(self);
    *(f32*)(e + @N0@) = 1.0f;
    func_@A1@(e);
    u8* e2 = func_@A0@(self);
    *(u32*)(e2 + @N1@) = 0;
}
