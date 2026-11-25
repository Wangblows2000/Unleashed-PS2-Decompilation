// Family template: call another function with the arguments unchanged and return 0
// (`jal f; ...; daddu $v0, $zero, $zero`). @A0@ the callee.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@();
extern "C" s32 func_@SELF@() {
    func_@A0@();
    return 0;
}
