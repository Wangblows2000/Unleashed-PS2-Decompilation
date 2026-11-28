// Family template: `return func_@A0@(self, *(u8**)(self+@N0@) + @N1@)` tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* a, void* b);
extern "C" void* func_@SELF@(u8* self) {
    return func_@A0@(self, *(u8**)(self + @N0@) + @N1@);
}
