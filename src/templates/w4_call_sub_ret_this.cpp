// Family template: `func_@A0@(this+@N0@); return this;` -- initialise an embedded sub-object and return
// this (constructor-like). Real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* sub);
extern "C" u8* func_@SELF@(u8* self) {
    func_@A0@(self + @N0@);
    return self;
}
