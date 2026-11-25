// Family template: forwarder `return func_@A1@(D_@A0@, arg);` (global object D_@A0@ outside small data passed
// as the first argument), emitted as a tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A0@[];
extern "C" void* func_@A1@(void* obj, void* arg);
extern "C" void* func_@SELF@(void* arg) {
    return func_@A1@(D_@A0@, arg);
}
