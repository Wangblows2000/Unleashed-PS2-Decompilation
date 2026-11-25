// Family template: forwarder `return func_@A0@(b, (u8*)a + N0);` emitted as a tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* a, void* b);
extern "C" void* func_@SELF@(u8* a, void* b) {
    return func_@A0@(b, a + @N0@);
}
