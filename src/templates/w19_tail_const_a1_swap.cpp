// Family template: tail call func_@A0@(self, @N0@, a). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* self, s32 k, s32 a);
extern "C" void func_@SELF@(void* self, s32 a) {
    func_@A0@(self, @N0@, a);
}
