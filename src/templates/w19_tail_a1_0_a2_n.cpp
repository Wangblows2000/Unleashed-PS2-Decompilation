// Family template: forwarder `return func_@A0@(self, 0, N0);` as a tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* a, s32 b, s32 c);
extern "C" void* func_@SELF@(void* self) {
    return func_@A0@(self, 0, @N0@);
}
