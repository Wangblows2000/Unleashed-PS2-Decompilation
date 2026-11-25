// Family template: `func_@A1@(func_@A0@(this), @N0@); func_@A2@(this);` Real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* self);
extern "C" void func_@A1@(void* obj, s32 v);
extern "C" void func_@A2@(void* self);
extern "C" void func_@SELF@(void* self) {
    func_@A1@(func_@A0@(self), @N0@);
    func_@A2@(self);
}
