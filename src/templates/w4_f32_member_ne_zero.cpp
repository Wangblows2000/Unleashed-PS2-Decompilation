// Family template: `return this->f@N0@ != 0.0f;` (float member compared with zero). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(const u8* self) {
    return *(const f32*)(self + @N0@) != 0.0f;
}
