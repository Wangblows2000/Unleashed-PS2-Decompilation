// Family template: call another function with the arguments unchanged, discard its result and return the
// constant @N0@ (`jal f; ...; addiu $v0, $zero, N`). @A0@ the callee.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@();
extern "C" s32 func_@SELF@() {
    func_@A0@();
    return @N0@;
}
