// Family template: tail call func_@A0@((f32)a). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(f32 x);
extern "C" void func_@SELF@(void* self, s32 a) {
    func_@A0@((f32)a);
}
