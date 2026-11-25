// Family template: forwarder `return func_@A0@(a, a, b);` emitted as a tail call (e.g. an in-place operation
// `x = x op y`). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* dst, void* a, void* b);
extern "C" void* func_@SELF@(void* a, void* b) {
    return func_@A0@(a, a, b);
}
