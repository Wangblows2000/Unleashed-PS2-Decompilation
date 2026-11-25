// Family template: forwarder `return func_@A0@(n, 0, 0, 0);` emitted as a tail call (e.g. operator new
// variants calling the allocator with default arguments). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(u32 n, s32 a, s32 b, s32 c);
extern "C" void* func_@SELF@(u32 n) {
    return func_@A0@(n, 0, 0, 0);
}
