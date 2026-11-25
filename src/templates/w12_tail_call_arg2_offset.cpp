// Family template: forwarder `return func_@A0@(a, (u8*)b + N0);` (address of a member of the second argument),
// emitted as a tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* a, void* b);
extern "C" void* func_@SELF@(void* a, u8* b) {
    return func_@A0@(a, b + @N0@);
}
