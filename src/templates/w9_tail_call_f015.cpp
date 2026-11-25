// Family template: tail call func_@A0@(this, 0.15f) (float literal in .lit4).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* self, f32 t);
extern "C" void func_@SELF@(void* self) {
    func_@A0@(self, 0.15f);
}
