// Family template: forward the address of the member at offset @N0@ of `this` to another function, compiled as a
// tail jump (`j func; addiu $a0, $a0, N`), e.g. a wrapper forwarding to a sub-object. @A0@ the callee.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self + @N0@);
}
