// Family template: return b % func_@A0@(self) (unsigned). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 func_@A0@(void* a);
extern "C" u32 func_@SELF@(void* self, u32 b) {
    return b % func_@A0@(self);
}
