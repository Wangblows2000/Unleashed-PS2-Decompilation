// Family template: forwarder `return func_@A0@(this->word at +N0, N1);` emitted as a tail call. Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* p, s32 n);
extern "C" void* func_@SELF@(u8* self) {
    return func_@A0@(*(void**)(self + @N0@), @N1@);
}
