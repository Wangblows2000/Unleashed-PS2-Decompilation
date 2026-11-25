// Family template: forward the pointer member at offset @N0@ of `this` to another function as its only argument,
// compiled as a tail jump (`j func; lw $a0, N($a0)`), e.g. pimpl/handle wrappers. @A0@ the callee.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(*(void**)(self + @N0@));
}
