// Family template: `func_@A0@(this); if (!arg) func_@A1@(this, 0);` Real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* self);
extern "C" void func_@A1@(void* self, s32 v);
extern "C" void func_@SELF@(void* self, s32 arg) {
    func_@A0@(self);
    if (!arg) {
        func_@A1@(self, 0);
    }
}
