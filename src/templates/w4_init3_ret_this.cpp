// Family template: `func_@A0@(this); func_@A1@(this+@N0@); func_@A2@(this+@N1@, 0); return this;`
// (constructor-like initialisation of sub-objects). Real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a);
extern "C" void func_@A1@(void* a);
extern "C" void func_@A2@(void* a, s32 v);
extern "C" u8* func_@SELF@(u8* self) {
    func_@A0@(self);
    func_@A1@(self + @N0@);
    func_@A2@(self + @N1@, 0);
    return self;
}
