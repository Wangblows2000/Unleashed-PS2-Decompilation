// Family template: if (func_@A0@(self)->u8@@N0@ == 0) func_@A1@(self);
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void* self);
extern "C" void func_@A1@(void* self);
extern "C" void func_@SELF@(void* self) {
    if (func_@A0@(self)[@N0@] == 0) func_@A1@(self);
}
