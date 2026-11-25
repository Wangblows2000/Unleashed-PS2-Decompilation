// Family template: returns *func_@A0@(*this). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32* func_@A0@(u32 a);
extern "C" u32 func_@SELF@(u32* self) {
    return *func_@A0@(*self);
}
