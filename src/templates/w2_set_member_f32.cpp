// Family template: a setter storing the float argument at offset @N0@ (`jr $ra; swc1 $f12, N($a0)`).
// Owners unknown; the member is addressed by offset @N0@ from `this`.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 v) {
    *(f32*)(self + @N0@) = v;
}
