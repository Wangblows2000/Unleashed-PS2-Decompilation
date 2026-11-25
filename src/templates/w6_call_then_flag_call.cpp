// Family template: func_@A0@(this, x); then func_@A1@(this, 1) if x is non-zero, else func_@A1@(this, 0).
// Meanings unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* self, s32 x);
extern "C" void func_@A1@(void* self, s32 flag);
extern "C" void func_@SELF@(void* self, s32 x) {
    func_@A0@(self, x);
    if (x) {
        func_@A1@(self, 1);
    } else {
        func_@A1@(self, 0);
    }
}
