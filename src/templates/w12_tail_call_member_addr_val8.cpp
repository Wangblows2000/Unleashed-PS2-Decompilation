// Family template: forwarder `return func_@A0@((u8*)self + N0, *v);` where *v is an 8-byte, 4-aligned value
// passed by value (loaded with ldl/ldr), emitted as a tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_VAL8
#define DEF_W12_VAL8
struct W12Val8 { u32 a; u32 b; };
#endif
extern "C" void* func_@A0@(void* p, W12Val8 v);
extern "C" void* func_@SELF@(u8* self, const W12Val8* v) {
    return func_@A0@(self + @N0@, *v);
}
